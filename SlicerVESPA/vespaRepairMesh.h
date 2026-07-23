#ifndef vespaRepairMesh_h
#define vespaRepairMesh_h

// VTK includes
#include <vtkCellArray.h>
#include <vtkIdList.h>
#include <vtkNew.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkSmartPointer.h>

// CGAL includes
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/Polygon_mesh_processing/orient_polygon_soup.h>
#include <CGAL/Polygon_mesh_processing/polygon_soup_to_polygon_mesh.h>
#include <CGAL/Polygon_mesh_processing/repair_polygon_soup.h>
#include <CGAL/Polygon_mesh_processing/repair_self_intersections.h>
#include <CGAL/Polygon_mesh_processing/self_intersections.h>
#include <CGAL/Polygon_mesh_processing/stitch_borders.h>
#include <CGAL/Polygon_mesh_processing/triangulate_faces.h>
#include <CGAL/Surface_mesh.h>
#include <CGAL/boost/graph/helpers.h>

#include <iostream>
#include <string>
#include <vector>

// Mesh repair utilities shared by the CLI modules that need a valid, closed,
// non-self-intersecting 2-manifold (e.g. vespaRepairMesh exposes it directly,
// vespaBooleanOperation repairs its operands before CGAL corefinement). The
// functions are inline so each module can include this header and compile them
// into its own standalone executable.
namespace vespa
{

namespace PMP = CGAL::Polygon_mesh_processing;
using Kernel = CGAL::Exact_predicates_inexact_constructions_kernel;
using SurfaceMesh = CGAL::Surface_mesh<Kernel::Point_3>;

//------------------------------------------------------------------------------
inline void polyDataToSoup(vtkPolyData* polyData, std::vector<Kernel::Point_3>& points,
  std::vector<std::vector<std::size_t>>& polygons)
{
  points.reserve(polyData->GetNumberOfPoints());
  for (vtkIdType pointId = 0; pointId < polyData->GetNumberOfPoints(); ++pointId)
  {
    double coordinates[3];
    polyData->GetPoint(pointId, coordinates);
    points.emplace_back(coordinates[0], coordinates[1], coordinates[2]);
  }

  polygons.reserve(polyData->GetNumberOfCells());
  vtkCellArray* faces = polyData->GetPolys();
  vtkNew<vtkIdList> facePointIds;
  faces->InitTraversal();
  while (faces->GetNextCell(facePointIds))
  {
    std::vector<std::size_t> polygon;
    polygon.reserve(facePointIds->GetNumberOfIds());
    for (vtkIdType i = 0; i < facePointIds->GetNumberOfIds(); ++i)
    {
      polygon.push_back(static_cast<std::size_t>(facePointIds->GetId(i)));
    }
    polygons.push_back(std::move(polygon));
  }
}

//------------------------------------------------------------------------------
// Rebuild the mesh as a valid, closed, outward-orientable manifold using CGAL
// polygon soup repair. Non-manifold vertices are duplicated so the result is a
// proper 2-manifold that CGAL corefinement accepts. Returns nullptr on hard
// failure; sets `closed` to whether the repaired mesh bounds a volume.
inline vtkSmartPointer<vtkPolyData> repairWithCGAL(vtkPolyData* polyData, const std::string& label,
  bool& closed)
{
  closed = false;

  std::vector<Kernel::Point_3> points;
  std::vector<std::vector<std::size_t>> polygons;
  polyDataToSoup(polyData, points, polygons);

  SurfaceMesh mesh;
  try
  {
    PMP::repair_polygon_soup(points, polygons);
    if (!PMP::orient_polygon_soup(points, polygons))
    {
      std::cerr << label
                << ": mesh was not orientable as-is; non-manifold vertices were duplicated."
                << std::endl;
    }
    PMP::polygon_soup_to_polygon_mesh(points, polygons, mesh);
    PMP::stitch_borders(mesh);
    if (!CGAL::is_triangle_mesh(mesh))
    {
      PMP::triangulate_faces(mesh);
    }

    // Corefinement refuses inputs that self-intersect in the corefined region.
    // Real-world inputs (decimated/smoothed segmentation surfaces) often carry
    // a few tiny localized self-intersections, so remove them by local
    // remeshing (remove the offending faces and refill the holes).
    if (PMP::does_self_intersect(mesh))
    {
      std::cerr << label << ": mesh self-intersects; attempting local repair." << std::endl;
      if (PMP::experimental::remove_self_intersections(mesh))
      {
        std::cerr << label << ": self-intersections resolved." << std::endl;
      }
      else
      {
        std::cerr << label
                  << ": some self-intersections could not be resolved; the boolean operation "
                     "may fail."
                  << std::endl;
      }
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << label << ": CGAL exception while repairing mesh: " << e.what() << std::endl;
    return nullptr;
  }

  closed = CGAL::is_closed(mesh);

  if (mesh.has_garbage())
  {
    mesh.collect_garbage();
  }

  vtkNew<vtkPoints> outputPoints;
  outputPoints->SetNumberOfPoints(static_cast<vtkIdType>(mesh.number_of_vertices()));
  for (SurfaceMesh::Vertex_index vertexIndex : mesh.vertices())
  {
    const Kernel::Point_3& point = mesh.point(vertexIndex);
    outputPoints->SetPoint(static_cast<vtkIdType>(vertexIndex.idx()), CGAL::to_double(point.x()),
      CGAL::to_double(point.y()), CGAL::to_double(point.z()));
  }

  vtkNew<vtkCellArray> outputFaces;
  for (SurfaceMesh::Face_index faceIndex : mesh.faces())
  {
    outputFaces->InsertNextCell(0);
    vtkIdType faceSize = 0;
    for (SurfaceMesh::Vertex_index vertexIndex :
      CGAL::vertices_around_face(mesh.halfedge(faceIndex), mesh))
    {
      outputFaces->InsertCellPoint(static_cast<vtkIdType>(vertexIndex.idx()));
      ++faceSize;
    }
    outputFaces->UpdateCellCount(faceSize);
  }

  vtkSmartPointer<vtkPolyData> repaired = vtkSmartPointer<vtkPolyData>::New();
  repaired->SetPoints(outputPoints);
  repaired->SetPolys(outputFaces);
  return repaired;
}

} // namespace vespa

#endif
