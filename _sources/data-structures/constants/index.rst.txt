..
    Copyright (c) 2024 Joseph Edwards

    Distributed under the terms of the GPL license version 3.

    The full license is in the file LICENSE, distributed with this software.

.. currentmodule:: libsemigroups_pybind11

Constants
=========

This page describes some of the constants used in |libsemigroups_pybind11|.

Constant types
--------------

.. autoclass:: LimitMax

.. autoclass:: NegativeInfinity

.. autoclass:: PositiveInfinity

.. autoclass:: Undefined

Constant values
---------------

.. py:data:: LIMIT_MAX

    This value represents the maximum value that certain function parameters
    can have. This value has type :any:`LimitMax`.

    For the comparisons ``<=`` and ``>=``, :any:`LIMIT_MAX` is an upper bound
    for integers. It can be compared to other constants only for equality
    and inequality.

.. py:data:: NEGATIVE_INFINITY
   :value: -∞

    This value represents :math:`-\infty` and has type :any:`NegativeInfinity`.

    :any:`NEGATIVE_INFINITY` compares below integers and :any:`POSITIVE_INFINITY`
    using ``<``, ``<=``, ``>`` and ``>=``.

.. py:data:: POSITIVE_INFINITY
   :value: +∞

    This value represents :math:`+\infty` and has type :any:`PositiveInfinity`.

    :any:`POSITIVE_INFINITY` compares above integers and :any:`NEGATIVE_INFINITY`
    using ``<``, ``<=``, ``>`` and ``>=``.

.. py:data:: UNDEFINED

    This value indicates that a value is undefined and has type :any:`Undefined`.
    Ordering comparisons with :any:`UNDEFINED` are only supported with itself.

Comparisons
-----------

All four constants support ``==`` and ``!=``. Each constant is both ``<=`` and
``>=`` itself. The non-strict comparisons accept integers in the range
:math:`-2^{63}` to :math:`2^{64}-1` wherever integer comparisons are supported.
Unsupported ordering comparisons raise :any:`TypeError`.

.. doctest::

    >>> from libsemigroups_pybind11 import (
    ...     LIMIT_MAX, NEGATIVE_INFINITY, POSITIVE_INFINITY, UNDEFINED
    ... )
    >>> NEGATIVE_INFINITY <= 0 <= POSITIVE_INFINITY
    True
    >>> LIMIT_MAX >= 42
    True
    >>> UNDEFINED <= UNDEFINED
    True
    >>> UNDEFINED >= 0
    Traceback (most recent call last):
    ...
    TypeError: ...
