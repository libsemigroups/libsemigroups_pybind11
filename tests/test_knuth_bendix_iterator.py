# Copyright (c) 2026 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""Tests for the public KnuthBendixIterator bindings."""

# pylint: disable=missing-function-docstring

import pytest

from libsemigroups_pybind11 import (
    KnuthBendixIterator,
    LibsemigroupsError,
    Presentation,
    presentation,
)

pytestmark = pytest.mark.quick


def make_presentation():
    p = Presentation("ab")
    presentation.add_rule(p, "a", "b")
    return p


def test_iteration():
    p = make_presentation()
    it = KnuthBendixIterator(p=p, max_depth=100, max_queue_size=10)
    assert iter(it) is it
    results = [q.copy() for q in it]
    assert len(results) == 2
    assert all(isinstance(q, Presentation) for q in results)
    assert [q.alphabet() for q in results] == ["ab", "ab"]
    assert [q.rules for q in results] == [["a", "b"], ["b", "a"]]
    assert results[0] is not results[1]
    assert p.rules == ["a", "b"]
    for _ in range(2):
        with pytest.raises(StopIteration):
            next(it)


def test_borrowed_results():
    p = make_presentation()
    it = KnuthBendixIterator(p, 100, 10)
    p.alphabet("abc")
    presentation.add_rule(p, "b", "c")
    del p

    first = next(it)
    assert isinstance(first, Presentation)
    assert first.alphabet() == "ab"
    assert first.rules == ["a", "b"]
    saved = first.copy()

    second = next(it)
    assert first.rules == ["b", "a"]
    del it
    assert second.alphabet() == "ab"
    assert second.rules == ["b", "a"]
    second.rules.clear()
    assert not first.rules
    assert saved.rules == ["a", "b"]


def test_next_and_for_share_position():
    it = KnuthBendixIterator(make_presentation(), 100, 10)
    assert next(it).rules == ["a", "b"]
    assert [list(q.rules) for q in it] == [["b", "a"]]
    with pytest.raises(StopIteration):
        next(it)


def test_borrowed_rules_outlive_iterator():
    it = KnuthBendixIterator(make_presentation(), 100, 10)
    rules = next(it).rules
    del it
    assert list(rules) == ["a", "b"]


def test_empty_presentation():
    p = Presentation("ab")
    results = list(KnuthBendixIterator(p, 0, 0))
    assert len(results) == 1
    assert results[0].alphabet() == "ab"
    assert results[0].rules == []


def test_empty_words():
    p = Presentation("a")
    p.contains_empty_word(True)
    presentation.add_rule(p, "a", "")
    results = list(KnuthBendixIterator(p, 100, 20))
    assert len(results) == 1
    assert results[0].rules == ["a", ""]
    assert results[0].contains_empty_word()


def test_critical_pairs():
    # The first completion and total count are from the C++ iterator tests.
    p = Presentation("abc")
    presentation.add_rule(p, "baa", "c")
    presentation.add_rule(p, "aba", "cc")
    results = [q.copy() for q in KnuthBendixIterator(p, 100, 50)]
    assert len(results) == 3
    assert results[0].rules == [
        "baa",
        "c",
        "aba",
        "cc",
        "ac",
        "cca",
        "bcccca",
        "cba",
        "abcc",
        "ccba",
        "bcccccc",
        "cbcc",
    ]
    assert all(q.alphabet() == "abc" for q in results)


@pytest.mark.parametrize(
    "max_depth, max_queue_size, count", [(0, 50, 0), (100, 2, 0), (100, 10, 1)]
)
def test_search_bounds(max_depth, max_queue_size, count):
    p = Presentation("abc")
    presentation.add_rule(p, "baa", "c")
    presentation.add_rule(p, "aba", "cc")
    it = KnuthBendixIterator(p, max_depth, max_queue_size)
    assert sum(1 for _ in it) == count
    with pytest.raises(StopIteration):
        next(it)


@pytest.mark.parametrize("rules", [["a"], ["a", "c"], ["a", ""]])
def test_invalid_presentation(rules):
    p = make_presentation()
    p.rules = rules
    with pytest.raises(LibsemigroupsError):
        KnuthBendixIterator(p, 100, 10)


def test_queue_too_small():
    with pytest.raises(LibsemigroupsError, match="max_queue_size"):
        KnuthBendixIterator(make_presentation(), 100, 0)


@pytest.mark.parametrize("bound", [-1, 1 << 100, "10", 1.5])
@pytest.mark.parametrize("argument", ["max_depth", "max_queue_size"])
def test_invalid_bounds(argument, bound):
    kwargs = {"max_depth": 100, "max_queue_size": 10, argument: bound}
    with pytest.raises(TypeError):
        KnuthBendixIterator(make_presentation(), **kwargs)


def test_invalid_factory_arguments():
    with pytest.raises(TypeError):
        KnuthBendixIterator()  # pylint: disable=no-value-for-parameter
    with pytest.raises(TypeError):
        KnuthBendixIterator(Presentation([0, 1]), 100, 10)
    with pytest.raises(TypeError):
        KnuthBendixIterator("ab", 100, 10)
    with pytest.raises(TypeError):
        KnuthBendixIterator(  # pylint: disable=no-value-for-parameter
            make_presentation(), 100
        )
    with pytest.raises(TypeError):
        KnuthBendixIterator(  # pylint: disable=unexpected-keyword-arg, no-value-for-parameter
            unexpected=10
        )
