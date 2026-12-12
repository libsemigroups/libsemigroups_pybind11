..
    Copyright (c) 2025 Joseph Edwards

    Distributed under the terms of the GPL license version 3.

    The full license is in the file LICENSE, distributed with this software.

.. currentmodule:: libsemigroups_pybind11

Converting to a KnuthBendix
===========================

This page contains documentation relating to converting
|libsemigroups_pybind11| objects into :any:`KnuthBendix` instances using the
:any:`to` function.

.. seealso::

    :doc:`/data-structures/to-function` for an overview of possible conversions
    between |libsemigroups_pybind11| types.

Various uses
------------

Recall that the signature for the :any:`to` function is ``to(*args, rtype)``.
In what follows, we explain how different values of *args* and *rtype* may be
used to construct :any:`KnuthBendix` objects. The following options are
possible:

    - :ref:`todd-coxeter-to-knuth-bendix-default`;
    - :ref:`todd-coxeter-to-knuth-bendix`; and
    - :ref:`froidure-pin-to-knuth-bendix`.

.. _todd-coxeter-to-knuth-bendix-default:

Converting a :any:`ToddCoxeter` to a :any:`KnuthBendix` (default rewriting system and order)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

To construct a :any:`KnuthBendix` from a :any:`ToddCoxeter` using the default
rewriter, specify all of the following values for *args*:

    - **knd** (:any:`congruence_kind`) -- the kind of the congruence being
      constructed.
    - **tc** (:any:`ToddCoxeter`) -- the :any:`ToddCoxeter` object being
      converted.

Additionally, specify the following for *rtype*:

    - ``(KnuthBendix,)`` for constructing a :any:`KnuthBendix` with the default
      rewriter.

This function converts a :any:`ToddCoxeter` object *tc* to a :any:`KnuthBendix`
object using :any:`ToddCoxeter.presentation`. This is equivalent to specifying
``(KnuthBendix, 'Trie', LenLexCmp())`` as described below.

This returned :any:`KnuthBendix` object represents the trivial congruence over
the semigroup defined by *tc*.

.. doctest:: Python

    >>> from libsemigroups_pybind11 import (
    ...     congruence_kind,
    ...     to,
    ...     KnuthBendix,
    ...     Presentation,
    ...     presentation,
    ...     ToddCoxeter,
    ... )

    >>> p = Presentation('ab')
    >>> presentation.add_rule(p, 'ab', 'ba')
    >>> presentation.add_rule(p, 'aa', 'a')
    >>> presentation.add_rule(p, 'bb', 'b')

    >>> tc = ToddCoxeter(congruence_kind.twosided, p)

    >>> kb = to(
    ...     congruence_kind.twosided,   # knd
    ...     tc,                         # tc
    ...     rtype=(KnuthBendix,)
    ... )
    >>> kb.run()

    >>> kb.number_of_classes() == tc.number_of_classes()
    True

.. _todd-coxeter-to-knuth-bendix:

Converting a :any:`ToddCoxeter` to a :any:`KnuthBendix`
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

To construct a :any:`KnuthBendix` from a :any:`ToddCoxeter`, specify all of the
following values for *args*:

    - **knd** (:any:`congruence_kind`) -- the kind of the congruence being
      constructed.
    - **tc** (:any:`ToddCoxeter`) -- the :any:`ToddCoxeter` object being
      converted.

Additionally, specify *rtype* to be a tuple with first item :any:`KnuthBendix`, second item one of

    - ``'Trie'`` for constructing a :any:`KnuthBendix`
      with a trie based rewriting system.
    - ``'Set'`` for constructing a :any:`KnuthBendix`
      with a set based rewriting system.

and the third item a comparison object without an alphabet. All ten
:ref:`KnuthBendix reduction orders <knuth-bendix-reduction-orders>` are supported.

* For :any:`LenLexCmp`, :any:`RevLenLexCmp`, :any:`RPOCmp` and :any:`RevRPOCmp`,
  you can pass either the class or an instance.
* For :any:`LenWtLexCmp`, :any:`RevLenWtLexCmp`, :any:`WtLenLexCmp` and
  :any:`RevWtLenLexCmp`, pass an instance with the letter weights, such as
  ``WtLenLexCmp([1, 3])``.
* For :any:`WrCmp` and :any:`RevWrCmp`, pass an instance with the letter
  levels, such as ``WrCmp([1, 2])``.

Supply the weights or levels in the order of the letters of the presentation.
For a one-sided congruence, append one more value for its internal generator.

This function converts a :any:`ToddCoxeter` object *tc* to a :any:`KnuthBendix`
object with the rewriter as specified above, using
:any:`ToddCoxeter.presentation`.

This returned :any:`KnuthBendix` object represents the trivial congruence over
the semigroup defined by *tc*.

.. doctest:: Python

    >>> from libsemigroups_pybind11 import (
    ...     congruence_kind,
    ...     to,
    ...     KnuthBendix,
    ...     WtLenLexCmp,
    ...     Presentation,
    ...     presentation,
    ...     ToddCoxeter,
    ... )

    >>> p = Presentation('ab')
    >>> presentation.add_rule(p, 'ab', 'ba')
    >>> presentation.add_rule(p, 'aa', 'a')
    >>> presentation.add_rule(p, 'bb', 'b')

    >>> tc = ToddCoxeter(congruence_kind.twosided, p)

    >>> kb = to(
    ...     congruence_kind.twosided,               # knd
    ...     tc,                                     # tc
    ...     rtype=(KnuthBendix, 'Set', WtLenLexCmp([1, 3]))
    ... )
    >>> kb.run()

    >>> kb.number_of_classes() == tc.number_of_classes()
    True

.. _froidure-pin-to-knuth-bendix:

Converting a :any:`FroidurePin` to a :any:`KnuthBendix`
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

To construct a :any:`KnuthBendix` from a :any:`FroidurePin`, specify all of the
following values for *args*:

    - **knd** (:any:`congruence_kind`) -- the kind of the congruence being
      constructed.
    - **fpb** (:any:`FroidurePin`) -- the :any:`FroidurePin` object being
      converted.

Specify ``rtype=(KnuthBendix, word, system, order)``, where *word* is
``str`` or ``list[int]``, *system* is ``'Trie'`` or ``'Set'``, and *order* is any
of the :ref:`ten reduction orders <knuth-bendix-reduction-orders>` described
above. Weights and levels correspond to the generators of *fpb* in order.

This function converts a :any:`FroidurePin` object *fpb* to a :any:`KnuthBendix`
object with the word type and rewriter as specified above. This is done using
the presentation obtained from ``to(fpb, rtype=(Presentation, Word))`` where
``Word`` is either ``str`` or ``list[int]``.

This returned :any:`KnuthBendix` object represents the trivial congruence over
the semigroup defined by *fpb*.

.. doctest:: Python

    >>> from libsemigroups_pybind11 import (
    ...     Bipartition,
    ...     FroidurePin,
    ...     KnuthBendix,
    ...     Presentation,
    ...     WrCmp,
    ...     congruence_kind,
    ...     presentation,
    ...     to,
    ... )

    >>> b1 = Bipartition([[1, -1], [2, -2], [3, -3], [4, -4]])
    >>> b2 = Bipartition([[1, -2], [2, -3], [3, -4], [4, -1]])
    >>> b3 = Bipartition([[1, -2], [2, -1], [3, -3], [4, -4]])
    >>> b4 = Bipartition([[1, 2], [3, -3], [4, -4], [-1, -2]])
    >>> S = FroidurePin(b1, b2, b3, b4)

    >>> kb = to(
    ...     congruence_kind.twosided,                           # knd
    ...     S,                                                  # fpb
    ...     rtype=(KnuthBendix, list[int], 'Set', WrCmp([1, 1, 1, 1]))
    ... )
    >>> kb.run()

    >>> kb.number_of_classes() == S.size()
    True
