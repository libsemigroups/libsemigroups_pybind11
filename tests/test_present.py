# Copyright (c) 2022-2024 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""This module contains some tests for the Presentation class."""

# pylint: disable=missing-function-docstring, invalid-name
# pylint: disable=comparison-with-callable, too-many-lines

import copy
from itertools import pairwise

import pytest

from libsemigroups_pybind11 import (
    UNDEFINED,
    Alphabet,
    InversePresentation,
    LibsemigroupsError,
    Presentation,
    order,
    presentation,
    words,
)
from libsemigroups_pybind11.detail.cxx_wrapper import to_cxx
from libsemigroups_pybind11.presentation import examples

###############################################################################
# Helper functions
###############################################################################


def to_string(w: list[int] | int) -> chr:
    if isinstance(w, int):
        return chr(w + 97)
    return "".join(chr(x + 97) for x in w)


def to_word(w: list[int] | int) -> list[int]:
    return w


###############################################################################
# The functions with prefix check_* are used to test the code for Presentations
# of strings and lists of ints without duplicating code.
###############################################################################


def check_constructors(p):
    p.throw_if_bad_alphabet_or_rules()
    pp = copy.copy(p)
    pp.throw_if_bad_alphabet_or_rules()
    assert pp == p
    assert pp is not p
    assert pp.alphabet() == p.alphabet()
    assert pp.rules == p.rules


def check_inverse_constructors(W):
    p = Presentation(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 0, 0]), W([0]))
    presentation.add_rule(p, W([1, 2, 0]), W([2, 1]))
    ip = InversePresentation(p)

    with pytest.raises(LibsemigroupsError):
        ip.throw_if_bad_alphabet_rules_or_inverses()
    assert ip.alphabet() == p.alphabet()
    assert ip.rules == p.rules
    assert ip.inverses() == W([])


def check_inverses(W):
    ip = InversePresentation(W([0, 1, 2]))
    presentation.add_rule(ip, W([0, 0, 0]), W([0]))
    presentation.add_rule(ip, W([1, 2, 0]), W([2, 1]))
    with pytest.raises(LibsemigroupsError):
        ip.throw_if_bad_alphabet_rules_or_inverses()
    with pytest.raises(LibsemigroupsError):
        ip.inverses(W([1, 2, 0]))
    with pytest.raises(LibsemigroupsError):
        ip.inverses(W([0, 0, 0]))
    with pytest.raises(LibsemigroupsError):
        ip.inverses(W([0, 1, 2, 0]))
    with pytest.raises(LibsemigroupsError):
        ip.inverses(W([0, 1, 3]))
    ip.inverses(W([2, 1, 0]))
    assert ip.inverses() == W([2, 1, 0])
    assert ip.inverse(W(0)) == W(2)
    assert ip.inverse(W(1)) == W(1)
    assert ip.inverse(W(2)) == W(0)


def check_alphabet_letters(W):
    if W is to_word:
        p = Presentation([0, 1, 2])
    elif W is to_string:
        p = Presentation("012")
    else:
        raise RuntimeError("the parameter W must be to_word or to_string")
    with pytest.raises(LibsemigroupsError):
        p.alphabet(W([0, 1, 1]))
    assert int(p.letter(0)) == 0
    assert int(p.letter(1)) == 1
    assert int(p.letter(2)) == 2
    if W is to_word:
        assert p.in_alphabet(0)
        assert p.in_alphabet(1)
        assert p.in_alphabet(2)
        assert not p.in_alphabet(3)
    else:
        assert p.in_alphabet("0")
        assert p.in_alphabet("1")
        assert p.in_alphabet("2")
        assert not p.in_alphabet("3")

    p.alphabet(4)
    p.throw_if_bad_alphabet_or_rules()

    presentation.add_rule(p, W([0, 1, 1, 1]), W([0, 0]))
    presentation.add_rule(p, W([3, 1]), W([0, 1, 1, 1, 1, 1, 1, 1, 1, 1]))
    p.alphabet_from_rules()
    assert p.alphabet() == W([0, 1, 3])
    assert int(p.index(W(0))) == 0
    assert int(p.index(W(1))) == 1
    assert int(p.index(W(3))) == 2


def check_contains_empty_word(W):
    p = Presentation(W([]))
    assert not p.contains_empty_word()
    p.contains_empty_word(True)
    assert p.contains_empty_word()
    p.contains_empty_word(False)
    assert not p.contains_empty_word()


def check_throw_if_bad_rules_throws(W):
    p = Presentation(W([]))
    p.rules = [W([])]
    with pytest.raises(LibsemigroupsError):
        p.throw_if_bad_rules()


def check_throw_if_bad_inverses(W):
    p = Presentation(W([0, 1, 2]))
    with pytest.raises(LibsemigroupsError):
        presentation.throw_if_bad_inverses(p, W([0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.throw_if_bad_inverses(p, W([0, 0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.throw_if_bad_inverses(p, W([1, 2, 0]))
    presentation.throw_if_bad_inverses(p, W([0, 1, 2]))


def check_add_rules(W):
    p = Presentation(W([]))
    p.alphabet(7)
    presentation.add_rule(p, W([0, 1, 2, 1]), W([0, 0]))
    q = Presentation(W([]))
    q.alphabet(7)
    presentation.add_rule(q, W([4, 1]), W([0, 5]))
    presentation.add_rule(q, W([4, 1]), W([0, 1, 1, 1, 1, 1, 1, 1, 1, 1]))
    presentation.add_rules(p, q)
    assert p.rules == [
        W([0, 1, 2, 1]),
        W([0, 0]),
        W([4, 1]),
        W([0, 5]),
        W([4, 1]),
        W([0, 1, 1, 1, 1, 1, 1, 1, 1, 1]),
    ]
    assert q.rules == [W([4, 1]), W([0, 5]), W([4, 1]), W([0, 1, 1, 1, 1, 1, 1, 1, 1, 1])]
    assert presentation.contains_rule(p, W([4, 1]), W([0, 5]))
    assert not presentation.contains_rule(p, W([0, 0]), W([4, 1]))
    p.throw_if_bad_alphabet_or_rules()
    q.throw_if_bad_alphabet_or_rules()


def check_add_identity_rules(W):
    p = Presentation(W([0, 1, 2]))
    presentation.add_rule(p, [0, 1, 2, 1], [0, 0])
    presentation.add_identity_rules(p, 0)
    assert p.rules == [
        [0, 1, 2, 1],
        [0, 0],
        [0, 0],
        [0],
        [1, 0],
        [1],
        [0, 1],
        [1],
        [2, 0],
        [2],
        [0, 2],
        [2],
    ]


def check_commutator_errors(W):  # pylint: disable=too-many-statements
    # Alphabet specified, inverses specified

    # Words not over the alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([0]), W([]), W([]), W([]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([]), W([0]), W([]), W([]))

    # Incorrect number of inverses
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([]), W([]), W([0]), W([]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([]), W([]), W([]), W([0]))

    # Alphabet and inverses contain duplicates
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([]), W([]), W([0, 0]), W([0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([]), W([]), W([0, 1]), W([0, 0]))

    # Invalid inverses
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(W([]), W([]), W([0, 1, 2]), W([1, 2, 0]))

    # Alphabet inferred, inverses specified

    p = Presentation(W([]))
    p.contains_empty_word(True)

    # Words not over the presentation's alphabet
    p.alphabet(W([0]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([1]), W([]), W([0]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([1]), W([0]))

    # Incorrect number of inverses
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([]), W([]))

    # Inverses contain letters not in the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([]), W([1]))

    # Inverses contain duplicates
    p.alphabet(W([0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([]), W([0, 0]))

    # Invalid duplicates
    p.alphabet(W([0, 1, 2]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([]), W([1, 2, 0]))

    # Alphabet inferred, inverses inferred

    p.init()
    p.alphabet(W([]))
    p.contains_empty_word(True)

    p.alphabet(W([0]))
    # Words not over presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([1]), W([]))
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([1]))

    p.alphabet(W([0, 1]))
    presentation.add_rule(p, W([0, 0]), W([]))
    presentation.add_rule(p, W([0, 1]), W([]))
    # The rules provided don't provide consistent inverses
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([]), W([]))

    p.init()
    p.contains_empty_word(True)
    p.alphabet(W([0, 1, 2]))

    # 0 and 1 have inverses, but 2 does not
    presentation.add_rule(p, W([0, 1]), W([]))
    presentation.add_rule(p, W([1, 0]), W([]))

    # Words are not over the letters that have inverses
    with pytest.raises(LibsemigroupsError):
        presentation.commutator(p, W([0, 1, 2]), W([1, 2]))


def check_commutator(W):
    p = Presentation(W([]))
    p.contains_empty_word(True)

    # alphabet specified, inverses specified
    assert presentation.commutator(W([]), W([]), W([]), W([])) == W([])

    assert presentation.commutator(W([0]), W([]), W([0]), W([1])) == W([1, 0])
    assert presentation.commutator(W([]), W([0]), W([0]), W([1])) == W([1, 0])
    assert presentation.commutator(W([0, 1]), W([]), W([0, 1]), W([2, 3])) == W([3, 2, 0, 1])
    assert presentation.commutator(W([]), W([0, 1]), W([0, 1]), W([2, 3])) == W([3, 2, 0, 1])
    assert presentation.commutator(W([]), W([0, 1]), W([0, 1]), W([1, 0])) == W([0, 1, 0, 1])
    assert presentation.commutator(W([0, 1]), W([]), W([0, 1]), W([1, 0])) == W([0, 1, 0, 1])

    assert presentation.commutator(W([0, 1, 2]), W([1, 0, 1]), W([0, 1, 2]), W([3, 4, 5])) == W(
        [5, 4, 3, 4, 3, 4, 0, 1, 2, 1, 0, 1]
    )
    assert presentation.commutator(W([0, 1, 2]), W([1, 0, 1]), W([0, 1, 2]), W([2, 1, 0])) == W(
        [0, 1, 2, 1, 2, 1, 0, 1, 2, 1, 0, 1]
    )

    # alphabet inferred, inverses specified
    assert presentation.commutator(p, W([]), W([]), W([])) == W([])

    p.alphabet(W([0, 1, 2]))
    assert presentation.commutator(p, W([0, 1]), W([1]), W([1, 0, 2])) == W([0, 1, 0, 0, 1, 1])
    assert presentation.commutator(p, W([0, 1]), W([1]), W([0, 1, 2])) == W([1, 0, 1, 0, 1, 1])
    assert presentation.commutator(p, W([0, 1]), W([1]), W([0, 2, 1])) == W([2, 0, 2, 0, 1, 1])

    # alphabet inferred, inverses inferred
    assert presentation.commutator(p, W([]), W([])) == W([])

    p.alphabet(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 2]), W([]))
    presentation.add_rule(p, W([2, 0]), W([]))
    assert presentation.commutator(p, W([0, 0]), W([2])) == W([2, 2, 0, 0, 0, 2])


def check_add_commutator_rule_errors(W):  # pylint: disable=too-many-statements
    p = Presentation(W([]))

    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([0]), W([]), W([]), W([]))

    p.contains_empty_word(True)
    p.alphabet(W([0]))

    # The words are not over the provided alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([0]), W([]), W([]), W([]))

    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([0]), W([]), W([]))

    # The words are not over the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([1]), W([]), W([0]), W([0]))

    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([1]), W([0]), W([0]))

    # The provided alphabet and inverses are not over the presentation's
    # alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([1]), W([]))

    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([]), W([1]))

    # Alphabet and inverses contain duplicates
    p.alphabet(W([0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([0, 0]), W([0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([0, 1]), W([0, 0]))

    # The inverses are not valid
    p.alphabet(W([0, 1, 2]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([0, 1, 2]), W([1, 2, 0]))

    # The id is not in the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([0, 1, 2]), W([2, 1, 0]), id=W([4])[0])

    p.init()
    p.contains_empty_word(True)
    p.alphabet(W([0]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([0]), W([]), W([]))

    p.alphabet(W([0]))
    # The words are not over the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([1]), W([]), W([0]))
        presentation.add_commutator_rule(p, W([]), W([1]), W([0]))

    # The provided inverses are not over the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([1]))

    # Inverses contain duplicates
    p.alphabet(W([0, 1]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([0, 0]))

    # The inverses are not valid
    p.alphabet(W([0, 1, 2]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([1, 2, 0]))

    # The id is not in the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), W([2, 1, 0]), id=W([4])[0])

    p.contains_empty_word(True)
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([0]), W([]))

    p.init()
    p.contains_empty_word(True)
    p.alphabet(W([0]))
    # The words are not over the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([1]), W([]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([1]))

    p.alphabet(W([0, 1]))
    presentation.add_rule(p, W([0, 0]), W([]))
    presentation.add_rule(p, W([0, 1]), W([]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]))

    p.init()
    p.contains_empty_word(True)
    p.alphabet(W([0, 1, 2]))
    # 0 and 1 have inverses, but 2 does not
    presentation.add_rule(p, W([0, 1]), W([]))
    presentation.add_rule(p, W([1, 0]), W([]))

    # The words are not over the subset of the presentation's alphabet that
    # has inverses
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([0, 1, 2]), W([1, 2]))

    # The id is not in the presentation's alphabet
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutator_rule(p, W([]), W([]), id=W([3])[0])


def check_add_commutator_rule(W):
    p = Presentation(W([0, 1, 2, 3]))
    p.contains_empty_word(True)
    presentation.add_commutator_rule(p, W([0]), W([1]), W([0, 1]), W([2, 3]))
    presentation.add_commutator_rule(p, W([2, 0]), W([1]), W([2, 1, 0]), W([0, 3, 2]), id=W([0])[0])

    assert p.rules == [W([2, 3, 0, 1]), W([]), W([2, 0, 3, 2, 0, 1]), W([0])]

    p.init()
    p.contains_empty_word(True)
    p.alphabet(W([0, 1, 2, 3]))
    presentation.add_commutator_rule(p, W([0]), W([1]), W([2, 3, 0, 1]))
    presentation.add_commutator_rule(p, W([2, 0]), W([1]), W([2, 3, 0, 1]), id=W([0])[0])

    assert p.rules == [W([2, 3, 0, 1]), W([]), W([2, 0, 3, 2, 0, 1]), W([0])]

    p.init()
    p.contains_empty_word(True)
    p.alphabet(W([0, 1, 2, 3]))
    presentation.add_rule(p, W([0, 2]), W([]))
    presentation.add_rule(p, W([2, 0]), W([]))
    presentation.add_commutator_rule(p, W([2, 0]), W([0]))
    presentation.add_commutator_rule(p, W([2, 0]), W([0]), id=W([0])[0])
    assert p.rules == [
        W([0, 2]),
        W([]),
        W([2, 0]),
        W([]),
        W([2, 0, 2, 2, 0, 0]),
        W([]),
        W([2, 0, 2, 2, 0, 0]),
        W([0]),
    ]


def check_add_commutes_rules(W):
    p = Presentation(W([0]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_commutes_rules(p, W([0]), W([1]))

    p.alphabet(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([0, 0]))
    presentation.add_commutes_rules(p, W([0]), W([1]))

    assert p.rules == [W([0, 1, 2, 1]), W([0, 0]), W([0, 1]), W([1, 0])]

    presentation.add_commutes_rules(p, W([1, 1]), W([2]))
    assert p.rules == [W([0, 1, 2, 1]), W([0, 0]), W([0, 1]), W([1, 0]), W([2, 1]), W([1, 2])]

    presentation.add_commutes_rules(p, W([2]))
    assert p.rules == [W([0, 1, 2, 1]), W([0, 0]), W([0, 1]), W([1, 0]), W([2, 1]), W([1, 2])]

    presentation.add_commutes_rules(p, W([2, 0]))
    assert p.rules == [
        W([0, 1, 2, 1]),
        W([0, 0]),
        W([0, 1]),
        W([1, 0]),
        W([2, 1]),
        W([1, 2]),
        W([2, 0]),
        W([0, 2]),
    ]

    presentation.add_commutes_rules(p, W([1, 2]), [W([0, 0, 1]), W([1, 0])])
    assert p.rules == [
        W([0, 1, 2, 1]),
        W([0, 0]),
        W([0, 1]),
        W([1, 0]),
        W([2, 1]),
        W([1, 2]),
        W([2, 0]),
        W([0, 2]),
        W([1, 0, 0, 1]),
        W([0, 0, 1, 1]),
        W([1, 1, 0]),
        W([1, 0, 1]),
        W([2, 0, 0, 1]),
        W([0, 0, 1, 2]),
        W([2, 1, 0]),
        W([1, 0, 2]),
    ]


def check_add_inverse_rules(W):
    p = Presentation(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([0, 0]))

    with pytest.raises(LibsemigroupsError):
        presentation.add_inverse_rules(p, W([0, 1, 1]), W(0))
    with pytest.raises(LibsemigroupsError):
        presentation.add_inverse_rules(p, W([1, 2, 0]), W(0))
    p.alphabet(W([0, 1, 2, 3]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_inverse_rules(p, W([0, 2, 3, 1]), W(0))
    with pytest.raises(LibsemigroupsError):
        presentation.add_inverse_rules(p, W([0, 2, 1]), W(0))
    p.alphabet(W([0, 1, 2]))
    presentation.add_inverse_rules(p, W([0, 2, 1]), W(0))

    assert p.rules == [W([0, 1, 2, 1]), W([0, 0]), W([1, 2]), W([0]), W([2, 1]), W([0])]


def check_add_involution_rules(W):
    p = Presentation(W([0]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_involution_rules(p, W([0, 1]))
    p.alphabet(W([0, 1, 2]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_involution_rules(p, W([0, 1]))

    p.contains_empty_word(True)
    presentation.add_rule(p, W([0, 1, 2, 1]), W([0, 0]))
    presentation.add_involution_rules(p, W([0, 1]))
    assert p.rules == [W([0, 1, 2, 1]), W([0, 0]), W([0, 0]), W([]), W([1, 1]), W([])]


def check_add_idempotent_rules(W):
    p = Presentation(W([0]))
    with pytest.raises(LibsemigroupsError):
        presentation.add_idempotent_rules(p, W([0, 1]))

    p.alphabet(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([0, 0]))
    presentation.add_idempotent_rules(p, W([0, 1]))
    assert p.rules == [W([0, 1, 2, 1]), W([0, 0]), W([0, 0]), W([0]), W([1, 1]), W([1])]


def check_remove_duplicate_rules(W):
    p = Presentation(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([0, 0]))
    presentation.add_rule(p, W([0, 0]), W([0, 1, 2, 1]))
    p.alphabet_from_rules()
    assert len(p.rules) == 4
    presentation.remove_duplicate_rules(p)
    assert len(p.rules) == 2


def check_sort_each_rule(W):
    p = Presentation(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([1, 2, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([1, 1, 2, 1]))
    presentation.add_rule(p, W([1, 1, 2, 1]), W([1, 1]))
    presentation.add_rule(p, W([1, 1]), W([1, 2, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([0]))
    p.alphabet_from_rules()
    presentation.sort_each_rule(p)
    assert p.rules == [
        W([0, 1, 2, 1]),
        W([1, 2, 1]),
        W([1, 1, 2, 1]),
        W([1, 2, 1]),
        W([1, 1, 2, 1]),
        W([1, 1]),
        W([1, 2, 1]),
        W([1, 1]),
        W([1, 2, 1]),
        W([0]),
    ]


def check_sort_rules(W):
    p = Presentation(W([0, 1, 2]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([1, 2, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([1, 1, 2, 1]))
    presentation.add_rule(p, W([1, 1, 2, 1]), W([1, 1]))
    presentation.add_rule(p, W([1, 1]), W([1, 2, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([0]))
    p.alphabet_from_rules()
    presentation.sort_rules(p)
    assert p.rules == [
        W([1, 2, 1]),
        W([0]),
        W([1, 1]),
        W([1, 2, 1]),
        W([1, 1, 2, 1]),
        W([1, 1]),
        W([0, 1, 2, 1]),
        W([1, 2, 1]),
        W([1, 2, 1]),
        W([1, 1, 2, 1]),
    ]


def check_longest_subword_reducing_length(W):
    p = Presentation(W([0, 1, 2, 3]))
    presentation.add_rule(p, W([0, 1, 2, 1]), W([1, 2, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([1, 1, 2, 1]))
    presentation.add_rule(p, W([1, 1, 2, 1]), W([1, 1]))
    presentation.add_rule(p, W([1, 1]), W([1, 2, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([0]))
    assert presentation.longest_subword_reducing_length(p) == W([1, 2, 1])
    presentation.replace_subword(p, W([1, 2, 1]), W([3]))
    presentation.add_rule(p, W([3]), W([1, 2, 1]))
    assert p.rules == [
        W([0, 3]),
        W([3]),
        W([3]),
        W([1, 3]),
        W([1, 3]),
        W([1, 1]),
        W([1, 1]),
        W([3]),
        W([3]),
        W([0]),
        W([3]),
        W([1, 2, 1]),
    ]
    presentation.replace_subword(p, W([1, 2, 1]), W([1]))
    assert p.rules == [
        W([0, 3]),
        W([3]),
        W([3]),
        W([1, 3]),
        W([1, 3]),
        W([1, 1]),
        W([1, 1]),
        W([3]),
        W([3]),
        W([0]),
        W([3]),
        W([1]),
    ]


def check_longest_rule(W):
    p = Presentation(W([0, 1, 2]))
    with pytest.raises(LibsemigroupsError):
        assert presentation.longest_rule(p)
    with pytest.raises(LibsemigroupsError):
        assert presentation.shortest_rule(p)
    p.rules = [W([0, 1, 2, 1])]
    with pytest.raises(LibsemigroupsError):
        assert presentation.longest_rule(p)

    p.rules = [W([0, 1, 2, 1]), W([1, 2, 1])]
    presentation.add_rule(p, W([1, 1, 2, 1]), W([1, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([0]))
    assert p.rules[presentation.longest_rule(p)] == W([0, 1, 2, 1])
    assert p.rules[presentation.shortest_rule(p)] == W([1, 2, 1])


def check_longest_rule_length(W):
    p = Presentation(W([]))
    with pytest.raises(LibsemigroupsError):
        assert presentation.longest_rule_length(p)
    with pytest.raises(LibsemigroupsError):
        assert presentation.shortest_rule_length(p)
    p.rules = [W([0, 1, 2, 1])]
    with pytest.raises(LibsemigroupsError):
        presentation.longest_rule_length(p)
    p.rules = [W([0, 1, 2, 1]), W([1, 2, 1])]
    p.alphabet_from_rules()
    presentation.add_rule(p, W([1, 1, 2, 1]), W([1, 1]))
    presentation.add_rule(p, W([1, 2, 1]), W([0]))
    assert presentation.longest_rule_length(p) == 7
    assert presentation.shortest_rule_length(p) == 4


def check_make_semigroup(W):
    p = Presentation(W([0, 1, 2, 3]))
    p.contains_empty_word(True)
    presentation.add_rule(p, W([0, 0]), W([]))
    presentation.add_rule(p, W([1, 1]), W([]))
    presentation.add_rule(p, W([2, 2]), W([]))
    presentation.add_rule(p, W([0, 1, 0, 1, 0, 1]), W([]))
    presentation.add_rule(p, W([1, 2, 1, 0, 1, 2, 1, 0]), W([]))
    presentation.add_rule(p, W([2, 0, 2, 1, 2, 0, 2, 1]), W([0, 3]))

    p.alphabet_from_rules()
    e = presentation.make_semigroup(p)
    if e == "e":
        e = 4
    print(type(e))
    assert p.rules == [
        W([0, 0]),
        W([e]),
        W([1, 1]),
        W([e]),
        W([2, 2]),
        W([e]),
        W([0, 1, 0, 1, 0, 1]),
        W([e]),
        W([1, 2, 1, 0, 1, 2, 1, 0]),
        W([e]),
        W([2, 0, 2, 1, 2, 0, 2, 1]),
        W([0, 3]),
        W([0, e]),
        W([0]),
        W([e, 0]),
        W([0]),
        W([1, e]),
        W([1]),
        W([e, 1]),
        W([1]),
        W([2, e]),
        W([2]),
        W([e, 2]),
        W([2]),
        W([3, e]),
        W([3]),
        W([e, 3]),
        W([3]),
        W([e, e]),
        W([e]),
    ]
    e = presentation.make_semigroup(p)
    assert e in (UNDEFINED, "\x7f")
    # TODO allow comparison of UNDEFINED and chars (or strings of length 1),
    # and remove the "or" in the previous line


def check_remove_generator(conversion_function):
    if conversion_function == to_string:
        letter = words.human_readable_letter
    else:

        def letter(x):
            return x

    p = Presentation(conversion_function([0, 1, 2, 3, 4, 5, 6, 7, 8, 9]))
    p.remove_generator(letter(0))
    p.remove_generator(letter(4))
    p.remove_generator(letter(7))
    p.remove_generator(letter(9))
    if conversion_function == to_string:
        assert p.alphabet() == "bcdfgi"
    else:
        assert p.alphabet() == conversion_function([1, 2, 3, 5, 6, 8])

    assert p.index(letter(1)) == 0
    assert p.index(letter(2)) == 1
    assert p.index(letter(3)) == 2
    assert p.index(letter(5)) == 3
    assert p.index(letter(6)) == 4
    assert p.index(letter(8)) == 5
    assert p.letter(0) == letter(1)
    assert p.letter(1) == letter(2)
    assert p.letter(2) == letter(3)
    assert p.letter(3) == letter(5)
    assert p.letter(4) == letter(6)
    assert p.letter(5) == letter(8)

    with pytest.raises(LibsemigroupsError):
        p.remove_generator(letter(11))


def check_to_ace_string(W):
    p = Presentation(W([0, 1]))
    p.contains_empty_word(True)
    presentation.add_rule(p, W([0, 0]), W([]))
    presentation.add_rule(p, W([1, 1, 1]), W([]))
    presentation.add_rule(p, W([0, 1, 0, 1]), W([]))
    assert (
        presentation.to_ace_string(p)
        == """Group: a, b;
wo: 4g; # workspace size, adjust as necessary
Rel: aa, bbb, abab;
Mess: 100000; # message frequency, adjust as necessary
End;"""
    )


def check_to_gap_string(W):
    p = Presentation(W([0, 1]))
    presentation.add_rule(p, W([0, 1]), W([1, 0]))

    a, b = ("s0", "s1") if W is to_word else ("a", "b")
    assert (
        presentation.to_gap_string(p)
        == f"""F := FreeSemigroup("{a}", "{b}");
AssignGeneratorVariables(F);;
R := [
       [{a} * {b}, {b} * {a}]
     ];
S := F / R;
"""
    )

    a, b = ("m0", "m1") if W is to_word else ("a", "b")
    p.contains_empty_word(True)
    presentation.add_rule(p, W([0, 0]), W([]))
    assert (
        presentation.to_gap_string(p, "M")
        == f"""F := FreeMonoid("{a}", "{b}");
AssignGeneratorVariables(F);;
R := [
       [{a} * {b}, {b} * {a}],
       [{a} * {a}, One(F)]
     ];
M := F / R;
"""
    )


###############################################################################
# Test functions begin
###############################################################################


def test_constructors_000():
    p = Presentation([0, 1, 2])
    presentation.add_rule(p, [0, 0, 0], [0])
    assert len(p.rules) == 2
    presentation.add_rule(p, [0, 0, 0], [0])
    p.throw_if_bad_alphabet_or_rules()
    check_constructors(p)

    p = Presentation("abc")
    presentation.add_rule(p, "aaa", "a")
    assert len(p.rules) == 2
    presentation.add_rule(p, "aaa", "a")
    p.throw_if_bad_alphabet_or_rules()
    check_constructors(p)


@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("word", [str, list[int]])
@pytest.mark.parametrize("keyword", ["typo", "w", "or"])
def test_presentation_constructor_rejects_unexpected_keyword(presentation_type, word, keyword):
    with pytest.raises(TypeError, match="^expected between 0 and 1 keyword arguments, found 2$"):
        presentation_type(word=word, **{keyword: True})


@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("keyword", ["typo", "w", "or"])
def test_presentation_constructor_rejects_unknown_keyword_name(presentation_type, keyword):
    with pytest.raises(TypeError, match=f'^unexpected keyword argument "{keyword}",'):
        presentation_type(**{keyword: str})


@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("word, empty", [(str, ""), (list[int], [])])
def test_presentation_constructor_accepts_word_keyword(presentation_type, word, empty):
    p = presentation_type(word=word)
    assert p.alphabet() == empty
    assert p.py_template_params == (word,)


@pytest.mark.quick
@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("word, letters", [(str, "abc"), (list[int], [0, 1, 2])])
@pytest.mark.parametrize("size", [0, 3])
def test_presentation_constructor_from_size(presentation_type, word, letters, size):
    p = presentation_type(size, word=word)
    assert p.alphabet() == letters[:size]
    assert p.rules == []
    if isinstance(p, InversePresentation):
        assert p.inverses() == letters[:0]


@pytest.mark.quick
@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("letters", ["cab", [4, 9, 0]])
def test_presentation_constructor_from_alphabet(presentation_type, letters):
    a = Alphabet(letters)
    p = presentation_type(a)
    a.init()
    assert p.alphabet() == letters
    assert p.rules == []
    if isinstance(p, InversePresentation):
        assert p.inverses() == letters[:0]


@pytest.mark.quick
@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize(
    "args, kwargs",
    [
        ((), {}),
        ((3,), {}),
        (("abc",), {"word": str}),
        ((Alphabet([0, 1]),), {"word": list[int]}),
        (("ab", "ba", "ab"), {}),
    ],
)
def test_presentation_constructor_invalid_arguments(presentation_type, args, kwargs):
    with pytest.raises(TypeError, match="^invalid arguments for Presentation$"):
        presentation_type(*args, **kwargs)


@pytest.mark.quick
@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
def test_presentation_constructor_invalid_letters(presentation_type):
    with pytest.raises(TypeError, match="^expected the argument to consist of int values$"):
        presentation_type([0, "a"])


@pytest.mark.quick
@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("letters", ["aba", [1, 2, 1]])
def test_presentation_constructor_duplicate_letters(presentation_type, letters):
    with pytest.raises(LibsemigroupsError, match="duplicate letter .* found in position 2"):
        presentation_type(letters)


@pytest.mark.quick
@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
def test_presentation_constructor_alphabet_too_large(presentation_type):
    size = Alphabet(word=str).max_size() + 1
    with pytest.raises(LibsemigroupsError, match="the size of the alphabet is too large"):
        presentation_type(size, word=str)


def test_strings_001():
    p = Presentation("abc")
    assert p.alphabet() == "abc"
    with pytest.raises(LibsemigroupsError):
        p.alphabet("aa")
    assert p.alphabet() == "abc"
    presentation.add_rule(p, "aaa", "a")
    assert len(p.rules) == 2
    assert p.rules == ["aaa", "a"]
    with pytest.raises(LibsemigroupsError):
        presentation.add_rule(p, "abz", "a")
    with pytest.raises(LibsemigroupsError):
        presentation.add_rule(p, "", "a")
    assert p.rules == ["aaa", "a"]


def test_constructors_word_type_002():
    p = Presentation([0, 1, 2])
    presentation.add_rule(p, [0, 0, 0], [0])
    assert len(p.rules) == 2
    presentation.add_rule(p, [0, 0, 0], [0])
    p.throw_if_bad_alphabet_or_rules()
    check_constructors(p)


def test_constructors_std_string_003():
    p = Presentation("abc")
    presentation.add_rule(p, "aaaa", "aa")
    assert len(p.rules) == 2
    presentation.add_rule(p, "aaa", "aa")
    p.throw_if_bad_alphabet_or_rules()
    check_constructors(p)


def test_alphabet___letters__word_type_004():
    check_alphabet_letters(to_word)
    check_alphabet_letters(to_string)


def test_alphabet__letters__std__string_005():
    p = Presentation("abc")
    assert p.alphabet() == "abc"
    assert p.letter(0) == "a"
    assert p.letter(1) == "b"
    assert p.letter(2) == "c"
    p.alphabet("abcdef")
    assert len(p.alphabet()) == 6
    p.throw_if_bad_alphabet_or_rules()
    with pytest.raises(LibsemigroupsError):
        p.alphabet("abb")

    presentation.add_rule(p, "abca", "aa")
    presentation.add_rule(p, "eb", "af")
    presentation.add_rule(p, "eb", "abbbbbb")
    p.alphabet_from_rules()
    assert p.alphabet() == "abcef"
    assert p.index("a") == 0
    assert p.index("b") == 1
    assert p.index("c") == 2
    assert p.index("e") == 3
    assert p.index("f") == 4


def test_contains_empty_word_006():
    check_contains_empty_word(to_word)
    check_contains_empty_word(to_string)


def test_throw_if_bad_rules_throws_007():
    check_throw_if_bad_rules_throws(to_word)
    check_throw_if_bad_rules_throws(to_string)


def test_throw_if_bad_inverses_008():
    check_throw_if_bad_inverses(to_word)
    check_throw_if_bad_inverses(to_string)


def test_helpers_add_rule_s_009():
    check_add_rules(to_word)
    check_add_rules(to_string)


def test_helpers_add_rule_s__std__string__010():
    p = Presentation("abcdef")
    presentation.add_rule(p, "abcb", "aa")
    q = Presentation("abcdef")
    presentation.add_rule(q, "eb", "af")
    presentation.add_rule(q, "eb", "abbbbbbbbb")
    presentation.add_rules(p, q)
    assert p.rules == ["abcb", "aa", "eb", "af", "eb", "abbbbbbbbb"]
    assert q.rules == ["eb", "af", "eb", "abbbbbbbbb"]
    p.throw_if_bad_alphabet_or_rules()
    q.throw_if_bad_alphabet_or_rules()


def test_helpers_add_identity_rules_011():
    check_add_identity_rules(to_word)


def test_helpers_add_identity_rules_std_string_012():
    p = Presentation("abc")
    presentation.add_rule(p, "abcb", "aa")
    presentation.add_identity_rules(p, "a")
    assert p.rules == ["abcb", "aa", "aa", "a", "ba", "b", "ab", "b", "ca", "c", "ac", "c"]


def test_helpers_add_inverse_rules_013():
    check_add_inverse_rules(to_word)
    check_add_inverse_rules(to_string)


def test_helpers_add_inverse_rules_std_string_014():
    p = Presentation("")
    p.contains_empty_word(False)

    p.alphabet("aAbBcCe")
    presentation.add_identity_rules(p, "e")

    presentation.add_inverse_rules(p, "AaBbCce", "e")
    presentation.add_rule(p, "aaCac", "e")
    presentation.add_rule(p, "acbbACb", "e")
    presentation.add_rule(p, "ABabccc", "e")
    assert p.rules == [
        "ae",
        "a",
        "ea",
        "a",
        "Ae",
        "A",
        "eA",
        "A",
        "be",
        "b",
        "eb",
        "b",
        "Be",
        "B",
        "eB",
        "B",
        "ce",
        "c",
        "ec",
        "c",
        "Ce",
        "C",
        "eC",
        "C",
        "ee",
        "e",
        "aA",
        "e",
        "Aa",
        "e",
        "bB",
        "e",
        "Bb",
        "e",
        "cC",
        "e",
        "Cc",
        "e",
        "aaCac",
        "e",
        "acbbACb",
        "e",
        "ABabccc",
        "e",
    ]


def test_add_generator_015():
    p = Presentation("ab")
    p.add_generator()
    assert p.alphabet() == "abc"
    p.alphabet("ac")
    p.add_generator()
    assert p.alphabet() == "acb"
    p.alphabet("ac")
    p.add_generator("b")
    assert p.alphabet() == "acb"
    p.alphabet("ac")
    with pytest.raises(LibsemigroupsError):
        p.add_generator("c")


def test_helpers_remove_duplicate_rules_016():
    check_remove_duplicate_rules(to_word)
    check_remove_duplicate_rules(to_string)


def test_helpers_reduce_complements_017():
    p = Presentation([0, 1, 2])
    presentation.add_rule(p, [0, 1, 2, 1], [1, 2, 1])
    presentation.add_rule(p, [1, 2, 1], [1, 1, 2, 1])
    presentation.add_rule(p, [1, 1, 2, 1], [1, 1])
    presentation.add_rule(p, [1, 1], [1, 2, 1])
    presentation.add_rule(p, [1, 2, 1], [0])
    p.alphabet_from_rules()
    presentation.reduce_complements(p)
    presentation.sort_each_rule(p)
    presentation.sort_rules(p)
    assert p.rules == [[1, 1], [0], [1, 2, 1], [0], [0, 1, 2, 1], [0], [1, 1, 2, 1], [0]]

    p = Presentation("abc")
    presentation.add_rule(p, "abcb", "bcb")
    presentation.add_rule(p, "bcb", "bbcb")
    presentation.add_rule(p, "bbcb", "bb")
    presentation.add_rule(p, "bb", "bcb")
    presentation.add_rule(p, "bcb", "a")
    p.alphabet_from_rules()
    presentation.reduce_complements(p)
    presentation.sort_each_rule(p)
    presentation.sort_rules(p)
    assert p.rules == ["bb", "a", "bcb", "a", "abcb", "a", "bbcb", "a"]
    assert p.alphabet() == "abc"
    presentation.normalize_alphabet(p)
    assert p.letter(0) == chr(0)
    assert p.letter(1) == chr(1)
    assert p.letter(2) == chr(2)

    p.throw_if_bad_alphabet_or_rules()


def test_helpers_normalize_inverse_alphabet():
    p = InversePresentation([5, 7, 3, 9]).inverses([7, 5, 9, 3])
    p.rules = [[5, 3, 7], [9, 5]]
    presentation.normalize_alphabet(p)
    assert p.alphabet() == [0, 1, 2, 3]
    assert p.rules == [[0, 2, 1], [3, 0]]
    assert p.inverses() == [1, 0, 3, 2]
    p.throw_if_bad_alphabet_rules_or_inverses()

    p = InversePresentation("xXyY").inverses("XxYy")
    p.rules = ["xyX", "Yx"]
    presentation.normalize_alphabet(p)
    assert p.alphabet() == "\0\1\2\3"
    assert p.rules == ["\0\2\1", "\3\0"]
    assert p.inverses() == "\1\0\3\2"
    p.throw_if_bad_alphabet_rules_or_inverses()


def test_helpers_sort_each_rule_018():
    check_sort_each_rule(to_word)
    check_sort_each_rule(to_string)


def test_helpers_sort_rules_019():
    check_sort_rules(to_word)
    check_sort_rules(to_string)


@pytest.mark.parametrize("letters", ["\x00\x01\x02", [0, 1, 2]])
@pytest.mark.parametrize(
    "Cmp, args",
    [
        (order.LexCmp, ()),
        (order.RevLexCmp, ()),
        (order.LenLexCmp, ()),
        (order.RevLenLexCmp, ()),
        (order.RPOCmp, ()),
        (order.RevRPOCmp, ()),
        (order.WrCmp, ([1, 0, 1],)),
        (order.RevWrCmp, ([1, 0, 1],)),
        (order.WtLexCmp, ([2, 3, 1],)),
        (order.RevWtLexCmp, ([2, 3, 1],)),
        (order.WtLenLexCmp, ([2, 3, 1],)),
        (order.RevWtLenLexCmp, ([2, 3, 1],)),
        (order.LenWtLexCmp, ([2, 3, 1],)),
        (order.RevLenWtLexCmp, ([2, 3, 1],)),
    ],
)
def test_sort_rules_with_comparator(letters, Cmp, args):
    # Use letter values 0, 1, 2 so the same weights and levels work for
    # strings and integer lists even without an explicit alphabet.
    a, b, c = letters[:1], letters[1:2], letters[2:]
    empty = letters[:0]
    rules = [(b, c + b), (a, c), (c, a), (a, b), (c + c, a), (b, empty), (empty, c), (b, a)]
    for cmp in (Cmp(*args), Cmp(Alphabet(c + a + b), *args)):
        p = Presentation(letters)
        p.contains_empty_word(True)
        p.rules = [w for rule in rules for w in rule]
        assert not presentation.are_rules_sorted(p, cmp)
        assert presentation.sort_rules(p, cmp=cmp) is None
        assert presentation.are_rules_sorted(p, cmp=cmp)
        pairs = list(zip(p.rules[::2], p.rules[1::2], strict=True))
        assert sorted(pairs) == sorted(rules)
        joined = [lhs + rhs for lhs, rhs in pairs]
        assert all(cmp(x, y) for x, y in pairwise(joined))

        assert presentation.sort_each_rule(p, cmp=cmp)
        expected = [(y, x) if cmp(x, y) else (x, y) for x, y in pairs]
        assert list(zip(p.rules[::2], p.rules[1::2], strict=True)) == expected
        assert not presentation.sort_each_rule(p, cmp)


@pytest.mark.parametrize("cmp", [order.LexCmp(), order.LexCmp(Alphabet("ab"))])
def test_sort_rules_uses_native_overloads(monkeypatch, cmp):
    def unexpected_call(*_args):
        pytest.fail("a native comparator went through the Python callable overload")

    monkeypatch.setattr(type(to_cxx(cmp)), "__call__", unexpected_call)
    p = Presentation("ab")
    p.rules = ["b", "a", "aa", "b"]
    presentation.sort_rules(p, cmp=cmp)
    assert presentation.are_rules_sorted(p, cmp)
    assert presentation.sort_each_rule(p, cmp=cmp)
    assert p.rules == ["b", "aa", "b", "a"]


@pytest.mark.parametrize("presentation_type", [Presentation, InversePresentation])
@pytest.mark.parametrize("W", [to_string, to_word])
def test_sort_rules_with_python_callable(presentation_type, W):
    def cmp(x, y):
        return x < y

    p = presentation_type(W([0, 1]))
    a, b = W([0]), W([1])
    p.rules = [a, b, a + a, a]
    assert presentation.are_rules_sorted(p)
    assert not presentation.are_rules_sorted(p, cmp)
    presentation.sort_rules(p, cmp)
    assert p.rules == [a + a, a, a, b]
    assert presentation.are_rules_sorted(p, cmp)
    assert presentation.sort_each_rule(p, cmp)
    assert p.rules == [a + a, a, b, a]


@pytest.mark.parametrize(
    "helper", [presentation.sort_rules, presentation.are_rules_sorted, presentation.sort_each_rule]
)
def test_sort_rules_comparator_errors(helper):
    def fail(_x, _y):
        raise ValueError("comparator failed")

    p = Presentation([0, 1, 2])
    p.rules = [[0], [2], [0], [1]]
    with pytest.raises(ValueError, match="comparator failed"):
        helper(p, fail)
    with pytest.raises(LibsemigroupsError):
        helper(p, order.WtLexCmp([1, 2]))
    with pytest.raises(TypeError):
        helper(p, 123)
    with pytest.raises(TypeError):
        helper(p, None)
    assert p.rules == [[0], [2], [0], [1]]
    p.rules.pop()
    with pytest.raises(LibsemigroupsError):
        helper(p, order.LexCmp())


def test_helpers_longest_subword_reducing_length_020():
    check_longest_subword_reducing_length(to_word)
    check_longest_subword_reducing_length(to_string)


def test_helpers_remove_trivial_rules_021():
    p = Presentation([0, 1])
    presentation.add_rule(p, [0], [0])
    presentation.add_rule(p, [1], [1])
    presentation.add_rule(p, [1, 0, 1], [1])
    p.alphabet_from_rules()
    p.throw_if_bad_alphabet_or_rules()

    presentation.remove_trivial_rules(p)

    assert p.rules == [[1, 0, 1], [1]]


def test_helpers_remove_redundant_generators_022():
    p = Presentation([0, 1])
    presentation.add_rule(p, [0], [1])
    presentation.add_rule(p, [1], [1])
    presentation.add_rule(p, [1, 0, 1], [1])
    p.alphabet_from_rules()
    p.throw_if_bad_alphabet_or_rules()

    presentation.remove_redundant_generators(p)
    assert p.rules == [[0, 0, 0], [0]]
    p.rules = p.rules + [[1, 1, 1], [0]]
    p.alphabet_from_rules()
    presentation.remove_redundant_generators(p)
    assert p.rules == [[1, 1, 1, 1, 1, 1, 1, 1, 1], [1, 1, 1]]

    p = Presentation("abcdefghi")
    presentation.add_rule(p, "d", "ffg")
    presentation.add_rule(p, "bcbc", "cc")
    presentation.add_rule(p, "bbb", "d")
    presentation.add_rule(p, "biib", "e")
    presentation.add_rule(p, "iii", "h")
    presentation.add_rule(p, "h", "gg")
    presentation.add_rule(p, "d", "iii")

    presentation.remove_redundant_generators(p)
    assert p.alphabet() == "abcfgi"
    assert p.rules == ["bcbc", "cc", "bbb", "ffg", "iii", "gg", "ffg", "iii"]


def test_helpers_replace_word_023():
    p = Presentation([0])
    p.contains_empty_word(True)
    presentation.add_rule(p, [0, 0, 0, 0, 0], [])
    p.alphabet_from_rules()
    p.throw_if_bad_alphabet_or_rules()

    presentation.replace_word(p, [], [1])
    p.alphabet_from_rules()
    p.throw_if_bad_alphabet_or_rules()


def test_helpers_add_zero_rules_024():
    p = Presentation("abc")
    presentation.add_rule(p, "abcb", "aa")

    with pytest.raises(LibsemigroupsError):
        presentation.add_zero_rules(p, "0")
    p.alphabet("abc0")
    presentation.add_zero_rules(p, "0")
    assert p.rules == [
        "abcb",
        "aa",
        "a0",
        "0",
        "0a",
        "0",
        "b0",
        "0",
        "0b",
        "0",
        "c0",
        "0",
        "0c",
        "0",
        "00",
        "0",
    ]


def test_helpers_are_rules_sorted_025():
    p = Presentation("")
    p.contains_empty_word(False)
    p.alphabet("aAbBcCe")
    presentation.add_inverse_rules(p, "AaBbCce", "e")
    assert p.rules == ["aA", "e", "Aa", "e", "bB", "e", "Bb", "e", "cC", "e", "Cc", "e"]

    assert not presentation.are_rules_sorted(p)
    presentation.sort_rules(p)
    assert presentation.are_rules_sorted(p)


def test_change_alphabet__026():
    p = Presentation("")
    p.alphabet("ab")
    presentation.add_rule(p, "ba", "abaaabaa")
    presentation.replace_word_with_new_generator(p, "ba")
    presentation.change_alphabet(p, "abc")
    assert p.rules == ["c", "acaaca", "c", "ba"]
    assert p.alphabet() == "abc"
    p.throw_if_bad_alphabet_or_rules()
    # Alphabet wrong size
    with pytest.raises(LibsemigroupsError):
        presentation.change_alphabet(p, "ab")
    with pytest.raises(LibsemigroupsError):
        presentation.change_alphabet(p, "aab")
    assert p.alphabet() == "abc"
    assert p.rules == ["c", "acaaca", "c", "ba"]
    presentation.change_alphabet(p, "bac")
    assert p.rules == ["c", "bcbbcb", "c", "ab"]
    assert p.alphabet() == "bac"

    presentation.change_alphabet(p, "xyz")
    assert p.rules == ["z", "xzxxzx", "z", "yx"]
    assert p.alphabet() == "xyz"

    presentation.change_alphabet(p, "xyt")
    assert p.rules == ["t", "xtxxtx", "t", "yx"]
    assert p.alphabet() == "xyt"


def test_first_unused_letter_028():
    p = Presentation("ab")

    presentation.add_rule(p, "baabaa", "ababa")
    assert presentation.first_unused_letter(p) == "c"
    p.alphabet("abcdefghijklmnopq")
    assert presentation.first_unused_letter(p) == "r"
    p.alphabet("abcdefghijklmnopqrstuvwxyz")
    assert presentation.first_unused_letter(p) == "A"
    p.alphabet("abcdefgijklmnopqrstuvwxyz")
    assert presentation.first_unused_letter(p) == "h"
    p.alphabet("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ")
    assert presentation.first_unused_letter(p) == "0"
    p.alphabet("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ02")
    assert presentation.first_unused_letter(p) == "1"
    letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
    for i, c in enumerate(letters):
        assert c == words.human_readable_letter(i)

    p.alphabet(256)
    with pytest.raises(LibsemigroupsError):
        assert presentation.first_unused_letter(p)
    with pytest.raises(LibsemigroupsError):
        assert p.alphabet(257)


def test_greedy_reduce_length_029():
    p = Presentation("ab")
    presentation.add_rule(p, "aaaaaaaaaaaaaaaa", "a")
    presentation.add_rule(p, "bbbbbbbbbbbbbbbb", "b")
    presentation.add_rule(p, "abb", "baa")
    assert presentation.length(p) == 40
    presentation.greedy_reduce_length(p)
    assert presentation.length(p) == 26
    assert p.rules == ["dddd", "a", "cccc", "b", "abb", "baa", "c", "bbbb", "d", "aaaa"]
    assert presentation.longest_subword_reducing_length(p) == ""


def test_greedy_reduce_length_and_number_of_gens_030():
    p1 = Presentation("ab")
    presentation.add_rule(p1, "aaaaaa", "a")
    presentation.add_rule(p1, "bbbbbb", "b")
    presentation.add_rule(p1, "abb", "baa")
    q1 = Presentation("ab")
    presentation.add_rules(q1, p1)

    assert presentation.length(p1) == 20
    assert len(p1.alphabet()) == 2

    presentation.greedy_reduce_length_and_number_of_gens(p1)
    assert presentation.length(p1) == 20
    assert len(p1.alphabet()) == 2
    assert presentation.longest_subword_reducing_length(p1) != ""

    presentation.greedy_reduce_length(q1)
    assert presentation.length(q1) == 18
    assert len(q1.alphabet()) == 4
    assert presentation.longest_subword_reducing_length(q1) == ""
    assert p1 != q1

    p2 = Presentation("ab")
    presentation.add_rule(p2, "aaaaaaaaaaaaaaaa", "a")
    presentation.add_rule(p2, "bbbbbbbbbbbbbbbb", "b")
    presentation.add_rule(p2, "abb", "baa")
    q2 = Presentation("ab")
    presentation.add_rules(q2, p2)
    presentation.greedy_reduce_length(p2)
    presentation.greedy_reduce_length_and_number_of_gens(q2)
    assert p2 == q2


def test_longest_shortest_rule_031():
    check_longest_rule(to_word)
    check_longest_rule(to_string)
    check_longest_rule_length(to_word)
    check_longest_rule_length(to_string)


def test_make_semigroup_032():
    check_make_semigroup(to_word)
    check_make_semigroup(to_string)


def test_033():
    p = Presentation("ab")
    p.alphabet("ab")
    presentation.add_rule(p, "aaaaaaaab", "aaaaaaaaab")
    assert presentation.is_strongly_compressible(p)
    assert presentation.strongly_compress(p)
    assert p.rules == ["\0", "\1\0"]

    p.rules = ["adadnadnasnamdnamdna", "akdjskadjksajdaldja"]
    p.alphabet_from_rules()

    assert presentation.is_strongly_compressible(p)
    assert presentation.strongly_compress(p)
    assert presentation.reduce_to_2_generators(p)
    assert p.rules == [
        "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0",
        "\1\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0",
    ]

    # Only works for 1-relation monoids at present
    p.alphabet("ab")
    presentation.add_rule(p, "aaaaaaaab", "aaaaaaaaab")
    presentation.add_rule(p, "aaaaaaaab", "aaaaaaaaab")
    assert not presentation.is_strongly_compressible(p)
    assert not presentation.strongly_compress(p)


def test_034():
    p = Presentation("ab")
    presentation.add_rule(p, "abaaaabab", "abbabaaaab")
    assert presentation.strongly_compress(p)
    assert p.rules == ["\0\1\2\2\3\0\4", "\5\6\4\0\1\2\2\3"]

    q = copy.copy(p)
    assert presentation.reduce_to_2_generators(q)
    assert q.rules == ["\0\0\0\0\0\0\0", "\1\0\0\0\0\0\0\0"]

    q = copy.copy(p)
    assert presentation.reduce_to_2_generators(q, 1)
    assert q.rules == ["\0\1\1\1\1\0\1", "\1\1\1\0\1\1\1\1"]


def test_035():
    p = Presentation("ab")
    presentation.add_rule(p, "aabb", "aaabaaab")
    assert presentation.is_strongly_compressible(p)
    assert presentation.strongly_compress(p)
    presentation.reverse(p)
    assert p.rules == ["\2\1\0", "\1\0\0\3\1\0\0"]

    q = copy.copy(p)
    assert presentation.reduce_to_2_generators(q)
    assert q.rules == ["\0\1\0", "\1\0\0\0\1\0\0"]
    assert p.rules == ["\2\1\0", "\1\0\0\3\1\0\0"]

    q = copy.copy(p)
    assert presentation.reduce_to_2_generators(q, 1)
    assert q.rules == ["\0\1\1", "\1\1\1\1\1\1\1"]

    with pytest.raises(LibsemigroupsError):
        presentation.reduce_to_2_generators(q, 2)

    q = copy.copy(p)
    presentation.add_rule(q, "\0\0\1\1", "\0\0\0\1\0\0\0\1")

    assert not presentation.reduce_to_2_generators(q, 1)

    q.rules = ["\0\0\0\0\0", "\0"]
    assert not presentation.reduce_to_2_generators(q)

    q.rules = ["\0\0\0\0\0", ""]
    assert not presentation.reduce_to_2_generators(q)

    q.rules = ["\0\1\2\0\2\1\0\1\0\1", ""]
    assert not presentation.reduce_to_2_generators(q)


def test_036():
    p = Presentation("ab")
    p.rules = ["aabb", "aaabaab"]
    assert presentation.is_strongly_compressible(p)
    assert presentation.strongly_compress(p)
    assert p.rules == ["\0\1\2", "\0\0\1\3\0\1"]
    assert not presentation.reduce_to_2_generators(p)
    presentation.reverse(p)
    assert presentation.reduce_to_2_generators(p)
    assert p.rules == ["\0\1\0", "\1\0\0\1\0\0"]


def test_inverse_presentation_constructors_037():
    ip = InversePresentation([0, 1, 2])
    presentation.add_rule(ip, [0, 0, 0], [0])
    assert len(ip.rules) == 2
    presentation.add_rule(ip, [0, 0, 0], [0])
    with pytest.raises(LibsemigroupsError):
        ip.throw_if_bad_alphabet_rules_or_inverses()
    ip.inverses([2, 1, 0])
    check_constructors(ip)

    ip = InversePresentation("abc")
    presentation.add_rule(ip, "aaa", "a")
    assert len(ip.rules) == 2
    presentation.add_rule(ip, "aaa", "a")
    with pytest.raises(LibsemigroupsError):
        ip.throw_if_bad_alphabet_rules_or_inverses()
    ip.inverses("cba")
    check_constructors(ip)


@pytest.mark.parametrize("word, empty", [(str, ""), (list[int], [])])
def test_inverse_presentation_keyword_constructor(word, empty):
    p = InversePresentation(word=word)
    assert p.alphabet() == empty
    assert p.inverses() == empty
    assert p.rules == []
    assert p.py_template_params == (word,)


@pytest.mark.quick
@pytest.mark.parametrize("letters, inverses", [("abc", "bac"), ([4, 9, 0], [9, 4, 0])])
@pytest.mark.parametrize("as_alphabets", [False, True])
def test_inverse_presentation_constructor_with_inverses(letters, inverses, as_alphabets):
    if as_alphabets:
        p = InversePresentation(Alphabet(letters), Alphabet(inverses))
    else:
        p = InversePresentation(letters, inverses)
    assert p.alphabet() == letters
    assert p.inverses() == inverses
    assert p.inverse(letters[0]) == inverses[0]
    assert p.rules == []
    p.throw_if_bad_alphabet_rules_or_inverses()


@pytest.mark.quick
@pytest.mark.parametrize("letters, inverses", [("ab", [1, 0]), ([0, 1], "ba")])
def test_inverse_presentation_constructor_mixed_types(letters, inverses):
    with pytest.raises(TypeError) as exc:
        InversePresentation(letters, inverses)
    assert str(exc.value) == "the arguments must either both be str or both list[int]"


@pytest.mark.quick
@pytest.mark.parametrize("letters, inverses", [("ab", [1, 0]), ([0, 1], "ba")])
def test_inverse_presentation_constructor_mixed_alphabets(letters, inverses):
    with pytest.raises(TypeError) as exc:
        InversePresentation(Alphabet(letters), Alphabet(inverses))
    assert str(exc.value) == (
        "the arguments must be Alphabet objects of the same type (i.e. both str or list[int])"
    )


@pytest.mark.quick
@pytest.mark.parametrize("letters, inverses", [([0, "a"], [1, 0]), ([0, 1], ["a", 0])])
def test_inverse_presentation_constructor_invalid_letters(letters, inverses):
    with pytest.raises(TypeError, match="^expected the argument to consist of int values$"):
        InversePresentation(letters, inverses)


@pytest.mark.quick
@pytest.mark.parametrize("letters, inverses", [("abc", "baa"), ([0, 1, 2], [1, 0, 0])])
def test_inverse_presentation_constructor_duplicate_inverses(letters, inverses):
    with pytest.raises(LibsemigroupsError, match="duplicate letter .* found in position 2"):
        InversePresentation(letters, inverses)


def test_inverse_constructors_038():
    check_inverse_constructors(to_string)
    check_inverse_constructors(to_word)


def test_inverses_039():
    check_inverses(to_string)
    check_inverses(to_word)


@pytest.mark.quick
@pytest.mark.parametrize(
    "letters, inverses, word, expected",
    [("abc", "bac", "abac", "cbab"), ([4, 9, 0], [9, 4, 0], [4, 9, 4, 0], [0, 9, 4, 9])],
)
def test_presentation_invert(letters, inverses, word, expected):
    p = InversePresentation(letters, inverses)
    original = word[:]
    result = presentation.invert(p, word)
    assert isinstance(result, type(word))
    assert result == expected
    assert word == original
    assert presentation.invert(p, result) == original


@pytest.mark.quick
@pytest.mark.parametrize("letters, inverses, empty", [("ab", "ba", ""), ([0, 1], [1, 0], [])])
def test_presentation_invert_empty_word(letters, inverses, empty):
    p = InversePresentation(letters, inverses)
    with pytest.raises(LibsemigroupsError, match="does not contain the empty word"):
        presentation.invert(p, empty)

    p.contains_empty_word(True)
    assert presentation.invert(p, empty) == empty


@pytest.mark.quick
@pytest.mark.parametrize(
    "letters, inverses, word, message",
    [
        ("abc", "bac", "abx", "invalid letter"),
        ([4, 9, 0], [9, 4, 0], [4, 9, 3], "invalid letter"),
        ("abc", "bca", "abc", "invalid inverses"),
        ([4, 9, 0], [9, 0, 4], [4, 9, 0], "invalid inverses"),
    ],
)
def test_presentation_invert_invalid_input(letters, inverses, word, message):
    p = InversePresentation(letters, inverses)
    with pytest.raises(LibsemigroupsError, match=message):
        presentation.invert(p, word)


def test_inverse_alphabet_040():
    p = InversePresentation([0, 1, 2, 3])
    p.inverses([2, 3, 0, 1])
    assert presentation.inverse_alphabet(p) == [0, 1]

    p.alphabet([0, 2, 1, 3])
    p.inverses([2, 0, 3, 1])
    assert presentation.inverse_alphabet(p) == [0, 1]

    p.alphabet([0, 2, 1, 3])
    p.inverses([2, 0, 1, 3])
    assert presentation.inverse_alphabet(p) == [0, 1, 3]

    p.rules = [[4], [0]]
    with pytest.raises(LibsemigroupsError):
        presentation.inverse_alphabet(p)

    p = InversePresentation("abAB")
    p.inverses("ABab")
    assert presentation.inverse_alphabet(p) == "ab"

    p.alphabet("aAbB")
    p.inverses("AaBb")
    assert presentation.inverse_alphabet(p) == "ab"

    p.inverses("AabB")
    assert presentation.inverse_alphabet(p) == "abB"


def test_remove_generator_041():
    check_remove_generator(to_string)
    check_remove_generator(to_word)


def test_presentation_return_policy():
    p = Presentation([0, 1, 2])
    presentation.add_rule(p, [0, 0, 0], [0])

    assert p.copy() is not p
    assert p.alphabet() is not p.alphabet()
    assert p.alphabet(5) is p
    assert p.alphabet([1]) is p
    assert p.alphabet_from_rules() is p
    assert p.contains_empty_word(False) is p
    assert p.init() is p
    assert p.add_generator(2) is p
    assert p.remove_generator(2) is p

    p = Presentation("abc")
    assert p.copy() is not p
    assert p.alphabet() is not p.alphabet()
    assert p.alphabet(5) is p
    assert p.alphabet_from_rules() is p
    assert p.alphabet("a") is p
    assert p.contains_empty_word(False) is p
    assert p.init() is p
    assert p.add_generator("b") is p
    assert p.remove_generator("b") is p


def test_presentation_balance_1_arg():
    p = examples.symmetric_group_Car56(8)
    assert p.rules == [
        [0, 0],
        [],
        [1, 1],
        [],
        [2, 2],
        [],
        [3, 3],
        [],
        [4, 4],
        [],
        [5, 5],
        [],
        [6, 6],
        [],
        [0, 1, 0, 1, 0, 1],
        [],
        [1, 2, 1, 2, 1, 2],
        [],
        [2, 3, 2, 3, 2, 3],
        [],
        [3, 4, 3, 4, 3, 4],
        [],
        [4, 5, 4, 5, 4, 5],
        [],
        [5, 6, 5, 6, 5, 6],
        [],
        [6, 0, 6, 0, 6, 0],
        [],
        [0, 1, 0, 2, 0, 1, 0, 2],
        [],
        [0, 1, 0, 3, 0, 1, 0, 3],
        [],
        [0, 1, 0, 4, 0, 1, 0, 4],
        [],
        [0, 1, 0, 5, 0, 1, 0, 5],
        [],
        [0, 1, 0, 6, 0, 1, 0, 6],
        [],
        [1, 2, 1, 0, 1, 2, 1, 0],
        [],
        [1, 2, 1, 3, 1, 2, 1, 3],
        [],
        [1, 2, 1, 4, 1, 2, 1, 4],
        [],
        [1, 2, 1, 5, 1, 2, 1, 5],
        [],
        [1, 2, 1, 6, 1, 2, 1, 6],
        [],
        [2, 3, 2, 0, 2, 3, 2, 0],
        [],
        [2, 3, 2, 1, 2, 3, 2, 1],
        [],
        [2, 3, 2, 4, 2, 3, 2, 4],
        [],
        [2, 3, 2, 5, 2, 3, 2, 5],
        [],
        [2, 3, 2, 6, 2, 3, 2, 6],
        [],
        [3, 4, 3, 0, 3, 4, 3, 0],
        [],
        [3, 4, 3, 1, 3, 4, 3, 1],
        [],
        [3, 4, 3, 2, 3, 4, 3, 2],
        [],
        [3, 4, 3, 5, 3, 4, 3, 5],
        [],
        [3, 4, 3, 6, 3, 4, 3, 6],
        [],
        [4, 5, 4, 0, 4, 5, 4, 0],
        [],
        [4, 5, 4, 1, 4, 5, 4, 1],
        [],
        [4, 5, 4, 2, 4, 5, 4, 2],
        [],
        [4, 5, 4, 3, 4, 5, 4, 3],
        [],
        [4, 5, 4, 6, 4, 5, 4, 6],
        [],
        [5, 6, 5, 0, 5, 6, 5, 0],
        [],
        [5, 6, 5, 1, 5, 6, 5, 1],
        [],
        [5, 6, 5, 2, 5, 6, 5, 2],
        [],
        [5, 6, 5, 3, 5, 6, 5, 3],
        [],
        [5, 6, 5, 4, 5, 6, 5, 4],
        [],
        [6, 0, 6, 1, 6, 0, 6, 1],
        [],
        [6, 0, 6, 2, 6, 0, 6, 2],
        [],
        [6, 0, 6, 3, 6, 0, 6, 3],
        [],
        [6, 0, 6, 4, 6, 0, 6, 4],
        [],
        [6, 0, 6, 5, 6, 0, 6, 5],
        [],
    ]
    presentation.balance(p)
    assert p.rules == [
        [0, 0],
        [],
        [1, 1],
        [],
        [2, 2],
        [],
        [3, 3],
        [],
        [4, 4],
        [],
        [5, 5],
        [],
        [6, 6],
        [],
        [0, 1, 0],
        [1, 0, 1],
        [1, 2, 1],
        [2, 1, 2],
        [2, 3, 2],
        [3, 2, 3],
        [3, 4, 3],
        [4, 3, 4],
        [4, 5, 4],
        [5, 4, 5],
        [5, 6, 5],
        [6, 5, 6],
        [6, 0, 6],
        [0, 6, 0],
        [0, 1, 0, 2],
        [2, 0, 1, 0],
        [0, 1, 0, 3],
        [3, 0, 1, 0],
        [0, 1, 0, 4],
        [4, 0, 1, 0],
        [0, 1, 0, 5],
        [5, 0, 1, 0],
        [0, 1, 0, 6],
        [6, 0, 1, 0],
        [1, 2, 1, 0],
        [0, 1, 2, 1],
        [1, 2, 1, 3],
        [3, 1, 2, 1],
        [1, 2, 1, 4],
        [4, 1, 2, 1],
        [1, 2, 1, 5],
        [5, 1, 2, 1],
        [1, 2, 1, 6],
        [6, 1, 2, 1],
        [2, 3, 2, 0],
        [0, 2, 3, 2],
        [2, 3, 2, 1],
        [1, 2, 3, 2],
        [2, 3, 2, 4],
        [4, 2, 3, 2],
        [2, 3, 2, 5],
        [5, 2, 3, 2],
        [2, 3, 2, 6],
        [6, 2, 3, 2],
        [3, 4, 3, 0],
        [0, 3, 4, 3],
        [3, 4, 3, 1],
        [1, 3, 4, 3],
        [3, 4, 3, 2],
        [2, 3, 4, 3],
        [3, 4, 3, 5],
        [5, 3, 4, 3],
        [3, 4, 3, 6],
        [6, 3, 4, 3],
        [4, 5, 4, 0],
        [0, 4, 5, 4],
        [4, 5, 4, 1],
        [1, 4, 5, 4],
        [4, 5, 4, 2],
        [2, 4, 5, 4],
        [4, 5, 4, 3],
        [3, 4, 5, 4],
        [4, 5, 4, 6],
        [6, 4, 5, 4],
        [5, 6, 5, 0],
        [0, 5, 6, 5],
        [5, 6, 5, 1],
        [1, 5, 6, 5],
        [5, 6, 5, 2],
        [2, 5, 6, 5],
        [5, 6, 5, 3],
        [3, 5, 6, 5],
        [5, 6, 5, 4],
        [4, 5, 6, 5],
        [6, 0, 6, 1],
        [1, 6, 0, 6],
        [6, 0, 6, 2],
        [2, 6, 0, 6],
        [6, 0, 6, 3],
        [3, 6, 0, 6],
        [6, 0, 6, 4],
        [4, 6, 0, 6],
        [6, 0, 6, 5],
        [5, 6, 0, 6],
    ]


def test_presentation_balance_2_arg():
    p = Presentation("ab")
    p.contains_empty_word(True)
    p.rules = ["ab", "", "aaaaaaaaaaaaaa", ""]

    presentation.balance(p)
    assert p.rules == ["ab", "", "aaaaaaaaaaaaaa", ""]

    presentation.balance(p, "ba")
    assert p.rules == ["ab", "", "aaaaaaa", "bbbbbbb"]


def test_presentation_balance_3_arg():
    p = Presentation("abc")
    p.contains_empty_word(True)
    p.rules = ["aaaaaaaaaaaaaa", "", "caccacacacaccacacbbbb", "babbbcbcab"]

    presentation.balance(p, "ac", "ac")
    assert p.rules == ["aaaaaaa", "aaaaaaa", "cacacaccacacbbbb", "accacbabbbcbcab"]


def test_presentation_add_cyclic_conjugates():
    p = Presentation("abc")
    p.contains_empty_word(True)

    presentation.add_cyclic_conjugates(p, "abcaabbcc")
    assert p.rules == [
        "abcaabbcc",
        "",
        "bcaabbcca",
        "",
        "caabbccab",
        "",
        "aabbccabc",
        "",
        "abbccabca",
        "",
        "bbccabcaa",
        "",
        "bccabcaab",
        "",
        "ccabcaabb",
        "",
        "cabcaabbc",
        "",
        "abcaabbcc",
        "",
    ]
    p.rules = []
    p.contains_empty_word(False)

    with pytest.raises(LibsemigroupsError):
        presentation.add_cyclic_conjugates(p, "abcaabbcc")
    with pytest.raises(LibsemigroupsError):
        presentation.add_cyclic_conjugates(p, "dadadad")


def test_presentation_index_rule():
    p = Presentation("abc")
    p.contains_empty_word(True)
    p.rules = ["aaaa", ""]

    assert presentation.index_rule(p, "aaaa", "") == 0
    assert presentation.index_rule(p, "a", "") == UNDEFINED


def test_presentation_is_normalized():
    p = Presentation("abc")
    p.contains_empty_word(True)
    p.rules = ["aaaa", ""]
    assert not presentation.is_normalized(p)
    p.alphabet("bac")
    assert not presentation.is_normalized(p)

    p = Presentation([0, 1, 2])
    p.contains_empty_word(True)
    p.rules = [[0] * 4, []]
    assert presentation.is_normalized(p)


def test_presentation_is_rule():
    p = Presentation("abc")
    p.contains_empty_word(True)
    p.rules = ["aaaa", ""]

    assert not presentation.is_rule(p, "a" * 3, "")
    assert presentation.is_rule(p, "a" * 4, "")
    assert not presentation.is_rule(p, "", "a" * 4)
    assert not presentation.is_rule(p, "ad" * 4, "")


def test_presentation_try_detect_inverses():
    p = Presentation("abc")
    p.contains_empty_word(True)
    p.rules = ["aa", ""]

    assert presentation.try_detect_inverses(p) == ("a", "a")
    p.alphabet("abcdef")
    p.rules = ["ab", "", "ba", "", "cd", "", "dc", "", "e", "ef"]
    letters, inverses = zip(
        *sorted(zip(*presentation.try_detect_inverses(p), strict=True)), strict=True
    )
    letters, inverses = "".join(letters), "".join(inverses)
    assert (letters, inverses) == ("abcd", "badc")


def test_commutator_errors():
    check_commutator_errors(to_word)
    check_commutator_errors(to_string)


def test_commutator():
    check_commutator(to_word)
    check_commutator(to_string)


def test_add_commutator_rule_errors():
    check_add_commutator_rule_errors(to_word)
    check_add_commutator_rule_errors(to_string)


def test_add_commutator_rule():
    check_add_commutator_rule(to_word)
    check_add_commutator_rule(to_string)


def test_add_commutes_rules():
    check_add_commutes_rules(to_word)
    check_add_commutes_rules(to_string)


def test_add_involution_rules():
    check_add_involution_rules(to_word)
    check_add_involution_rules(to_string)


def test_add_idempotent_rules():
    check_add_idempotent_rules(to_word)
    check_add_idempotent_rules(to_string)


def test_to_ace_string():
    check_to_ace_string(to_word)
    check_to_ace_string(to_string)


def test_to_gap_string():
    check_to_gap_string(to_word)
    check_to_gap_string(to_string)


def test_change_alphabet_inverse_presentation():
    p = InversePresentation("ab")
    p.inverses("ba")
    presentation.change_alphabet(p, "xy")
    assert p.inverses() == "yx"

    p = InversePresentation([0, 1])
    p.inverses([1, 0])
    presentation.change_alphabet(p, [2, 3])
    assert p.inverses() == [3, 2]


def test_make_semigroup_inverse_presentation():
    p = InversePresentation("ab")
    p.inverses("ba")
    p.contains_empty_word(True)
    presentation.make_semigroup(p)
    assert p.inverses() == "bac"


def test_replace_word_with_new_generator_inverse_presentation():
    p = InversePresentation("ab")
    p.inverses("ba")
    pair = presentation.replace_word_with_new_generator(p, "aa")
    assert pair == ("c", "d")
    assert p.inverses() == "badc"


def test_helpers_remove_redundant_generators_inverse_presentation():
    p = InversePresentation("ab")
    p.inverses("ba")
    p.rules = ["a", "bb"]
    presentation.remove_redundant_generators(p)
    assert (p.alphabet(), p.inverses()) == ("", "")


def test_greedy_reduce_length_inverse_presentation():
    p = InversePresentation("ab")
    p.inverses("ba")
    p.rules = ["a" * 20, "b" * 20]
    presentation.greedy_reduce_length(p)
    assert p.inverses() == "badcfe"


def test_greedy_reduce_length_and_number_of_gens_inverse_presentation():
    p = InversePresentation("ab")
    p.inverses("ba")
    p.rules = ["a" * 20, "b" * 20]
    presentation.greedy_reduce_length_and_number_of_gens(p)
    assert p.inverses() == "badcfe"


@pytest.mark.quick
def test_invert():
    p = InversePresentation("aA", "Aa")
    assert presentation.invert(p, "aaA") == "aAA"

    p = InversePresentation([0, 1], [1, 0])
    assert presentation.invert(p, [0, 0, 1]) == [0, 1, 1]
