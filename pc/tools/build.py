"""Prepare generated sources and build turismo.exe (Release, Win32)."""
import os
import argparse
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]


def main():
    argparse.ArgumentParser(description=__doc__).parse_args()
    # MSBuild rejects duplicate case variants of Path/PATH in some host environments.
    env = {key.upper(): value for key, value in os.environ.items()}
    cmake = pathlib.Path('C:/Program Files/CMake/bin/cmake.exe')
    if not cmake.is_file():
        cmake = pathlib.Path(shutil.which('cmake') or 'cmake')
    subprocess.run([sys.executable, str(ROOT / 'pc/tools/prepare_assets.py')], env=env, check=True)
    subprocess.run([sys.executable, str(ROOT / 'pc/tools/prepare_native.py')], env=env, check=True)
    build = ROOT / 'pc/build'
    subprocess.run([str(cmake), '-S', str(ROOT / 'pc'), '-B', str(build),
                    '-G', 'Visual Studio 17 2022', '-A', 'Win32'], env=env, check=True)
    subprocess.run([str(cmake), '--build', str(build), '--config', 'Release', '--parallel', '4'], env=env, check=True)
    print(build / 'Release' / 'turismo.exe')


if __name__ == '__main__':
    main()
