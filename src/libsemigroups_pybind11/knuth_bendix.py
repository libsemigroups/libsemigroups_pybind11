# Copyright (c) 2024, J. D. Mitchell, Joseph Edwards
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.

"""This page contains the documentation for various helper functions for
manipulating :any:`KnuthBendix` objects. All such functions
are contained in the submodule ``knuth_bendix``.
"""

from warnings import warn

from _libsemigroups_pybind11 import (
    KnuthBendixStringLenLexSet as _KnuthBendixStringLenLexSet,
    KnuthBendixStringLenLexTrie as _KnuthBendixStringLenLexTrie,
    KnuthBendixStringLenWtLexSet as _KnuthBendixStringLenWtLexSet,
    KnuthBendixStringLenWtLexTrie as _KnuthBendixStringLenWtLexTrie,
    KnuthBendixStringRevLenLexSet as _KnuthBendixStringRevLenLexSet,
    KnuthBendixStringRevLenLexTrie as _KnuthBendixStringRevLenLexTrie,
    KnuthBendixStringRevLenWtLexSet as _KnuthBendixStringRevLenWtLexSet,
    KnuthBendixStringRevLenWtLexTrie as _KnuthBendixStringRevLenWtLexTrie,
    KnuthBendixStringRevRPOSet as _KnuthBendixStringRevRPOSet,
    KnuthBendixStringRevRPOTrie as _KnuthBendixStringRevRPOTrie,
    KnuthBendixStringRevWrSet as _KnuthBendixStringRevWrSet,
    KnuthBendixStringRevWrTrie as _KnuthBendixStringRevWrTrie,
    KnuthBendixStringRevWtLenLexSet as _KnuthBendixStringRevWtLenLexSet,
    KnuthBendixStringRevWtLenLexTrie as _KnuthBendixStringRevWtLenLexTrie,
    KnuthBendixStringRPOSet as _KnuthBendixStringRPOSet,
    KnuthBendixStringRPOTrie as _KnuthBendixStringRPOTrie,
    KnuthBendixStringWrSet as _KnuthBendixStringWrSet,
    KnuthBendixStringWrTrie as _KnuthBendixStringWrTrie,
    KnuthBendixStringWtLenLexSet as _KnuthBendixStringWtLenLexSet,
    KnuthBendixStringWtLenLexTrie as _KnuthBendixStringWtLenLexTrie,
    KnuthBendixWordLenLexSet as _KnuthBendixWordLenLexSet,
    KnuthBendixWordLenLexTrie as _KnuthBendixWordLenLexTrie,
    KnuthBendixWordLenWtLexSet as _KnuthBendixWordLenWtLexSet,
    KnuthBendixWordLenWtLexTrie as _KnuthBendixWordLenWtLexTrie,
    KnuthBendixWordRevLenLexSet as _KnuthBendixWordRevLenLexSet,
    KnuthBendixWordRevLenLexTrie as _KnuthBendixWordRevLenLexTrie,
    KnuthBendixWordRevLenWtLexSet as _KnuthBendixWordRevLenWtLexSet,
    KnuthBendixWordRevLenWtLexTrie as _KnuthBendixWordRevLenWtLexTrie,
    KnuthBendixWordRevRPOSet as _KnuthBendixWordRevRPOSet,
    KnuthBendixWordRevRPOTrie as _KnuthBendixWordRevRPOTrie,
    KnuthBendixWordRevWrSet as _KnuthBendixWordRevWrSet,
    KnuthBendixWordRevWrTrie as _KnuthBendixWordRevWrTrie,
    KnuthBendixWordRevWtLenLexSet as _KnuthBendixWordRevWtLenLexSet,
    KnuthBendixWordRevWtLenLexTrie as _KnuthBendixWordRevWtLenLexTrie,
    KnuthBendixWordRPOSet as _KnuthBendixWordRPOSet,
    KnuthBendixWordRPOTrie as _KnuthBendixWordRPOTrie,
    KnuthBendixWordWrSet as _KnuthBendixWordWrSet,
    KnuthBendixWordWrTrie as _KnuthBendixWordWrTrie,
    KnuthBendixWordWtLenLexSet as _KnuthBendixWordWtLenLexSet,
    KnuthBendixWordWtLenLexTrie as _KnuthBendixWordWtLenLexTrie,
    knuth_bendix_by_overlap_length as _knuth_bendix_by_overlap_length,
    knuth_bendix_is_reduced as _knuth_bendix_is_reduced,
    knuth_bendix_non_trivial_classes as _knuth_bendix_non_trivial_classes,
    knuth_bendix_normal_forms as _knuth_bendix_normal_forms,
    knuth_bendix_partition as _knuth_bendix_partition,
    knuth_bendix_redundant_rule as _knuth_bendix_redundant_rule,
)

from .detail.congruence_common import CongruenceCommon as _CongruenceCommon
from .detail.cxx_wrapper import (
    copy_cxx_mem_fns as _copy_cxx_mem_fns,
    register_cxx_wrapped_type as _register_cxx_wrapped_type,
    to_cxx as _to_cxx,
    wrap_cxx_free_fn as _wrap_cxx_free_fn,
)
from .detail.decorators import copydoc as _copydoc
from .order import (
    LenLexCmp as _LenLexCmp,
    LenWtLexCmp as _LenWtLexCmp,
    RevLenLexCmp as _RevLenLexCmp,
    RevLenWtLexCmp as _RevLenWtLexCmp,
    RevRPOCmp as _RevRPOCmp,
    RevWrCmp as _RevWrCmp,
    RevWtLenLexCmp as _RevWtLenLexCmp,
    RPOCmp as _RPOCmp,
    WrCmp as _WrCmp,
    WtLenLexCmp as _WtLenLexCmp,
    _ClassCmp,
    _ConfiguredCmp,
)
from .presentation import Presentation as _Presentation

########################################################################
# The KnuthBendix class
########################################################################

_default_order_parameter = _LenLexCmp()


class KnuthBendix(_CongruenceCommon):
    __doc__ = _KnuthBendixStringLenLexTrie.__doc__

    _py_template_params_to_cxx_type = {
        (list[int],): _KnuthBendixWordLenLexTrie,
        (str,): _KnuthBendixStringLenLexTrie,
        (list[int], "Trie", _LenLexCmp): _KnuthBendixWordLenLexTrie,
        (str, "Trie", _LenLexCmp): _KnuthBendixStringLenLexTrie,
        (list[int], "Set", _LenLexCmp): _KnuthBendixWordLenLexSet,
        (str, "Set", _LenLexCmp): _KnuthBendixStringLenLexSet,
        (list[int], "Trie", _RPOCmp): _KnuthBendixWordRPOTrie,
        (str, "Trie", _RPOCmp): _KnuthBendixStringRPOTrie,
        (list[int], "Set", _RPOCmp): _KnuthBendixWordRPOSet,
        (str, "Set", _RPOCmp): _KnuthBendixStringRPOSet,
        (list[int], "Trie", _RevRPOCmp): _KnuthBendixWordRevRPOTrie,
        (str, "Trie", _RevRPOCmp): _KnuthBendixStringRevRPOTrie,
        (list[int], "Set", _RevRPOCmp): _KnuthBendixWordRevRPOSet,
        (str, "Set", _RevRPOCmp): _KnuthBendixStringRevRPOSet,
        (list[int], "Trie", _LenWtLexCmp): _KnuthBendixWordLenWtLexTrie,
        (str, "Trie", _LenWtLexCmp): _KnuthBendixStringLenWtLexTrie,
        (list[int], "Set", _LenWtLexCmp): _KnuthBendixWordLenWtLexSet,
        (str, "Set", _LenWtLexCmp): _KnuthBendixStringLenWtLexSet,
        (list[int], "Trie", _RevLenLexCmp): _KnuthBendixWordRevLenLexTrie,
        (str, "Trie", _RevLenLexCmp): _KnuthBendixStringRevLenLexTrie,
        (list[int], "Set", _RevLenLexCmp): _KnuthBendixWordRevLenLexSet,
        (str, "Set", _RevLenLexCmp): _KnuthBendixStringRevLenLexSet,
        (list[int], "Trie", _RevLenWtLexCmp): _KnuthBendixWordRevLenWtLexTrie,
        (str, "Trie", _RevLenWtLexCmp): _KnuthBendixStringRevLenWtLexTrie,
        (list[int], "Set", _RevLenWtLexCmp): _KnuthBendixWordRevLenWtLexSet,
        (str, "Set", _RevLenWtLexCmp): _KnuthBendixStringRevLenWtLexSet,
        (list[int], "Trie", _RevWrCmp): _KnuthBendixWordRevWrTrie,
        (str, "Trie", _RevWrCmp): _KnuthBendixStringRevWrTrie,
        (list[int], "Set", _RevWrCmp): _KnuthBendixWordRevWrSet,
        (str, "Set", _RevWrCmp): _KnuthBendixStringRevWrSet,
        (list[int], "Trie", _RevWtLenLexCmp): _KnuthBendixWordRevWtLenLexTrie,
        (str, "Trie", _RevWtLenLexCmp): _KnuthBendixStringRevWtLenLexTrie,
        (list[int], "Set", _RevWtLenLexCmp): _KnuthBendixWordRevWtLenLexSet,
        (str, "Set", _RevWtLenLexCmp): _KnuthBendixStringRevWtLenLexSet,
        (list[int], "Trie", _WrCmp): _KnuthBendixWordWrTrie,
        (str, "Trie", _WrCmp): _KnuthBendixStringWrTrie,
        (list[int], "Set", _WrCmp): _KnuthBendixWordWrSet,
        (str, "Set", _WrCmp): _KnuthBendixStringWrSet,
        (list[int], "Trie", _WtLenLexCmp): _KnuthBendixWordWtLenLexTrie,
        (str, "Trie", _WtLenLexCmp): _KnuthBendixStringWtLenLexTrie,
        (list[int], "Set", _WtLenLexCmp): _KnuthBendixWordWtLenLexSet,
        (str, "Set", _WtLenLexCmp): _KnuthBendixStringWtLenLexSet,
    }

    _cxx_type_to_py_template_params = dict(
        zip(
            _py_template_params_to_cxx_type.values(),
            _py_template_params_to_cxx_type.keys(),
            strict=True,
        )
    )

    _all_wrapped_cxx_types = {*_py_template_params_to_cxx_type.values()}

    options = _KnuthBendixStringLenLexTrie.options

    @_copydoc(_KnuthBendixStringLenLexTrie.__init__)
    def __init__(
        self, *args, rewriting_system="Trie", order=_default_order_parameter, **kwargs
    ) -> None:
        if "rewriter" in kwargs:
            # TODO(v2) remove this entire if-statement
            warn(
                'The keyword argument "rewriter" is deprecated, please use a combination '
                'of "rewriting_system" and "order" instead. If you also specified the '
                'keyword argument "rewriting_system" or "order", then the value(s) you '
                "specified will be ignored!",
                DeprecationWarning,
                2,
            )
            rewriter = kwargs.pop("rewriter")
            if rewriter not in ("RewriteFromLeft", "RewriteTrie"):
                raise TypeError(
                    'expected the keyword argument "rewriter" to be '
                    f'"RewriteFromLeft" or "RewriteTrie", but found "{rewriter}"'
                )
            order = _default_order_parameter
            if rewriter == "RewriteFromLeft":
                rewriting_system = "Set"
            else:
                rewriting_system = "Trie"

        msg = f"""expected either:
1) 2 positional arguments of types congruence_kind and Presentation; or
2) 0 positional arguments and the keyword argument "word"
   (and possibly the keyword arguments "rewriting_system" and "order").
Found {len(args)} positional arguments and keyword arguments
{list(kwargs.keys())}!"""

        super().__init__(*args, wrong_num_args_msg=msg, **kwargs)
        if _to_cxx(self) is not None:
            self.options = _to_cxx(self).options
            return
        # args + kwargs are o/w checked by super().__init__ above
        if len(args) == 2 and not isinstance(args[1], _Presentation):
            raise TypeError(
                f"expected the 2nd argument to be a Presentation, but found {type(args[1])}"
            )
        if not isinstance(order, _ClassCmp):
            raise TypeError(
                "expected the 3rd argument to be reduction ordering (LenLexCmp, RPOCmp, ...),"
                f" but found {type(order)}"
            )
        if order.has_alphabet:
            raise TypeError(
                "the 3rd argument must not have an alphabet defined (to avoid "
                "conflicting with the alphabet of the 2nd argument (Presentation))"
            )

        if len(args) == 2:
            self.py_template_params = args[1].py_template_params + (rewriting_system, type(order))
        elif rewriting_system != "Trie" or order is not _default_order_parameter:
            self.py_template_params += (rewriting_system, type(order))

        if isinstance(order, (_WrCmp, _RevWrCmp)):
            args += (order.levels(),)
        elif isinstance(order, _ConfiguredCmp):
            args += (order.weights(),)
        self.init_cxx_obj(*args)
        self.options = _to_cxx(self).options


########################################################################
# Copy mem fns from sample C++ type and register types
########################################################################

_copy_cxx_mem_fns(_KnuthBendixStringLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringLenLexSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordLenLexSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringRPOTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRPOTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringRPOSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRPOSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringRevRPOTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevRPOTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringRevRPOSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevRPOSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringLenWtLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordLenWtLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringLenWtLexSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordLenWtLexSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringRevLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringRevLenLexSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevLenLexSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringRevLenWtLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevLenWtLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringRevLenWtLexSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevLenWtLexSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringRevWrTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevWrTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringRevWrSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevWrSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringRevWtLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevWtLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringRevWtLenLexSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordRevWtLenLexSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringWrTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordWrTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringWrSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordWrSet, KnuthBendix)

_register_cxx_wrapped_type(_KnuthBendixStringWtLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordWtLenLexTrie, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixStringWtLenLexSet, KnuthBendix)
_register_cxx_wrapped_type(_KnuthBendixWordWtLenLexSet, KnuthBendix)

########################################################################
# Helpers
########################################################################

by_overlap_length = _wrap_cxx_free_fn(_knuth_bendix_by_overlap_length)
is_reduced = _wrap_cxx_free_fn(_knuth_bendix_is_reduced)
non_trivial_classes = _wrap_cxx_free_fn(_knuth_bendix_non_trivial_classes)
normal_forms = _wrap_cxx_free_fn(_knuth_bendix_normal_forms)
partition = _wrap_cxx_free_fn(_knuth_bendix_partition)
redundant_rule = _wrap_cxx_free_fn(_knuth_bendix_redundant_rule)

__all__ = [
    "KnuthBendix",
    "by_overlap_length",
    "is_reduced",
    "non_trivial_classes",
    "normal_forms",
    "partition",
    "redundant_rule",
]
