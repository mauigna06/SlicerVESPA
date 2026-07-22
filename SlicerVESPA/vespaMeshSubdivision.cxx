#include "vespaMeshSubdivisionCLP.h"

#include "vespaPolyDataIO.h"

#include <vtkCGALMeshSubdivision.h>
#include <vtkNew.h>

extern "C"
{

static int CGALMeshSubdivisionFromString(const std::string& str)
{
  if (str == "CatmullClark")
  {
    return vtkCGALMeshSubdivision::CATMULL_CLARK;
  }
  else if (str == "Loop")
  {
    return vtkCGALMeshSubdivision::LOOP;
  }
  else if (str == "DooSabin")
  {
    return vtkCGALMeshSubdivision::DOO_SABIN;
  }
  else if (str == "Sqrt3")
  {
    return vtkCGALMeshSubdivision::SQRT3;
  }

  return -1;
}

int ModuleEntryPoint(int argc, char* argv[])
{
  PARSE_ARGS;

  vtkSmartPointer<vtkAlgorithm> polyReader = vespa::CreatePolyDataReader(poly);

  vtkNew<vtkCGALMeshSubdivision> meshSubdivision;
  meshSubdivision->SetInputConnection(polyReader->GetOutputPort());
  meshSubdivision->SetSubdivisionType(CGALMeshSubdivisionFromString(subdivisionType));
  meshSubdivision->SetNumberOfIterations(numberOfIterations);

  return vespa::WritePolyData(meshSubdivision->GetOutputPort(), output) ? 0 : 1;
}

}
