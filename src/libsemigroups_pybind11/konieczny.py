# Copyright (c) 2022-2025 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""This page contains the documentation for the ``konieczny`` subpackage, that
contains helper functions for the :any:`Konieczny` class.
"""

from collections.abc import Iterator as _Iterator
from typing import TypeVar as _TypeVar

from typing_extensions import Self as _Self

from _libsemigroups_pybind11 import (
    LIBSEMIGROUPS_HPCOMBI_ENABLED as _LIBSEMIGROUPS_HPCOMBI_ENABLED,
    BMat as _BMat,
    BMat8 as _BMat8,
    KoniecznyBMat as _KoniecznyBMat,
    KoniecznyBMat8 as _KoniecznyBMat8,
    KoniecznyMaxPlusTruncMat as _KoniecznyMaxPlusTruncMat,
    KoniecznyPPerm1 as _KoniecznyPPerm1,
    KoniecznyPPerm2 as _KoniecznyPPerm2,
    KoniecznyPPerm4 as _KoniecznyPPerm4,
    KoniecznyTransf1 as _KoniecznyTransf1,
    KoniecznyTransf2 as _KoniecznyTransf2,
    KoniecznyTransf4 as _KoniecznyTransf4,
    MaxPlusTruncMat as _MaxPlusTruncMat,
    PPerm1 as _PPerm1,
    PPerm2 as _PPerm2,
    PPerm4 as _PPerm4,
    Transf1 as _Transf1,
    Transf2 as _Transf2,
    Transf4 as _Transf4,
)

from .detail.cxx_wrapper import (
    CxxWrapper as _CxxWrapper,
    copy_cxx_mem_fns as _copy_cxx_mem_fns,
    register_cxx_wrapped_type as _register_cxx_wrapped_type,
    to_cxx as _to_cxx,
    to_py as _to_py,
)
from .detail.decorators import copydoc as _copydoc

if _LIBSEMIGROUPS_HPCOMBI_ENABLED:
    # Disable pylint which complains if HPCOMBI is not enabled
    # pylint: disable=no-name-in-module
    from _libsemigroups_pybind11 import (
        KoniecznyHPCombiBMat8 as _KoniecznyHPCombiBMat8,
        KoniecznyHPCombiPPerm16 as _KoniecznyHPCombiPPerm16,
        KoniecznyHPCombiPTransf16 as _KoniecznyHPCombiPTransf16,
        KoniecznyHPCombiTransf16 as _KoniecznyHPCombiTransf16,
        hpcombi_BMat8 as _HPCombiBMat8,
        hpcombi_PPerm16 as _HPCombiPPerm16,
        hpcombi_PTransf16 as _HPCombiPTransf16,
        hpcombi_Transf16 as _HPCombiTransf16,
    )

########################################################################
# Konieczny python class
########################################################################


class Konieczny(_CxxWrapper):
    Element = _TypeVar("Element")
    __doc__ = _KoniecznyBMat.__doc__

    _py_template_params_to_cxx_type = {
        (_BMat,): _KoniecznyBMat,
        (_BMat8,): _KoniecznyBMat8,
        (_MaxPlusTruncMat,): _KoniecznyMaxPlusTruncMat,
        (_PPerm1,): _KoniecznyPPerm1,
        (_PPerm2,): _KoniecznyPPerm2,
        (_PPerm4,): _KoniecznyPPerm4,
        (_Transf1,): _KoniecznyTransf1,
        (_Transf2,): _KoniecznyTransf2,
        (_Transf4,): _KoniecznyTransf4,
    } | (
        {
            (_HPCombiBMat8,): _KoniecznyHPCombiBMat8,
            (_HPCombiPPerm16,): _KoniecznyHPCombiPPerm16,
            (_HPCombiPTransf16,): _KoniecznyHPCombiPTransf16,
            (_HPCombiTransf16,): _KoniecznyHPCombiTransf16,
        }
        if _LIBSEMIGROUPS_HPCOMBI_ENABLED
        else {}
    )

    _cxx_type_to_py_template_params = dict(
        zip(
            _py_template_params_to_cxx_type.values(),
            _py_template_params_to_cxx_type.keys(),
            strict=True,
        )
    )

    _all_wrapped_cxx_types = {*_py_template_params_to_cxx_type.values()}

    ########################################################################
    # Konieczny nested classes
    ########################################################################

    class DClass(_CxxWrapper):
        __doc__ = _KoniecznyBMat8.DClass.__doc__

        Element = _TypeVar("Element")

        def __contains__(self: _Self, x: Element) -> bool:
            return _to_cxx(self).contains(_to_cxx(x))

        @_copydoc(_KoniecznyBMat8.DClass.__init__)
        def __init__(self: _Self, *args) -> None:
            super().__init__(*args)
            assert _to_cxx(self) is not None

    class RegularDClass(DClass):
        __doc__ = _KoniecznyBMat8.RegularDClass.__doc__

        def __init__(self: _Self, obj) -> None:
            if type(obj) not in self._all_wrapped_cxx_types:
                raise TypeError("obtain a RegularDClass from a Konieczny object")
            super().__init__(obj)

    ########################################################################
    # Konieczny special methods
    ########################################################################

    # TODO(1) Add a keyword argument for element type to the __init__ function,
    # so that we know which Konieczny type to construct based on the element
    # and/or the underlying cxx type.
    @_copydoc(_KoniecznyBMat.__init__)
    def __init__(self: _Self, *args) -> None:
        super().__init__(*args)
        if _to_cxx(self) is not None:
            return
        if len(args) == 0:
            raise TypeError("expected at least 1 argument, found 0")

        if isinstance(args[0], list) and len(args) == 1:
            gens = args[0]
        else:
            gens = list(args)
        gens = [_to_cxx(x) for x in gens]
        self.py_template_params = (type(gens[0]),)
        self.init_cxx_obj(gens)

    def __contains__(self: _Self, x: Element) -> bool:
        return _to_cxx(self).contains(_to_cxx(x))

    ########################################################################
    # Iterators
    ########################################################################

    @_copydoc(_KoniecznyBMat.generators)
    def generators(self: _Self) -> _Iterator[Element]:
        # pylint: disable=missing-function-docstring
        return (_to_py(x) for x in _to_cxx(self).generators())

    @_copydoc(_KoniecznyBMat.current_D_classes)
    def current_D_classes(self: _Self) -> _Iterator[DClass]:
        # pylint: disable=missing-function-docstring,invalid-name
        return (_to_py(x) for x in _to_cxx(self).current_D_classes())

    @_copydoc(_KoniecznyBMat.D_classes)
    def D_classes(self: _Self) -> _Iterator[DClass]:
        # pylint: disable=missing-function-docstring,invalid-name
        return (_to_py(x) for x in _to_cxx(self).D_classes())

    @_copydoc(_KoniecznyBMat.current_regular_D_classes)
    def current_regular_D_classes(self: _Self) -> _Iterator[RegularDClass]:
        # pylint: disable=missing-function-docstring,invalid-name
        return (_to_py(x) for x in _to_cxx(self).current_regular_D_classes())

    @_copydoc(_KoniecznyBMat.regular_D_classes)
    def regular_D_classes(self: _Self) -> _Iterator[RegularDClass]:
        # pylint: disable=missing-function-docstring,invalid-name
        return (_to_py(x) for x in _to_cxx(self).regular_D_classes())


########################################################################
# Copy mem fns from sample C++ type and register types
########################################################################

_copy_cxx_mem_fns(_KoniecznyBMat8, Konieczny)
_copy_cxx_mem_fns(_KoniecznyBMat8.DClass, Konieczny.DClass)

for _type in (
    Konieczny._py_template_params_to_cxx_type.values()  # pylint: disable=protected-access
):
    _register_cxx_wrapped_type(_type, Konieczny)


def _register_d_class(cls):
    # Both nested classes have the same element specializations as Konieczny.
    # pylint: disable=protected-access
    cls._py_template_params_to_cxx_type = {
        params: getattr(cxx_type, cls.__name__)
        for params, cxx_type in Konieczny._py_template_params_to_cxx_type.items()
    }
    cls._cxx_type_to_py_template_params = {
        cxx_type: params for params, cxx_type in cls._py_template_params_to_cxx_type.items()
    }
    cls._all_wrapped_cxx_types = set(cls._cxx_type_to_py_template_params)
    for cxx_type in cls._all_wrapped_cxx_types:
        _register_cxx_wrapped_type(cxx_type, cls)


_register_d_class(Konieczny.DClass)
_register_d_class(Konieczny.RegularDClass)

__all__ = ["Konieczny"]
