//
// libsemigroups_pybind11
// Copyright (C) 2024 James Mitchell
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

#include <libsemigroups/detail/kbe.hpp>
#include <libsemigroups/knuth-bendix.hpp>

#include "froidure-pin.hpp"

namespace libsemigroups {
  void bind_froidure_pin_kbe_2(py::module& m) {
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

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevLenWtLexSet>>>(
        m, "KBEStringRevLenWtLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevLenWtLexTrie>>>(
        m, "KBEStringRevLenWtLexTrie");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, RevLenWtLexSet>>>(
        m, "KBEWordRevLenWtLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, RevLenWtLexTrie>>>(
        m, "KBEWordRevLenWtLexTrie");

    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<std::string, RevWrSet>>>(
        m, "KBEStringRevWrSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevWrTrie>>>(m,
                                                          "KBEStringRevWrTrie");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, RevWrSet>>>(
        m, "KBEWordRevWrSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, RevWrTrie>>>(
        m, "KBEWordRevWrTrie");

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevWtLenLexSet>>>(
        m, "KBEStringRevWtLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevWtLenLexTrie>>>(
        m, "KBEStringRevWtLenLexTrie");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, RevWtLenLexSet>>>(
        m, "KBEWordRevWtLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, RevWtLenLexTrie>>>(
        m, "KBEWordRevWtLenLexTrie");

    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<std::string, WrSet>>>(
        m, "KBEStringWrSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<std::string, WrTrie>>>(
        m, "KBEStringWrTrie");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, WrSet>>>(
        m, "KBEWordWrSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, WrTrie>>>(
        m, "KBEWordWrTrie");

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, WtLenLexSet>>>(
        m, "KBEStringWtLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, WtLenLexTrie>>>(
        m, "KBEStringWtLenLexTrie");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, WtLenLexSet>>>(m,
                                                          "KBEWordWtLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, WtLenLexTrie>>>(
        m, "KBEWordWtLenLexTrie");
  }
}  // namespace libsemigroups
