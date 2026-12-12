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
#include <cstddef>  // for size_t
#include <cstdint>  // for uint32_t

// C++ std headers
#include <string>  // for string

// libsemigroups headers
#include <libsemigroups/cong-class.hpp>          // for Congruence
#include <libsemigroups/froidure-pin.hpp>        // for FroidurePin
#include <libsemigroups/kambites-class.hpp>      // for Kambites
#include <libsemigroups/knuth-bendix-class.hpp>  // for KnuthBendix
#include <libsemigroups/to-froidure-pin.hpp>     // for to<FroidurePin>
#include <libsemigroups/todd-coxeter-class.hpp>  // for ToddCoxeter
#include <libsemigroups/transf.hpp>              // for Transf
#include <libsemigroups/types.hpp>               // for word_type
#include <libsemigroups/word-graph.hpp>          // for WordGraph

// pybind11....
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "main.hpp"  // for init_froidure_pin

namespace libsemigroups {
  namespace py = pybind11;
  namespace {
    template <typename InputType>
    void bind_to_froidure_pin(py::module& m) {
      m.def("to_froidure_pin",
            [](InputType& input) { return to<FroidurePin>(input); });
    }
  }  // namespace

  void init_to_froidure_pin(py::module& m) {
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

    // Congruence
    bind_to_froidure_pin<Congruence<std::string>>(m);
    bind_to_froidure_pin<Congruence<word_type>>(m);

    // Kambites
    bind_to_froidure_pin<Kambites<std::string>>(m);
    bind_to_froidure_pin<Kambites<detail::MultiView<std::string>>>(m);
    bind_to_froidure_pin<Kambites<word_type>>(m);

    // KnuthBendix
    bind_to_froidure_pin<KnuthBendix<std::string, LenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, LenLexTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, LenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, LenLexTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, RPOSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, RPOTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RPOSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RPOTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, RevRPOSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, RevRPOTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevRPOSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevRPOTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, LenWtLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, LenWtLexTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, LenWtLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, LenWtLexTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, RevLenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, RevLenLexTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevLenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevLenLexTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, RevLenWtLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, RevLenWtLexTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevLenWtLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevLenWtLexTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, RevWrSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, RevWrTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevWrSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevWrTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, RevWtLenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, RevWtLenLexTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevWtLenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, RevWtLenLexTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, WrSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, WrTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, WrSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, WrTrie>>(m);

    bind_to_froidure_pin<KnuthBendix<std::string, WtLenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<std::string, WtLenLexTrie>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, WtLenLexSet>>(m);
    bind_to_froidure_pin<KnuthBendix<word_type, WtLenLexTrie>>(m);

    // ToddCoxeter
    bind_to_froidure_pin<ToddCoxeter<std::string>>(m);
    bind_to_froidure_pin<ToddCoxeter<word_type>>(m);

    // WordGraph
    m.def("to_froidure_pin", [](WordGraph<uint32_t> const& input) {
      return to<FroidurePin<Transf<0, uint32_t>>>(input);
    });
    m.def("to_froidure_pin",
          [](WordGraph<uint32_t> const& input, size_t first, size_t last) {
            return to<FroidurePin<Transf<0, uint32_t>>>(input, first, last);
          });
  }

}  // namespace libsemigroups
