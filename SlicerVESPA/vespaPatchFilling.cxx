#include "vespaPatchFillingCLP.h"

#include "vespaPolyDataIO.h"

#include <vtkCGALPatchFilling.h>
#include <vtkNew.h>

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkSmartPointer<vtkAlgorithm> polyReader = vespa::CreatePolyDataReader(poly);

  vtkNew<vtkCGALPatchFilling> patchFilling;
  patchFilling->SetInputConnection(polyReader->GetOutputPort());
  patchFilling->SetFairingContinuity(fairingContinuity);

  return vespa::WritePolyData(patchFilling->GetOutputPort(), output) ? 0 : 1;
}

}
