// Shared, format-agnostic polydata I/O helpers for the VESPA CLI modules.
//
// Slicer writes model nodes to CLI modules as either legacy VTK files (.vtk)
// or XML PolyData files (.vtp) depending on how the node was created, and users
// may also invoke the executables directly on files of either format. These
// helpers pick the right reader/writer from the file extension so every module
// accepts both, instead of assuming a single format.

#ifndef vespaPolyDataIO_h
#define vespaPolyDataIO_h

#include <vtkAlgorithm.h>
#include <vtkAlgorithmOutput.h>
#include <vtkBYUReader.h>
#include <vtkOBJReader.h>
#include <vtkPLYReader.h>
#include <vtkPolyDataReader.h>
#include <vtkPolyDataWriter.h>
#include <vtkSTLReader.h>
#include <vtkSmartPointer.h>
#include <vtkXMLPolyDataReader.h>
#include <vtkXMLPolyDataWriter.h>

#include <algorithm>
#include <cctype>
#include <string>

namespace vespa
{

// Case-insensitive check that "path" ends with the given (lower-case) extension.
inline bool HasExtension(const std::string& path, const std::string& ext)
{
  if (path.size() < ext.size())
  {
    return false;
  }
  std::string tail = path.substr(path.size() - ext.size());
  std::transform(tail.begin(), tail.end(), tail.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return tail == ext;
}

// Returns a reader matched to the file format, chosen from the file extension:
//   .vtp        -> vtkXMLPolyDataReader (also the default for unknown extensions)
//   .vtk        -> vtkPolyDataReader (legacy)
//   .ply        -> vtkPLYReader
//   .obj        -> vtkOBJReader
//   .stl        -> vtkSTLReader
//   .byu / .g   -> vtkBYUReader
// The concrete readers do not share a common polydata-algorithm base (the XML
// and legacy readers descend from vtkAlgorithm through vtkXMLReader/vtkDataReader,
// while the STL/PLY/OBJ/BYU readers are vtkPolyDataAlgorithms), so the reader is
// returned as vtkAlgorithm; every one of them exposes GetOutputPort() and emits
// polydata, which is all the caller needs.
inline vtkSmartPointer<vtkAlgorithm> CreatePolyDataReader(const std::string& fileName)
{
  if (HasExtension(fileName, ".vtk"))
  {
    vtkSmartPointer<vtkPolyDataReader> reader = vtkSmartPointer<vtkPolyDataReader>::New();
    reader->SetFileName(fileName.c_str());
    return reader;
  }
  if (HasExtension(fileName, ".ply"))
  {
    vtkSmartPointer<vtkPLYReader> reader = vtkSmartPointer<vtkPLYReader>::New();
    reader->SetFileName(fileName.c_str());
    return reader;
  }
  if (HasExtension(fileName, ".obj"))
  {
    vtkSmartPointer<vtkOBJReader> reader = vtkSmartPointer<vtkOBJReader>::New();
    reader->SetFileName(fileName.c_str());
    return reader;
  }
  if (HasExtension(fileName, ".stl"))
  {
    vtkSmartPointer<vtkSTLReader> reader = vtkSmartPointer<vtkSTLReader>::New();
    reader->SetFileName(fileName.c_str());
    return reader;
  }
  if (HasExtension(fileName, ".byu") || HasExtension(fileName, ".g"))
  {
    // vtkBYUReader names its geometry input differently from the other readers.
    vtkSmartPointer<vtkBYUReader> reader = vtkSmartPointer<vtkBYUReader>::New();
    reader->SetGeometryFileName(fileName.c_str());
    return reader;
  }

  vtkSmartPointer<vtkXMLPolyDataReader> reader = vtkSmartPointer<vtkXMLPolyDataReader>::New();
  reader->SetFileName(fileName.c_str());
  return reader;
}

// Writes the polydata coming out of "inputPort" to "fileName", choosing the
// legacy writer for .vtk and the XML writer otherwise. Returns true on success.
inline bool WritePolyData(vtkAlgorithmOutput* inputPort, const std::string& fileName)
{
  if (HasExtension(fileName, ".vtk"))
  {
    vtkSmartPointer<vtkPolyDataWriter> writer = vtkSmartPointer<vtkPolyDataWriter>::New();
    writer->SetFileName(fileName.c_str());
    writer->SetInputConnection(inputPort);
    return writer->Write() != 0;
  }

  vtkSmartPointer<vtkXMLPolyDataWriter> writer = vtkSmartPointer<vtkXMLPolyDataWriter>::New();
  writer->SetFileName(fileName.c_str());
  writer->SetInputConnection(inputPort);
  return writer->Write() != 0;
}

} // namespace vespa

#endif // vespaPolyDataIO_h
