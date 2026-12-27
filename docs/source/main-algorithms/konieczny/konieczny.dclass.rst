..
    Copyright (c) 2025 J. D. Mitchell

    Distributed under the terms of the GPL license version 3.

    The full license is in the file LICENSE, distributed with this software.

.. currentmodule:: libsemigroups_pybind11

Konieczny D-classes
===================

Use :any:`Konieczny.D_classes` to iterate over all :math:`\mathscr{D}`-classes
or :any:`Konieczny.regular_D_classes` to iterate over only the regular classes.

.. warning::

    Calling :any:`Konieczny.init` deletes the classes that the object has found.
    Do not use those classes or their iterators after this call.

Contents
--------

.. autosummary::
    :signatures: short

    ~Konieczny.DClass
    Konieczny.DClass.contains
    Konieczny.DClass.is_regular_D_class
    Konieczny.DClass.number_of_L_classes
    Konieczny.DClass.number_of_R_classes
    Konieczny.DClass.number_of_idempotents
    Konieczny.DClass.rep
    Konieczny.DClass.size
    Konieczny.DClass.size_H_class
    ~Konieczny.RegularDClass

Full API
--------

.. autoclass:: libsemigroups_pybind11::Konieczny.DClass
    :members:
    :exclude-members: name

.. autoclass:: libsemigroups_pybind11::Konieczny.RegularDClass
    :show-inheritance:
