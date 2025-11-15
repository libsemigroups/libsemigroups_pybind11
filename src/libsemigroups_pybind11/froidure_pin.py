# Copyright (c) 2021-2024 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

# The module doc string is what appears at the top of the helper function
# doc page, and so is omitted.

"""This page contains the documentation for various helper functions for
manipulating :any:`FroidurePin` objects. All such functions
are contained in the submodule ``libsemigroups_pybind11.froidure_pin``.
"""

from collections.abc import Iterator as _Iterator
from typing import TypeVar as _TypeVar

from typing_extensions import Self as _Self

from _libsemigroups_pybind11 import (
    LIBSEMIGROUPS_HPCOMBI_ENABLED as _LIBSEMIGROUPS_HPCOMBI_ENABLED,
    Bipartition as _Bipartition,
    BMat as _BMat,
    BMat8 as _BMat8,
    FroidurePinBipartition as _FroidurePinBipartition,
    FroidurePinBMat as _FroidurePinBMat,
    FroidurePinBMat8 as _FroidurePinBMat8,
    FroidurePinIntMat as _FroidurePinIntMat,
    FroidurePinKBEStringLenLexSet as _FroidurePinKBEStringLenLexSet,
    FroidurePinKBEStringLenLexTrie as _FroidurePinKBEStringLenLexTrie,
    FroidurePinKBEStringLenWtLexSet as _FroidurePinKBEStringLenWtLexSet,
    FroidurePinKBEStringLenWtLexTrie as _FroidurePinKBEStringLenWtLexTrie,
    FroidurePinKBEStringRevLenLexSet as _FroidurePinKBEStringRevLenLexSet,
    FroidurePinKBEStringRevLenLexTrie as _FroidurePinKBEStringRevLenLexTrie,
    FroidurePinKBEStringRevLenWtLexSet as _FroidurePinKBEStringRevLenWtLexSet,
    FroidurePinKBEStringRevLenWtLexTrie as _FroidurePinKBEStringRevLenWtLexTrie,
    FroidurePinKBEStringRevRPOSet as _FroidurePinKBEStringRevRPOSet,
    FroidurePinKBEStringRevRPOTrie as _FroidurePinKBEStringRevRPOTrie,
    FroidurePinKBEStringRevWrSet as _FroidurePinKBEStringRevWrSet,
    FroidurePinKBEStringRevWrTrie as _FroidurePinKBEStringRevWrTrie,
    FroidurePinKBEStringRevWtLenLexSet as _FroidurePinKBEStringRevWtLenLexSet,
    FroidurePinKBEStringRevWtLenLexTrie as _FroidurePinKBEStringRevWtLenLexTrie,
    FroidurePinKBEStringRPOSet as _FroidurePinKBEStringRPOSet,
    FroidurePinKBEStringRPOTrie as _FroidurePinKBEStringRPOTrie,
    FroidurePinKBEStringWrSet as _FroidurePinKBEStringWrSet,
    FroidurePinKBEStringWrTrie as _FroidurePinKBEStringWrTrie,
    FroidurePinKBEStringWtLenLexSet as _FroidurePinKBEStringWtLenLexSet,
    FroidurePinKBEStringWtLenLexTrie as _FroidurePinKBEStringWtLenLexTrie,
    FroidurePinKBEWordLenLexSet as _FroidurePinKBEWordLenLexSet,
    FroidurePinKBEWordLenLexTrie as _FroidurePinKBEWordLenLexTrie,
    FroidurePinKBEWordLenWtLexSet as _FroidurePinKBEWordLenWtLexSet,
    FroidurePinKBEWordLenWtLexTrie as _FroidurePinKBEWordLenWtLexTrie,
    FroidurePinKBEWordRevLenLexSet as _FroidurePinKBEWordRevLenLexSet,
    FroidurePinKBEWordRevLenLexTrie as _FroidurePinKBEWordRevLenLexTrie,
    FroidurePinKBEWordRevLenWtLexSet as _FroidurePinKBEWordRevLenWtLexSet,
    FroidurePinKBEWordRevLenWtLexTrie as _FroidurePinKBEWordRevLenWtLexTrie,
    FroidurePinKBEWordRevRPOSet as _FroidurePinKBEWordRevRPOSet,
    FroidurePinKBEWordRevRPOTrie as _FroidurePinKBEWordRevRPOTrie,
    FroidurePinKBEWordRevWrSet as _FroidurePinKBEWordRevWrSet,
    FroidurePinKBEWordRevWrTrie as _FroidurePinKBEWordRevWrTrie,
    FroidurePinKBEWordRevWtLenLexSet as _FroidurePinKBEWordRevWtLenLexSet,
    FroidurePinKBEWordRevWtLenLexTrie as _FroidurePinKBEWordRevWtLenLexTrie,
    FroidurePinKBEWordRPOSet as _FroidurePinKBEWordRPOSet,
    FroidurePinKBEWordRPOTrie as _FroidurePinKBEWordRPOTrie,
    FroidurePinKBEWordWrSet as _FroidurePinKBEWordWrSet,
    FroidurePinKBEWordWrTrie as _FroidurePinKBEWordWrTrie,
    FroidurePinKBEWordWtLenLexSet as _FroidurePinKBEWordWtLenLexSet,
    FroidurePinKBEWordWtLenLexTrie as _FroidurePinKBEWordWtLenLexTrie,
    FroidurePinKEMultiViewString as _FroidurePinKEMultiViewString,
    FroidurePinKEString as _FroidurePinKEString,
    FroidurePinKEWord as _FroidurePinKEWord,
    FroidurePinMaxPlusMat as _FroidurePinMaxPlusMat,
    FroidurePinMaxPlusTruncMat as _FroidurePinMaxPlusTruncMat,
    FroidurePinMinPlusMat as _FroidurePinMinPlusMat,
    FroidurePinMinPlusTruncMat as _FroidurePinMinPlusTruncMat,
    FroidurePinNTPMat as _FroidurePinNTPMat,
    FroidurePinPBR as _FroidurePinPBR,
    FroidurePinPerm1 as _FroidurePinPerm1,
    FroidurePinPerm2 as _FroidurePinPerm2,
    FroidurePinPerm4 as _FroidurePinPerm4,
    FroidurePinPPerm1 as _FroidurePinPPerm1,
    FroidurePinPPerm2 as _FroidurePinPPerm2,
    FroidurePinPPerm4 as _FroidurePinPPerm4,
    FroidurePinProjMaxPlusMat as _FroidurePinProjMaxPlusMat,
    FroidurePinTCE as _FroidurePinTCE,
    FroidurePinTransf1 as _FroidurePinTransf1,
    FroidurePinTransf2 as _FroidurePinTransf2,
    FroidurePinTransf4 as _FroidurePinTransf4,
    IntMat as _IntMat,
    KBEStringLenLexSet as _KBEStringLenLexSet,
    KBEStringLenLexTrie as _KBEStringLenLexTrie,
    KBEStringLenWtLexSet as _KBEStringLenWtLexSet,
    KBEStringLenWtLexTrie as _KBEStringLenWtLexTrie,
    KBEStringRevLenLexSet as _KBEStringRevLenLexSet,
    KBEStringRevLenLexTrie as _KBEStringRevLenLexTrie,
    KBEStringRevLenWtLexSet as _KBEStringRevLenWtLexSet,
    KBEStringRevLenWtLexTrie as _KBEStringRevLenWtLexTrie,
    KBEStringRevRPOSet as _KBEStringRevRPOSet,
    KBEStringRevRPOTrie as _KBEStringRevRPOTrie,
    KBEStringRevWrSet as _KBEStringRevWrSet,
    KBEStringRevWrTrie as _KBEStringRevWrTrie,
    KBEStringRevWtLenLexSet as _KBEStringRevWtLenLexSet,
    KBEStringRevWtLenLexTrie as _KBEStringRevWtLenLexTrie,
    KBEStringRPOSet as _KBEStringRPOSet,
    KBEStringRPOTrie as _KBEStringRPOTrie,
    KBEStringWrSet as _KBEStringWrSet,
    KBEStringWrTrie as _KBEStringWrTrie,
    KBEStringWtLenLexSet as _KBEStringWtLenLexSet,
    KBEStringWtLenLexTrie as _KBEStringWtLenLexTrie,
    KBEWordLenLexSet as _KBEWordLenLexSet,
    KBEWordLenLexTrie as _KBEWordLenLexTrie,
    KBEWordLenWtLexSet as _KBEWordLenWtLexSet,
    KBEWordLenWtLexTrie as _KBEWordLenWtLexTrie,
    KBEWordRevLenLexSet as _KBEWordRevLenLexSet,
    KBEWordRevLenLexTrie as _KBEWordRevLenLexTrie,
    KBEWordRevLenWtLexSet as _KBEWordRevLenWtLexSet,
    KBEWordRevLenWtLexTrie as _KBEWordRevLenWtLexTrie,
    KBEWordRevRPOSet as _KBEWordRevRPOSet,
    KBEWordRevRPOTrie as _KBEWordRevRPOTrie,
    KBEWordRevWrSet as _KBEWordRevWrSet,
    KBEWordRevWrTrie as _KBEWordRevWrTrie,
    KBEWordRevWtLenLexSet as _KBEWordRevWtLenLexSet,
    KBEWordRevWtLenLexTrie as _KBEWordRevWtLenLexTrie,
    KBEWordRPOSet as _KBEWordRPOSet,
    KBEWordRPOTrie as _KBEWordRPOTrie,
    KBEWordWrSet as _KBEWordWrSet,
    KBEWordWrTrie as _KBEWordWrTrie,
    KBEWordWtLenLexSet as _KBEWordWtLenLexSet,
    KBEWordWtLenLexTrie as _KBEWordWtLenLexTrie,
    MaxPlusMat as _MaxPlusMat,
    MaxPlusTruncMat as _MaxPlusTruncMat,
    MinPlusMat as _MinPlusMat,
    MinPlusTruncMat as _MinPlusTruncMat,
    NTPMat as _NTPMat,
    PBR as _PBR,
    Perm1 as _Perm1,
    Perm2 as _Perm2,
    Perm4 as _Perm4,
    PPerm1 as _PPerm1,
    PPerm2 as _PPerm2,
    PPerm4 as _PPerm4,
    ProjMaxPlusMat as _ProjMaxPlusMat,
    Transf1 as _Transf1,
    Transf2 as _Transf2,
    Transf4 as _Transf4,
    froidure_pin_current_minimal_factorisation as _froidure_pin_current_minimal_factorisation,
    froidure_pin_current_normal_forms as _froidure_pin_current_normal_forms,
    froidure_pin_current_position as _froidure_pin_current_position,
    froidure_pin_current_rules as _froidure_pin_current_rules,
    froidure_pin_dot_current_left_cayley_graph as _froidure_pin_dot_current_left_cayley_graph,
    froidure_pin_dot_current_right_cayley_graph as _froidure_pin_dot_current_right_cayley_graph,
    froidure_pin_dot_left_cayley_graph as _froidure_pin_dot_left_cayley_graph,
    froidure_pin_dot_right_cayley_graph as _froidure_pin_dot_right_cayley_graph,
    froidure_pin_equal_to as _froidure_pin_equal_to,
    froidure_pin_factorisation as _froidure_pin_factorisation,
    froidure_pin_minimal_factorisation as _froidure_pin_minimal_factorisation,
    froidure_pin_normal_forms as _froidure_pin_normal_forms,
    froidure_pin_position as _froidure_pin_position,
    froidure_pin_product_by_reduction as _froidure_pin_product_by_reduction,
    froidure_pin_rules as _froidure_pin_rules,
    froidure_pin_to_element as _froidure_pin_to_element,
)

from .detail.cxx_wrapper import (
    CxxWrapper as _CxxWrapper,
    copy_cxx_mem_fns as _copy_cxx_mem_fns,
    register_cxx_wrapped_type as _register_cxx_wrapped_type,
    to_cxx as _to_cxx,
    to_py as _to_py,
    wrap_cxx_free_fn as _wrap_cxx_free_fn,
)
from .detail.decorators import copydoc as _copydoc

if _LIBSEMIGROUPS_HPCOMBI_ENABLED:
    # Disable pylint which complains if HPCOMBI is not enabled
    # pylint: disable=no-name-in-module
    from _libsemigroups_pybind11 import (
        FroidurePinHPCombiBMat8 as _FroidurePinHPCombiBMat8,
        FroidurePinHPCombiPerm16 as _FroidurePinHPCombiPerm16,
        FroidurePinHPCombiPPerm16 as _FroidurePinHPCombiPPerm16,
        FroidurePinHPCombiPTransf16 as _FroidurePinHPCombiPTransf16,
        FroidurePinHPCombiTransf16 as _FroidurePinHPCombiTransf16,
        hpcombi_BMat8 as _HPCombiBMat8,
        hpcombi_Perm16 as _HPCombiPerm16,
        hpcombi_PPerm16 as _HPCombiPPerm16,
        hpcombi_PTransf16 as _HPCombiPTransf16,
        hpcombi_Transf16 as _HPCombiTransf16,
    )


########################################################################
# The FroidurePin python class
########################################################################


class FroidurePin(_CxxWrapper):
    Element = _TypeVar("Element")

    __doc__ = _FroidurePinPBR.__doc__

    _py_template_params_to_cxx_type = {
        (_BMat,): _FroidurePinBMat,
        (_BMat8,): _FroidurePinBMat8,
        (_Bipartition,): _FroidurePinBipartition,
        (_IntMat,): _FroidurePinIntMat,
        (_MaxPlusMat,): _FroidurePinMaxPlusMat,
        (_MaxPlusTruncMat,): _FroidurePinMaxPlusTruncMat,
        (_MinPlusMat,): _FroidurePinMinPlusMat,
        (_MinPlusTruncMat,): _FroidurePinMinPlusTruncMat,
        (_NTPMat,): _FroidurePinNTPMat,
        (_PBR,): _FroidurePinPBR,
        (_PPerm1,): _FroidurePinPPerm1,
        (_PPerm2,): _FroidurePinPPerm2,
        (_PPerm4,): _FroidurePinPPerm4,
        (_Perm1,): _FroidurePinPerm1,
        (_Perm2,): _FroidurePinPerm2,
        (_Perm4,): _FroidurePinPerm4,
        (_ProjMaxPlusMat,): _FroidurePinProjMaxPlusMat,
        (_Transf1,): _FroidurePinTransf1,
        (_Transf2,): _FroidurePinTransf2,
        (_Transf4,): _FroidurePinTransf4,
        (_KBEStringLenLexTrie,): _FroidurePinKBEStringLenLexTrie,
        (_KBEStringLenLexSet,): _FroidurePinKBEStringLenLexSet,
        (_KBEWordLenLexTrie,): _FroidurePinKBEWordLenLexTrie,
        (_KBEWordLenLexSet,): _FroidurePinKBEWordLenLexSet,
        (_KBEStringRPOTrie,): _FroidurePinKBEStringRPOTrie,
        (_KBEStringRPOSet,): _FroidurePinKBEStringRPOSet,
        (_KBEWordRPOTrie,): _FroidurePinKBEWordRPOTrie,
        (_KBEWordRPOSet,): _FroidurePinKBEWordRPOSet,
        (_KBEStringRevRPOTrie,): _FroidurePinKBEStringRevRPOTrie,
        (_KBEStringRevRPOSet,): _FroidurePinKBEStringRevRPOSet,
        (_KBEWordRevRPOTrie,): _FroidurePinKBEWordRevRPOTrie,
        (_KBEWordRevRPOSet,): _FroidurePinKBEWordRevRPOSet,
        (_KBEStringLenWtLexTrie,): _FroidurePinKBEStringLenWtLexTrie,
        (_KBEStringLenWtLexSet,): _FroidurePinKBEStringLenWtLexSet,
        (_KBEWordLenWtLexTrie,): _FroidurePinKBEWordLenWtLexTrie,
        (_KBEWordLenWtLexSet,): _FroidurePinKBEWordLenWtLexSet,
        (_KBEStringRevLenLexTrie,): _FroidurePinKBEStringRevLenLexTrie,
        (_KBEStringRevLenLexSet,): _FroidurePinKBEStringRevLenLexSet,
        (_KBEWordRevLenLexTrie,): _FroidurePinKBEWordRevLenLexTrie,
        (_KBEWordRevLenLexSet,): _FroidurePinKBEWordRevLenLexSet,
        (_KBEStringRevLenWtLexTrie,): _FroidurePinKBEStringRevLenWtLexTrie,
        (_KBEStringRevLenWtLexSet,): _FroidurePinKBEStringRevLenWtLexSet,
        (_KBEWordRevLenWtLexTrie,): _FroidurePinKBEWordRevLenWtLexTrie,
        (_KBEWordRevLenWtLexSet,): _FroidurePinKBEWordRevLenWtLexSet,
        (_KBEStringRevWrTrie,): _FroidurePinKBEStringRevWrTrie,
        (_KBEStringRevWrSet,): _FroidurePinKBEStringRevWrSet,
        (_KBEWordRevWrTrie,): _FroidurePinKBEWordRevWrTrie,
        (_KBEWordRevWrSet,): _FroidurePinKBEWordRevWrSet,
        (_KBEStringRevWtLenLexTrie,): _FroidurePinKBEStringRevWtLenLexTrie,
        (_KBEStringRevWtLenLexSet,): _FroidurePinKBEStringRevWtLenLexSet,
        (_KBEWordRevWtLenLexTrie,): _FroidurePinKBEWordRevWtLenLexTrie,
        (_KBEWordRevWtLenLexSet,): _FroidurePinKBEWordRevWtLenLexSet,
        (_KBEStringWrTrie,): _FroidurePinKBEStringWrTrie,
        (_KBEStringWrSet,): _FroidurePinKBEStringWrSet,
        (_KBEWordWrTrie,): _FroidurePinKBEWordWrTrie,
        (_KBEWordWrSet,): _FroidurePinKBEWordWrSet,
        (_KBEStringWtLenLexTrie,): _FroidurePinKBEStringWtLenLexTrie,
        (_KBEStringWtLenLexSet,): _FroidurePinKBEStringWtLenLexSet,
        (_KBEWordWtLenLexTrie,): _FroidurePinKBEWordWtLenLexTrie,
        (_KBEWordWtLenLexSet,): _FroidurePinKBEWordWtLenLexSet,
    } | (
        {
            (_HPCombiBMat8,): _FroidurePinHPCombiBMat8,
            (_HPCombiPTransf16,): _FroidurePinHPCombiPTransf16,
            (_HPCombiTransf16,): _FroidurePinHPCombiTransf16,
            (_HPCombiPerm16,): _FroidurePinHPCombiPerm16,
            (_HPCombiPPerm16,): _FroidurePinHPCombiPPerm16,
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

    _all_wrapped_cxx_types = {*_py_template_params_to_cxx_type.values()} | {
        _FroidurePinKEMultiViewString,
        _FroidurePinKEString,
        _FroidurePinKEWord,
        _FroidurePinTCE,
    }

    ########################################################################
    # Protected methods
    ########################################################################

    def _raise_if_element_not_implemented(self: _Self):
        if type(_to_cxx(self)) not in self._cxx_type_to_py_template_params:
            raise NotImplementedError(
                "It is not yet possible to call functions that return an element "
                "on FroidurePin objects with this type of element."
            )

    ########################################################################
    # Special methods
    ########################################################################

    # TODO(1) Add a keyword argument for element type to the __init__ function,
    # so that we know which FroidurePin type to construct based on the element
    # and/or the underlying cxx type.
    @_copydoc(_FroidurePinPBR.__init__)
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

    def __getitem__(self: _Self, i: int) -> Element:
        self._raise_if_element_not_implemented()
        return _to_py(_to_cxx(self)[i])

    def __iter__(self: _Self) -> _Iterator[Element]:
        self._raise_if_element_not_implemented()
        return (_to_py(x) for x in iter(_to_cxx(self)))

    # TODO(1) __contains__?

    ########################################################################
    # Iterators
    ########################################################################

    @_copydoc(_FroidurePinPBR.current_elements)
    def current_elements(  # pylint: disable=missing-function-docstring
        self: _Self,
    ) -> _Iterator[Element]:
        self._raise_if_element_not_implemented()
        return (_to_py(x) for x in _to_cxx(self).current_elements())

    @_copydoc(_FroidurePinPBR.idempotents)
    def idempotents(  # pylint: disable=missing-function-docstring
        self: _Self,
    ) -> _Iterator[Element]:
        self._raise_if_element_not_implemented()
        return (_to_py(x) for x in _to_cxx(self).idempotents())

    @_copydoc(_FroidurePinPBR.sorted_elements)
    def sorted_elements(  # pylint: disable=missing-function-docstring
        self: _Self,
    ) -> _Iterator[Element]:
        self._raise_if_element_not_implemented()
        return (_to_py(x) for x in _to_cxx(self).sorted_elements())


_copy_cxx_mem_fns(_FroidurePinBMat, FroidurePin)

for _fp_type in (
    FroidurePin._py_template_params_to_cxx_type.values()  # pylint:disable=protected-access
):
    _register_cxx_wrapped_type(_fp_type, FroidurePin)


_register_cxx_wrapped_type(_FroidurePinKEMultiViewString, FroidurePin)
_register_cxx_wrapped_type(_FroidurePinKEString, FroidurePin)
_register_cxx_wrapped_type(_FroidurePinKEWord, FroidurePin)
_register_cxx_wrapped_type(_FroidurePinTCE, FroidurePin)

########################################################################
# Helpers -- from froidure-pin.cpp
########################################################################

# TODO(1) be good to get the notes about enumeration being triggered or not, in
# this doc

current_minimal_factorisation = _wrap_cxx_free_fn(_froidure_pin_current_minimal_factorisation)
current_normal_forms = _wrap_cxx_free_fn(_froidure_pin_current_normal_forms)
current_position = _wrap_cxx_free_fn(_froidure_pin_current_position)
current_rules = _wrap_cxx_free_fn(_froidure_pin_current_rules)
dot_current_left_cayley_graph = _wrap_cxx_free_fn(_froidure_pin_dot_current_left_cayley_graph)
dot_current_right_cayley_graph = _wrap_cxx_free_fn(_froidure_pin_dot_current_right_cayley_graph)
dot_left_cayley_graph = _wrap_cxx_free_fn(_froidure_pin_dot_left_cayley_graph)
dot_right_cayley_graph = _wrap_cxx_free_fn(_froidure_pin_dot_right_cayley_graph)
equal_to = _wrap_cxx_free_fn(_froidure_pin_equal_to)
factorisation = _wrap_cxx_free_fn(_froidure_pin_factorisation)
minimal_factorisation = _wrap_cxx_free_fn(_froidure_pin_minimal_factorisation)
normal_forms = _wrap_cxx_free_fn(_froidure_pin_normal_forms)
position = _wrap_cxx_free_fn(_froidure_pin_position)
product_by_reduction = _wrap_cxx_free_fn(_froidure_pin_product_by_reduction)
rules = _wrap_cxx_free_fn(_froidure_pin_rules)
to_element = _wrap_cxx_free_fn(_froidure_pin_to_element)

__all__ = [
    "FroidurePin",
    "current_minimal_factorisation",
    "current_normal_forms",
    "current_position",
    "current_rules",
    "dot_current_left_cayley_graph",
    "dot_current_right_cayley_graph",
    "dot_left_cayley_graph",
    "dot_right_cayley_graph",
    "equal_to",
    "factorisation",
    "minimal_factorisation",
    "normal_forms",
    "position",
    "product_by_reduction",
    "rules",
    "to_element",
]
