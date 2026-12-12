..
    Copyright (c) 2026 James D. Mitchell

    Distributed under the terms of the GPL license version 3.
    The full license is in the file LICENSE, distributed with this software.

.. currentmodule:: libsemigroups_pybind11

Converting to a WordGraph
=========================

Use ``to(source, rtype=(WordGraph,))`` to construct an independent
:any:`WordGraph` from a :any:`Forest`.

Converting a forest
-------------------

The result has the same nodes as the forest. An edge from a parent to a child
has the child's label in the forest. The out-degree is one greater than the
maximum edge label, or zero if there are no edges. Roots have no incoming
forest edges. It is necessary for the forest to have different labels for
different children with the same parent, otherwise it is not possible to
distinguish them in a :any:`WordGraph` object.  

.. doctest::

    >>> from libsemigroups_pybind11 import Forest, UNDEFINED, WordGraph, to
    >>> f = Forest([UNDEFINED, 0, 1], [UNDEFINED, 0, 1])
    >>> g = to(f, rtype=(WordGraph,))
    >>> g.number_of_nodes(), g.out_degree()
    (3, 2)
    >>> g.target(0, 0), g.target(1, 1)
    (1, 2)

.. seealso:: :doc:`/data-structures/to-function`
