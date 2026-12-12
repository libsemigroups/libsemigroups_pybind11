//
// libsemigroups_pybind11
// Copyright (C) 2025 Joseph Edwards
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

// C std headers
#include <cstdint>  // for unint32_t

// C++ std headers
#include <string>  // for string

// libsemigroups headers
#include <libsemigroups/froidure-pin-base.hpp>   // for FroidurePinBase
#include <libsemigroups/knuth-bendix-class.hpp>  // for KnuthBendix
#include <libsemigroups/to-todd-coxeter.hpp>     // for to-todd-coxeter
#include <libsemigroups/todd-coxeter-class.hpp>  // for ToddCoxeter
#include <libsemigroups/types.hpp>               // for congruence_kind
#include <libsemigroups/word-graph.hpp>          // for WordGraph

// pybind11....
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "main.hpp"  // for init_froidure_pin

namespace libsemigroups {
  namespace py = pybind11;

  namespace {
    template <typename Word, typename Rewriter>
    void bind_to_todd_coxeter_kb(py::module& m) {
      m.def("to_todd_coxeter",
            [](congruence_kind knd, KnuthBendix<Word, Rewriter>& kb) {
              return to<ToddCoxeter>(knd, kb);
            });
    }
  }  // namespace

  void init_to_todd_coxeter(py::module& m) {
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

    // KnuthBendix
    bind_to_todd_coxeter_kb<std::string, LenLexSet>(m);
    bind_to_todd_coxeter_kb<std::string, LenLexTrie>(m);
    bind_to_todd_coxeter_kb<word_type, LenLexSet>(m);
    bind_to_todd_coxeter_kb<word_type, LenLexTrie>(m);

    bind_to_todd_coxeter_kb<std::string, RPOSet>(m);
    bind_to_todd_coxeter_kb<std::string, RPOTrie>(m);
    bind_to_todd_coxeter_kb<word_type, RPOSet>(m);
    bind_to_todd_coxeter_kb<word_type, RPOTrie>(m);

    bind_to_todd_coxeter_kb<std::string, RevRPOSet>(m);
    bind_to_todd_coxeter_kb<std::string, RevRPOTrie>(m);
    bind_to_todd_coxeter_kb<word_type, RevRPOSet>(m);
    bind_to_todd_coxeter_kb<word_type, RevRPOTrie>(m);

    bind_to_todd_coxeter_kb<std::string, LenWtLexSet>(m);
    bind_to_todd_coxeter_kb<std::string, LenWtLexTrie>(m);
    bind_to_todd_coxeter_kb<word_type, LenWtLexSet>(m);
    bind_to_todd_coxeter_kb<word_type, LenWtLexTrie>(m);

    bind_to_todd_coxeter_kb<std::string, RevLenLexSet>(m);
    bind_to_todd_coxeter_kb<std::string, RevLenLexTrie>(m);
    bind_to_todd_coxeter_kb<word_type, RevLenLexSet>(m);
    bind_to_todd_coxeter_kb<word_type, RevLenLexTrie>(m);

    bind_to_todd_coxeter_kb<std::string, RevLenWtLexSet>(m);
    bind_to_todd_coxeter_kb<std::string, RevLenWtLexTrie>(m);
    bind_to_todd_coxeter_kb<word_type, RevLenWtLexSet>(m);
    bind_to_todd_coxeter_kb<word_type, RevLenWtLexTrie>(m);

    bind_to_todd_coxeter_kb<std::string, RevWrSet>(m);
    bind_to_todd_coxeter_kb<std::string, RevWrTrie>(m);
    bind_to_todd_coxeter_kb<word_type, RevWrSet>(m);
    bind_to_todd_coxeter_kb<word_type, RevWrTrie>(m);

    bind_to_todd_coxeter_kb<std::string, RevWtLenLexSet>(m);
    bind_to_todd_coxeter_kb<std::string, RevWtLenLexTrie>(m);
    bind_to_todd_coxeter_kb<word_type, RevWtLenLexSet>(m);
    bind_to_todd_coxeter_kb<word_type, RevWtLenLexTrie>(m);

    bind_to_todd_coxeter_kb<std::string, WrSet>(m);
    bind_to_todd_coxeter_kb<std::string, WrTrie>(m);
    bind_to_todd_coxeter_kb<word_type, WrSet>(m);
    bind_to_todd_coxeter_kb<word_type, WrTrie>(m);

    bind_to_todd_coxeter_kb<std::string, WtLenLexSet>(m);
    bind_to_todd_coxeter_kb<std::string, WtLenLexTrie>(m);
    bind_to_todd_coxeter_kb<word_type, WtLenLexSet>(m);
    bind_to_todd_coxeter_kb<word_type, WtLenLexTrie>(m);

    // WordGraph
    m.def("to_todd_coxeter_word",
          [](congruence_kind            knd,
             FroidurePinBase&           fpb,
             WordGraph<uint32_t> const& wg) {
            return to<ToddCoxeter<word_type>>(knd, fpb, wg);
          });
    m.def("to_todd_coxeter_string",
          [](congruence_kind            knd,
             FroidurePinBase&           fpb,
             WordGraph<uint32_t> const& wg) {
            return to<ToddCoxeter<std::string>>(knd, fpb, wg);
          });
  }

}  // namespace libsemigroups
