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
  void init_knuth_bendix_2(py::module& m) {
    using RevLenWtLexSet  = detail::RewritingSystemSet<RevLenWtLexCmp>;
    using RevLenWtLexTrie = detail::RewritingSystemTrie<RevLenWtLexCmp>;
    using RevWrSet        = detail::RewritingSystemSet<RevWrCmp>;
    using RevWrTrie       = detail::RewritingSystemTrie<RevWrCmp>;
    using RevWtLenLexSet  = detail::RewritingSystemSet<RevWtLenLexCmp>;
    using RevWtLenLexTrie = detail::RewritingSystemTrie<RevWtLenLexCmp>;
    using WrSet           = detail::RewritingSystemSet<WrCmp>;
    using WrTrie          = detail::RewritingSystemTrie<WrCmp>;
    using WtLenLexSet     = detail::RewritingSystemSet<WtLenLexCmp>;
    using WtLenLexTrie    = detail::RewritingSystemTrie<WtLenLexCmp>;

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
  }
}  // namespace libsemigroups
