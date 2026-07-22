#include "vespaBooleanOperationCLP.h"

#include "vespaPolyDataIO.h"

#include <vtkCGALBooleanOperation.h>
#include <vtkNew.h>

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

  vtkSmartPointer<vtkAlgorithm> firstPolyReader = vespa::CreatePolyDataReader(firstPoly);
  vtkSmartPointer<vtkAlgorithm> secondPolyReader = vespa::CreatePolyDataReader(secondPoly);

  vtkNew<vtkCGALBooleanOperation> boolFilter;
  boolFilter->SetOperationType(CGALBooleanOperationFromString(operation));
  boolFilter->SetInputConnection(firstPolyReader->GetOutputPort());
  boolFilter->SetSourceConnection(secondPolyReader->GetOutputPort());

  return vespa::WritePolyData(boolFilter->GetOutputPort(), output) ? 0 : 1;
}

}
