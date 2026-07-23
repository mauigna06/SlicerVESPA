#include "vespaRepairMeshCLP.h"

#include "vespaRepairMesh.h"

// VTK includes
#include <vtkNew.h>
#include <vtkPolyData.h>
#include <vtkSmartPointer.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkXMLPolyDataWriter.h>

#include <iostream>
#include <string>

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkNew<vtkXMLPolyDataReader> reader;
  reader->SetFileName(inputMesh.c_str());
  reader->Update();
  vtkPolyData* polyData = vtkPolyData::SafeDownCast(reader->GetOutputDataObject(0));
  if (!polyData || polyData->GetNumberOfPoints() == 0)
  {
    std::cerr << "Failed to read mesh (or mesh is empty): " << inputMesh << std::endl;
    return 1;
  }

  bool closed = false;
  vtkSmartPointer<vtkPolyData> repaired = vespa::repairWithCGAL(polyData, "input mesh", closed);
  if (!repaired)
  {
    return 1;
  }
  if (!closed)
  {
    std::cerr << "input mesh: mesh is not closed after repair." << std::endl;
  }

  vtkNew<vtkXMLPolyDataWriter> writer;
  writer->SetFileName(output.c_str());
  writer->SetInputData(repaired);
  return writer->Write() ? 0 : 1;
}

}
