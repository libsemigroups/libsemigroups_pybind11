//
// libsemigroups_pybind11
// Copyright (C) 2025 James D. Mitchell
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

// libsemigroups headers
#include <libsemigroups/froidure-pin.hpp>
#include <libsemigroups/knuth-bendix.hpp>

#include <libsemigroups/detail/kbe.hpp>

// pybind11....
#include <pybind11/operators.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "kbe.hpp"   // for ElementStateful
#include "main.hpp"  // for init_kbe

namespace libsemigroups {
  namespace py = pybind11;

  template <typename Thing>
  void bind_kbe(py::module& m, std::string_view thing_name) {
    using Result = ElementStateful<FroidurePin<Thing>>;
    using Word   = typename FroidurePin<Thing>::element_type::native_word_type;

    py::class_<Result> thing(m, thing_name.data());

    thing.def("__repr__", [](Result const& self) {
      return fmt::format("\"{}\"", self.element.word());
    });
    thing.def("__str__",
              [](Result const& self) { return self.element.word(); });

    thing.def("word", [](Result const& self) { return self.element.word(); });

    thing.def("__mul__", [](Result const& self, Result const& other) {
      Result result;
      result.state_ptr = self.state_ptr;
      Product<typename Result::element_type>()(
          result.element, self.element, other.element, result.state_ptr, 0);
      return result;
    });

    thing.def("__eq__", [](Result const& self, Result const& other) {
      return self.element == other.element && self.state_ptr == other.state_ptr;
    });

    thing.def("__eq__", [](Result const& self, Word const& other) {
      return self.element.word() == other;
    });
    thing.def("__eq__", [](Word const& other, Result const& self) {
      return self.element.word() == other;
    });

    // This class does not have very many methods, maybe that's a good thing,
    // better to convert to a "word" and use that instead.
  }

  void init_kbe(py::module& m) {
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

    // LenLex
    using KBEStringLenLexTrie
        = detail::KBE<KnuthBendix<std::string, LenLexTrie>>;
    using KBEWordLenLexTrie  = detail::KBE<KnuthBendix<word_type, LenLexTrie>>;
    using KBEStringLenLexSet = detail::KBE<KnuthBendix<std::string, LenLexSet>>;
    using KBEWordLenLexSet   = detail::KBE<KnuthBendix<word_type, LenLexSet>>;

    bind_kbe<KBEStringLenLexTrie>(m, "KBEStringLenLexTrie");
    bind_kbe<KBEWordLenLexTrie>(m, "KBEWordLenLexTrie");
    bind_kbe<KBEStringLenLexSet>(m, "KBEStringLenLexSet");
    bind_kbe<KBEWordLenLexSet>(m, "KBEWordLenLexSet");

    // RPO
    using KBEStringRPOTrie = detail::KBE<KnuthBendix<std::string, RPOTrie>>;
    using KBEWordRPOTrie   = detail::KBE<KnuthBendix<word_type, RPOTrie>>;
    using KBEStringRPOSet  = detail::KBE<KnuthBendix<std::string, RPOSet>>;
    using KBEWordRPOSet    = detail::KBE<KnuthBendix<word_type, RPOSet>>;

    bind_kbe<KBEStringRPOTrie>(m, "KBEStringRPOTrie");
    bind_kbe<KBEWordRPOTrie>(m, "KBEWordRPOTrie");
    bind_kbe<KBEStringRPOSet>(m, "KBEStringRPOSet");
    bind_kbe<KBEWordRPOSet>(m, "KBEWordRPOSet");

    // RevRPO
    using KBEStringRevRPOTrie
        = detail::KBE<KnuthBendix<std::string, RevRPOTrie>>;
    using KBEWordRevRPOTrie  = detail::KBE<KnuthBendix<word_type, RevRPOTrie>>;
    using KBEStringRevRPOSet = detail::KBE<KnuthBendix<std::string, RevRPOSet>>;
    using KBEWordRevRPOSet   = detail::KBE<KnuthBendix<word_type, RevRPOSet>>;

    bind_kbe<KBEStringRevRPOTrie>(m, "KBEStringRevRPOTrie");
    bind_kbe<KBEWordRevRPOTrie>(m, "KBEWordRevRPOTrie");
    bind_kbe<KBEStringRevRPOSet>(m, "KBEStringRevRPOSet");
    bind_kbe<KBEWordRevRPOSet>(m, "KBEWordRevRPOSet");

    // LenWtLex
    using KBEStringLenWtLexTrie
        = detail::KBE<KnuthBendix<std::string, LenWtLexTrie>>;
    using KBEWordLenWtLexTrie
        = detail::KBE<KnuthBendix<word_type, LenWtLexTrie>>;
    using KBEStringLenWtLexSet
        = detail::KBE<KnuthBendix<std::string, LenWtLexSet>>;
    using KBEWordLenWtLexSet = detail::KBE<KnuthBendix<word_type, LenWtLexSet>>;

    bind_kbe<KBEStringLenWtLexTrie>(m, "KBEStringLenWtLexTrie");
    bind_kbe<KBEWordLenWtLexTrie>(m, "KBEWordLenWtLexTrie");
    bind_kbe<KBEStringLenWtLexSet>(m, "KBEStringLenWtLexSet");
    bind_kbe<KBEWordLenWtLexSet>(m, "KBEWordLenWtLexSet");

    // RevLenLex
    using KBEStringRevLenLexTrie
        = detail::KBE<KnuthBendix<std::string, RevLenLexTrie>>;
    using KBEWordRevLenLexTrie
        = detail::KBE<KnuthBendix<word_type, RevLenLexTrie>>;
    using KBEStringRevLenLexSet
        = detail::KBE<KnuthBendix<std::string, RevLenLexSet>>;
    using KBEWordRevLenLexSet
        = detail::KBE<KnuthBendix<word_type, RevLenLexSet>>;

    bind_kbe<KBEStringRevLenLexTrie>(m, "KBEStringRevLenLexTrie");
    bind_kbe<KBEWordRevLenLexTrie>(m, "KBEWordRevLenLexTrie");
    bind_kbe<KBEStringRevLenLexSet>(m, "KBEStringRevLenLexSet");
    bind_kbe<KBEWordRevLenLexSet>(m, "KBEWordRevLenLexSet");

    // RevLenWtLex
    using KBEStringRevLenWtLexTrie
        = detail::KBE<KnuthBendix<std::string, RevLenWtLexTrie>>;
    using KBEWordRevLenWtLexTrie
        = detail::KBE<KnuthBendix<word_type, RevLenWtLexTrie>>;
    using KBEStringRevLenWtLexSet
        = detail::KBE<KnuthBendix<std::string, RevLenWtLexSet>>;
    using KBEWordRevLenWtLexSet
        = detail::KBE<KnuthBendix<word_type, RevLenWtLexSet>>;

    bind_kbe<KBEStringRevLenWtLexTrie>(m, "KBEStringRevLenWtLexTrie");
    bind_kbe<KBEWordRevLenWtLexTrie>(m, "KBEWordRevLenWtLexTrie");
    bind_kbe<KBEStringRevLenWtLexSet>(m, "KBEStringRevLenWtLexSet");
    bind_kbe<KBEWordRevLenWtLexSet>(m, "KBEWordRevLenWtLexSet");

    // RevWr
    using KBEStringRevWrTrie = detail::KBE<KnuthBendix<std::string, RevWrTrie>>;
    using KBEWordRevWrTrie   = detail::KBE<KnuthBendix<word_type, RevWrTrie>>;
    using KBEStringRevWrSet  = detail::KBE<KnuthBendix<std::string, RevWrSet>>;
    using KBEWordRevWrSet    = detail::KBE<KnuthBendix<word_type, RevWrSet>>;

    bind_kbe<KBEStringRevWrTrie>(m, "KBEStringRevWrTrie");
    bind_kbe<KBEWordRevWrTrie>(m, "KBEWordRevWrTrie");
    bind_kbe<KBEStringRevWrSet>(m, "KBEStringRevWrSet");
    bind_kbe<KBEWordRevWrSet>(m, "KBEWordRevWrSet");

    // RevWtLenLex
    using KBEStringRevWtLenLexTrie
        = detail::KBE<KnuthBendix<std::string, RevWtLenLexTrie>>;
    using KBEWordRevWtLenLexTrie
        = detail::KBE<KnuthBendix<word_type, RevWtLenLexTrie>>;
    using KBEStringRevWtLenLexSet
        = detail::KBE<KnuthBendix<std::string, RevWtLenLexSet>>;
    using KBEWordRevWtLenLexSet
        = detail::KBE<KnuthBendix<word_type, RevWtLenLexSet>>;

    bind_kbe<KBEStringRevWtLenLexTrie>(m, "KBEStringRevWtLenLexTrie");
    bind_kbe<KBEWordRevWtLenLexTrie>(m, "KBEWordRevWtLenLexTrie");
    bind_kbe<KBEStringRevWtLenLexSet>(m, "KBEStringRevWtLenLexSet");
    bind_kbe<KBEWordRevWtLenLexSet>(m, "KBEWordRevWtLenLexSet");

    // Wr
    using KBEStringWrTrie = detail::KBE<KnuthBendix<std::string, WrTrie>>;
    using KBEWordWrTrie   = detail::KBE<KnuthBendix<word_type, WrTrie>>;
    using KBEStringWrSet  = detail::KBE<KnuthBendix<std::string, WrSet>>;
    using KBEWordWrSet    = detail::KBE<KnuthBendix<word_type, WrSet>>;

    bind_kbe<KBEStringWrTrie>(m, "KBEStringWrTrie");
    bind_kbe<KBEWordWrTrie>(m, "KBEWordWrTrie");
    bind_kbe<KBEStringWrSet>(m, "KBEStringWrSet");
    bind_kbe<KBEWordWrSet>(m, "KBEWordWrSet");

    // WtLenLex
    using KBEStringWtLenLexTrie
        = detail::KBE<KnuthBendix<std::string, WtLenLexTrie>>;
    using KBEWordWtLenLexTrie
        = detail::KBE<KnuthBendix<word_type, WtLenLexTrie>>;
    using KBEStringWtLenLexSet
        = detail::KBE<KnuthBendix<std::string, WtLenLexSet>>;
    using KBEWordWtLenLexSet = detail::KBE<KnuthBendix<word_type, WtLenLexSet>>;

    bind_kbe<KBEStringWtLenLexTrie>(m, "KBEStringWtLenLexTrie");
    bind_kbe<KBEWordWtLenLexTrie>(m, "KBEWordWtLenLexTrie");
    bind_kbe<KBEStringWtLenLexSet>(m, "KBEStringWtLenLexSet");
    bind_kbe<KBEWordWtLenLexSet>(m, "KBEWordWtLenLexSet");
  }
}  // namespace libsemigroups
