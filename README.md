# SlicerVESPA

SlicerVESPA is a [3D Slicer](https://www.slicer.org/) extension that exposes a set
of surface-mesh processing algorithms as command-line (CLI) modules. The algorithms
come from [CGAL](https://www.cgal.org/) (the Computational Geometry Algorithms
Library) and are wrapped as VTK filters by Kitware's
[VESPA](https://gitlab.kitware.com/vtk/meshing/vespa) library.

## Modules

All modules take a surface model as input and write a processed surface model as
output. Input meshes can be read from any of the common surface formats — `.vtp`,
`.vtk`, `.ply`, `.obj`, `.stl`, `.byu` or `.g` — with the reader chosen from the
file extension. The output is written as XML PolyData (`.vtp`), or as legacy VTK
(`.vtk`) when the output path ends in `.vtk`. They appear under the **VESPA**
category in the module finder, and
can also be run from Python like any other CLI module. Each module wraps a CGAL
algorithm — follow the documentation link for the algorithm details and parameters.

| Module | What it does | Algorithm docs |
|--------|--------------|----------------|
| **Alpha Wrapping** | Computes a watertight, 2-manifold surface that tightly "shrink-wraps" the input mesh. Useful for repairing meshes that are non-manifold, self-intersecting, or contain holes. | [CGAL 3D Alpha Wrapping](https://doc.cgal.org/latest/Alpha_wrap_3/index.html) |
| **Boolean Operation** | Computes the boolean combination — union, intersection, or difference — of two triangulated surface meshes via mesh corefinement. | [CGAL Polygon Mesh Processing](https://doc.cgal.org/latest/Polygon_mesh_processing/index.html) |
| **Isotropic Remesher** | Remeshes a surface toward a uniform target edge length, optionally preserving sharp feature edges. | [CGAL Polygon Mesh Processing](https://doc.cgal.org/latest/Polygon_mesh_processing/index.html) |
| **Mesh Subdivision** | Refines and smooths a mesh by recursively subdividing its faces (Catmull-Clark, Loop, Doo-Sabin, or √3 schemes). | [CGAL 3D Surface Subdivision Methods](https://doc.cgal.org/latest/Subdivision_method_3/index.html) |
| **Patch Filling** | Fills holes in a surface by triangulating each boundary and optionally fairing the new patch to a target continuity (C0/C1/C2). | [CGAL Polygon Mesh Processing](https://doc.cgal.org/latest/Polygon_mesh_processing/index.html) |
| **Shape Smoothing** | Smooths a surface using mean-curvature flow, reducing noise while preserving overall shape. | [CGAL Polygon Mesh Processing](https://doc.cgal.org/latest/Polygon_mesh_processing/index.html) |

## Building

SlicerVESPA is built as a standard Slicer superbuild extension. Its dependencies
(CGAL, Boost, Eigen3 and VESPA) are downloaded and built automatically. CGAL is
configured with `CGAL_DISABLE_GMP=ON` and uses Boost.Multiprecision for exact
arithmetic, so **no GMP/MPFR binaries are required or shipped** on any platform.
VESPA is linked statically, so the resulting CLI executables are self-contained.

### Against a Slicer build

```
$ cmake -S SlicerVESPA -B SlicerVESPA-build -DSlicer_DIR=Slicer-build
$ cmake --build SlicerVESPA-build --config Release
$ cmake --install SlicerVESPA-build --config Release --prefix SlicerVESPA-install
```

### In a SlicerCAT application

```
set(Slicer_EXTENSION_SOURCE_DIRS <path-to-SlicerVESPA>)
```

## Usage

The modules are in the **VESPA** folder of the Slicer module finder. They can also be
called from Python code like any other CLI module.

## License

The SlicerVESPA source code is distributed under the terms in
[LICENSE.txt](LICENSE.txt).

Note that CGAL is dual-licensed, and the algorithms used here are only available
under the GPL. The CLI modules are therefore built as **separate-process
executables** (`EXECUTABLE_ONLY`) so that CGAL/VESPA code runs as a separate process
("mere aggregation") rather than inside the host application. The distributed CLI
binaries link CGAL and are consequently governed by the **GPLv3** license.
