# Copyright (c) 2026 James D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
# The full license is in the file LICENSE, distributed with this software.

"""Tests for converting forests to word graphs."""

# pylint: disable=missing-function-docstring

import pytest

from libsemigroups_pybind11 import UNDEFINED, Forest, WordGraph, to

pytestmark = pytest.mark.quick


def test_forest_to_word_graph():
    forest = Forest([UNDEFINED, 0, 0, UNDEFINED, 3], [UNDEFINED, 0, 2, UNDEFINED, 1])
    graph = to(forest, rtype=(WordGraph,))
    assert isinstance(graph, WordGraph)
    assert graph.number_of_nodes() == 5
    assert graph.out_degree() == 3
    assert graph == WordGraph(
        5,
        [
            [1, UNDEFINED, 2],
            [UNDEFINED] * 3,
            [UNDEFINED] * 3,
            [UNDEFINED, 4, UNDEFINED],
            [UNDEFINED] * 3,
        ],
    )
    forest.set_parent_and_label(2, 0, 1)
    assert graph.target(0, 2) == 2


@pytest.mark.parametrize("size", [0, 1, 4])
def test_edgeless_forest_to_word_graph(size):
    graph = to(Forest(size), rtype=(WordGraph,))
    assert graph.number_of_nodes() == size
    assert graph.out_degree() == 0


def test_unsupported_conversion():
    with pytest.raises(TypeError, match="possible values of rtype for WordGraph"):
        to(42, rtype=(WordGraph,))
