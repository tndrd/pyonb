#include "pybind11/pybind11.h"
#include "pybind11/stl.h"

#include "apiclient.h"

namespace py = pybind11;

using C = typename API::Client; 

PYBIND11_MODULE(PYTHON_MODULE_NAME, m)
{
  m.doc() = "API for ONBExplorer.\n"
            "Author: Lekhterev V.V. @tndrd, WaveLab 2025";
  
  py::class_<C>(m, "Client")
    .def(py::init<const std::string&, size_t>(),
          py::arg("address")="127.0.0.1",
          py::arg("port")=4242)
    
    .def("get_param_str", &C::getParamStr)
    .def("set_param_str", &C::setParamStr)

    .def("get_param_bool",  &C::getParam<bool> )
    .def("get_param_int",   &C::getParam<int>  )
    .def("get_param_float", &C::getParam<float>)
    
    .def("set_param_bool",  &C::setParam<bool> )
    .def("set_param_int",   &C::setParam<int>  )
    .def("set_param_float", &C::setParam<float>)

    .def("list_devices", &C::listDevices)
    .def("list_params",  &C::listParams )
    .def("get_samples",  &C::getSamples )
    .def("set_ag_request", &C::setAGRequest)

    .def("fetch_device", &C::fetchDevice)

    .def("invoke_str", &C::invokeStr,
        py::arg("dev"), py::arg("param"),
        py::arg("value") = "");
}