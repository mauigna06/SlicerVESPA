/*==============================================================================

  VESPABooleanOperations - robust mesh booleans for 3D Slicer.

  Source code license: BSD-3-Clause.
  IMPORTANT: this program links the CGAL library (through Kitware's VESPA);
  distributed binaries are therefore governed by the GPLv3 license.

  This module is intentionally built EXECUTABLE_ONLY so that it always runs
  as a separate process, communicating with the calling application only
  through files and command-line arguments.

==============================================================================*/

#include "VESPABooleanOperationsCLP.h"

// VESPA includes
#include <vtkCGALBooleanOperation.h>

// VTK includes
#include <vtkCallbackCommand.h>
#include <vtkCellArray.h>
#include <vtkCleanPolyData.h>
#include <vtkCommand.h>
#include <vtkExecutive.h>
#include <vtkFeatureEdges.h>
#include <vtkFillHolesFilter.h>
#include <vtkNew.h>
#include <vtkOBJReader.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkPolyDataReader.h>
#include <vtkPolyDataWriter.h>
#include <vtkSTLReader.h>
#include <vtkSTLWriter.h>
#include <vtkSmartPointer.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkTriangleFilter.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkXMLPolyDataWriter.h>
#include <vtksys/SystemTools.hxx>

// CGAL includes (input repair)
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

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace
{

namespace PMP = CGAL::Polygon_mesh_processing;
using Kernel = CGAL::Exact_predicates_inexact_constructions_kernel;
using SurfaceMesh = CGAL::Surface_mesh<Kernel::Point_3>;

//------------------------------------------------------------------------------
vtkSmartPointer<vtkPolyData> readPolyData(const std::string& path)
{
  const std::string ext =
    vtksys::SystemTools::LowerCase(vtksys::SystemTools::GetFilenameLastExtension(path));
  vtkSmartPointer<vtkPolyData> polyData;
  if (ext == ".vtp")
  {
    vtkNew<vtkXMLPolyDataReader> reader;
    reader->SetFileName(path.c_str());
    reader->Update();
    polyData = reader->GetOutput();
  }
  else if (ext == ".vtk")
  {
    vtkNew<vtkPolyDataReader> reader;
    reader->SetFileName(path.c_str());
    reader->Update();
    polyData = reader->GetOutput();
  }
  else if (ext == ".stl")
  {
    vtkNew<vtkSTLReader> reader;
    reader->SetFileName(path.c_str());
    reader->Update();
    polyData = reader->GetOutput();
  }
  else if (ext == ".obj")
  {
    vtkNew<vtkOBJReader> reader;
    reader->SetFileName(path.c_str());
    reader->Update();
    polyData = reader->GetOutput();
  }
  else
  {
    std::cerr << "Unsupported input file format '" << ext << "': " << path << std::endl;
    return nullptr;
  }
  if (!polyData || polyData->GetNumberOfPoints() == 0)
  {
    std::cerr << "Failed to read mesh (or mesh is empty): " << path << std::endl;
    return nullptr;
  }
  return polyData;
}

//------------------------------------------------------------------------------
bool writePolyData(const std::string& path, vtkPolyData* polyData)
{
  const std::string ext =
    vtksys::SystemTools::LowerCase(vtksys::SystemTools::GetFilenameLastExtension(path));
  int success = 0;
  if (ext == ".vtk")
  {
    vtkNew<vtkPolyDataWriter> writer;
    writer->SetFileName(path.c_str());
    writer->SetInputData(polyData);
    success = writer->Write();
  }
  else if (ext == ".stl")
  {
    vtkNew<vtkSTLWriter> writer;
    writer->SetFileName(path.c_str());
    writer->SetInputData(polyData);
    success = writer->Write();
  }
  else // default: .vtp
  {
    vtkNew<vtkXMLPolyDataWriter> writer;
    writer->SetFileName(path.c_str());
    writer->SetInputData(polyData);
    success = writer->Write();
  }
  if (!success)
  {
    std::cerr << "Failed to write output mesh: " << path << std::endl;
  }
  return success != 0;
}

//------------------------------------------------------------------------------
// Triangulate and merge duplicate points/degenerate cells.
vtkSmartPointer<vtkPolyData> triangulateAndClean(vtkPolyData* polyData)
{
  vtkNew<vtkTriangleFilter> triangleFilter;
  triangleFilter->SetInputData(polyData);
  triangleFilter->PassLinesOff();
  triangleFilter->PassVertsOff();

  vtkNew<vtkCleanPolyData> cleanFilter;
  cleanFilter->SetInputConnection(triangleFilter->GetOutputPort());
  cleanFilter->Update();

  vtkSmartPointer<vtkPolyData> result = cleanFilter->GetOutput();
  return result;
}

//------------------------------------------------------------------------------
int countBoundaryEdges(vtkPolyData* polyData)
{
  vtkNew<vtkFeatureEdges> featureEdges;
  featureEdges->SetInputData(polyData);
  featureEdges->BoundaryEdgesOn();
  featureEdges->FeatureEdgesOff();
  featureEdges->ManifoldEdgesOff();
  featureEdges->NonManifoldEdgesOff();
  featureEdges->Update();
  return static_cast<int>(featureEdges->GetOutput()->GetNumberOfCells());
}

//------------------------------------------------------------------------------
// Rebuild the mesh as a valid, closed, outward-orientable manifold using CGAL
// polygon soup repair. Non-manifold vertices (e.g. the "pinch points" of
// extruded text glyphs, where two solid parts meet at a single vertex or edge)
// are duplicated so the result is a proper 2-manifold that CGAL corefinement
// accepts. Returns nullptr on hard failure; sets `closed` to whether the
// repaired mesh bounds a volume.
void polyDataToSoup(vtkPolyData* polyData, std::vector<Kernel::Point_3>& points,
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
vtkSmartPointer<vtkPolyData> repairWithCGAL(vtkPolyData* polyData, const std::string& label,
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

//------------------------------------------------------------------------------
// Full input preparation: triangulate/clean, repair to closed manifold,
// filling holes with VTK if the first repair pass leaves border edges.
vtkSmartPointer<vtkPolyData> prepareInput(vtkPolyData* polyData, const std::string& label)
{
  vtkSmartPointer<vtkPolyData> cleaned = triangulateAndClean(polyData);
  if (!cleaned || cleaned->GetNumberOfCells() == 0)
  {
    std::cerr << label << ": no triangles left after cleaning." << std::endl;
    return nullptr;
  }

  bool closed = false;
  vtkSmartPointer<vtkPolyData> repaired = repairWithCGAL(cleaned, label, closed);
  if (!repaired)
  {
    return nullptr;
  }

  if (!closed)
  {
    const int boundaryEdges = countBoundaryEdges(repaired);
    std::cerr << label << ": mesh is not closed after repair (" << boundaryEdges
              << " boundary edges); trying to fill holes." << std::endl;

    vtkNew<vtkFillHolesFilter> fillHolesFilter;
    fillHolesFilter->SetInputData(repaired);
    fillHolesFilter->SetHoleSize(1e6);
    fillHolesFilter->Update();

    vtkSmartPointer<vtkPolyData> filled = triangulateAndClean(fillHolesFilter->GetOutput());
    repaired = repairWithCGAL(filled, label, closed);
    if (!repaired)
    {
      return nullptr;
    }
    if (!closed)
    {
      std::cerr << label
                << ": mesh is still not closed; the boolean operation will likely fail."
                << std::endl;
    }
  }

  return repaired;
}

//------------------------------------------------------------------------------
// Diagnostic used on the failure path: CGAL corefinement (run with
// throw_on_self_intersection) refuses inputs that self-intersect in the
// corefined region, and that is the most likely remaining failure mode once
// both inputs are known to be closed. Returns 1/0, or -1 if the check failed.
int checkSelfIntersection(vtkPolyData* polyData)
{
  std::vector<Kernel::Point_3> points;
  std::vector<std::vector<std::size_t>> polygons;
  polyDataToSoup(polyData, points, polygons);

  try
  {
    SurfaceMesh mesh;
    PMP::orient_polygon_soup(points, polygons);
    PMP::polygon_soup_to_polygon_mesh(points, polygons, mesh);
    return PMP::does_self_intersect(mesh) ? 1 : 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Self-intersection check failed: " << e.what() << std::endl;
    return -1;
  }
}

//------------------------------------------------------------------------------
vtkSmartPointer<vtkPolyData> translatePolyData(vtkPolyData* polyData, const double offset[3])
{
  vtkNew<vtkTransform> transform;
  transform->Translate(offset);

  vtkNew<vtkTransformPolyDataFilter> transformFilter;
  transformFilter->SetInputData(polyData);
  transformFilter->SetTransform(transform);
  transformFilter->Update();

  vtkSmartPointer<vtkPolyData> result = transformFilter->GetOutput();
  return result;
}

//------------------------------------------------------------------------------
struct ErrorObserver
{
  bool ErrorOccurred = false;
  std::string Messages;

  // Accumulate every error message: the algorithm's own message (the real
  // failure reason, e.g. CGAL's self-intersection error) fires before the
  // executive's generic "returned failure" message, so keeping only the last
  // one would discard the useful part.
  static void Callback(vtkObject*, unsigned long, void* clientData, void* callData)
  {
    auto* self = static_cast<ErrorObserver*>(clientData);
    self->ErrorOccurred = true;
    if (callData)
    {
      if (!self->Messages.empty())
      {
        self->Messages += "\n";
      }
      self->Messages += static_cast<const char*>(callData);
    }
  }
};

//------------------------------------------------------------------------------
// Run one boolean attempt. Returns the output mesh on success, nullptr on
// failure (errorMessage is filled with the reason).
vtkSmartPointer<vtkPolyData> runBooleanOnce(vtkPolyData* inputA, vtkPolyData* inputB,
  int operationType, std::string& errorMessage)
{
  vtkNew<vtkCGALBooleanOperation> booleanFilter;
  booleanFilter->SetInputData(0, inputA);
  booleanFilter->SetInputData(1, inputB);
  booleanFilter->SetOperationType(operationType);

  ErrorObserver observer;
  vtkNew<vtkCallbackCommand> errorCallback;
  errorCallback->SetCallback(&ErrorObserver::Callback);
  errorCallback->SetClientData(&observer);
  booleanFilter->AddObserver(vtkCommand::ErrorEvent, errorCallback);
  booleanFilter->GetExecutive()->AddObserver(vtkCommand::ErrorEvent, errorCallback);

  booleanFilter->Update();

  if (observer.ErrorOccurred)
  {
    errorMessage = observer.Messages;
    return nullptr;
  }

  vtkSmartPointer<vtkPolyData> result = booleanFilter->GetOutput();
  return result;
}

} // end anonymous namespace

//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
  PARSE_ARGS;

  int operationType = vtkCGALBooleanOperation::UNION;
  bool swapInputs = false;
  if (operation == "union")
  {
    operationType = vtkCGALBooleanOperation::UNION;
  }
  else if (operation == "intersection")
  {
    operationType = vtkCGALBooleanOperation::INTERSECTION;
  }
  else if (operation == "difference")
  {
    operationType = vtkCGALBooleanOperation::DIFFERENCE;
  }
  else if (operation == "difference2")
  {
    operationType = vtkCGALBooleanOperation::DIFFERENCE;
    swapInputs = true;
  }
  else
  {
    std::cerr << "Unknown operation: " << operation << std::endl;
    return EXIT_FAILURE;
  }

  vtkSmartPointer<vtkPolyData> polyDataA = readPolyData(inputModelA);
  vtkSmartPointer<vtkPolyData> polyDataB = readPolyData(inputModelB);
  if (!polyDataA || !polyDataB)
  {
    return EXIT_FAILURE;
  }
  if (swapInputs)
  {
    std::swap(polyDataA, polyDataB);
  }

  vtkSmartPointer<vtkPolyData> preparedA = prepareInput(polyDataA, "input A");
  vtkSmartPointer<vtkPolyData> preparedB = prepareInput(polyDataB, "input B");
  if (!preparedA || !preparedB)
  {
    return EXIT_FAILURE;
  }

  // Deterministic pseudo-random retry offsets (reproducible runs). Semantics
  // follow the CombineModels module: random unit vector scaled by
  // 10^-translateRandomly, and numberOfRetries extra attempts after the first.
  std::mt19937 randomGenerator(20240715);
  std::uniform_real_distribution<double> uniformDistribution(-0.5, 0.5);
  const double translationMagnitude = std::pow(10.0, -static_cast<double>(translateRandomly));

  const int totalAttempts = std::max(0, numberOfRetries) + 1;
  std::string errorMessage;
  for (int attempt = 0; attempt < totalAttempts; ++attempt)
  {
    vtkSmartPointer<vtkPolyData> attemptInputB = preparedB;
    if (attempt > 0)
    {
      double offset[3] = { uniformDistribution(randomGenerator),
        uniformDistribution(randomGenerator), uniformDistribution(randomGenerator) };
      const double norm = std::sqrt(offset[0] * offset[0] + offset[1] * offset[1] +
        offset[2] * offset[2]);
      for (double& component : offset)
      {
        component *= translationMagnitude / (norm > 0 ? norm : 1.0);
      }
      std::cerr << "Retrying with input B translated by (" << offset[0] << ", " << offset[1]
                << ", " << offset[2] << ")." << std::endl;
      attemptInputB = translatePolyData(preparedB, offset);
    }

    vtkSmartPointer<vtkPolyData> result =
      runBooleanOnce(preparedA, attemptInputB, operationType, errorMessage);

    if (result)
    {
      // An empty result is only meaningful for intersections (disjoint
      // inputs); for union/difference it means the operation failed.
      const bool emptyResultIsFailure =
        (operationType != vtkCGALBooleanOperation::INTERSECTION) &&
        (result->GetNumberOfCells() == 0);
      if (!emptyResultIsFailure)
      {
        if (!writePolyData(outputModel, result))
        {
          return EXIT_FAILURE;
        }
        return EXIT_SUCCESS;
      }
      errorMessage = "boolean operation produced an empty mesh";
    }

    std::cerr << "Boolean attempt " << (attempt + 1) << "/" << totalAttempts
              << " failed: " << errorMessage << std::endl;
  }

  std::cerr << "VESPABooleanOperations: all attempts failed. Last error: " << errorMessage
            << std::endl;

  // Failure diagnostics: report the usual corefinement precondition and keep
  // the prepared inputs on disk so the failure can be replayed offline.
  const char* selfIntersectionText[] = { "check failed", "no", "YES" };
  const int selfIntersectA = checkSelfIntersection(preparedA);
  const int selfIntersectB = checkSelfIntersection(preparedB);
  std::cerr << "Prepared input A self-intersects: " << selfIntersectionText[selfIntersectA + 1]
            << std::endl;
  std::cerr << "Prepared input B self-intersects: " << selfIntersectionText[selfIntersectB + 1]
            << std::endl;

  const std::string dumpPathA = outputModel + ".failed_inputA.vtp";
  const std::string dumpPathB = outputModel + ".failed_inputB.vtp";
  if (writePolyData(dumpPathA, preparedA) && writePolyData(dumpPathB, preparedB))
  {
    std::cerr << "Prepared inputs saved for offline replay:" << std::endl
              << "  " << dumpPathA << std::endl
              << "  " << dumpPathB << std::endl;
  }

  return EXIT_FAILURE;
}
