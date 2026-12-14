# Copyright (c) 2022-2024 J. D. Mitchell
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.


"""This package provides the function _view for the Dot class, which uses the
graphviz package.
"""

from os import PathLike

from graphviz import Source as _Source

from _libsemigroups_pybind11 import Dot


def _view(  # pylint: disable=too-many-arguments, too-many-positional-arguments
    # pylint: disable=line-too-long
    self: Dot,
    filename: PathLike[str] | str | None = None,
    directory: PathLike[str] | str | None = None,
    fmt: str | None = None,
    engine: str | None = None,
    encoding: str | None = "utf-8",
) -> None:
    """:sig=(self: Dot, filename: ~os.PathLike[str] | str | None = None, directory: ~os.PathLike[str] | str | None = None, format: str | None = None, engine: str | None = None, encoding: str | None = "utf-8") -> None:

    Render the dot object and view it.

    This function is just a combination of `graphviz.Source`_ (called with
    ``str(self)`` as 1st argument) and `graphviz.Source.view`_.

    :param filename:
        Filename for saving the source (defaults to ``'Source.gv'``).
    :type filename: ~os.PathLike[str] | str | None
    :param directory:
        (Sub)directory for source saving and rendering (defaults to the current
        directory).
    :type directory: ~os.PathLike[str] | str | None
    :param format:
        Rendering output format (``'pdf'``, ``'png'``, ...).
    :type format: str | None
    :param engine:
        Layout engine used (``'dot'``, ``'neato'``, ...).
    :type engine: str | None
    :param encoding:
        Encoding for saving the source.
    :type encoding: str | None

    :returns: ``None``.
    :rtype: None

    .. note::
       All parameters except ``self`` are optional.

    .. _graphviz.Source: https://graphviz.readthedocs.io/en/stable/api.html#graphviz.Source
    .. _graphviz.Source.view: https://graphviz.readthedocs.io/en/stable/api.html#graphviz.Source.view

    """  # noqa: E501

    s = _Source(
        str(self),
        filename=filename,
        directory=directory,
        format=fmt,
        engine=engine,
        encoding=encoding,
    )
    s.view()


Dot.view = _view
