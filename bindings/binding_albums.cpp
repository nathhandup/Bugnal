
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "albums.hpp"

namespace py = pybind11;

//std::vector	list
//std::string	str

void bind_albums(py::module_& m) {
    // this is for the structure, after is for the class
    py::class_<Album>(m, "Album")
        .def(py::init<>())
        .def_readwrite("name", &Album::name)
        .def_readwrite("description", &Album::description)
        .def_readwrite("score", &Album::score);

    py::class_<Albums>(m, "Albums")
        .def(py::init<>())
        .def("find_album", &Albums::findAlbum)
        .def("add_album", &Albums::addAlbum)
        .def("remove_album", &Albums::removeAlbum)
        .def("add_description", &Albums::addDescription)
        .def("add_score", &Albums::addScore)
        .def("get_albums", py::overload_cast<>(&Albums::getAlbums));
}
