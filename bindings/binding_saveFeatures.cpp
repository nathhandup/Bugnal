#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "saveFeatures.hpp"

namespace py = pybind11;

void bind_saveFeatures(py::module_& m) {
    m.def("saveList", &saveList);
}