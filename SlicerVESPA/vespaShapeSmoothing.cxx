#include "vespaShapeSmoothingCLP.h"

#include "vespaPolyDataIO.h"

#include <vtkCGALShapeSmoothing.h>
#include <vtkNew.h>

extern "C"
{

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkSmartPointer<vtkAlgorithm> polyReader = vespa::CreatePolyDataReader(poly);

  vtkNew<vtkCGALShapeSmoothing> shapeSmoothing;
  shapeSmoothing->SetInputConnection(polyReader->GetOutputPort());
  shapeSmoothing->SetTimeStep(timeStep);
  shapeSmoothing->SetNumberOfIterations(numberOfIterations);

  return vespa::WritePolyData(shapeSmoothing->GetOutputPort(), output) ? 0 : 1;
}

}
