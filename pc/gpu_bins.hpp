#pragma once
#include "gpu_backend.hpp"
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace turismo {
// Stable command lists in O(commands + tiles + actual overlaps), rather than
// testing every command against every tile on the GPU. Scratch storage survives
// frames; command order, inclusive bounds and clipped edge tiles are preserved.
struct GpuBins {
    std::vector<std::uint32_t> offsets, indices, grid, cursors;
    std::vector<GpuRect> bounds;
    bool opaque_scan{}, needs_setup{};
    void build(std::span<const GpuCommand> commands,GpuRect region){
        const int nx=(region.x1-region.x0+16)/16,ny=(region.y1-region.y0+16)/16;
        const std::size_t stride=std::size_t(nx)+1;
        grid.assign(stride*(ny+1),0);
        needs_setup=false;
        bounds.clear();
        bounds.reserve(commands.size());
        std::size_t overwriters=0;
        auto tiles=[&](const GpuRect& c){
            int x0=std::max(c.x0,region.x0),y0=std::max(c.y0,region.y0);
            int x1=std::min(c.x1,region.x1),y1=std::min(c.y1,region.y1);
            if(x0>x1 || y0>y1)return GpuRect{};
            return GpuRect{(x0-region.x0)/16,(y0-region.y0)/16,(x1-region.x0)/16,(y1-region.y0)/16};
        };
        for(const auto& c:commands){
            // Gather shader bounds and count opaque commands in the same
            // pass over the large command records as the tile histogram.
            bounds.push_back({c.x0(),c.y0(),c.x1(),c.y1()});
            const auto flags=c.w[GpuCommand::Flags];
            needs_setup |= (flags&GpuCommand::SetupTriangle)!=0;
            if((flags&15u)<=GpuCommand::Rectangle && !(flags&(GpuCommand::Textured|GpuCommand::Blend|GpuCommand::CheckMask)))++overwriters;
            auto b=tiles(bounds.back());if(b.empty())continue;
            ++grid[b.y0*stride+b.x0];--grid[b.y0*stride+b.x1+1];
            --grid[(b.y1+1)*stride+b.x0];++grid[(b.y1+1)*stride+b.x1+1];
        }
        offsets.resize(std::size_t(nx)*ny+1);
        std::uint64_t total=0;
        for(int y=0;y<ny;++y){
            std::uint32_t row=0;
            for(int x=0;x<nx;++x){
                auto at=y*stride+x;row+=grid[at];
                grid[at]=row+(y?grid[at-stride]:0);
                offsets[std::size_t(y)*nx+x]=std::uint32_t(total);
                total+=grid[at];
            }
        }
        if(total>0x3fffffffull)throw std::runtime_error("Vulkan: draw batch too large");
        offsets.back()=std::uint32_t(total);
        // Large projected primitives can touch millions of tiles per frame.
        // Keep only counts on the CPU and let the GPU populate those lists.
        opaque_scan=overwriters>1 && overwriters>=commands.size()/8;
        const auto cpu_index_limit=opaque_scan?1048576u:32768u;
        if(total>cpu_index_limit){indices.clear();return;}
        indices.resize(std::size_t(total));
        cursors=offsets;
        for(std::size_t i=0;i<commands.size();++i){
            auto b=tiles(bounds[i]);
            for(int y=b.y0;y<=b.y1;++y)for(int x=b.x0;x<=b.x1;++x)
                indices[cursors[std::size_t(y)*nx+x]++]=std::uint32_t(i);
        }
    }
};
}
