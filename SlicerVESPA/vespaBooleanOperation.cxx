#include "vespaBooleanOperationCLP.h"

#include "vespaRepairMesh.h"

#include <vtkCGALBooleanOperation.h>

// VTK includes
#include <vtkNew.h>
#include <vtkPolyData.h>
#include <vtkSmartPointer.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkXMLPolyDataWriter.h>

#include <iostream>
#include <string>

namespace
{

//------------------------------------------------------------------------------
// Repair the mesh into the closed, non-self-intersecting 2-manifold that CGAL
// corefinement requires. The CGAL soup repair already merges duplicate points,
// drops degenerate faces and triangulates, so no VTK pre-cleaning is needed.
// When `repair` is false the mesh is passed through unchanged, which only works
// if it is already a valid manifold.
vtkSmartPointer<vtkPolyData> prepareInput(vtkPolyData* polyData, const std::string& label,
  bool repair)
{
  if (!repair)
  {
    return polyData;
  }

  bool closed = false;
  vtkSmartPointer<vtkPolyData> repaired = vespa::repairWithCGAL(polyData, label, closed);
  if (!repaired)
  {
    return nullptr;
  }
  if (!closed)
  {
    std::cerr << label << ": mesh is not closed after repair; the boolean operation may fail."
              << std::endl;
  }
  return repaired;
}

//------------------------------------------------------------------------------
// Reads an XML PolyData (.vtp) mesh into a vtkPolyData, or returns nullptr on
// failure.
vtkSmartPointer<vtkPolyData> readMesh(const std::string& fileName)
{
  vtkNew<vtkXMLPolyDataReader> reader;
  reader->SetFileName(fileName.c_str());
  reader->Update();
  vtkPolyData* polyData = vtkPolyData::SafeDownCast(reader->GetOutputDataObject(0));
  if (!polyData || polyData->GetNumberOfPoints() == 0)
  {
    std::cerr << "Failed to read mesh (or mesh is empty): " << fileName << std::endl;
    return nullptr;
  }
  return polyData;
}

} // end anonymous namespace

static int CGALBooleanOperationFromString(const std::string& str)
{
  if (str == "difference")
  {
    return vtkCGALBooleanOperation::DIFFERENCE;
  }
  else if (str == "intersection")
  {
    return vtkCGALBooleanOperation::INTERSECTION;
  }
  else if (str == "union")
  {
    return vtkCGALBooleanOperation::UNION;
  }

  return -1;
}

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkSmartPointer<vtkPolyData> firstMesh = readMesh(firstPoly);
  vtkSmartPointer<vtkPolyData> secondMesh = readMesh(secondPoly);
  if (!firstMesh || !secondMesh)
  {
    return 1;
  }

  // CGAL corefinement requires closed, non-self-intersecting 2-manifolds, which
  // real-world inputs rarely are; repair both operands before the boolean unless
  // the caller disabled repair (inputs already valid).
  vtkSmartPointer<vtkPolyData> preparedFirst =
    prepareInput(firstMesh, "first operand", repairInputs);
  vtkSmartPointer<vtkPolyData> preparedSecond =
    prepareInput(secondMesh, "second operand", repairInputs);
  if (!preparedFirst || !preparedSecond)
  {
    return 1;
  }

  vtkNew<vtkCGALBooleanOperation> boolFilter;
  boolFilter->SetOperationType(CGALBooleanOperationFromString(operation));
  boolFilter->SetInputData(0, preparedFirst);
  boolFilter->SetInputData(1, preparedSecond);

  vtkNew<vtkXMLPolyDataWriter> writer;
  writer->SetFileName(output.c_str());
  writer->SetInputConnection(boolFilter->GetOutputPort());
  return writer->Write() ? 0 : 1;
}

}
