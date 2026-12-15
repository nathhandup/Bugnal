#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "linkedList.hpp"

namespace py = pybind11;

//std::vector	list
//std::string	str

void bind_linkedList(py::module_& m) {
    py::class_<Node>(m, "Node")
        .def(py::init<>())
        .def(py::init<Artist*>())
        .def_readwrite("data", &Node::data)
        .def_readwrite("next", &Node::next);
    py::class_<LinkedList>(m, "LinkedList")
        .def(py::init<>())
        .def("add_artist", &LinkedList::addArtist,
            py::return_value_policy::reference_internal
        )
        .def("print_list", &LinkedList::printList)
        .def("remove_artist", &LinkedList::removeArtist)
        .def("get_artist", &LinkedList::getArtist)
        .def("get_artist_by_index", &LinkedList::getArtistByIndex,
            py::return_value_policy::reference_internal
        )
        .def("get_size", &LinkedList::getSize);
}