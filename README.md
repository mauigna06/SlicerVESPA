# VespaCLI

VespaCLI is a Slicer extension that makes [VESPA](https://gitlab.kitware.com/vtk-cgal/vespa) algorithms available in Slicer.

# Algorithms
The following algorithms are available:
 - Alpha wrapping
 - Boolean Operation
 - Isotropic Remesher
 - Mesh Subdivision
 - Patch Filling
 - Shape Smoothing

# Building

VespaCLI can be built against any Slicer build, or built as an extension in a SlicerCAT

### Against a Slicer build:
```
$ cmake -S VespaCLI -B VespaCLI-build -DSlicer_DIR=... -DSlicerExecutionModel_DIR=...
$ cmake --build VespaCLI-build
```

### In a SlicerCAT application
```
set(Slicer_EXTENSION_SOURCE_DIRS <path-to-VespaCLI>)
```

# Usage

Modules are in the Vespa folder in slicer module finder. They can also be called from python code like any other CLI module.

# License

VespaCLI is distributed under the terms of the VTK-CGAL license, see LICENSE.txt for details
