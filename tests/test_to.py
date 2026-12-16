# Copyright (c) 2025 Joseph Edwards
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

# pylint: disable=missing-function-docstring, invalid-name, too-many-lines

"""This module contains some tests for the to function."""

from typing import Literal

import pytest

# TODO(1) be good to remove the imports from _libsemigroups_pybind11, but
# couldn't immediately figure out how to.
from _libsemigroups_pybind11 import (
    FroidurePinKBEStringLenLexSet,
    FroidurePinKBEStringLenLexTrie,
    FroidurePinKBEStringRevRPOSet,
    FroidurePinKBEStringRevRPOTrie,
    FroidurePinKBEStringRPOSet,
    FroidurePinKBEStringRPOTrie,
    FroidurePinKBEWordLenLexSet,
    FroidurePinKBEWordLenLexTrie,
    FroidurePinKBEWordRevRPOSet,
    FroidurePinKBEWordRevRPOTrie,
    FroidurePinKBEWordRPOSet,
    FroidurePinKBEWordRPOTrie,
    FroidurePinKEMultiViewString,
    FroidurePinKEString,
    FroidurePinKEWord,
    FroidurePinTCE,
    PresentationString,
    PresentationWord,
)
from libsemigroups_pybind11 import (
    Alphabet,
    Bipartition,
    Congruence,
    FroidurePin,
    InversePresentation,
    Kambites,
    KnuthBendix,
    LenLexCmp,
    LenWtLexCmp,
    LibsemigroupsError,
    Presentation,
    RevLenLexCmp,
    RevLenWtLexCmp,
    RevRPOCmp,
    RevWrCmp,
    RevWtLenLexCmp,
    RPOCmp,
    Stephen,
    ToddCoxeter,
    Transf,
    WordGraph,
    WrCmp,
    WtLenLexCmp,
    congruence_kind,
    presentation,
    to,
)
from libsemigroups_pybind11.detail.cxx_wrapper import to_cxx
from libsemigroups_pybind11.to import _nice_name

###############################################################################
# Helper functions
###############################################################################


def sample_pres(Word):
    if Word is not str:
        p = Presentation([0, 1])
        presentation.add_rule(p, [0, 1], [1, 0])
        presentation.add_rule(p, [0, 0], [0])
        presentation.add_rule(p, [1, 1], [1])
        return p

    p = Presentation("ab")
    presentation.add_rule(p, "ab", "ba")
    presentation.add_rule(p, "aa", "a")
    presentation.add_rule(p, "bb", "b")
    return p


def sample_to_str(i):
    return "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM9876543210"[i]


def sample_to_int(x):
    return "mnbvcxzlkjhgfdsapoiuytrewqMNBVCXZLKJHGFDSAPOIUYTREWQ5432167890".index(x)


def sample_froidure_pin():
    return FroidurePin(
        Bipartition([[1, -1], [2, -2], [3, -3], [4, -4]]),
        Bipartition([[1, -2], [2, -3], [3, -4], [4, -1]]),
        Bipartition([[1, -2], [2, -1], [3, -3], [4, -4]]),
        Bipartition([[1, 2], [3, -3], [4, -4], [-1, -2]]),
    )


def sample_kambites_from_pres(Word):
    p = sample_pres(Word)
    S = Kambites(congruence_kind.twosided, p)
    return S


def cong_from_sample_pres(ReturnType, Word, **kwargs):
    p = sample_pres(Word)
    return ReturnType(congruence_kind.twosided, p, **kwargs)


def stephen_from_sample_pres(PresType, Word):
    p = sample_pres(Word)
    if PresType is InversePresentation:
        p = InversePresentation(p)
        if Word is str:
            p.inverses("ba")
        else:
            p.inverses([1, 0])
    s = Stephen(p)
    if Word is str:
        s.set_word("ab").run()
    else:
        s.set_word([0, 1]).run()
    return s


def check_cong_to_froidure_pin(Type, Word, **kwargs):
    thing = cong_from_sample_pres(Type, Word, **kwargs)
    fp = to(thing, rtype=(FroidurePin,))
    fp.run()
    assert fp.is_finite()
    assert fp.number_of_idempotents() == 3
    assert isinstance(fp, FroidurePin)
    return fp


def check_cong_to_todd_coxeter(Type, Word, **kwargs):
    thing = cong_from_sample_pres(Type, Word, **kwargs)
    tc = to(congruence_kind.twosided, thing, rtype=(ToddCoxeter,))
    tc.run()
    assert tc.number_of_classes() == 3
    return tc


def check_knuth_bendix_to_pres(WordIn, WordOut, Rewriter, ROrder):
    p = sample_pres(WordIn)
    kb = KnuthBendix(congruence_kind.twosided, p, rewriting_system=Rewriter, order=ROrder)
    q = to(kb, rtype=(Presentation, WordOut))

    assert len(q.rules) == kb.number_of_active_rules() * 2

    if WordIn is WordOut:
        assert q == to(kb, rtype=(Presentation,))
        presentation.sort_each_rule(p)
        presentation.sort_each_rule(q)
        presentation.sort_rules(p)
        presentation.sort_rules(q)
        # This is because sample_pres is already confluent
        assert p == q
    elif WordOut is str:
        assert isinstance(to_cxx(q), PresentationString)
        assert q.alphabet() == "ab"
    else:
        assert isinstance(to_cxx(q), PresentationWord)
        assert q.alphabet() == [0, 1]


def check_froidure_pin_to_pres(Word):
    S = sample_froidure_pin()
    assert S.size() == 105

    p = to(S, rtype=(Presentation, Word))
    assert len(p.alphabet()) == 4
    assert len(p.rules) == 86
    assert isinstance(p, Presentation)


def check_kambites_to_pres(WordIn, WordOut):
    S = sample_kambites_from_pres(WordIn)

    p = to(S, rtype=(Presentation, WordOut))
    assert len(p.alphabet()) == len(S.presentation().alphabet())
    assert len(p.rules) == len(S.presentation().rules)

    # Kambites uses MultiViewString which returns value
    if WordIn is not str and WordIn == WordOut:
        assert id(to_cxx(p)) == id(to_cxx(S.presentation()))


def check_cong_to_pres(Type, WordIn, WordOut):
    S = cong_from_sample_pres(Type, WordIn)
    s_pres = S.presentation()

    p = to(S, rtype=(Presentation, WordOut))
    assert len(p.alphabet()) == len(s_pres.alphabet())
    assert len(p.rules) == len(s_pres.rules)

    if WordIn == WordOut:
        assert id(to_cxx(p)) == id(to_cxx(s_pres))


def check_stephen_to_pres(PresType, WordIn, WordOut):
    s = stephen_from_sample_pres(PresType, WordIn)
    s_pres = s.presentation()

    p = to(s, rtype=(Presentation, WordOut))
    assert len(p.alphabet()) == len(s_pres.alphabet())
    assert len(p.rules) == len(s_pres.rules)


def check_froidure_pin_to_knuth_bendix(Word, RewritingSystem, ROrder):
    S = sample_froidure_pin()
    kb = to(congruence_kind.twosided, S, rtype=(KnuthBendix, Word, RewritingSystem, ROrder))
    assert S.size() == kb.number_of_classes()
    return kb


def check_todd_coxeter_to_knuth_bendix(Word, RewritingSystem, ROrder):
    tc = cong_from_sample_pres(ToddCoxeter, Word)
    kb = to(congruence_kind.twosided, tc, rtype=(KnuthBendix, RewritingSystem, ROrder))
    assert kb.number_of_classes() == tc.number_of_classes()
    return kb


def check_todd_coxeter_to_knuth_bendix_default(Word):
    tc = cong_from_sample_pres(ToddCoxeter, Word)
    kb = to(congruence_kind.twosided, tc, rtype=(KnuthBendix,))
    assert kb.number_of_classes() == tc.number_of_classes()
    return kb


def check_froidure_pin_to_congruence(Word):
    S = sample_froidure_pin()
    cong = to(congruence_kind.twosided, S, S.right_cayley_graph(), rtype=(Congruence, Word))
    cong.run()
    assert S.size() == cong.number_of_classes()
    return cong


################################################################################
# FroidurePin
################################################################################

# From KnuthBendix


def test_to_FroidurePin_000():
    fp = check_cong_to_froidure_pin(KnuthBendix, str, rewriting_system="Set", order=LenLexCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEStringLenLexSet)

    fp = check_cong_to_froidure_pin(KnuthBendix, str, rewriting_system="Set", order=RPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEStringRPOSet)

    fp = check_cong_to_froidure_pin(KnuthBendix, str, rewriting_system="Set", order=RevRPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEStringRevRPOSet)


def test_to_FroidurePin_001():
    fp = check_cong_to_froidure_pin(KnuthBendix, str, rewriting_system="Trie", order=LenLexCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEStringLenLexTrie)

    fp = check_cong_to_froidure_pin(KnuthBendix, str, rewriting_system="Trie", order=RPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEStringRPOTrie)

    fp = check_cong_to_froidure_pin(KnuthBendix, str, rewriting_system="Trie", order=RevRPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEStringRevRPOTrie)


def test_to_FroidurePin_002():
    fp = check_cong_to_froidure_pin(KnuthBendix, int, rewriting_system="Set", order=LenLexCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEWordLenLexSet)

    fp = check_cong_to_froidure_pin(KnuthBendix, int, rewriting_system="Set", order=RPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEWordRPOSet)

    fp = check_cong_to_froidure_pin(KnuthBendix, int, rewriting_system="Set", order=RevRPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEWordRevRPOSet)


def test_to_FroidurePin_003():
    fp = check_cong_to_froidure_pin(KnuthBendix, int, rewriting_system="Trie", order=LenLexCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEWordLenLexTrie)

    fp = check_cong_to_froidure_pin(KnuthBendix, int, rewriting_system="Trie", order=RPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEWordRPOTrie)

    fp = check_cong_to_froidure_pin(KnuthBendix, int, rewriting_system="Trie", order=RevRPOCmp())
    assert isinstance(to_cxx(fp), FroidurePinKBEWordRevRPOTrie)


# From ToddCoxeter


def test_to_FroidurePin_004():
    fp = check_cong_to_froidure_pin(ToddCoxeter, str)
    assert isinstance(to_cxx(fp), FroidurePinTCE)


def test_to_FroidurePin_005():
    fp = check_cong_to_froidure_pin(ToddCoxeter, int)
    assert isinstance(to_cxx(fp), FroidurePinTCE)


# From Congruence


def test_to_FroidurePin_006():
    check_cong_to_froidure_pin(Congruence, str)


def test_to_FroidurePin_007():
    check_cong_to_froidure_pin(Congruence, int)


# From Kambites


def test_to_FroidurePin_008():
    k = Kambites(word=str)
    fp = to(k, rtype=(FroidurePin,))
    assert isinstance(fp, FroidurePin)


def test_to_FroidurePin_009():
    p = Presentation("abcdefg")
    presentation.add_rule(p, "abcd", "aaaeaa")
    presentation.add_rule(p, "ef", "dg")
    k = Kambites(congruence_kind.twosided, p)

    fp = to(k, rtype=(FroidurePin,))
    fp.enumerate(100)
    assert fp.current_size() == 8205
    assert isinstance(to_cxx(fp), FroidurePinKEMultiViewString)
    assert isinstance(fp, FroidurePin)


def test_to_FroidurePin_010():
    p = Presentation([0, 1, 2, 3, 4, 5, 6])
    presentation.add_rule(p, [0, 1, 2, 3], [0, 0, 0, 4, 0, 0])
    presentation.add_rule(p, [4, 5], [3, 6])
    k = Kambites(congruence_kind.twosided, p)

    fp = to(k, rtype=(FroidurePin,))
    fp.enumerate(100)
    assert fp.current_size() == 8205
    assert isinstance(to_cxx(fp), FroidurePinKEWord)
    assert isinstance(fp, FroidurePin)


def test_to_FroidurePin_011():
    p = Presentation("abcdefg")
    presentation.add_rule(p, "abcd", "aaaeaa")
    presentation.add_rule(p, "ef", "dg")
    # Kambites wins here, so this checks FroidurePinKEString
    c = Congruence(congruence_kind.twosided, p)

    fp = to(c, rtype=(FroidurePin,))
    fp.enumerate(100)
    assert fp.current_size() == 8205
    assert isinstance(to_cxx(fp), FroidurePinKEString)
    assert isinstance(fp, FroidurePin)


# From WordGraph


def test_to_FroidurePin_012():
    w = WordGraph(3, 1)
    w.target(0, 0, 1)
    w.target(1, 0, 1)
    w.target(2, 0, 1)

    fp = to(w, rtype=(FroidurePin,))
    fp.run()
    assert fp.number_of_rules() == 1
    assert isinstance(fp, FroidurePin)


def test_to_FroidurePin_013():
    w = WordGraph(3, 1)
    w.target(0, 0, 1)
    w.target(1, 0, 1)
    w.target(2, 0, 1)

    fp = to(w, 1, 2, rtype=(FroidurePin,))
    fp.run()
    assert fp.number_of_rules() == 1
    assert isinstance(fp, FroidurePin)


################################################################################
# ToddCoxeter
################################################################################

# From KnuthBendix


def test_to_ToddCoxeter_014():
    tc = check_cong_to_todd_coxeter(KnuthBendix, str, rewriting_system="Set", order=LenLexCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)

    tc = check_cong_to_todd_coxeter(KnuthBendix, str, rewriting_system="Set", order=RPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)

    tc = check_cong_to_todd_coxeter(KnuthBendix, str, rewriting_system="Set", order=RevRPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)


def test_to_ToddCoxeter_015():
    tc = check_cong_to_todd_coxeter(KnuthBendix, str, rewriting_system="Trie", order=LenLexCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)

    tc = check_cong_to_todd_coxeter(KnuthBendix, str, rewriting_system="Trie", order=RPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)

    tc = check_cong_to_todd_coxeter(KnuthBendix, str, rewriting_system="Trie", order=RevRPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)


def test_to_ToddCoxeter_016():
    tc = check_cong_to_todd_coxeter(KnuthBendix, int, rewriting_system="Set", order=LenLexCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)

    tc = check_cong_to_todd_coxeter(KnuthBendix, int, rewriting_system="Set", order=RPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)

    tc = check_cong_to_todd_coxeter(KnuthBendix, int, rewriting_system="Set", order=RevRPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)


def test_to_ToddCoxeter_017():
    tc = check_cong_to_todd_coxeter(KnuthBendix, int, rewriting_system="Trie", order=LenLexCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)

    tc = check_cong_to_todd_coxeter(KnuthBendix, int, rewriting_system="Trie", order=RPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)

    tc = check_cong_to_todd_coxeter(KnuthBendix, int, rewriting_system="Trie", order=RevRPOCmp())
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)


# From FroidurePin


@pytest.mark.parametrize("kind", [congruence_kind.onesided, congruence_kind.twosided])
def test_to_ToddCoxeter_018(kind):
    S = FroidurePin(Transf([1, 3, 4, 2, 3]), Transf([3, 2, 1, 3, 3]))
    tc = to(kind, S, S.right_cayley_graph(), rtype=(ToddCoxeter, str))
    assert tc.current_word_graph().number_of_nodes() == S.size() + 1
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (str,)
    assert tc.number_of_classes() == S.size()


@pytest.mark.parametrize("kind", [congruence_kind.onesided, congruence_kind.twosided])
def test_to_ToddCoxeter_019(kind):
    S = FroidurePin(Transf([1, 3, 4, 2, 3]), Transf([3, 2, 1, 3, 3]))
    tc = to(kind, S, S.right_cayley_graph(), rtype=(ToddCoxeter, list[int]))
    assert tc.current_word_graph().number_of_nodes() == S.size() + 1
    assert isinstance(tc, ToddCoxeter)
    assert tc.py_template_params == (list[int],)
    assert tc.number_of_classes() == S.size()


@pytest.mark.parametrize("kind", [congruence_kind.onesided, congruence_kind.twosided])
@pytest.mark.parametrize("unwrap", [False, True])
def test_to_todd_coxeter_missing_word_type(kind, unwrap):
    # https://github.com/libsemigroups/libsemigroups_pybind11/issues/461
    S = FroidurePin(Transf([1, 3, 4, 2, 3]), Transf([3, 2, 1, 3, 3]))
    wg = S.right_cayley_graph()
    if unwrap:
        S = to_cxx(S)
    with pytest.raises(TypeError, match="possible values of rtype for ToddCoxeter") as exc:
        to(kind, S, wg, rtype=(ToddCoxeter,))
    assert "(ToddCoxeter, str)" in str(exc.value)
    assert "(ToddCoxeter, list[int])" in str(exc.value)
    assert isinstance(exc.value.__cause__, TypeError)
    assert "to_todd_coxeter(): incompatible function arguments" in str(exc.value.__cause__)


###############################################################################
# Presentation
###############################################################################

# From Presentation


def test_to_Presentation_020():
    p = Presentation("abcdef")
    presentation.add_zero_rules(p, "e")
    assert p.rules == [
        "ae",
        "e",
        "ea",
        "e",
        "be",
        "e",
        "eb",
        "e",
        "ce",
        "e",
        "ec",
        "e",
        "de",
        "e",
        "ed",
        "e",
        "ee",
        "e",
        "fe",
        "e",
        "ef",
        "e",
    ]
    assert p == to(p, rtype=(Presentation, str))
    q = to(p, rtype=(Presentation, list[int]))
    assert isinstance(q, Presentation)
    assert q.alphabet() == [0, 1, 2, 3, 4, 5]
    assert q.rules == [
        [0, 4],
        [4],
        [4, 0],
        [4],
        [1, 4],
        [4],
        [4, 1],
        [4],
        [2, 4],
        [4],
        [4, 2],
        [4],
        [3, 4],
        [4],
        [4, 3],
        [4],
        [4, 4],
        [4],
        [5, 4],
        [4],
        [4, 5],
        [4],
    ]
    assert p == to(q, rtype=(Presentation, str))


# From func + Presentation


def test_to_Presentation_021():
    p = Presentation("abcde")
    presentation.add_zero_rules(p, "e")
    assert p.rules == [
        "ae",
        "e",
        "ea",
        "e",
        "be",
        "e",
        "eb",
        "e",
        "ce",
        "e",
        "ec",
        "e",
        "de",
        "e",
        "ed",
        "e",
        "ee",
        "e",
    ]
    with pytest.raises(TypeError):
        q = to(p, sample_to_str, rtype=(Presentation, str))

    q = to(p, sample_to_int, rtype=(Presentation, list[int]))
    assert isinstance(q, Presentation)
    assert q.alphabet() == [15, 2, 4, 13, 23]
    assert q.rules == [
        [15, 23],
        [23],
        [23, 15],
        [23],
        [2, 23],
        [23],
        [23, 2],
        [23],
        [4, 23],
        [23],
        [23, 4],
        [23],
        [13, 23],
        [23],
        [23, 13],
        [23],
        [23, 23],
        [23],
    ]

    with pytest.raises(TypeError):
        r = to(q, sample_to_int, rtype=(Presentation, list[int]))

    r = to(q, sample_to_str, rtype=(Presentation, str))
    assert isinstance(r, Presentation)
    assert r.alphabet() == "hetfb"
    assert r.rules == [
        "hb",
        "b",
        "bh",
        "b",
        "eb",
        "b",
        "be",
        "b",
        "tb",
        "b",
        "bt",
        "b",
        "fb",
        "b",
        "bf",
        "b",
        "bb",
        "b",
    ]


def test_to_Presentation_022():
    p = Presentation("abcde")
    presentation.add_zero_rules(p, "e")
    assert p.rules == [
        "ae",
        "e",
        "ea",
        "e",
        "be",
        "e",
        "eb",
        "e",
        "ce",
        "e",
        "ec",
        "e",
        "de",
        "e",
        "ed",
        "e",
        "ee",
        "e",
    ]
    q = to(p, lambda x: chr(ord(x) + 10), rtype=(Presentation, str))
    assert q.alphabet() == "klmno"
    assert q.rules == [
        "ko",
        "o",
        "ok",
        "o",
        "lo",
        "o",
        "ol",
        "o",
        "mo",
        "o",
        "om",
        "o",
        "no",
        "o",
        "on",
        "o",
        "oo",
        "o",
    ]


def test_to_Presentation_023():
    p = Presentation([0, 1, 2, 3, 4])
    presentation.add_zero_rules(p, 4)
    assert p.rules == [
        [0, 4],
        [4],
        [4, 0],
        [4],
        [1, 4],
        [4],
        [4, 1],
        [4],
        [2, 4],
        [4],
        [4, 2],
        [4],
        [3, 4],
        [4],
        [4, 3],
        [4],
        [4, 4],
        [4],
    ]
    q = to(p, lambda x: x + 10, rtype=(Presentation, list[int]))
    assert q.alphabet() == [10, 11, 12, 13, 14]
    assert q.rules == [
        [10, 14],
        [14],
        [14, 10],
        [14],
        [11, 14],
        [14],
        [14, 11],
        [14],
        [12, 14],
        [14],
        [14, 12],
        [14],
        [13, 14],
        [14],
        [14, 13],
        [14],
        [14, 14],
        [14],
    ]


# From KnuthBendix


def test_to_Presentation_024():
    check_knuth_bendix_to_pres(str, str, "Set", LenLexCmp())
    check_knuth_bendix_to_pres(str, list[int], "Set", LenLexCmp())
    check_knuth_bendix_to_pres(str, str, "Set", RPOCmp())
    check_knuth_bendix_to_pres(str, list[int], "Set", RPOCmp())
    check_knuth_bendix_to_pres(str, str, "Set", RevRPOCmp())
    check_knuth_bendix_to_pres(str, list[int], "Set", RevRPOCmp())


def test_to_Presentation_025():
    check_knuth_bendix_to_pres(str, str, "Trie", LenLexCmp())
    check_knuth_bendix_to_pres(str, list[int], "Trie", LenLexCmp())
    check_knuth_bendix_to_pres(str, str, "Trie", RPOCmp())
    check_knuth_bendix_to_pres(str, list[int], "Trie", RPOCmp())
    check_knuth_bendix_to_pres(str, str, "Trie", RevRPOCmp())
    check_knuth_bendix_to_pres(str, list[int], "Trie", RevRPOCmp())


def test_to_Presentation_026():
    check_knuth_bendix_to_pres(list[int], str, "Set", LenLexCmp())
    check_knuth_bendix_to_pres(list[int], list[int], "Set", LenLexCmp())
    check_knuth_bendix_to_pres(list[int], str, "Set", RPOCmp())
    check_knuth_bendix_to_pres(list[int], list[int], "Set", RPOCmp())
    check_knuth_bendix_to_pres(list[int], str, "Set", RevRPOCmp())
    check_knuth_bendix_to_pres(list[int], list[int], "Set", RevRPOCmp())


def test_to_Presentation_027():
    check_knuth_bendix_to_pres(list[int], str, "Trie", LenLexCmp())
    check_knuth_bendix_to_pres(list[int], list[int], "Trie", LenLexCmp())
    check_knuth_bendix_to_pres(list[int], str, "Trie", RPOCmp())
    check_knuth_bendix_to_pres(list[int], list[int], "Trie", RPOCmp())
    check_knuth_bendix_to_pres(list[int], str, "Trie", RevRPOCmp())
    check_knuth_bendix_to_pres(list[int], list[int], "Trie", RevRPOCmp())


# From FroidurePin


def test_to_Presentation_028():
    check_froidure_pin_to_pres(str)


def test_to_Presentation_029():
    check_froidure_pin_to_pres(list[int])


# From Kambites


def test_to_Presentation_030():
    check_kambites_to_pres(str, str)


def test_to_Presentation_031():
    check_kambites_to_pres(list[int], list[int])


def test_to_Presentation_032():
    check_kambites_to_pres(str, list[int])


def test_to_Presentation_033():
    check_kambites_to_pres(list[int], str)


# From Congruence


def test_to_Presentation_034():
    check_cong_to_pres(Congruence, str, str)


def test_to_Presentation_035():
    check_cong_to_pres(Congruence, list[int], list[int])


def test_to_Presentation_036():
    check_cong_to_pres(Congruence, str, list[int])


def test_to_Presentation_037():
    check_cong_to_pres(Congruence, list[int], str)


# From ToddCoxeter


def test_to_Presentation_038():
    check_cong_to_pres(ToddCoxeter, str, str)


def test_to_Presentation_039():
    check_cong_to_pres(ToddCoxeter, list[int], list[int])


def test_to_Presentation_040():
    check_cong_to_pres(ToddCoxeter, str, list[int])


def test_to_Presentation_041():
    check_cong_to_pres(ToddCoxeter, list[int], str)


# From Stephen


def test_to_Presentation_042():
    check_stephen_to_pres(Presentation, list[int], list[int])


def test_to_Presentation_043():
    check_stephen_to_pres(Presentation, list[int], str)


def test_to_Presentation_044():
    check_stephen_to_pres(InversePresentation, list[int], list[int])


def test_to_Presentation_045():
    check_stephen_to_pres(InversePresentation, list[int], str)


###############################################################################
# InversePresentation
###############################################################################

# From InversePresentation


def test_to_InversePresentation_046():
    ip = InversePresentation("abc")
    ip.inverses("cba")
    presentation.add_rule(ip, "aaa", "b")
    presentation.add_rule(ip, "bac", "cab")
    assert ip == to(ip, rtype=(InversePresentation, str))

    iq = to(ip, rtype=(InversePresentation, list[int]))
    assert iq.alphabet() == [0, 1, 2]
    assert iq.inverses() == [2, 1, 0]
    assert iq.rules == [[0, 0, 0], [1], [1, 0, 2], [2, 0, 1]]

    ir = to(iq, rtype=(InversePresentation, str))
    assert ir == ip
    assert iq == to(ir, rtype=(InversePresentation, list[int]))
    assert ip == to(iq, rtype=(Presentation, str))
    assert iq == to(ir, rtype=(Presentation, list[int]))


# From function + InversePresentation


def test_to_InversePresentation_047():
    ip = InversePresentation("abc")
    ip.inverses("cba")
    presentation.add_rule(ip, "aaa", "b")
    presentation.add_rule(ip, "bac", "cab")

    iq = to(ip, sample_to_int, rtype=(InversePresentation, list[int]))
    assert iq.alphabet() == [15, 2, 4]
    assert iq.inverses() == [4, 2, 15]
    assert iq.rules == [[15, 15, 15], [2], [2, 15, 4], [4, 15, 2]]

    ir = to(iq, sample_to_str, rtype=(InversePresentation, str))
    assert ir.alphabet() == "het"
    assert ir.inverses() == "teh"  # codespell:ignore teh
    assert ir.rules == ["hhh", "e", "eht", "the"]

    iu = to(ip, lambda x: chr(ord(x) + 11), rtype=(InversePresentation, str))
    assert iu.alphabet() == "lmn"
    assert iu.inverses() == "nml"
    assert iu.rules == ["lll", "m", "mln", "nlm"]

    iv = to(iq, lambda x: x + 11, rtype=(InversePresentation, list[int]))
    assert iv.alphabet() == [26, 13, 15]
    assert iv.inverses() == [15, 13, 26]
    assert iv.rules == [[26, 26, 26], [13], [13, 26, 15], [15, 26, 13]]


# From Presentation


def test_to_InversePresentation_048():
    p = Presentation("abc")
    presentation.add_rule(p, "aaa", "b")
    presentation.add_rule(p, "bac", "cab")
    ip = to(p, rtype=(InversePresentation,))
    assert ip.alphabet() == "\0\1\2\3\4\5"
    assert ip.inverses() == "\3\4\5\0\1\2"

    q = to(p, rtype=(Presentation, list[int]))
    iq = to(q, rtype=(InversePresentation,))
    assert iq.alphabet() == [0, 1, 2, 3, 4, 5]
    assert iq.inverses() == [3, 4, 5, 0, 1, 2]
    assert iq.rules == q.rules

    assert to(to(p, rtype=(Presentation, list[int])), rtype=(InversePresentation,)) == to(
        to(p, rtype=(InversePresentation,)), rtype=(Presentation, list[int])
    )


###############################################################################
# KnuthBendix
###############################################################################


@pytest.mark.parametrize("system", ["Set", "Trie"])
@pytest.mark.parametrize("word", [str, list[int]])
@pytest.mark.parametrize(
    "order",
    [
        LenLexCmp(),
        RevLenLexCmp(),
        RPOCmp(),
        RevRPOCmp(),
        LenWtLexCmp([2, 1]),
        RevLenWtLexCmp([2, 1]),
        WtLenLexCmp([2, 1]),
        RevWtLenLexCmp([2, 1]),
        WrCmp([2, 1]),
        RevWrCmp([2, 1]),
    ],
)
def test_knuth_bendix_order_conversions(system, word, order):
    kind = congruence_kind.twosided
    tc = ToddCoxeter(kind, sample_pres(word))
    kb = to(kind, tc, rtype=(KnuthBendix, system, order))
    assert kb.py_template_params == (word, system, type(order))
    assert kb.number_of_classes() == 3
    assert to(kb, rtype=(Presentation,)) == to(kb, rtype=(Presentation, word))
    other = list[int] if word is str else str
    assert to(kb, rtype=(Presentation, other)).alphabet() == sample_pres(other).alphabet()
    assert to(kind, kb, rtype=(ToddCoxeter,)).number_of_classes() == 3

    fp = to(kb, rtype=(FroidurePin,))
    assert fp.size() == 3
    converted = to(kind, fp, rtype=(KnuthBendix, word, system, order))
    assert converted.py_template_params == kb.py_template_params
    assert converted.number_of_classes() == fp.size()


@pytest.mark.parametrize(
    "order_type", [LenWtLexCmp, RevLenWtLexCmp, WtLenLexCmp, RevWtLenLexCmp, WrCmp, RevWrCmp]
)
@pytest.mark.parametrize("kind", [congruence_kind.onesided, congruence_kind.twosided])
def test_to_knuth_bendix_uses_order_values(order_type, kind):
    p = Presentation("ab")
    presentation.add_rule(p, "a", "b")
    tc = ToddCoxeter(kind, p)
    fp = FroidurePin(Transf([1, 0]), Transf([1, 0]))
    for values in ([1, 2], [2, 1]):
        order = order_type(values + [1] if kind == congruence_kind.onesided else values)
        expected = "a" if order([0], [1]) else "b"
        for source, rtype in (
            (tc, (KnuthBendix, "Trie", order)),
            (fp, (KnuthBendix, str, "Set", order)),
        ):
            kb = to(kind, source, rtype=rtype)
            assert kb.reduce("a") == kb.reduce("b") == expected


def test_to_knuth_bendix_order_arguments():
    tc = ToddCoxeter(congruence_kind.twosided, sample_pres(str))
    kb = to(congruence_kind.twosided, tc, rtype=(KnuthBendix, "Trie", RevLenLexCmp()))
    assert kb.reduce("ab") == "ba"
    # KnuthBendix also has presentation(), but this conversion requires ToddCoxeter.
    with pytest.raises(TypeError, match="possible values of rtype for KnuthBendix") as exc:
        to(congruence_kind.twosided, kb, rtype=(KnuthBendix, "Trie", RevLenLexCmp()))
    assert isinstance(exc.value.__cause__, TypeError)
    for order in (RevLenLexCmp, WrCmp, [1, 2], (1, 2), None):
        with pytest.raises(TypeError, match="comparison object"):
            to(congruence_kind.twosided, tc, rtype=(KnuthBendix, "Set", order))
    with pytest.raises(TypeError, match="alphabet of the presentation"):
        to(congruence_kind.twosided, tc, rtype=(KnuthBendix, "Set", LenLexCmp(Alphabet("ab"))))
    # TODO Re-enable when libsemigroups checks the number of levels and weights.
    # with pytest.raises(ValueError, match="expected at least 3 levels"):
    #     to(congruence_kind.onesided, tc, rtype=(KnuthBendix, "Set", WrCmp([1, 2])))
    # fp = FroidurePin(Transf([1, 0]), Transf([0, 1]))
    # with pytest.raises(ValueError, match="expected at least 2 weights"):
    #     to(congruence_kind.twosided, fp, rtype=(KnuthBendix, str, "Trie", WtLenLexCmp([1])))


# From FroidurePin


def test_to_KnuthBendix_049():
    kb = check_froidure_pin_to_knuth_bendix(str, "Set", LenLexCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (str, "Set", LenLexCmp)

    kb = check_froidure_pin_to_knuth_bendix(str, "Set", RPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (str, "Set", RPOCmp)

    kb = check_froidure_pin_to_knuth_bendix(str, "Set", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (str, "Set", RevRPOCmp)


def test_to_KnuthBendix_050():
    kb = check_froidure_pin_to_knuth_bendix(str, "Trie", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_froidure_pin_to_knuth_bendix(str, "Trie", RPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (str, "Trie", RPOCmp)

    kb = check_froidure_pin_to_knuth_bendix(str, "Trie", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (str, "Trie", RevRPOCmp)


def test_to_KnuthBendix_051():
    kb = check_froidure_pin_to_knuth_bendix(list[int], "Set", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_froidure_pin_to_knuth_bendix(list[int], "Set", RPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (list[int], "Set", RPOCmp)

    kb = check_froidure_pin_to_knuth_bendix(list[int], "Set", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (list[int], "Set", RevRPOCmp)


def test_to_KnuthBendix_052():
    kb = check_froidure_pin_to_knuth_bendix(list[int], "Trie", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_froidure_pin_to_knuth_bendix(list[int], "Trie", RPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (list[int], "Trie", RPOCmp)

    kb = check_froidure_pin_to_knuth_bendix(list[int], "Trie", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)
    assert kb.py_template_params == (list[int], "Trie", RevRPOCmp)


# From ToddCoxeter + Rewriter


def test_to_KnuthBendix_053():
    kb = check_todd_coxeter_to_knuth_bendix(str, "Set", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(str, "Set", RPOCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(str, "Set", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)


def test_to_KnuthBendix_054():
    kb = check_todd_coxeter_to_knuth_bendix(str, "Trie", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(str, "Trie", RPOCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(str, "Trie", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)


def test_to_KnuthBendix_055():
    kb = check_todd_coxeter_to_knuth_bendix(list[int], "Set", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(list[int], "Set", RPOCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(list[int], "Set", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)


def test_to_KnuthBendix_056():
    kb = check_todd_coxeter_to_knuth_bendix(list[int], "Trie", LenLexCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(list[int], "Trie", RPOCmp())
    assert isinstance(kb, KnuthBendix)

    kb = check_todd_coxeter_to_knuth_bendix(list[int], "Trie", RevRPOCmp())
    assert isinstance(kb, KnuthBendix)


# From ToddCoxeter


def test_to_KnuthBendix_057():
    kb = check_todd_coxeter_to_knuth_bendix_default(str)
    # LenLexTrie is the default rewriter
    assert isinstance(kb, KnuthBendix)


def test_to_KnuthBendix_058():
    kb = check_todd_coxeter_to_knuth_bendix_default(list[int])
    # LenLexTrie is the default rewriter
    assert isinstance(kb, KnuthBendix)


###############################################################################
# Congruence
###############################################################################

# From FroidurePin


def test_to_Congruence_059():
    c = check_froidure_pin_to_congruence(str)
    assert isinstance(c, Congruence)
    assert c.py_template_params == (str,)


def test_to_Congruence_060():
    c = check_froidure_pin_to_congruence(list[int])
    assert isinstance(c, Congruence)
    assert c.py_template_params == (list[int],)


# From WordGraph


def test_to_Congruence_010():
    wg = WordGraph(7, [[1, 2], [1, 3], [4, 2], [5, 3], [4, 6], [5, 3], [4, 6]])
    cong = to(congruence_kind.twosided, wg, rtype=(Congruence, list[int]))
    cong.add_generating_pair([0], [1])
    assert cong.number_of_classes() == 1

    cong = to(congruence_kind.twosided, wg, rtype=(Congruence, str))
    cong.add_generating_pair("a", "b")
    assert cong.number_of_classes() == 1


###############################################################################
# Exceptions
###############################################################################


@pytest.mark.parametrize(
    "value, expected",
    [
        (list[int], "list[int]"),
        (list[str], "list[str]"),
        (dict[str, list[int]], "dict[str, list[int]]"),
        (tuple[int, ...], "tuple[int, ...]"),
        (Literal[1, 2], "typing.Literal[1, 2]"),
        (list, "list"),
        (str, "str"),
        (Presentation, "Presentation"),
        ("Set", '"Set"'),
        (LenLexCmp, "LenLexCmp(...)"),
        ((Presentation,), "(Presentation,)"),
        ((Presentation, list[int]), "(Presentation, list[int])"),
        (
            (KnuthBendix, list[int], "Trie", LenLexCmp()),
            '(KnuthBendix, list[int], "Trie", <LenLexCmp object>)',
        ),
    ],
)
def test_nice_name(value, expected):
    assert _nice_name(value) == expected


def test_to_invalid_word_type():
    with pytest.raises(TypeError) as exc_info:
        to(sample_froidure_pin(), rtype=(Presentation, list[str]))

    message = str(exc_info.value)
    assert "\n    * (Presentation, list[int])\n" in message
    assert '\n    * (KnuthBendix, list[int], "Trie", LenLexCmp(...))\n' in message
    assert message.endswith("but found: (Presentation, list[str])")


@pytest.mark.parametrize(
    "rtype",
    [
        (Alphabet, str),
        (Congruence, str),
        (FroidurePin,),
        (InversePresentation,),
        (KnuthBendix,),
        (Presentation,),
        (ToddCoxeter,),
    ],
)
def test_to_conversion_error_suggests_rtypes(rtype):
    with pytest.raises(TypeError, match="possible values of rtype") as exc:
        to(object(), rtype=rtype)

    name = rtype[0].__name__
    message = str(exc.value)
    assert f"possible values of rtype for {name}" in message
    suggestions = [line for line in message.splitlines() if line.startswith("    * ")]
    assert suggestions
    assert all(line.startswith(f"    * ({name}") for line in suggestions)
    assert isinstance(exc.value.__cause__, TypeError)
    assert "incompatible function arguments" in str(exc.value.__cause__)


def test_to_presentation_error_suggests_word_types():
    S = FroidurePin(Transf([1, 0]))
    with pytest.raises(TypeError, match="possible values of rtype for Presentation") as exc:
        to(S, rtype=(Presentation,))
    assert "(Presentation, str)" in str(exc.value)
    assert "(Presentation, list[int])" in str(exc.value)
    for word_type in (str, list[int]):
        assert len(to(S, rtype=(Presentation, word_type)).alphabet()) == 1


def test_to_conversion_error_preserves_callback_cause():
    error = TypeError("invalid letter mapping")

    def bad_mapping(_):
        raise error

    with pytest.raises(TypeError, match="possible values of rtype for Presentation") as exc:
        to(Presentation("ab"), bad_mapping, rtype=(Presentation, list[int]))
    assert exc.value.__cause__ is error


@pytest.mark.parametrize("word_type", [str, list[int]])
def test_to_conversion_error_preserves_libsemigroups_error(word_type):
    S = FroidurePin(Transf([1, 0]))
    with pytest.raises(LibsemigroupsError, match="expected the 3rd argument") as exc:
        to(congruence_kind.twosided, S, WordGraph(0, 0), rtype=(ToddCoxeter, word_type))
    assert exc.value.__cause__ is None


def test_to_999():
    x = 10
    with pytest.raises(TypeError):
        to(x, rtype=(FroidurePin,))
    with pytest.raises(TypeError):
        to(x, rtype=(ToddCoxeter,))
    with pytest.raises(TypeError):
        to(x, rtype=(str,))
