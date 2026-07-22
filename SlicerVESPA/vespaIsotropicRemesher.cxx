#include "vespaIsotropicRemesherCLP.h"

#include "vespaPolyDataIO.h"

#include <vtkCGALIsotropicRemesher.h>
#include <vtkNew.h>

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkSmartPointer<vtkAlgorithm> polyReader = vespa::CreatePolyDataReader(poly);

  vtkNew<vtkCGALIsotropicRemesher> isotropicRemesher;
  isotropicRemesher->SetInputConnection(polyReader->GetOutputPort());
  isotropicRemesher->SetProtectAngle(protectAngle);
  isotropicRemesher->SetTargetLength(targetLength);
  isotropicRemesher->SetNumberOfIterations(numberOfIterations);

  return vespa::WritePolyData(isotropicRemesher->GetOutputPort(), output) ? 0 : 1;
}

}
