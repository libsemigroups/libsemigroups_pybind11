..
    Copyright (c) 2026 J. D. Mitchell

    Distributed under the terms of the GPL license version 3.

    The full license is in the file LICENSE, distributed with this software.

.. currentmodule:: libsemigroups_pybind11

Iterating over confluent rewriting systems
==========================================

This function returns an iterator that enumerates confluent rewriting systems
obtained from a backtracking version of the Knuth-Bendix algorithm. The
iterator is bounded by a maximum rewriting depth and a maximum number of rules
in the rewriting system.

.. autofunction:: KnuthBendixIterator
