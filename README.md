## QSS Solver 6.3.0
The QSS Solver is a modeling and simulation environment for 
continuous and hybrid systems and it's optimized for large scale model simulation.
The solver is implemented as a set of modules coded in plain C language, 
simulations can be performed using one of the following integration methods:

* QSS methods (the entire family is supported)
* DASSL
* DOPRI
* CVODE
* IDA

Models are described using a subset of the standard Modelica language called μ–Modelica 
(the language specification can be found [here](http://www.cifasis-conicet.gov.ar/jfernandez/micromodelica/micromodelicaspec.pdf)), 
the compiler extracts all the structural information needed and
automatically generates the plain C code that contains an appropiate 
model definition needed by the 
QSS Solver engine together with all the configuration files (makefiles, config, etc.).

The QSS Solver has a simple GUI interface that allows the end-user
to access all the developed tools in a unified way.

The GUI has the following features:

* It has a text editor, where models in μ-Modelica can be defined.
* It invokes the corresponding tools to compile and run simulations.
* It provides debug information in case of errors during the model generation.
* It invokes GnuPlot to plot the simulation output trajectories.
* It shows statistics about simulations (number of steps, simulation time,
etc.).

## Related Publications

[8] Ernesto Kofman, Joaquin Fernandez, Denise Marzorati.
**Compact sparse symbolic Jacobian computation in large systems of ODEs**
Applied Mathematics and Computation

[7] Franco Di Pietro, Joaquin Fernandez, Gustavo Migoni, Ernesto Kofman.
**Mixed-mode state–time discretization in ODE numerical integration**
Journal of Computational and Applied Mathematics 

[6] Gustavo Migoni, Ernesto Kofman, Federico Bergero, Joaquin Fernandez.
**Quantization-based simulation of switched mode power supplies**
Simulation

[5] Federico Bergero, Joaquin Fernandez, Ernesto Kofman, Margarita Portapila.
**Time discretization versus state quantization in the simulation of a one-dimensional advection–diffusion–reaction equation**
Simulation

[4] Federico Bergero, Francesco Casella, Ernesto Kofman, Joaquin Fernandez.
**On the efficiency of quantization-based integration methods for building simulation**
Building Simulation

[3] Joaquin Fernandez, Ernesto Kofman, Federico Bergero.
**A parallel Quantized State System Solver for ODEs**
Journal of Parallel and Distributed Computing

[2] Federico Bergero, Xenofon Floros, Joaquin Fernandez, Ernesto Kofman, Francois Cellier.
**Simulating Modelica models with a Stand–Alone Quantized State Systems Solver**
Proceedings of the 9th International Modelica Conference

[1] Joaquin Fernandez, Ernesto Kofman.
**A stand-alone quantized state system solver for continuous system simulation**
Simulation 


## Components

## MicroModelica Compiler

The MicroModelica compiler allows the user to describe models 
using a subset of the standard Modelica language called μ–Modelica 
(the language specification can be found [here](http://www.cifasis-conicet.gov.ar/jfernandez/micromodelica/micromodelicaspec.pdf)), 
the compiler extracts all the structural information needed and
automatically generates the plain C code that contains an appropiate 
model definition needed by the 
[QSS Solver engine](https://github.com/CIFASIS/qss-solver/tree/qss-solver-dev/src/engine)
together with all the configuration files (makefiles, config, etc.).
The compiler documentation can be found [here](http://www.cifasis-conicet.gov.ar/jfernandez/mmoc/)

## QSS Engine

The QSS Engine is a library that allows the simulation of continuous and hybrid 
systems and it's optimized for large scale model simulation. 
The solver is implemented as a set of modules coded in plain C language, where
the simulated models can contain time and state discontinuities.
Simulations can be performed using one of the following integration methods:

* QSS methods (the entire family is supported)
* DASSL
* DOPRI
* CVODE
* IDA

In order to obtain an executable model, a plain C file that contains the 
following functions must be provided:

* Model definition.
* Model settings.
* Model dependencies (for QSS methods).
* Model Jacobian.
* Model zero-crossing function.
* Model event handlers.
* A function in charge of the simulator data structure initialization.
 
The signature of these functions and the data structures that are used depends 
on the integration method used and they can ve viewed [here](http://www.cifasis-conicet.gov.ar/jfernandez/engine/)

Finally, the file containing the model has to be compiled and linked with the 
engine library.

## QSS Solver GUI

The QSS Solver GUI is a simple interface that allows the end-user
of the QSS Solver to access all the developed tools in a
unified way.

The GUI has the following features:

* It has a text editor, where models in μ-Modelica can be defined.
* It invokes the corresponding tools to compile and run simulations.
* It provides debug information in case of errors during the model generation.
* It invokes GnuPlot to plot the simulation output trajectories.
* It shows statistics about simulations (number of steps, simulation time,
etc.).

The GUI documentation can be found [here](http://www.cifasis-conicet.gov.ar/jfernandez/gui/)


## Distributed MicroModelica User Packages

MicroModelica packages with math helper functions and file manipulation functions that uses the C user libraries described bellow. 

These packages are included in qss-solver, so that in order to use them no aditional annotation 
has to be used (such as package location, include paths, etc), just import the package into the corresponding model.

Available packages:

* math.mo: That contains math utility functions.
* file.mo: That contains file manipulation functions.

Both files are located in the `packages` folder in the root install location.

## C User Libraries

C libraries that contains helper functions used in MicroModelica packages. The Makefile included compiles the source 
files and generates the static library in the lib folder of the qss-solver. 
To compile a new user library, follow these steps:

1. Put the header file in the include directory.

2. Put the source file in the src directory.

3. Add the source file and the target library name in the Makefile.

4. Finally, run make to generate the corresponding static lib.

The generated lib is stored in the default path that the MMOC looks for, so the lib can be directly accesed from MicroModelica
functions.  

## Installation

These are generic installation instructions.

## Dependences

In order to be able to install and compile the QSS Solver, 
the following dependencies must be installed (**Ubuntu 24.04**): 

* bison++
* cmake 
* g++
* gfortran
* gnuplot
* libatlas-base-dev
* libboost1.83-dev
* libcln-dev
* libconfig-dev
* libginac-dev
* libgsl-dev
* libmetis-dev
* libsbml5-dev
* libscotch-dev
* libsuitesparse-dev
* pkgconf
* python3
* qtbase5-dev
* qtbase5-dev-tools
* rapidjson-dev

On **Ubuntu 26.04**, ATLAS and the versioned Boost package are no longer available. Use the same list with these
replacements:

* `libatlas-base-dev` -> `libblas-dev` and `liblapack-dev`
* `libboost1.83-dev` -> `libboost-dev`

Additionally, `flex-old` must be installed:
`sudo apt install ${QSS_SOLVER_ROOT}/src/mmoc/3rd-party/flex/flex-old.deb`

## Basic Installation

The simplest way to compile this package is:

1. `cd` to the directory containing the package's source code (**src**) and create
		 `build` directory to compile the binaries and libraries.
	
2. `cd` to the `build` directory and run `cmake ..` to install all the binary files and the libraries.
	
3. Type `make` to build the libraries and binary files.

4. Type `make install` to install the package, the binaries are located in the bin folder and the libraries 
		are located in the lib folder. 

## Makefile options and targets

* Type `make help` to check the available targets and compile options.

## retQSS (optional)

retQSS is a geometry and particle tracking library for μ-Modelica models. It is built together with the engine
(`make engine`) and the user libraries (`make usr`). It requires the following additional dependencies:

* libcgal-dev (CGAL 5.0 or later, used header-only)
* libgmp-dev
* libmpfr-dev

The build is controlled by the CMake cache option `QSS_ENABLE_RETQSS`:

* `AUTO` (default): retQSS is built only if CGAL, GMP and MPFR are found. Otherwise CMake prints a warning and
  the rest of the solver is built without it.
* `ON`: retQSS is required. CMake stops with an error if a dependency is missing.
* `OFF`: retQSS is not built.

Set it when configuring the top-level build. It is forwarded to the engine and user library builds. From the
`src` folder:

```bash
mkdir -p build && cd build
cmake -DQSS_ENABLE_RETQSS=ON ..
make && make install
```

To print the retQSS debug traces, also pass `-DQSS_RETQSS_DEBUG=ON`.

When retQSS is built, `make install` installs:

* `libretqss.a` (`libretqssd.a` for the debug build), the retQSS library.
* `libretqss-pic.a`, `libretqss-md.a`, `libretqss-boids.a`, `libretqss-covid19.a` and `libretqss-indinf.a`, the
  domain helper libraries.

The matching μ-Modelica packages are in the `packages` folder: `retQSS.mo`, `retQSS_PIC.mo`, `retQSS_md.mo`,
`retQSS_boids.mo`, `retQSS_covid19.mo` and `retQSS_indinf.mo`. retQSS models can only be simulated with the
sequential QSS integrator.

### Running the retQSS examples

The examples are in `models/retqss`, one folder per model, each with its geometry in a `geom` folder:

* `bouncing_ball`: a ball bouncing inside a 3D box.
* `helix`: a particle following a helical trajectory in a 3D cube mesh.
* `balls_and_rocks`: balls moving in a geometry with rocks that make them bounce.
* `plasma`: a simple plasma model using the particle-in-cell method (uses `retQSS_PIC.mo`).
* `boids`: 3D boids flocking inside a torus (uses `retQSS_boids.mo`).

The models load their geometry from the relative path `geom/<file>.vtk`, so the simulation must be run from the
example folder. With the `MMOC_*` environment variables set (see `bin/exportvars.sh`), compile and run a model
from its folder:

```bash
cd models/retqss/bouncing_ball
$MMOC_BIN/mmoc bouncing_ball.mo
make -f bouncing_ball.makefile
./bouncing_ball
```

The output trajectories (`.dat` files) and the simulation log (`bouncing_ball.log`) are written to the same
folder. The other examples are run the same way, replacing `bouncing_ball` with the model name.

The GUI runs simulations in `$MMOC_OUTPUT/<model>`. To run an example from the GUI, first copy its `geom` folder
there, for example `mkdir -p $MMOC_OUTPUT/bouncing_ball && cp -r models/retqss/bouncing_ball/geom
$MMOC_OUTPUT/bouncing_ball/`.

## Running on Windows (WSL)

QSS Solver runs on Windows 11 inside Ubuntu under the Windows Subsystem for Linux (WSL). The GUI is displayed
through WSLg, which is included in Windows 11, so no X server is needed.

### Prerequisites

1. Ubuntu must run under **WSL2** (WSL1 cannot display the GUI). In PowerShell, run `wsl -l -v` and check
   that the VERSION column says `2`. If it does not, run `wsl --set-version Ubuntu 2`.
2. Update WSL once, so that the GUI support is current: `wsl --update`, then `wsl --shutdown`, and reopen Ubuntu.

### Installation

1. Check your Ubuntu version with `lsb_release -d` and download the matching package:
   * Ubuntu 26.04: `qss-solver-X.Y.Z-u26.deb`
   * Ubuntu 24.04: `qss-solver-X.Y.Z.deb`
2. Copy the package into your Linux home folder and install it with `apt`, which also installs the
   required dependencies (`dpkg -i` does not):

   ```bash
   cp /mnt/c/Users/<windows-user>/Downloads/qss-solver-X.Y.Z.deb ~/
   sudo apt install ~/qss-solver-X.Y.Z.deb
   ```

3. Start QSS Solver from an Ubuntu terminal. `run.sh` must be run from its own folder:

   ```bash
   cd /opt/CIFASIS-CONICET/qss-solver/bin && ./run.sh
   ```

   On the first run, the application is copied to `~/qss-solver`.

### Working with models

No folder mapping is needed. Keep your models inside Ubuntu, under `~/qss-solver/models`:

* To open them from Windows, go to `\\wsl$\Ubuntu\home\<linux-user>\qss-solver` in File Explorer.
* Windows drives are available inside Ubuntu under `/mnt` (for example, `C:` is `/mnt/c`). To bring existing
  models in, copy them: `cp -r /mnt/c/path/to/models ~/qss-solver/models/`.

Do not install, build or simulate from `/mnt/c`. On Windows drives, symbolic links and file permissions do not
work as on Linux, and compiling is much slower.

### Troubleshooting

* **`error while loading shared libraries: libqtermwidget5.so.0`**: the package is not installed inside
  Ubuntu, `qss-solver` was started directly instead of through `run.sh`, or the files were copied or extracted
  from Windows and their symbolic links were lost. Install the `.deb` as described above and start the
  application with `run.sh`.
* **The window does not appear**: check that Ubuntu runs under WSL2 and update WSL (see Prerequisites).

## Changelog

## [6.3.0] - 14-12-2026

### Added
- **retQSS integration**: geometry and particle tracking library for μ-Modelica models, built together with the engine and the user libraries. Controlled by the new `QSS_ENABLE_RETQSS` CMake option (`AUTO` by default: built only if CGAL, GMP and MPFR are found; `ON`; `OFF`).
- **New retQSS μ-Modelica packages** `retQSS`, `retQSS_PIC`, `retQSS_md`, `retQSS_boids`, `retQSS_covid19` and `retQSS_indinf`, with their domain helper libraries.
- **Ubuntu 26.04 support**: the solver builds on Ubuntu 26.04 and a new `qss-solver-X.Y.Z-u26.deb` package is provided. `build.sh` detects the Ubuntu release and selects the matching package configuration.

### Fixed
- **Event handlers** compute the next time of all the reinitialized state variables before updating the derivatives.
- **Code generation** for external function scalar argument modifiers.
- **Code generation** for literal string arguments in expressions.
- **Code generation** for the order of initial variable dependencies.
- **Concurrent compilations** no longer overwrite each other's temporary files.
- **Output index** in the batch simulation log.
- **Compilation** with GCC 15 and CMake 4.

### Changed
- Generated model makefiles link against `BLAS` and `LAPACK` instead of `ATLAS`, which is no longer available in Ubuntu 26.04.

## [6.2.3] - 20-11-2026

### Added
- **Generate algebraic loop code** for variable arrays definition. 

### Fixed
- **Code generation** for multi-loop 2D array equations .
- **Code generation** for array variable start modifier.

## [6.2.2] - 14-10-2026

### Added
- **New VS code extension** that can be used instead of the GUI. 

### Fixed
- **Solve loop variable assignment** segfault is fixed.
- **Code Scanning alerts** from GitHub fixed.

## Licensing

Please see the file called LICENSE.

## Bug Reporting

Report bugs to: fernandez@cifasis-conicet.gov.ar
