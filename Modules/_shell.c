/* What runs the shell.
 *
 * os.system() and subprocess's shell=True are all that a Python needs a shell
 * for, so they have a module of their own: a Python without it is one that
 * runs where no shell is installed, and says so when asked for one.
 */

#include "Python.h"

#include <stdlib.h>               // system()

static PyObject *
shell_system(PyObject *Py_UNUSED(module), PyObject *command)
{
    char *bytes;
    if (PyBytes_AsStringAndSize(command, &bytes, NULL) < 0) {
        return NULL;
    }

    int status;
    Py_BEGIN_ALLOW_THREADS
    status = system(bytes);
    Py_END_ALLOW_THREADS
    return PyLong_FromLong(status);
}

static int
shell_exec(PyObject *module)
{
    return PyModule_AddStringConstant(module, "SHELL", "/sw/bash/bin/bash");
}

static PyMethodDef shell_methods[] = {
    {"system", shell_system, METH_O,
     PyDoc_STR("os.system, of the command as bytes.")},
    {NULL, NULL, 0, NULL}           /* sentinel */
};

static PyModuleDef_Slot shell_slots[] = {
    {Py_mod_exec, shell_exec},
    {Py_mod_multiple_interpreters, Py_MOD_PER_INTERPRETER_GIL_SUPPORTED},
    {Py_mod_gil, Py_MOD_GIL_NOT_USED},
    {0, NULL}
};

static struct PyModuleDef shellmodule = {
    PyModuleDef_HEAD_INIT,
    .m_name = "_shell",
    .m_size = 0,
    .m_methods = shell_methods,
    .m_slots = shell_slots,
};

PyMODINIT_FUNC
PyInit__shell(void)
{
    return PyModuleDef_Init(&shellmodule);
}
