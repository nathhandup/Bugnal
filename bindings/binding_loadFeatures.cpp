#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "loadFeatures.hpp"

namespace py = pybind11;

void bind_loadFeatures(py::module_& m) {
    m.def("loadList", &loadList);
}