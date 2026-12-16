//
// libsemigroups_pybind11
// Copyright (C) 2025 James Mitchell
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//

// C++ stl headers....
#include <memory>  // for make_unique

// libsemigroups headers
#include <libsemigroups/knuth-bendix-helpers.hpp>
#include <libsemigroups/knuth-bendix.hpp>

// pybind11....
#include <pybind11/chrono.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "cong-common.hpp"  // for def_construct_default
#include "main.hpp"         // for init_knuth_bendix

namespace libsemigroups {
  namespace py = pybind11;
  using std::literals::operator""sv;

  // Keep the previous size check for reference until libsemigroups validates
  // reduction orders.
  /*
  template <typename Order>
  void validate_knuth_bendix_order(congruence_kind knd,
                                   size_t          alphabet_size,
                                   size_t          nr_values) {
    // A one-sided congruence uses an extra letter for generating pairs.
    size_t const required = alphabet_size + (knd == congruence_kind::onesided);
    if (nr_values < required) {
      constexpr bool uses_levels
          = std::is_same_v<Order, WrCmp<Default, false>>
            || std::is_same_v<Order, RevWrCmp<Default, false>>;
      throw py::value_error(fmt::format("expected at least {} {}, found {}",
                                        required,
                                        uses_levels ? "levels" : "weights",
                                        nr_values));
    }
  }
  */

  namespace {
    template <typename Word, typename Rewriter>
    void bind_knuth_bendix(py::module& m, std::string const& name) {
      using KnuthBendix_     = KnuthBendix<Word, Rewriter>;
      using KnuthBendixImpl_ = detail::KnuthBendixImpl<Rewriter>;
      // The next line is a bit convoluted because we only expose the Cmp
      // functors with check = true in the python bindings but we require the
      // check = false variants in KnuthBendix_/Impl_
      using Order =
          typename Rewriter::template reduction_order_template<Default, true>;

      py::class_<KnuthBendix_, KnuthBendixImpl_> thing(m,
                                                       name.c_str(),
                                                       R"pbdoc(
Class containing an implementation of the Knuth-Bendix Algorithm.

On this page we describe the functionality relating to the Knuth-Bendix
algorithm for semigroups and monoids in |libsemigroups_pybind11|. This page
contains details of the member functions of the class
:any:`KnuthBendix`. This class is used to represent a
`string rewriting system <https://w.wiki/9Re>`_
defining a 1- or 2-sided congruence on a finitely presented monoid or
semigroup.

:any:`KnuthBendix` inherits from :any:`Runner` and has the
nested class :any:`KnuthBendix.options`.

.. seealso:: :any:`Runner`.

.. |name| replace:: :any:`KnuthBendix`

.. include:: ../../_static/runner_non_inherit.rst

.. doctest::

   >>> from libsemigroups_pybind11 import (KnuthBendix, Presentation,
   ... presentation, congruence_kind)
   >>> p = Presentation("abc")
   >>> presentation.add_rule(p, "aaaa", "a")
   >>> presentation.add_rule(p, "bbbb", "b")
   >>> presentation.add_rule(p, "cccc", "c")
   >>> presentation.add_rule(p, "abab", "aaa")
   >>> presentation.add_rule(p, "bcbc", "bbb")
   >>> kb = KnuthBendix(congruence_kind.twosided, p)
   >>> not kb.confluent()
   True
   >>> kb.run()
   >>> kb.number_of_active_rules()
   31
   >>> kb.confluent()
   True
)pbdoc");

      // __repr__ is implemented in KnuthBendixImpl_

      ////////////////////////////////////////////////////////////////////////

      def_construct_default(
          thing,
          "KnuthBendix",
          doc{.extra_kwargs     = ", rewriting_system: str = 'Trie'",
              .extra_kwargs_doc = R"pbdoc(
    * **rewriting_system** (*str*) -- use a trie (``"Trie"``, the default) or a set (``"Set"``).)pbdoc"sv});
      def_init_default(thing, "KnuthBendix");

      thing.def(
          py::init<congruence_kind, Presentation<Word> const&, Order const&>(),
          py::arg("knd"),
          py::arg("p"),
          py::arg("order") = LenLexCmp<Default, true>(),
          R"pbdoc(
:sig=(self: KnuthBendix, knd: congruence_kind, p: Presentation, *, rewriting_system: str = 'Trie', order = LenLexCmp()) -> None:
:only-document-once:
)pbdoc");

      thing.def(
          "init",
          [](KnuthBendix_&             self,
             congruence_kind           knd,
             Presentation<Word> const& p,
             Order const&              order) -> KnuthBendix_& {
            return self.init(knd, p, order);
          },
          py::arg("knd"),
          py::arg("p"),
          py::arg("order") = LenLexCmp<Default, true>(),
          py::return_value_policy::reference_internal,
          R"pbdoc(
:sig=(self: KnuthBendix, knd: congruence_kind, p: Presentation, order) -> KnuthBendix:

Re-initialise the instance with *knd*, *p* and a reduction order *order*.

:param knd: the kind (`onesided` or `twosided`) of the congruence.
:type knd: congruence_kind
:param p: the presentation.
:type p: Presentation
:param order: a comparison object of the same type as the current order,
    without an alphabet.

:returns: *self*.
:rtype: KnuthBendix

:raises TypeError: if *order* has a different type or an explicit alphabet.
:raises LibsemigroupsError: if *p* is not valid.
)pbdoc");

      def_copy(thing, "KnuthBendix");
      // number_of_classes is implemented in KnuthBendixImpl_
      def_generating_pairs(thing, "KnuthBendix");
      def_presentation(thing, "KnuthBendix");
      def_add_generating_pair(thing, "KnuthBendix");
      def_currently_contains(thing, "KnuthBendix");
      def_contains(thing, "KnuthBendix");

      auto extra_detail = R"pbdoc(
Otherwise, this function returns the word *w* rewritten according to
the current rules in the :py:class:`KnuthBendix` instance.
)pbdoc"sv;

      def_reduce_no_run(thing, "KnuthBendix", doc{.detail = extra_detail});
      def_reduce(thing, "KnuthBendix");

      thing.def(
          "active_rules",
          [](KnuthBendix_& kb) {
            auto rules = kb.active_rules();
            return py::make_iterator(rx::begin(rules), rx::end(rules));
          },
          R"pbdoc(
:sig=(self: KnuthBendix) -> collections.abc.Iterator[tuple[str, str]]:

Return a copy of the active rules.

This member function returns an iterator yielding the pairs of strings
which represent the rewriting rules. The first entry in every such pair is
greater than the second according to the reduction ordering of the
:py:class:`KnuthBendix` instance. The rules are sorted
according to the reduction ordering used by the rewriting system, on the first
entry.

:returns: An iterator yielding the currently active rules.
:rtype: collections.abc.Iterator[tuple[str, str]]
)pbdoc");

      thing.def("gilman_graph_node_labels",
                py::overload_cast<>(&KnuthBendix_::gilman_graph_node_labels),
                R"pbdoc(
:sig=(self: KnuthBendix) -> list[str]:

Return the node labels of the Gilman :py:class:`WordGraph`.

Return the node labels of the Gilman :py:class:`WordGraph`, corresponding to the
unique prefixes of the left-hand sides of the rules of the rewriting system.

:returns: The node labels of the Gilman :py:class:`WordGraph`.
:rtype: list[str]

.. seealso:: :any:`gilman_graph`.
)pbdoc",
                py::return_value_policy::reference_internal);

      ////////////////////////////////////////////////////////////////////////
      // Helpers from cong-common.hpp . . .
      ////////////////////////////////////////////////////////////////////////

      def_partition<KnuthBendix_>(m,
                                  "KnuthBendix",
                                  "knuth_bendix",
                                  doc{.only_document_once = true, .var = "kb"});

      def_non_trivial_classes<KnuthBendix_>(
          m,
          "KnuthBendix",
          "knuth_bendix",
          doc{.only_document_once = true, .var = "kb"});

      ////////////////////////////////////////////////////////////////////////
      // Helper functions - specific to KnuthBendix
      ////////////////////////////////////////////////////////////////////////

      // This does not use def_normal_forms in cong-common.hpp because it
      // does not return an Iterator object, and hence has its own
      // implementation and doc.
      m.def(
          "knuth_bendix_normal_forms",
          [](KnuthBendix_& ci) { return congruence_common::normal_forms(ci); },
          py::arg("kb"),
          R"pbdoc(
:sig=(kb: KnuthBendix) -> Range:
:only-document-once:

This function returns a range object (with the same methods as :any:`Paths`)
containing normal forms of the classes of the congruence represented by an
instance of :any:`KnuthBendix`. The order of the classes, and
the normal form that is returned, are controlled by the reduction order used to
construct *kb*. This function triggers a full enumeration of *kb*.

:param kb: the :any:`KnuthBendix` instance.
:type kb: KnuthBendix

:returns: A range object.
:rtype: Range

.. warning::
    Termination of the Knuth-Bendix algorithm is undecidable in general, and
    this function may never terminate.

.. doctest::

    >>> from libsemigroups_pybind11 import (KnuthBendix, Presentation,
    ... presentation, congruence_kind, knuth_bendix)
    >>> p = Presentation("abc")
    >>> presentation.add_rule(p, "aaaa", "a")
    >>> presentation.add_rule(p, "bbbb", "b")
    >>> presentation.add_rule(p, "cccc", "c")
    >>> presentation.add_rule(p, "abab", "aaa")
    >>> presentation.add_rule(p, "bcbc", "bbb")
    >>> kb = KnuthBendix(congruence_kind.twosided, p)
    >>> kb.number_of_classes()
    +∞
    >>> list(knuth_bendix.normal_forms(kb).min(1).max(2))
    ['a', 'b', 'c', 'aa', 'ab', 'ac', 'ba', 'bb', 'bc', 'ca', 'cb', 'cc']
)pbdoc");

      m.def(
          "knuth_bendix_by_overlap_length",
          [](KnuthBendix_& kb) { knuth_bendix::by_overlap_length(kb); },
          py::arg("kb"),
          R"pbdoc(
:sig=(kb: KnuthBendix) -> None:
:only-document-once:

Run the Knuth-Bendix algorithm by considering all overlaps of a given
length.

This function runs the Knuth-Bendix algorithm on the rewriting system
represented by a :any:`KnuthBendix` instance by considering all overlaps of a
given length :math:`n` (according to the :any:`KnuthBendix.options.overlap`)
before those overlaps of length :math:`n + 1`.

:param kb: the :any:`KnuthBendix` instance.
:type kb: KnuthBendix

.. seealso:: :any:`KnuthBendix.overlap_policy`
)pbdoc");

      m.def(
          "knuth_bendix_non_trivial_classes",
          [](KnuthBendix_& kb1, KnuthBendix_& kb2) {
            return knuth_bendix::non_trivial_classes(kb1, kb2);
          },
          py::arg("kb1"),
          py::arg("kb2"),
          R"pbdoc(
:sig=(kb1: KnuthBendix, kb2: KnuthBendix) -> list[list[list[int]]] | list[list[str]]:
:only-document-once:

Find the non-trivial classes of the quotient of one
:any:`KnuthBendix` instance in another.

This function returns the classes with size at least :math:`2` in the
normal forms of *kb2* in *kb1* (the greater congruence, with fewer
classes). This function triggers a full enumeration of both *kb2* and
*kb1*.

Note that this function does **not** compute the normal forms of *kb2* and try
to compute the partition of these induced by *kb1*, before filtering out the
classes of size :math:`1`. In particular, it is possible to compute the
non-trivial classes of *kb1* in *kb2* if there are only finitely many finite
such classes, regardless of whether or not *kb2* or *kb1* has infinitely many
classes.

:param kb1: the instance to compute the partition with.
:type kb1: KnuthBendix
:param kb2: the instance whose normal forms will be partitioned.
:type kb2: KnuthBendix

:returns: The non-trivial classes of *kb1* in *kb2*.
:rtype: list[list[list[int]]] | list[list[str]]

:raises LibsemigroupsError:
  if *kb1* has infinitely many classes and *kb2* has finitely many classes (so
  that there is at least one infinite non-trivial class).

:raises LibsemigroupsError:
  if the alphabets of the presentations of *kb1* and *kb2* are not equal.

:raises LibsemigroupsError:
  if the :any:`KnuthBendix.gilman_graph` of *kb1* has fewer
  nodes than that of *kb2*.

.. warning::
    Termination of the Knuth-Bendix algorithm is undecidable in general, and
    this function may never terminate.

.. doctest::

    >>> from libsemigroups_pybind11 import (knuth_bendix, presentation,
    ... Presentation, congruence_kind, KnuthBendix)
    >>> p = Presentation("abc")
    >>> p.rules = ["ab", "ba", "ac", "ca", "aa", "a", "ac", "a", "ca",
    ... "a", "bc", "cb", "bbb", "b", "bc", "b", "cb", "b"]
    >>> kb1 = KnuthBendix(congruence_kind.twosided, p)
    >>> presentation.add_rule(p, "a", "b")
    >>> kb2 = KnuthBendix(congruence_kind.twosided, p)
    >>> knuth_bendix.non_trivial_classes(kb1, kb2)
    [['b', 'ab', 'bb', 'abb', 'a']]
    >>> p = Presentation([0, 1, 2])
    >>> p.rules = [[0, 1], [1, 0], [0, 2], [2, 0], [0, 0], [0], [0, 2], [0], [2, 0],
    ... [0], [1, 2], [2, 1], [1, 1, 1], [1], [1, 2], [1], [2, 1], [1]]
    >>> kb1 = KnuthBendix(congruence_kind.twosided, p)
    >>> presentation.add_rule(p, [0], [1])
    >>> kb2 = KnuthBendix(congruence_kind.twosided, p)
    >>> knuth_bendix.non_trivial_classes(kb1, kb2)
    [[[1], [0, 1], [1, 1], [0, 1, 1], [0]]]
)pbdoc");

      m.def(
          "knuth_bendix_is_reduced",
          [](KnuthBendix_& kb) { return knuth_bendix::is_reduced(kb); },
          py::arg("kb"),
          R"pbdoc(
:sig=(kb: KnuthBendix) -> bool:
:only-document-once:

Check if all rules are reduced with respect to each other.

:param kb:
  the :any:`KnuthBendix` instance defining the rules that are
  to be checked for being reduced.
:type kb: KnuthBendix

:returns:
  ``True`` if for each pair :math:`(A, B)` and :math:`(C, D)` of rules stored
  within the :any:`KnuthBendix` instance, :math:`C` is neither a
  subword of :math:`A` nor of :math:`B`. Returns ``False`` otherwise.
:rtype: bool
)pbdoc");
    }  // bind_knuth_bendix

    template <typename Word, typename Rewriter>
    void bind_normal_form_range(py::module& m, char const* name) {
      using NormalFormRange
          = detail::KnuthBendixNormalFormRange<Word, Rewriter>;
      py::class_<NormalFormRange> thing(m, name);

      thing.def("__repr__", [](NormalFormRange const& nfr) {
        return to_human_readable_repr(nfr);
      });

      thing.def("__copy__", [](NormalFormRange const& self) {
        return std::make_unique<NormalFormRange>(self);
      });
      thing.def(
          "copy",
          [](NormalFormRange const& self) {
            return std::make_unique<NormalFormRange>(self);
          },
          R"pbdoc(
:sig=(self: NormalFormRange) -> NormalFormRange:

Copy a :any:`NormalFormRange` object.

:returns: A copy.
:rtype: NormalFormRange
)pbdoc");
      // __len__ is not allowed to return anything other than an int, hence
      // __len__ and count don't have the same behaviour.
      thing.def("__len__", [](NormalFormRange const& nfr) {
        auto result = nfr.count();
        if (result == POSITIVE_INFINITY) {
          return py::module_::import("sys").attr("maxsize").cast<uint64_t>();
        }
        return result;
      });

      thing.def("__iter__", [](NormalFormRange const& nfr) {
        return py::make_iterator(rx::begin(nfr), rx::end(nfr));
      });

      thing.def("at_end", [](NormalFormRange& nfr) { return nfr.at_end(); });
      thing.def("count", [](NormalFormRange& nfr) { return nfr.count(); });

      thing.def("get", [](NormalFormRange& nfr) { return nfr.get(); });

      thing.def("max", [](NormalFormRange const& self) { return self.max(); });

      thing.def("max",
                [](NormalFormRange& self, PositiveInfinity const& val)
                    -> NormalFormRange& { return self.max(val); });
      thing.def("max",
                [](NormalFormRange& self, size_t val) -> NormalFormRange& {
                  return self.max(val);
                });
      thing.def("min", [](NormalFormRange const& self) { return self.min(); });
      thing.def("min",
                [](NormalFormRange& self, size_t val) -> NormalFormRange& {
                  return self.min(val);
                });
      thing.def("next", [](NormalFormRange& nfr) { nfr.next(); });
    }  // bind_normal_form_range
  }    // namespace

  template <typename Word>
  void bind_redundant_rule(py::module& m) {
    m.def(
        "knuth_bendix_redundant_rule",
        [](Presentation<Word> const& p, std::chrono::milliseconds t)
            -> std::optional<std::pair<Word, Word>> {
          auto it = knuth_bendix::redundant_rule(p, t);
          if (it != p.rules.cend()) {
            return std::make_pair(*it, *(it + 1));
          }
          return {};
        },
        R"pbdoc(
:sig=(p: Presentation, t: datetime.timedelta) -> tuple[list[int], list[int]] | tuple[str, str] | None:
:only-document-once:

Return a redundant rule or ``None``.

Starting with the last rule in the presentation, this function attempts
to run the Knuth-Bendix algorithm on the rules of the presentation
except for a given omitted rule. For every such omitted rule,
Knuth-Bendix is run for the length of time indicated by the second
parameter *t*, and then it is checked if the omitted rule can be shown
to be redundant. If the omitted rule can be shown to be redundant in
this way, then this rule is returned. If no rule can be shown to be
redundant in this way, then ``None`` is returned.

:param p: the presentation.
:type p: Presentation

:param t: time to run Knuth-Bendix for every omitted rule.
:type t: datetime.timedelta

:returns: A redundant rule or ``None``.
:rtype: tuple[list[int], list[int]] | tuple[str, str] | None

.. warning::
  The progress of the Knuth-Bendix algorithm may differ between
  different calls to this function even if the parameters are identical.
  As such this is non-deterministic, and may produce different results
  with the same input.

.. doctest::

  >>> from libsemigroups_pybind11 import (knuth_bendix, presentation,
  ... Presentation)
  >>> from datetime import timedelta
  >>> p = Presentation("ab")
  >>> presentation.add_rule(p, "ab", "ba")
  >>> presentation.add_rule(p, "bab", "abb")
  >>> t = timedelta(seconds = 1)
  >>> p.rules
  ['ab', 'ba', 'bab', 'abb']
  >>> knuth_bendix.redundant_rule(p, t)
  ('bab', 'abb')
)pbdoc");
  }

  void init_knuth_bendix(py::module& m) {
    using LenLexSet       = detail::RewritingSystemSet<LenLexCmp>;
    using LenLexTrie      = detail::RewritingSystemTrie<LenLexCmp>;
    using LenWtLexSet     = detail::RewritingSystemSet<LenWtLexCmp>;
    using LenWtLexTrie    = detail::RewritingSystemTrie<LenWtLexCmp>;
    using RPOSet          = detail::RewritingSystemSet<RPOCmp>;
    using RPOTrie         = detail::RewritingSystemTrie<RPOCmp>;
    using RevLenLexSet    = detail::RewritingSystemSet<RevLenLexCmp>;
    using RevLenLexTrie   = detail::RewritingSystemTrie<RevLenLexCmp>;
    using RevLenWtLexSet  = detail::RewritingSystemSet<RevLenWtLexCmp>;
    using RevLenWtLexTrie = detail::RewritingSystemTrie<RevLenWtLexCmp>;
    using RevRPOSet       = detail::RewritingSystemSet<RevRPOCmp>;
    using RevRPOTrie      = detail::RewritingSystemTrie<RevRPOCmp>;
    using RevWrSet        = detail::RewritingSystemSet<RevWrCmp>;
    using RevWrTrie       = detail::RewritingSystemTrie<RevWrCmp>;
    using RevWtLenLexSet  = detail::RewritingSystemSet<RevWtLenLexCmp>;
    using RevWtLenLexTrie = detail::RewritingSystemTrie<RevWtLenLexCmp>;
    using WrSet           = detail::RewritingSystemSet<WrCmp>;
    using WrTrie          = detail::RewritingSystemTrie<WrCmp>;
    using WtLenLexSet     = detail::RewritingSystemSet<WtLenLexCmp>;
    using WtLenLexTrie    = detail::RewritingSystemTrie<WtLenLexCmp>;

    bind_knuth_bendix<word_type, LenLexTrie>(m, "KnuthBendixWordLenLexTrie");
    bind_knuth_bendix<word_type, LenLexSet>(m, "KnuthBendixWordLenLexSet");
    bind_knuth_bendix<std::string, LenLexTrie>(m,
                                               "KnuthBendixStringLenLexTrie");
    bind_knuth_bendix<std::string, LenLexSet>(m, "KnuthBendixStringLenLexSet");

    bind_knuth_bendix<word_type, RPOTrie>(m, "KnuthBendixWordRPOTrie");
    bind_knuth_bendix<word_type, RPOSet>(m, "KnuthBendixWordRPOSet");
    bind_knuth_bendix<std::string, RPOTrie>(m, "KnuthBendixStringRPOTrie");
    bind_knuth_bendix<std::string, RPOSet>(m, "KnuthBendixStringRPOSet");

    bind_knuth_bendix<word_type, RevRPOTrie>(m, "KnuthBendixWordRevRPOTrie");
    bind_knuth_bendix<word_type, RevRPOSet>(m, "KnuthBendixWordRevRPOSet");
    bind_knuth_bendix<std::string, RevRPOTrie>(m,
                                               "KnuthBendixStringRevRPOTrie");
    bind_knuth_bendix<std::string, RevRPOSet>(m, "KnuthBendixStringRevRPOSet");

    bind_knuth_bendix<word_type, LenWtLexTrie>(m,
                                               "KnuthBendixWordLenWtLexTrie");
    bind_knuth_bendix<word_type, LenWtLexSet>(m, "KnuthBendixWordLenWtLexSet");
    bind_knuth_bendix<std::string, LenWtLexTrie>(
        m, "KnuthBendixStringLenWtLexTrie");
    bind_knuth_bendix<std::string, LenWtLexSet>(m,
                                                "KnuthBendixStringLenWtLexSet");

    bind_knuth_bendix<word_type, RevLenLexTrie>(m,
                                                "KnuthBendixWordRevLenLexTrie");
    bind_knuth_bendix<word_type, RevLenLexSet>(m,
                                               "KnuthBendixWordRevLenLexSet");
    bind_knuth_bendix<std::string, RevLenLexTrie>(
        m, "KnuthBendixStringRevLenLexTrie");
    bind_knuth_bendix<std::string, RevLenLexSet>(
        m, "KnuthBendixStringRevLenLexSet");

    bind_knuth_bendix<word_type, RevLenWtLexTrie>(
        m, "KnuthBendixWordRevLenWtLexTrie");
    bind_knuth_bendix<word_type, RevLenWtLexSet>(
        m, "KnuthBendixWordRevLenWtLexSet");
    bind_knuth_bendix<std::string, RevLenWtLexTrie>(
        m, "KnuthBendixStringRevLenWtLexTrie");
    bind_knuth_bendix<std::string, RevLenWtLexSet>(
        m, "KnuthBendixStringRevLenWtLexSet");

    bind_knuth_bendix<word_type, RevWrTrie>(m, "KnuthBendixWordRevWrTrie");
    bind_knuth_bendix<word_type, RevWrSet>(m, "KnuthBendixWordRevWrSet");
    bind_knuth_bendix<std::string, RevWrTrie>(m, "KnuthBendixStringRevWrTrie");
    bind_knuth_bendix<std::string, RevWrSet>(m, "KnuthBendixStringRevWrSet");

    bind_knuth_bendix<word_type, RevWtLenLexTrie>(
        m, "KnuthBendixWordRevWtLenLexTrie");
    bind_knuth_bendix<word_type, RevWtLenLexSet>(
        m, "KnuthBendixWordRevWtLenLexSet");
    bind_knuth_bendix<std::string, RevWtLenLexTrie>(
        m, "KnuthBendixStringRevWtLenLexTrie");
    bind_knuth_bendix<std::string, RevWtLenLexSet>(
        m, "KnuthBendixStringRevWtLenLexSet");

    bind_knuth_bendix<word_type, WrTrie>(m, "KnuthBendixWordWrTrie");
    bind_knuth_bendix<word_type, WrSet>(m, "KnuthBendixWordWrSet");
    bind_knuth_bendix<std::string, WrTrie>(m, "KnuthBendixStringWrTrie");
    bind_knuth_bendix<std::string, WrSet>(m, "KnuthBendixStringWrSet");

    bind_knuth_bendix<word_type, WtLenLexTrie>(m,
                                               "KnuthBendixWordWtLenLexTrie");
    bind_knuth_bendix<word_type, WtLenLexSet>(m, "KnuthBendixWordWtLenLexSet");
    bind_knuth_bendix<std::string, WtLenLexTrie>(
        m, "KnuthBendixStringWtLenLexTrie");
    bind_knuth_bendix<std::string, WtLenLexSet>(m,
                                                "KnuthBendixStringWtLenLexSet");

    bind_normal_form_range<word_type, LenLexTrie>(
        m, "KnuthBendixNormalFormRangeWordLenLexTrie");
    bind_normal_form_range<word_type, LenLexSet>(
        m, "KnuthBendixNormalFormRangeWordLenLexSet");
    bind_normal_form_range<std::string, LenLexTrie>(
        m, "KnuthBendixNormalFormRangeStringLenLexTrie");
    bind_normal_form_range<std::string, LenLexSet>(
        m, "KnuthBendixNormalFormRangeStringLenLexSet");

    bind_normal_form_range<word_type, RPOTrie>(
        m, "KnuthBendixNormalFormRangeWordRPOTrie");
    bind_normal_form_range<word_type, RPOSet>(
        m, "KnuthBendixNormalFormRangeWordRPOSet");
    bind_normal_form_range<std::string, RPOTrie>(
        m, "KnuthBendixNormalFormRangeStringRPOTrie");
    bind_normal_form_range<std::string, RPOSet>(
        m, "KnuthBendixNormalFormRangeStringRPOSet");

    bind_normal_form_range<word_type, RevRPOTrie>(
        m, "KnuthBendixNormalFormRangeWordRevRPOTrie");
    bind_normal_form_range<word_type, RevRPOSet>(
        m, "KnuthBendixNormalFormRangeWordRevRPOSet");
    bind_normal_form_range<std::string, RevRPOTrie>(
        m, "KnuthBendixNormalFormRangeStringRevRPOTrie");
    bind_normal_form_range<std::string, RevRPOSet>(
        m, "KnuthBendixNormalFormRangeStringRevRPOSet");

    bind_normal_form_range<word_type, LenWtLexTrie>(
        m, "KnuthBendixNormalFormRangeWordLenWtLexTrie");
    bind_normal_form_range<word_type, LenWtLexSet>(
        m, "KnuthBendixNormalFormRangeWordLenWtLexSet");
    bind_normal_form_range<std::string, LenWtLexTrie>(
        m, "KnuthBendixNormalFormRangeStringLenWtLexTrie");
    bind_normal_form_range<std::string, LenWtLexSet>(
        m, "KnuthBendixNormalFormRangeStringLenWtLexSet");

    bind_normal_form_range<word_type, RevLenLexTrie>(
        m, "KnuthBendixNormalFormRangeWordRevLenLexTrie");
    bind_normal_form_range<word_type, RevLenLexSet>(
        m, "KnuthBendixNormalFormRangeWordRevLenLexSet");
    bind_normal_form_range<std::string, RevLenLexTrie>(
        m, "KnuthBendixNormalFormRangeStringRevLenLexTrie");
    bind_normal_form_range<std::string, RevLenLexSet>(
        m, "KnuthBendixNormalFormRangeStringRevLenLexSet");

    bind_normal_form_range<word_type, RevLenWtLexTrie>(
        m, "KnuthBendixNormalFormRangeWordRevLenWtLexTrie");
    bind_normal_form_range<word_type, RevLenWtLexSet>(
        m, "KnuthBendixNormalFormRangeWordRevLenWtLexSet");
    bind_normal_form_range<std::string, RevLenWtLexTrie>(
        m, "KnuthBendixNormalFormRangeStringRevLenWtLexTrie");
    bind_normal_form_range<std::string, RevLenWtLexSet>(
        m, "KnuthBendixNormalFormRangeStringRevLenWtLexSet");

    bind_normal_form_range<word_type, RevWrTrie>(
        m, "KnuthBendixNormalFormRangeWordRevWrTrie");
    bind_normal_form_range<word_type, RevWrSet>(
        m, "KnuthBendixNormalFormRangeWordRevWrSet");
    bind_normal_form_range<std::string, RevWrTrie>(
        m, "KnuthBendixNormalFormRangeStringRevWrTrie");
    bind_normal_form_range<std::string, RevWrSet>(
        m, "KnuthBendixNormalFormRangeStringRevWrSet");

    bind_normal_form_range<word_type, RevWtLenLexTrie>(
        m, "KnuthBendixNormalFormRangeWordRevWtLenLexTrie");
    bind_normal_form_range<word_type, RevWtLenLexSet>(
        m, "KnuthBendixNormalFormRangeWordRevWtLenLexSet");
    bind_normal_form_range<std::string, RevWtLenLexTrie>(
        m, "KnuthBendixNormalFormRangeStringRevWtLenLexTrie");
    bind_normal_form_range<std::string, RevWtLenLexSet>(
        m, "KnuthBendixNormalFormRangeStringRevWtLenLexSet");

    bind_normal_form_range<word_type, WrTrie>(
        m, "KnuthBendixNormalFormRangeWordWrTrie");
    bind_normal_form_range<word_type, WrSet>(
        m, "KnuthBendixNormalFormRangeWordWrSet");
    bind_normal_form_range<std::string, WrTrie>(
        m, "KnuthBendixNormalFormRangeStringWrTrie");
    bind_normal_form_range<std::string, WrSet>(
        m, "KnuthBendixNormalFormRangeStringWrSet");

    bind_normal_form_range<word_type, WtLenLexTrie>(
        m, "KnuthBendixNormalFormRangeWordWtLenLexTrie");
    bind_normal_form_range<word_type, WtLenLexSet>(
        m, "KnuthBendixNormalFormRangeWordWtLenLexSet");
    bind_normal_form_range<std::string, WtLenLexTrie>(
        m, "KnuthBendixNormalFormRangeStringWtLenLexTrie");
    bind_normal_form_range<std::string, WtLenLexSet>(
        m, "KnuthBendixNormalFormRangeStringWtLenLexSet");

    bind_redundant_rule<std::string>(m);
    bind_redundant_rule<word_type>(m);
  }

}  // namespace libsemigroups
