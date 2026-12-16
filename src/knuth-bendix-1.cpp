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

#include "knuth-bendix.hpp"

namespace libsemigroups {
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

  void init_knuth_bendix_1(py::module& m) {
    using LenLexSet     = detail::RewritingSystemSet<LenLexCmp>;
    using LenLexTrie    = detail::RewritingSystemTrie<LenLexCmp>;
    using LenWtLexSet   = detail::RewritingSystemSet<LenWtLexCmp>;
    using LenWtLexTrie  = detail::RewritingSystemTrie<LenWtLexCmp>;
    using RPOSet        = detail::RewritingSystemSet<RPOCmp>;
    using RPOTrie       = detail::RewritingSystemTrie<RPOCmp>;
    using RevLenLexSet  = detail::RewritingSystemSet<RevLenLexCmp>;
    using RevLenLexTrie = detail::RewritingSystemTrie<RevLenLexCmp>;
    using RevRPOSet     = detail::RewritingSystemSet<RevRPOCmp>;
    using RevRPOTrie    = detail::RewritingSystemTrie<RevRPOCmp>;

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

    bind_redundant_rule<std::string>(m);
    bind_redundant_rule<word_type>(m);
  }
}  // namespace libsemigroups
