..
    Copyright (c) 2021-2024 J. D. Mitchell

    Distributed under the terms of the GPL license version 3.

    The full license is in the file LICENSE, distributed with this software.

.. currentmodule:: libsemigroups_pybind11

The KnuthBendix class
=====================

.. autoclass:: KnuthBendix
    :doc-only:

.. _knuth-bendix-reduction-orders:

Reduction orders
----------------

The reduction order determines which way a rule rewrites. The larger word
rewrites to the smaller word. By default, :any:`KnuthBendix` uses short-lex
order (``LenLexCmp()``) and a trie (``rewriting_system="Trie"``). All ten orders
work with both ``"Trie"`` and ``"Set"`` and with words of type ``str`` or
``list[int]``.

Pass a comparison object as the ``order`` keyword argument. Each class in the
second column applies the order in the first column to the reversed words.

.. list-table::
    :header-rows: 1
    :widths: 24 27 49

    * - Order
      - Reversed words
      - Comparison
    * - :any:`LenLexCmp`
      - :any:`RevLenLexCmp`
      - Length, then lexicographic order.
    * - :any:`LenWtLexCmp`
      - :any:`RevLenWtLexCmp`
      - Length, then total weight, then lexicographic order.
    * - :any:`WtLenLexCmp`
      - :any:`RevWtLenLexCmp`
      - Total weight, then length, then lexicographic order.
    * - :any:`RPOCmp`
      - :any:`RevRPOCmp`
      - Recursive path order.
    * - :any:`WrCmp`
      - :any:`RevWrCmp`
      - Wreath product order with a level for each letter.

Construct the comparison object without an alphabet. :any:`KnuthBendix` uses
the alphabet of the presentation. For weighted orders, pass a list of weights
in alphabet order. For wreath product orders, pass a list of levels in the
same way, for example ``WrCmp([1, 2])``. A one-sided congruence requires one
extra entry at the end of the list for its internal generator.

For example, give ``a`` weight 1 and ``b`` weight 3. The word ``aa`` is longer
than ``b`` but weighs less. The two weighted orders therefore orient the same
relation in opposite directions.

.. doctest::

    >>> from libsemigroups_pybind11 import (
    ...     KnuthBendix, LenWtLexCmp, Presentation, WtLenLexCmp,
    ...     congruence_kind, presentation)
    >>> p = Presentation("ab")
    >>> presentation.add_rule(p, "aa", "b")
    >>> kind = congruence_kind.twosided
    >>> by_length = KnuthBendix(kind, p, order=LenWtLexCmp([1, 3]))
    >>> by_length.reduce("aa")
    'b'
    >>> by_weight = KnuthBendix(kind, p, rewriting_system="Set",
    ...                         order=WtLenLexCmp([1, 3]))
    >>> by_weight.reduce("b")
    'aa'

See :doc:`to-knuth-bendix` for how to choose an order when converting another
object with :any:`to`.

Contents
--------

.. autosummary::
    :signatures: short

    ~KnuthBendix
    KnuthBendix.active_rules
    KnuthBendix.add_generating_pair
    KnuthBendix.check_confluence_interval
    KnuthBendix.confluent
    KnuthBendix.confluent_known
    KnuthBendix.contains
    KnuthBendix.copy
    KnuthBendix.currently_contains
    KnuthBendix.generating_pairs
    KnuthBendix.gilman_graph
    KnuthBendix.gilman_graph_node_labels
    KnuthBendix.init
    KnuthBendix.kind
    KnuthBendix.max_overlap
    KnuthBendix.max_pending_rules
    KnuthBendix.max_rules
    KnuthBendix.number_of_active_rules
    KnuthBendix.number_of_classes
    KnuthBendix.number_of_generating_pairs
    KnuthBendix.number_of_inactive_rules
    KnuthBendix.overlap_policy
    KnuthBendix.presentation
    KnuthBendix.reduce
    KnuthBendix.reduce_no_run
    KnuthBendix.total_rules

Full API
--------

.. autoclass:: KnuthBendix
    :class-doc-from: init
    :members:
    :exclude-members: 
        options, run_for, run_until, run, finished, stopped, current_state, dead,
        internal_generating_pairs, internal_presentation, kill, last_report, report, report_every,
        report_prefix, report_why_we_stopped, reset_last_report, reset_start_time,
        running, running_for, running_until, start_time, started, state,
        stopped_by_predicate, success, timed_out
