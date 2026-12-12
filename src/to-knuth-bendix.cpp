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

// C++ std headers
#include <cstddef>
#include <string>  // for string
#include <type_traits>
#include <utility>
#include <vector>

// libsemigroups headers
#include <libsemigroups/froidure-pin-base.hpp>   // for FroidurePinBase
#include <libsemigroups/knuth-bendix-class.hpp>  // for KnuthBendix
#include <libsemigroups/to-knuth-bendix.hpp>     // for to<KnuthBendix>
#include <libsemigroups/to-presentation.hpp>
#include <libsemigroups/todd-coxeter-class.hpp>  // for ToddCoxeter
#include <libsemigroups/types.hpp>               // for word_type

#include <libsemigroups/detail/rewriting-system.hpp>  // for detail::LenLexTrie

// pybind11....
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "cong-common.hpp"  // for validate_knuth_bendix_order
#include "main.hpp"         // for init_to_knuth_bendix

namespace libsemigroups {
  namespace py = pybind11;
  namespace {
    template <typename Word, typename Rewriter>
    void bind_froidure_pin_to_knuth_bendix(py::module&        m,
                                           std::string const& name) {
      std::string fn_name = std::string("to_knuth_bendix_") + name;
      using Order         = typename Rewriter::reduction_order;
      if constexpr (std::is_constructible_v<Order, std::vector<size_t>>) {
        m.def(fn_name.c_str(),
              [](congruence_kind            knd,
                 FroidurePinBase&           fp,
                 std::vector<size_t> const& values) {
                auto p = to<Presentation<Word>>(fp);
                validate_knuth_bendix_order<Order>(
                    knd, p.alphabet_v4().size(), values.size());
                return KnuthBendix<Word, Rewriter>(knd, std::move(p), values);
              });
      } else {
        m.def(fn_name.c_str(), [](congruence_kind knd, FroidurePinBase& fp) {
          return to<KnuthBendix<Word, Rewriter>>(knd, fp);
        });
      }
    }

    template <typename Word, typename Rewriter>
    void bind_todd_coxeter_to_knuth_bendix(py::module&        m,
                                           std::string const& name) {
      std::string fn_name = std::string("to_knuth_bendix_") + name;
      using Order         = typename Rewriter::reduction_order;
      if constexpr (std::is_constructible_v<Order, std::vector<size_t>>) {
        m.def(fn_name.c_str(),
              [](congruence_kind            knd,
                 ToddCoxeter<Word>&         tc,
                 std::vector<size_t> const& values) {
                auto const& p = tc.presentation();
                validate_knuth_bendix_order<Order>(
                    knd, p.alphabet_v4().size(), values.size());
                return KnuthBendix<Word, Rewriter>(knd, p, values);
              });
      } else {
        m.def(fn_name.c_str(), [](congruence_kind knd, ToddCoxeter<Word>& tc) {
          return to<KnuthBendix<Word, Rewriter>>(knd, tc);
        });
      }
    }

    template <typename Word>
    void bind_todd_coxeter_to_knuth_bendix_default(py::module& m) {
      m.def("to_knuth_bendix", [](congruence_kind knd, ToddCoxeter<Word>& tc) {
        return to<KnuthBendix>(knd, tc);
      });
    }
  }  // namespace

  void init_to_knuth_bendix(py::module& m) {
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

    // FroidurePin
    bind_froidure_pin_to_knuth_bendix<std::string, LenLexSet>(
        m, "string_LenLexSet");
    bind_froidure_pin_to_knuth_bendix<std::string, LenLexTrie>(
        m, "string_LenLexTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, LenLexSet>(m,
                                                            "word_LenLexSet");
    bind_froidure_pin_to_knuth_bendix<word_type, LenLexTrie>(m,
                                                             "word_LenLexTrie");
    bind_froidure_pin_to_knuth_bendix<std::string, RPOSet>(m, "string_RPOSet");
    bind_froidure_pin_to_knuth_bendix<std::string, RPOTrie>(m,
                                                            "string_RPOTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, RPOSet>(m, "word_RPOSet");
    bind_froidure_pin_to_knuth_bendix<word_type, RPOTrie>(m, "word_RPOTrie");
    bind_froidure_pin_to_knuth_bendix<std::string, RevRPOSet>(
        m, "string_RevRPOSet");
    bind_froidure_pin_to_knuth_bendix<std::string, RevRPOTrie>(
        m, "string_RevRPOTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, RevRPOSet>(m,
                                                            "word_RevRPOSet");
    bind_froidure_pin_to_knuth_bendix<word_type, RevRPOTrie>(m,
                                                             "word_RevRPOTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, LenWtLexSet>(
        m, "string_LenWtLexSet");
    bind_froidure_pin_to_knuth_bendix<std::string, LenWtLexTrie>(
        m, "string_LenWtLexTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, LenWtLexSet>(
        m, "word_LenWtLexSet");
    bind_froidure_pin_to_knuth_bendix<word_type, LenWtLexTrie>(
        m, "word_LenWtLexTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, RevLenLexSet>(
        m, "string_RevLenLexSet");
    bind_froidure_pin_to_knuth_bendix<std::string, RevLenLexTrie>(
        m, "string_RevLenLexTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, RevLenLexSet>(
        m, "word_RevLenLexSet");
    bind_froidure_pin_to_knuth_bendix<word_type, RevLenLexTrie>(
        m, "word_RevLenLexTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, RevLenWtLexSet>(
        m, "string_RevLenWtLexSet");
    bind_froidure_pin_to_knuth_bendix<std::string, RevLenWtLexTrie>(
        m, "string_RevLenWtLexTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, RevLenWtLexSet>(
        m, "word_RevLenWtLexSet");
    bind_froidure_pin_to_knuth_bendix<word_type, RevLenWtLexTrie>(
        m, "word_RevLenWtLexTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, RevWrSet>(m,
                                                             "string_RevWrSet");
    bind_froidure_pin_to_knuth_bendix<std::string, RevWrTrie>(
        m, "string_RevWrTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, RevWrSet>(m, "word_RevWrSet");
    bind_froidure_pin_to_knuth_bendix<word_type, RevWrTrie>(m,
                                                            "word_RevWrTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, RevWtLenLexSet>(
        m, "string_RevWtLenLexSet");
    bind_froidure_pin_to_knuth_bendix<std::string, RevWtLenLexTrie>(
        m, "string_RevWtLenLexTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, RevWtLenLexSet>(
        m, "word_RevWtLenLexSet");
    bind_froidure_pin_to_knuth_bendix<word_type, RevWtLenLexTrie>(
        m, "word_RevWtLenLexTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, WrSet>(m, "string_WrSet");
    bind_froidure_pin_to_knuth_bendix<std::string, WrTrie>(m, "string_WrTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, WrSet>(m, "word_WrSet");
    bind_froidure_pin_to_knuth_bendix<word_type, WrTrie>(m, "word_WrTrie");

    bind_froidure_pin_to_knuth_bendix<std::string, WtLenLexSet>(
        m, "string_WtLenLexSet");
    bind_froidure_pin_to_knuth_bendix<std::string, WtLenLexTrie>(
        m, "string_WtLenLexTrie");
    bind_froidure_pin_to_knuth_bendix<word_type, WtLenLexSet>(
        m, "word_WtLenLexSet");
    bind_froidure_pin_to_knuth_bendix<word_type, WtLenLexTrie>(
        m, "word_WtLenLexTrie");

    // ToddCoxeter + rewriter
    bind_todd_coxeter_to_knuth_bendix<std::string, LenLexSet>(m, "LenLexSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, LenLexSet>(m, "LenLexSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, LenLexTrie>(m, "LenLexTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, LenLexTrie>(m, "LenLexTrie");
    bind_todd_coxeter_to_knuth_bendix<std::string, RPOSet>(m, "RPOSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, RPOSet>(m, "RPOSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, RPOTrie>(m, "RPOTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, RPOTrie>(m, "RPOTrie");
    bind_todd_coxeter_to_knuth_bendix<std::string, RevRPOSet>(m, "RevRPOSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevRPOSet>(m, "RevRPOSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, RevRPOTrie>(m, "RevRPOTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevRPOTrie>(m, "RevRPOTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, LenWtLexSet>(m,
                                                                "LenWtLexSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, LenWtLexSet>(m, "LenWtLexSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, LenWtLexTrie>(
        m, "LenWtLexTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, LenWtLexTrie>(m,
                                                               "LenWtLexTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, RevLenLexSet>(
        m, "RevLenLexSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevLenLexSet>(m,
                                                               "RevLenLexSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, RevLenLexTrie>(
        m, "RevLenLexTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevLenLexTrie>(
        m, "RevLenLexTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, RevLenWtLexSet>(
        m, "RevLenWtLexSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevLenWtLexSet>(
        m, "RevLenWtLexSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, RevLenWtLexTrie>(
        m, "RevLenWtLexTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevLenWtLexTrie>(
        m, "RevLenWtLexTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, RevWrSet>(m, "RevWrSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevWrSet>(m, "RevWrSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, RevWrTrie>(m, "RevWrTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevWrTrie>(m, "RevWrTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, RevWtLenLexSet>(
        m, "RevWtLenLexSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevWtLenLexSet>(
        m, "RevWtLenLexSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, RevWtLenLexTrie>(
        m, "RevWtLenLexTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, RevWtLenLexTrie>(
        m, "RevWtLenLexTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, WrSet>(m, "WrSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, WrSet>(m, "WrSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, WrTrie>(m, "WrTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, WrTrie>(m, "WrTrie");

    bind_todd_coxeter_to_knuth_bendix<std::string, WtLenLexSet>(m,
                                                                "WtLenLexSet");
    bind_todd_coxeter_to_knuth_bendix<word_type, WtLenLexSet>(m, "WtLenLexSet");
    bind_todd_coxeter_to_knuth_bendix<std::string, WtLenLexTrie>(
        m, "WtLenLexTrie");
    bind_todd_coxeter_to_knuth_bendix<word_type, WtLenLexTrie>(m,
                                                               "WtLenLexTrie");

    // ToddCoxeter
    bind_todd_coxeter_to_knuth_bendix_default<std::string>(m);
    bind_todd_coxeter_to_knuth_bendix_default<word_type>(m);
  }
}  // namespace libsemigroups
