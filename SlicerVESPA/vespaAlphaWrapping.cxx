#include "vespaAlphaWrappingCLP.h"

#include "vespaPolyDataIO.h"

#include <vtkCGALAlphaWrapping.h>
#include <vtkNew.h>

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkSmartPointer<vtkAlgorithm> polyReader = vespa::CreatePolyDataReader(poly);

  vtkNew<vtkCGALAlphaWrapping> alphaWrapping;
  alphaWrapping->SetInputConnection(polyReader->GetOutputPort());
  alphaWrapping->SetAlpha(alpha);
  alphaWrapping->SetOffset(offset);
  alphaWrapping->SetAbsoluteThresholds(absoluteThresholds);

  return vespa::WritePolyData(alphaWrapping->GetOutputPort(), output) ? 0 : 1;
}

}
