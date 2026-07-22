#include "vespaPatchFillingCLP.h"

#include <vtkCGALPatchFilling.h>
#include <vtkNew.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkXMLPolyDataWriter.h>

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkNew<vtkXMLPolyDataReader> polyReader;
  polyReader->SetFileName(poly.c_str());

  vtkNew<vtkCGALPatchFilling> patchFilling;
  patchFilling->SetInputConnection(polyReader->GetOutputPort());
  patchFilling->SetFairingContinuity(fairingContinuity);

  vtkNew<vtkXMLPolyDataWriter> writer;
  writer->SetFileName(output.c_str());
  writer->SetInputConnection(patchFilling->GetOutputPort());
  return writer->Write() ? 0 : 1;
}

}
