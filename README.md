# Qt Time Series Charts #

The Qt Time Series Charts enables you to create interactive charts visualising time series data in QML.

[Documentation](https://mishurov.github.io/qttimeseriescharts)

Documentation is generated with QDoc and the Qt's offline templates with minor tweaks, visually it differs from the Qt's official online documentation but it is consistent with my local development and what I expect to see after the static documentation files are deployed and served.

![Trading](./doc/images/charts-trading.png "Trading")

![Line Area](./doc/images/charts-linearea.png "Line Area")

## Videos made during development ##
* [Overview](https://www.youtube.com/watch?v=pXSUQIV_oxE)
* [Fluidity](https://www.youtube.com/watch?v=0j6NmqfgPng)


## Building the library with examples ##
The instructions assume that Qt binary distribution is installed in default locations and the version is 6.10.3.

### Building on Linux ###
```sh
# set up python environment for bindings
mkdir ./linux-build-python-env
python3 -m venv ./linux-build-python-env/env
source ./linux-build-python-env/env/bin/activate
pip install --index-url=https://download.qt.io/official_releases/QtForPython/ --trusted-host download.qt.io shiboken6==6.10.3 pyside6==6.10.3 shiboken6_generator==6.10.3
curl --output-dir ./linux-build-python-env -L -O https://download.qt.io/development_releases/prebuilt/libclang/libclang-release_20.1.3-based-linux-Debian-11.6-gcc10.2-arm64.7z
7z x ./linux-build-python-env/libclang-release_20.1.3-based-linux-Debian-11.6-gcc10.2-arm64.7z -o./linux-build-python-env

# build project
mkdir ./linux-build
cd ./linux-build
# deactivate
# source ../linux-build-python-env/env/bin/activate
export LLVM_INSTALL_DIR=$PWD/../linux-build-python-env/libclang
cmake -D CMAKE_PREFIX_PATH="$HOME/Qt/6.10.3/gcc_64" ../examples/
make

# link bindings to site-packages
rm -f $(python -c "import site; print(site.getsitepackages()[0])")/PyQtTimeSeriesCharts.abi3.so
ln -s $PWD/QtTimeSeriesCharts/PyQtTimeSeriesCharts.abi3.so $(python -c "import site; print(site.getsitepackages()[0])")/PyQtTimeSeriesCharts.abi3.so

# tests
./QtTimeSeriesCharts/Tests/runQtTimeSeriesChartsTests
# binary
./appQtTimeSeriesChartsExamples
# bindings
python ../examples/main.py
```
### Building on Macos ###
```sh
# set up python environment for bindings
mkdir ./macos-build-python-env
python3 -m venv ./macos-build-python-env/env
source ./macos-build-python-env/env/bin/activate
pip install --index-url=https://download.qt.io/official_releases/QtForPython/ --trusted-host download.qt.io shiboken6==6.10.3 pyside6==6.10.3 shiboken6_generator==6.10.3
curl --output-dir ./macos-build-python-env -L -O https://download.qt.io/development_releases/prebuilt/libclang/libclang-release_20.1.3-based-macos-universal.7z
brew install p7zip
7z x ./macos-build-python-env/libclang-release_20.1.3-based-macos-universal.7z -o./macos-build-python-env

# it is not necessary to install CMake, CMake packaged with Qt can be used too
brew install cmake

# build project
mkdir ./macos-build
cd ./macos-build
# deactivate
# source ../macos-build-python-env/env/bin/activate
export LLVM_INSTALL_DIR=$PWD/../macos-build-python-env/libclang
cmake -D CMAKE_PREFIX_PATH="$HOME/Qt/6.10.3/macos" ../examples/
make

# link bindings to site-packages
rm -f $(python -c "import site; print(site.getsitepackages()[0])")/PyQtTimeSeriesCharts.abi3.so
ln -s $PWD/QtTimeSeriesCharts/PyQtTimeSeriesCharts.abi3.so $(python -c "import site; print(site.getsitepackages()[0])")/PyQtTimeSeriesCharts.abi3.so

# tests
./QtTimeSeriesCharts/Tests/runQtTimeSeriesChartsTests
# binary
./appQtTimeSeriesChartsExamples
# bindings
python ../examples/main.py
```

### Building on Windows ###
The instructions for Windows are for Git Bash. Python bingings can be linked to the official PySide only if built with MSVC as Release. MinGW builds can't be linked to PySide and Shiboken binary libraries from PyPI
#### MSVC  ####
```sh
# download installer from python.org/downloads and install python
# download installer from 7-zip.org/download.html and install 7zip
# download installer from https://cmake.org/download and install Cmake
# it is not necessary to install CMake, CMake packaged with Qt can be used too
# add to PATH (Search "env". Edit the system environment variables)
# C:\Qt\6.10.3\msvc2022_64\bin
# C:\Qt\Tools\Ninja
# C:\Program Files\7-Zip
# install MSVC and Windows SDK (without IDE)
winget install -e --id Microsoft.VisualStudio.2022.BuildTools --override "--passive --wait --add Microsoft.VisualStudio.Component.VC.Tools.x86.x64"
# the command will show available SDK versions
winget search Microsoft.WindowsSDK
winget install -e --id Microsoft.WindowsSDK.10.0.28000

# set up python environment for bindings
mkdir ./windows-build-python-env
python3 -m venv ./windows-build-python-env/env
source ./windows-build-python-env/env/Scripts/activate
pip install --index-url=https://download.qt.io/official_releases/QtForPython/ --trusted-host download.qt.io shiboken6==6.10.3 pyside6==6.10.3 shiboken6_generator==6.10.3
curl --output-dir ./windows-build-python-env -L -O https://download.qt.io/development_releases/prebuilt/libclang/libclang-release_20.1.3-based-windows-vs2019_64.7z
7z x ./windows-build-python-env/libclang-release_20.1.3-based-windows-vs2019_64.7z -o./windows-build-python-env
# this script enables to set MSVC environment in Git Bash
curl -o ./windows-build-python-env/vcvarsall.sh https://raw.githubusercontent.com/nathan818fr/vcvars-bash/refs/heads/main/vcvarsall.sh

# build project
mkdir ./windows-build
cd ./windows-build
# deactivate
# source ../windows-build-python-env/env/Scripts/activate
export LLVM_INSTALL_DIR=$PWD/../windows-build-python-env/libclang
eval "$(../windows-build-python-env/vcvarsall.sh x64)"
cmake -G 'Ninja' -D CMAKE_BUILD_TYPE='Release' -D CMAKE_PREFIX_PATH='C:\Qt\6.10.3\msvc2022_64' ../examples
ninja

# link bindings to site-packages
rm -f $(python -c "import site; print(site.getsitepackages()[-1])")/PyQtTimeSeriesCharts.pyd
ln -s $PWD/QtTimeSeriesCharts/PyQtTimeSeriesCharts.pyd $(python -c "import site; print(site.getsitepackages()[-1])")/PyQtTimeSeriesCharts.pyd

# tests
./runQtTimeSeriesChartsTests.exe
# binary
./appQtTimeSeriesChartsExamples.exe
# bindings
python ../examples/main.py
```
#### MinGW  ####
```sh
# download installer from https://cmake.org/download/ and install Cmake (Linux and MacOS built with 4.3.1)
# it is not necessary to install CMake, CMake packaged with Qt can be used too
# add to PATH (Search "env". Edit the system environment variables)
# C:\Qt\6.10.3\mingw_64\bin
# C:\Qt\Tools\mingw1310_64\bin

mkdir ./windows-build
cd ./windows-build

cmake -G 'MinGW Makefiles' -D CMAKE_PREFIX_PATH='C:\Qt\6.10.3\mingw_64' ../examples
mingw32-make
# test
./runQtTimeSeriesChartsTests.exe
# binary
./appQtTimeSeriesChartsExamples.exe
```

### Building documentation on Debian ###
```sh
sudo apt install libclang-dev clang libclang-cpp-dev
mkdir ./doc-build
cd ./doc-build
cmake -D CMAKE_PREFIX_PATH="$HOME/Qt/6.10.3/gcc_64" ../doc/
make
```

## Techical debt ##

* Rendering still can't keep at 60 FPS framerate with large amounts of visible data.
It should be optimised. The bottlenek is geometry computations in the loop for every visible item.
The most meaningful solution is to move some of the computations to vertex shaders.
Probably even load all the vertices on data update and then update
only uniforms to scale data. Rounded corners, probably strokes and dash patterns,
some other local geometry can be computed in vertex shaders as it is. Unfortunately
it requires some time and funding, to don't starve while doing that.

* The QTimeAxis class is too specific. The module needs a more abstract class
such as QOrdinalAxis as a base for handling any series containing
discrete values that can be arranged in ascending order: numbers, strings.

* More profiling and optimisation needed. The order of emitting signals
and updates should also be revised.

* Add two scatter graphs (n-gons with varying radiuses and colors) to examples.

* Move more functions in QSimpleTableModel to its private class.

* Remove repetitions in series renderers, organise it in a more consise way.

* Refactor, cover the project with more tests, add QML tests too. Some of it probably
can be done with the modern AI tools but they require the commercial license.

* Documentation should be revised for typos, errors, especially qml commands
which are less strict than C++, and so on. The initial documentation
was made in an urgent manner without proper checks. Add more detailed descriptions.

* Add Python bindings for model mappers.

* Set up packaging. Set up Python bindings with PyQt-builder.
