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
  void bind_froidure_pin_kbe_1(py::module& m) {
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

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, LenLexSet>>>(m,
                                                          "KBEStringLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, LenLexTrie>>>(
        m, "KBEStringLenLexTrie");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, LenLexSet>>>(
        m, "KBEWordLenLexSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, LenLexTrie>>>(
        m, "KBEWordLenLexTrie");

    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<std::string, RPOSet>>>(
        m, "KBEStringRPOSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<std::string, RPOTrie>>>(
        m, "KBEStringRPOTrie");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, RPOSet>>>(
        m, "KBEWordRPOSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, RPOTrie>>>(
        m, "KBEWordRPOTrie");

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevRPOSet>>>(m,
                                                          "KBEStringRevRPOSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevRPOTrie>>>(
        m, "KBEStringRevRPOTrie");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, RevRPOSet>>>(
        m, "KBEWordRevRPOSet");
    bind_froidure_pin_stateful<detail::KBE<KnuthBendix<word_type, RevRPOTrie>>>(
        m, "KBEWordRevRPOTrie");

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, LenWtLexSet>>>(
        m, "KBEStringLenWtLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, LenWtLexTrie>>>(
        m, "KBEStringLenWtLexTrie");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, LenWtLexSet>>>(m,
                                                          "KBEWordLenWtLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, LenWtLexTrie>>>(
        m, "KBEWordLenWtLexTrie");

    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevLenLexSet>>>(
        m, "KBEStringRevLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<std::string, RevLenLexTrie>>>(
        m, "KBEStringRevLenLexTrie");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, RevLenLexSet>>>(
        m, "KBEWordRevLenLexSet");
    bind_froidure_pin_stateful<
        detail::KBE<KnuthBendix<word_type, RevLenLexTrie>>>(
        m, "KBEWordRevLenLexTrie");
  }
}  // namespace libsemigroups
