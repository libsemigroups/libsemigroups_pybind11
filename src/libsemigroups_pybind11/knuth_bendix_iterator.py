# Copyright (c) 2026 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""Iterate over confluent rewriting systems of a presentation."""

from _libsemigroups_pybind11 import KnuthBendixIterator as _KnuthBendixIterator

from .detail.decorators import copydoc as _copydoc
from .presentation import Presentation


@_copydoc(_KnuthBendixIterator)
def KnuthBendixIterator(p, max_depth, max_queue_size):  # pylint: disable=invalid-name,missing-function-docstring
    return (Presentation(result) for result in _KnuthBendixIterator(p, max_depth, max_queue_size))


__all__ = ["KnuthBendixIterator"]
