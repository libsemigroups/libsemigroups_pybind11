# Copyright (c) 2025 Joseph Edwards
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""Subpackage containing the :any:`to` function for converting
|libsemigroups_pybind11| objects from one type to another.
"""

from collections.abc import Iterator as _Iterator
from typing import Any as _Any, get_origin as _get_origin

from _libsemigroups_pybind11 import (
    WordGraph as _WordGraph,
    to_alphabet_string as _to_alphabet_string,
    to_alphabet_word as _to_alphabet_word,
    to_congruence_string as _to_congruence_string,
    to_congruence_word as _to_congruence_word,
    to_froidure_pin as _to_froidure_pin,
    to_inverse_presentation as _to_inverse_presentation,
    to_inverse_presentation_string as _to_inverse_presentation_string,
    to_inverse_presentation_word as _to_inverse_presentation_word,
    to_knuth_bendix as _to_knuth_bendix,
    to_knuth_bendix_LenLexSet as _to_knuth_bendix_LenLexSet,
    to_knuth_bendix_LenLexTrie as _to_knuth_bendix_LenLexTrie,
    to_knuth_bendix_RevRPOSet as _to_knuth_bendix_RevRPOSet,
    to_knuth_bendix_RevRPOTrie as _to_knuth_bendix_RevRPOTrie,
    to_knuth_bendix_RPOSet as _to_knuth_bendix_RPOSet,
    to_knuth_bendix_RPOTrie as _to_knuth_bendix_RPOTrie,
    to_knuth_bendix_string_LenLexSet as _to_knuth_bendix_string_LenLexSet,
    to_knuth_bendix_string_LenLexTrie as _to_knuth_bendix_string_LenLexTrie,
    to_knuth_bendix_string_RevRPOSet as _to_knuth_bendix_string_RevRPOSet,
    to_knuth_bendix_string_RevRPOTrie as _to_knuth_bendix_string_RevRPOTrie,
    to_knuth_bendix_string_RPOSet as _to_knuth_bendix_string_RPOSet,
    to_knuth_bendix_string_RPOTrie as _to_knuth_bendix_string_RPOTrie,
    to_knuth_bendix_word_LenLexSet as _to_knuth_bendix_word_LenLexSet,
    to_knuth_bendix_word_LenLexTrie as _to_knuth_bendix_word_LenLexTrie,
    to_knuth_bendix_word_RevRPOSet as _to_knuth_bendix_word_RevRPOSet,
    to_knuth_bendix_word_RevRPOTrie as _to_knuth_bendix_word_RevRPOTrie,
    to_knuth_bendix_word_RPOSet as _to_knuth_bendix_word_RPOSet,
    to_knuth_bendix_word_RPOTrie as _to_knuth_bendix_word_RPOTrie,
    to_presentation as _to_presentation,
    to_presentation_string as _to_presentation_string,
    to_presentation_word as _to_presentation_word,
    to_todd_coxeter as _to_todd_coxeter,
    to_todd_coxeter_string as _to_todd_coxeter_string,
    to_todd_coxeter_word as _to_todd_coxeter_word,
    to_word_graph as _to_word_graph,
)

from .alphabet import Alphabet as _Alphabet
from .congruence import Congruence as _Congruence
from .detail.cxx_wrapper import to_cxx as _to_cxx, to_py as _to_py
from .froidure_pin import FroidurePin as _FroidurePin
from .knuth_bendix import KnuthBendix as _KnuthBendix
from .order import (
    LenLexCmp as _LenLexCmp,
    RevRPOCmp as _RevRPOCmp,
    RPOCmp as _RPOCmp,
    _ClassCmp,
)
from .presentation import (
    InversePresentation as _InversePresentation,
    Presentation as _Presentation,
)
from .todd_coxeter import ToddCoxeter as _ToddCoxeter


def _nice_name(types: _Iterator[_Any]) -> str:
    """Convert an iterable of things into a string"""
    not_tuple = False
    if not isinstance(types, tuple):
        not_tuple = True
        types = (types,)
    out = []
    for t in types:
        if isinstance(t, str):
            out.append(f'"{t}"')
        elif _get_origin(t) is not None:
            out.append(str(t))
        elif hasattr(t, "__name__"):
            out.append(t.__name__)
        else:
            out.append(str(t))
    if not_tuple:
        return out[0]
    if len(types) == 1:
        out[0] += ","
    return f"({', '.join(out)})"


_RETURN_TYPE_TO_CONVERTER_FUNCTION = {
    (_Alphabet, str): _to_alphabet_string,
    (_Alphabet, list[int]): _to_alphabet_word,
    (_Congruence, list[int]): _to_congruence_word,
    (_Congruence, str): _to_congruence_string,
    (_FroidurePin,): _to_froidure_pin,
    (_InversePresentation,): _to_inverse_presentation,
    (_InversePresentation, list[int]): _to_inverse_presentation_word,
    (_InversePresentation, str): _to_inverse_presentation_string,
    (_KnuthBendix,): _to_knuth_bendix,
    (_KnuthBendix, "Set", _LenLexCmp): _to_knuth_bendix_LenLexSet,
    (_KnuthBendix, "Trie", _LenLexCmp): _to_knuth_bendix_LenLexTrie,
    (_KnuthBendix, list[int], "Set", _LenLexCmp): _to_knuth_bendix_word_LenLexSet,
    (_KnuthBendix, list[int], "Trie", _LenLexCmp): _to_knuth_bendix_word_LenLexTrie,
    (_KnuthBendix, str, "Set", _LenLexCmp): _to_knuth_bendix_string_LenLexSet,
    (_KnuthBendix, str, "Trie", _LenLexCmp): _to_knuth_bendix_string_LenLexTrie,
    (_KnuthBendix, "Set", _RPOCmp): _to_knuth_bendix_RPOSet,
    (_KnuthBendix, "Trie", _RPOCmp): _to_knuth_bendix_RPOTrie,
    (_KnuthBendix, list[int], "Set", _RPOCmp): _to_knuth_bendix_word_RPOSet,
    (_KnuthBendix, list[int], "Trie", _RPOCmp): _to_knuth_bendix_word_RPOTrie,
    (_KnuthBendix, str, "Set", _RPOCmp): _to_knuth_bendix_string_RPOSet,
    (_KnuthBendix, str, "Trie", _RPOCmp): _to_knuth_bendix_string_RPOTrie,
    (_KnuthBendix, "Set", _RevRPOCmp): _to_knuth_bendix_RevRPOSet,
    (_KnuthBendix, "Trie", _RevRPOCmp): _to_knuth_bendix_RevRPOTrie,
    (_KnuthBendix, list[int], "Set", _RevRPOCmp): _to_knuth_bendix_word_RevRPOSet,
    (_KnuthBendix, list[int], "Trie", _RevRPOCmp): _to_knuth_bendix_word_RevRPOTrie,
    (_KnuthBendix, str, "Set", _RevRPOCmp): _to_knuth_bendix_string_RevRPOSet,
    (_KnuthBendix, str, "Trie", _RevRPOCmp): _to_knuth_bendix_string_RevRPOTrie,
    (_Presentation,): _to_presentation,
    (_Presentation, str): _to_presentation_string,
    (_Presentation, list[int]): _to_presentation_word,
    (_ToddCoxeter,): _to_todd_coxeter,
    (_ToddCoxeter, str): _to_todd_coxeter_string,
    (_ToddCoxeter, list[int]): _to_todd_coxeter_word,
    (_WordGraph,): _to_word_graph,
}

_VALID_TYPES = (_nice_name(x) for x in _RETURN_TYPE_TO_CONVERTER_FUNCTION)
_VALID_TYPES_STRING = "\n    * " + "\n    * ".join(_VALID_TYPES) + "\n"


def to(*args, rtype: tuple):
    """Convert from one type of |libsemigroups_pybind11| object to another.

    This function converts the arguments specified in *args* to an object of
    type *rtype*.

    If a converter raises :any:`TypeError`, the error message lists the possible
    values of *rtype* for the requested output class. Which values can be used
    depends on *args*. The original exception is retained as the cause.

    :param args: the objects to convert.
    :param rtype: the type of object to convert to.
    :type rtype: tuple

    :returns: an object of type *rtype*.

    .. seealso::

        See the following pages for a detailed description of the various use
        cases of this function:

            * :doc:`/data-structures/presentations/to-alphabet`;
            * :doc:`/main-algorithms/congruence/to-cong`;
            * :doc:`/main-algorithms/froidure-pin/to-froidure-pin`;
            * :doc:`/data-structures/presentations/to-inverse-present`;
            * :doc:`/main-algorithms/knuth-bendix/to-knuth-bendix`;
            * :doc:`/data-structures/presentations/to-present`;
            * :doc:`/main-algorithms/todd-coxeter/to-todd-coxeter`; and
            * :doc:`/data-structures/word-graph/to-word-graph`.


    .. doctest::

        >>> from libsemigroups_pybind11 import (
        ...     congruence_kind,
        ...     FroidurePin,
        ...     KnuthBendix,
        ...     Presentation,
        ...     presentation,
        ...     to,
        ... )

        >>> p = Presentation([0, 1])
        >>> presentation.add_rule(p, [0, 1], [1, 0])
        >>> presentation.add_rule(p, [0, 0], [0])
        >>> presentation.add_rule(p, [1, 1], [1])
        >>> kb = KnuthBendix(congruence_kind.twosided, p)
        >>> fp = to(kb, rtype=(FroidurePin,))
        >>> fp  # doctest: +NORMALIZE_WHITESPACE
        <partially enumerated FroidurePin with 2 generators, 2 elements,
         Cayley graph ⌀ 1, & 0 rules>

        >>> fp.run()
        >>> fp
        <fully enumerated FroidurePin with 2 generators, 3 elements, Cayley graph ⌀ 2, & 3 rules>

    """
    cxx_args = [_to_cxx(arg) for arg in args]
    rtype = tuple(x if not isinstance(x, _ClassCmp) else type(x) for x in rtype)

    if rtype not in _RETURN_TYPE_TO_CONVERTER_FUNCTION:
        raise TypeError(
            "expected the first keyword argument to be one of:"
            f"{_VALID_TYPES_STRING}"
            f"but found: {_nice_name(rtype)}"
        )
    constructor = rtype[0]
    try:
        result = _RETURN_TYPE_TO_CONVERTER_FUNCTION[rtype](*cxx_args)
    except TypeError as error:
        possible_rtypes = (
            _nice_name(types)
            for types in _RETURN_TYPE_TO_CONVERTER_FUNCTION
            if types[0] is constructor
        )
        message = (
            f"could not convert the arguments with rtype={_nice_name(rtype)}; "
            f"possible values of rtype for {_nice_name(constructor)} are:"
            "\n    * " + "\n    * ".join(possible_rtypes) + "\n"
        )
        raise TypeError(message) from error
    return _to_py(result)


__all__ = ["to"]
