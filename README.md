# SlicerVESPA

Robust mesh boolean operations for [3D Slicer](https://www.slicer.org/), powered by
[CGAL](https://www.cgal.org/) exact corefinement through Kitware's
[VESPA](https://gitlab.kitware.com/vtk/meshing/vespa) library.

## Modules

### VESPA Boolean Operations (CGAL)

A command-line (CLI) module computing `union`, `intersection`, `difference` (A − B) and
`difference2` (B − A) between two closed triangulated surface meshes.

Robustness features:

- CGAL **exact corefinement** (`corefine_and_compute_*`) instead of floating-point clipping —
  no coplanar-face failures.
- **Input repair**: polygon soup repair, duplication of non-manifold "pinch" vertices
  (e.g. extruded text glyphs), border stitching, hole filling.
- Optional retries with a tiny random translation of input B
  (`--numberOfRetries`, `--translateRandomly`, matching the semantics of the
  CombineModels module from SlicerSandbox).

Example use from Slicer's Python console (runs in a **separate process**):

```python
parameters = {
  "inputModelA": modelNodeA,
  "inputModelB": modelNodeB,
  "outputModel": outputModelNode,
  "operation": "union",
}
cliNode = slicer.cli.runSync(slicer.modules.vespabooleanoperations, None, parameters)
```

## Licensing

- **This repository (source code): BSD-3-Clause** (same as upstream VESPA).
- **Distributed binaries: GPLv3**, because they link the open-source release of CGAL.
  Holders of a commercial CGAL license from GeometryFactory may distribute their own
  builds under different terms.

The CLI modules are built `EXECUTABLE_ONLY` on purpose: they always run as a separate
process and exchange data with the calling application only through files and
command-line arguments. Under the FSF's "mere aggregation" doctrine, applications that
invoke them this way remain separate works and keep their own licenses (for example,
BSD-licensed extensions such as BoneReconstructionPlanner can call this module without
becoming GPL). Do not convert these modules to shared-library CLIs — that would load
GPL code into the calling process.

## Build

Requires a 3D Slicer build tree (standard C++ extension build):

```bash
cmake -S SlicerVESPA -B SlicerVESPA-build -DSlicer_DIR=/path/to/Slicer-SuperBuild/Slicer-build -DCMAKE_BUILD_TYPE=Release
cmake --build SlicerVESPA-build -j$(nproc)
```

The superbuild automatically downloads and builds all dependencies (no system
packages required):

- Boost 1.86.0 (headers only — with `CGAL_DISABLE_GMP=ON`, Boost.Multiprecision
  provides the exact number types, so GMP/MPFR are not needed),
- Eigen 3.4.0 (headers only),
- CGAL 6.0.1 (header-only),
- VESPA (pinned commit, small compatibility patch for CGAL 6), built as **static** VTK
  modules against Slicer's VTK, so the CLI executable is self-contained.

To use system-installed dependencies instead (e.g. `libboost-dev`, `libeigen3-dev`),
configure with `-DSlicerVESPA_USE_SYSTEM_Boost=ON` and/or
`-DSlicerVESPA_USE_SYSTEM_Eigen3=ON`.
