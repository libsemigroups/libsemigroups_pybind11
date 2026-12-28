# Copyright (c) 2022-2024 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""The full API for :any:`Presentation` helper functions is given below."""

from typing_extensions import Self as _Self

from _libsemigroups_pybind11 import (
    InversePresentationString as _InversePresentationString,
    InversePresentationWord as _InversePresentationWord,
    PresentationString as _PresentationString,
    PresentationWord as _PresentationWord,
    presentation_add_commutator_rule as _add_commutator_rule,
    presentation_add_commutes_rules as _add_commutes_rules,
    presentation_add_cyclic_conjugates as _add_cyclic_conjugates,
    presentation_add_idempotent_rules as _add_idempotent_rules,
    presentation_add_identity_rules as _add_identity_rules,
    presentation_add_inverse_rules as _add_inverse_rules,
    presentation_add_involution_rules as _add_involution_rules,
    presentation_add_rule as _add_rule,
    presentation_add_rules as _add_rules,
    presentation_add_zero_rules as _add_zero_rules,
    presentation_are_rules_sorted as _are_rules_sorted,
    presentation_balance as _balance,
    presentation_change_alphabet as _change_alphabet,
    presentation_commutator as _commutator,
    presentation_contains_rule as _contains_rule,
    presentation_first_unused_letter as _first_unused_letter,
    presentation_greedy_reduce_length as _greedy_reduce_length,
    presentation_greedy_reduce_length_and_number_of_gens as _greedy_reduce_length_and_num_of_gens,
    presentation_index_rule as _index_rule,
    presentation_inverse_alphabet as _inverse_alphabet,
    presentation_invert as _invert,
    presentation_is_normalized as _is_normalized,
    presentation_is_rule as _is_rule,
    presentation_is_strongly_compressible as _is_strongly_compressible,
    presentation_length as _length,
    presentation_longest_rule as _longest_rule,
    presentation_longest_rule_length as _longest_rule_length,
    presentation_longest_subword_reducing_length as _longest_subword_reducing_length,
    presentation_make_semigroup as _make_semigroup,
    presentation_normalize_alphabet as _normalize_alphabet,
    presentation_reduce_complements as _reduce_complements,
    presentation_reduce_to_2_generators as _reduce_to_2_generators,
    presentation_remove_duplicate_rules as _remove_duplicate_rules,
    presentation_remove_redundant_generators as _remove_redundant_generators,
    presentation_remove_trivial_rules as _remove_trivial_rules,
    presentation_replace_subword as _replace_subword,
    presentation_replace_word as _replace_word,
    presentation_replace_word_with_new_generator as _replace_word_with_new_generator,
    presentation_reverse as _reverse,
    presentation_shortest_rule as _shortest_rule,
    presentation_shortest_rule_length as _shortest_rule_length,
    presentation_sort_each_rule as _sort_each_rule,
    presentation_sort_rules as _sort_rules,
    presentation_strongly_compress as _strongly_compress,
    presentation_throw_if_bad_inverses as _throw_if_bad_inverses,
    presentation_to_ace_string as _to_ace_string,
    presentation_to_gap_string as _to_gap_string,
    presentation_try_detect_inverses as _try_detect_inverses,
    presentation_validate as _validate,
)

from ..alphabet import Alphabet as _Alphabet
from ..detail.cxx_wrapper import (
    CxxWrapper as _CxxWrapper,
    copy_cxx_mem_fns as _copy_cxx_mem_fns,
    register_cxx_wrapped_type as _register_cxx_wrapped_type,
    to_cxx as _to_cxx,
    wrap_cxx_free_fn as _wrap_cxx_free_fn,
)
from ..detail.decorators import copydoc as _copydoc
from . import examples

########################################################################
# Presentation
########################################################################


class Presentation(_CxxWrapper):
    __doc__ = _PresentationString.__doc__

    _py_template_params_to_cxx_type = {(list[int],): _PresentationWord, (str,): _PresentationString}

    _cxx_type_to_py_template_params = dict(
        zip(
            _py_template_params_to_cxx_type.values(),
            _py_template_params_to_cxx_type.keys(),
            strict=True,
        )
    )

    _all_wrapped_cxx_types = {*_py_template_params_to_cxx_type.values()}

    def __eq__(self: _Self, other: _Self):
        return _to_cxx(self) == _to_cxx(other)

    def _init_from_word_type(self: _Self, word_type: type[str] | type[list[int]]) -> None:
        self.py_template_params = (word_type,)
        self.init_cxx_obj()

    def _init_from_word_type_and_alphabet_size(
        self: _Self, n: int, word_type: type[str] | type[list[int]]
    ) -> None:
        self.py_template_params = (word_type,)
        self.init_cxx_obj(n)

    def _init_from_alphabet_obj(self: _Self, alphabet: _Alphabet) -> None:
        self.py_template_params = alphabet.py_template_params
        self.init_cxx_obj(alphabet)

    def _init_from_letters(self: _Self, letters: str | list[int]) -> None:
        if isinstance(letters, list) and not all(isinstance(i, int) for i in letters):
            raise TypeError("expected the argument to consist of int values")
        self.py_template_params = (str if isinstance(letters, str) else list[int],)
        self.init_cxx_obj(letters)

    def __init__(self: _Self, *args, **kwargs) -> None:
        """__init__(*args, **kwargs)
        Overloaded function.

        1. __init__(self: Presentation, word: type) -> None

        Default constructor.

        This function default constructs an uninitialised :any:`Presentation`
        instance.

        :Keyword Arguments:
            * **word** (*type*) -- the type of words to use. Must be either
              ``str`` or ``list[int]``.

        2. __init__(self: Presentation, alphabet: str | list[int]) -> None

        Construct a presentation from an alphabet.

        This function constructs a :any:`Presentation` instance with the
        alphabet specified by *alphabet*.

        :param alphabet: the alphabet of the presentation.
        :type alphabet: str | list[int]

        :raises LibsemigroupsError: if there are duplicate letters in
            *alphabet*.
        """
        # super().__init__ checks if there are unexpected kwargs,
        # and sets _cxx_obj if the unique argument is a cxx_obj of type in _all_wrapped_cxx_types
        super().__init__(*args, optional_kwargs=("word",), **kwargs)
        if _to_cxx(self) is not None:
            return

        match args:
            case () if "word" in kwargs:
                self._init_from_word_type(kwargs["word"])
            case (int() as n,) if "word" in kwargs:
                self._init_from_word_type_and_alphabet_size(n, kwargs["word"])
            case (_Alphabet() as a,) if not kwargs:
                self._init_from_alphabet_obj(a)
            case (str() | list() as letters,) if not kwargs:
                self._init_from_letters(letters)
            case _:
                raise TypeError("invalid arguments for Presentation")

    @_copydoc(_PresentationWord.rules)
    @property
    def rules(self: _Self) -> list[list[int]] | list[str]:
        # pylint: disable=missing-function-docstring
        return _to_cxx(self).rules

    @rules.setter
    def rules(self: _Self, val: list[list[int]] | list[str]) -> None:
        _to_cxx(self).rules = list(val)


_copy_cxx_mem_fns(_PresentationWord, Presentation)
_register_cxx_wrapped_type(_PresentationWord, Presentation)
_register_cxx_wrapped_type(_PresentationString, Presentation)

########################################################################
# InversePresentation
########################################################################


class InversePresentation(Presentation):
    __doc__ = _InversePresentationString.__doc__

    _py_template_params_to_cxx_type = {
        (list[int],): _InversePresentationWord,
        (str,): _InversePresentationString,
        (Presentation,): _InversePresentationWord | _InversePresentationString,
    }

    _cxx_type_to_py_template_params = dict(
        zip(
            _py_template_params_to_cxx_type.values(),
            _py_template_params_to_cxx_type.keys(),
            strict=True,
        )
    )

    _all_wrapped_cxx_types = {*_py_template_params_to_cxx_type.values()}

    # TODO(v2) not really sure why this exists
    def _init_from_presentation(self: _Self, p: Presentation) -> None:
        self.py_template_params = p.py_template_params
        self.init_cxx_obj(p)

    def _init_from_alphabet_and_inverses(
        self: _Self, alphabet: _Alphabet, inverses: _Alphabet
    ) -> None:
        if alphabet.py_template_params != inverses.py_template_params:
            raise TypeError(
                "the arguments must be Alphabet objects of the same type "
                "(i.e. both str or list[int])"
            )
        self.py_template_params = alphabet.py_template_params
        self.init_cxx_obj(alphabet, inverses)

    def _init_from_letters_and_inverses(
        self: _Self, letters: str | list[int], inverses: str | list[int]
    ) -> None:
        if type(letters) is not type(inverses):
            raise TypeError("the arguments must either both be str or both list[int]")
        if isinstance(letters, list) and (
            not all(isinstance(i, int) for i in letters)
            or not all(isinstance(i, int) for i in inverses)
        ):
            raise TypeError("expected the argument to consist of int values")
        self.py_template_params = (str if isinstance(letters, str) else list[int],)
        self.init_cxx_obj(letters, inverses)

    @_copydoc(Presentation.__init__)
    def __init__(self: _Self, *args, **kwargs) -> None:
        """__init__(self: InversePresentation, p: Presentation) -> None

        Construct an :any:`InversePresentation`, initially with empty inverses,
        from a :any:`Presentation`.

        :param p: the :any:`Presentation` to construct from.
        :type p: Presentation
        """
        match args:
            case (Presentation() as p,) if not kwargs:
                self._init_from_presentation(p)
            case (_Alphabet() as alphabet, _Alphabet() as inverses) if not kwargs:
                self._init_from_alphabet_and_inverses(alphabet, inverses)
            case (str() | list() as letters, str() | list() as invs) if not kwargs:
                self._init_from_letters_and_inverses(letters, invs)
            case _:
                super().__init__(*args, **kwargs)


_copy_cxx_mem_fns(_InversePresentationWord, InversePresentation)
_register_cxx_wrapped_type(_InversePresentationWord, InversePresentation)
_register_cxx_wrapped_type(_InversePresentationString, InversePresentation)

########################################################################
# Helper functions
########################################################################


add_commutator_rule = _wrap_cxx_free_fn(_add_commutator_rule)
add_commutes_rules = _wrap_cxx_free_fn(_add_commutes_rules)
add_idempotent_rules = _wrap_cxx_free_fn(_add_idempotent_rules)
add_identity_rules = _wrap_cxx_free_fn(_add_identity_rules)
add_inverse_rules = _wrap_cxx_free_fn(_add_inverse_rules)
add_involution_rules = _wrap_cxx_free_fn(_add_involution_rules)
add_rule = _wrap_cxx_free_fn(_add_rule)
add_rules = _wrap_cxx_free_fn(_add_rules)
add_zero_rules = _wrap_cxx_free_fn(_add_zero_rules)
are_rules_sorted = _wrap_cxx_free_fn(_are_rules_sorted)
change_alphabet = _wrap_cxx_free_fn(_change_alphabet)
commutator = _wrap_cxx_free_fn(_commutator)
contains_rule = _wrap_cxx_free_fn(_contains_rule)
first_unused_letter = _wrap_cxx_free_fn(_first_unused_letter)
greedy_reduce_length = _wrap_cxx_free_fn(_greedy_reduce_length)
greedy_reduce_length_and_number_of_gens = _wrap_cxx_free_fn(_greedy_reduce_length_and_num_of_gens)
inverse_alphabet = _wrap_cxx_free_fn(_inverse_alphabet)
invert = _wrap_cxx_free_fn(_invert)
is_strongly_compressible = _wrap_cxx_free_fn(_is_strongly_compressible)
length = _wrap_cxx_free_fn(_length)
longest_rule = _wrap_cxx_free_fn(_longest_rule)
longest_rule_length = _wrap_cxx_free_fn(_longest_rule_length)
longest_subword_reducing_length = _wrap_cxx_free_fn(_longest_subword_reducing_length)
make_semigroup = _wrap_cxx_free_fn(_make_semigroup)
normalize_alphabet = _wrap_cxx_free_fn(_normalize_alphabet)
reduce_complements = _wrap_cxx_free_fn(_reduce_complements)
reduce_to_2_generators = _wrap_cxx_free_fn(_reduce_to_2_generators)
remove_duplicate_rules = _wrap_cxx_free_fn(_remove_duplicate_rules)
remove_redundant_generators = _wrap_cxx_free_fn(_remove_redundant_generators)
remove_trivial_rules = _wrap_cxx_free_fn(_remove_trivial_rules)
replace_subword = _wrap_cxx_free_fn(_replace_subword)
replace_word = _wrap_cxx_free_fn(_replace_word)
replace_word_with_new_generator = _wrap_cxx_free_fn(_replace_word_with_new_generator)
reverse = _wrap_cxx_free_fn(_reverse)
shortest_rule = _wrap_cxx_free_fn(_shortest_rule)
shortest_rule_length = _wrap_cxx_free_fn(_shortest_rule_length)
sort_each_rule = _wrap_cxx_free_fn(_sort_each_rule)
sort_rules = _wrap_cxx_free_fn(_sort_rules)
strongly_compress = _wrap_cxx_free_fn(_strongly_compress)
throw_if_bad_inverses = _wrap_cxx_free_fn(_throw_if_bad_inverses)
to_ace_string = _wrap_cxx_free_fn(_to_ace_string)
to_gap_string = _wrap_cxx_free_fn(_to_gap_string)
balance = _wrap_cxx_free_fn(_balance)
add_cyclic_conjugates = _wrap_cxx_free_fn(_add_cyclic_conjugates)
index_rule = _wrap_cxx_free_fn(_index_rule)
is_normalized = _wrap_cxx_free_fn(_is_normalized)
is_rule = _wrap_cxx_free_fn(_is_rule)
try_detect_inverses = _wrap_cxx_free_fn(_try_detect_inverses)
validate = _wrap_cxx_free_fn(_validate)

__all__ = [
    "Presentation",
    "InversePresentation",
    "add_commutes_rules",
    "add_commutator_rule",
    "add_idempotent_rules",
    "add_identity_rules",
    "add_inverse_rules",
    "add_involution_rules",
    "add_rule",
    "add_rules",
    "add_zero_rules",
    "are_rules_sorted",
    "change_alphabet",
    "commutator",
    "contains_rule",
    "first_unused_letter",
    "greedy_reduce_length",
    "greedy_reduce_length_and_number_of_gens",
    "inverse_alphabet",
    "invert",
    "is_strongly_compressible",
    "length",
    "longest_rule",
    "longest_rule_length",
    "longest_subword_reducing_length",
    "make_semigroup",
    "normalize_alphabet",
    "reduce_complements",
    "reduce_to_2_generators",
    "remove_duplicate_rules",
    "remove_redundant_generators",
    "remove_trivial_rules",
    "replace_subword",
    "replace_word",
    "replace_word_with_new_generator",
    "reverse",
    "shortest_rule",
    "shortest_rule_length",
    "sort_each_rule",
    "sort_rules",
    "strongly_compress",
    "throw_if_bad_inverses",
    "to_ace_string",
    "to_gap_string",
    "balance",
    "add_cyclic_conjugates",
    "index_rule",
    "is_normalized",
    "is_rule",
    "try_detect_inverses",
    "examples",
    "validate",  # TODO(v2) this shouldn't be here
]
