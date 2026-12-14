#include <pybind11/pybind11.h>

namespace py = pybind11;

void bind_albums(py::module_& m);
void bind_artist(py::module_& m);
void bind_linkedList(py::module_& m);
void bind_dLinkedList(py::module_& m);
void bind_saveFeatures(py::module_& m);
void bind_loadFeatures(py::module_& m);

PYBIND11_MODULE(music_journal, m) {
    bind_albums(m);
    bind_artist(m);
    bind_linkedList(m);
    bind_dLinkedList(m);
    bind_saveFeatures(m);
    bind_loadFeatures(m);
}