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
    void build(std::span<const GpuCommand> commands,GpuRect region,std::size_t cpu_index_limit=std::size_t(-1)){
        const int nx=(region.x1-region.x0+16)/16,ny=(region.y1-region.y0+16)/16;
        const std::size_t stride=std::size_t(nx)+1;
        grid.assign(stride*(ny+1),0);
        auto tiles=[&](const GpuCommand& c){
            int x0=std::max(c.x0(),region.x0),y0=std::max(c.y0(),region.y0);
            int x1=std::min(c.x1(),region.x1),y1=std::min(c.y1(),region.y1);
            if(x0>x1 || y0>y1)return GpuRect{};
            return GpuRect{(x0-region.x0)/16,(y0-region.y0)/16,(x1-region.x0)/16,(y1-region.y0)/16};
        };
        for(const auto& c:commands){
            auto b=tiles(c);if(b.empty())continue;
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
        if(total>cpu_index_limit){indices.clear();return;}
        indices.resize(std::size_t(total));
        cursors=offsets;
        for(std::size_t i=0;i<commands.size();++i){
            auto b=tiles(commands[i]);
            for(int y=b.y0;y<=b.y1;++y)for(int x=b.x0;x<=b.x1;++x)
                indices[cursors[std::size_t(y)*nx+x]++]=std::uint32_t(i);
        }
    }
};
}
