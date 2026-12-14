#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "artist.hpp"

namespace py = pybind11;

void bind_artist(py::module_& m) {
    py::class_<Artist>(m, "Artist")
        .def(py::init<>())
        .def("add_name", &Artist::addName)
        .def("add_description", &Artist::addDescription)
        .def("get_name", &Artist::getName)
        .def("equal", &Artist::equal)
        .def("before", &Artist::before)
        .def("get_albums", py::overload_cast<>(&Artist::getAlbums))
        .def("add_album", &Artist::addAlbum)
        .def("remove_album", &Artist::removeAlbum);
}