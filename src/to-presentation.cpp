//
// libsemigroups_pybind11
// Copyright (C) 2024 Joseph Edwards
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
#include <functional>  // for function
#include <pybind11/detail/common.h>
#include <string>  // for string, basic_string, oper...

#include <libsemigroups/cong.hpp>                // for Congruence
#include <libsemigroups/detail/multi-view.hpp>   // for MultiView
#include <libsemigroups/froidure-pin-base.hpp>   // for FroidurePinBase
#include <libsemigroups/kambites.hpp>            // for Kambites
#include <libsemigroups/knuth-bendix-class.hpp>  // for KnuthBendix
#include <libsemigroups/presentation.hpp>        // for Presentation
#include <libsemigroups/stephen.hpp>             // for Stephen
#include <libsemigroups/to-presentation.hpp>     // for to<Presentation>
#include <libsemigroups/todd-coxeter.hpp>        // for ToddCoxeter
#include <libsemigroups/types.hpp>               // for word_type

#include <pybind11/functional.h>
#include <pybind11/pybind11.h>  // for class_, init, module

#include "main.hpp"  // for init_present
#include "todd-coxeter-class.hpp"

namespace libsemigroups {
  namespace py = pybind11;
  namespace {
    template <typename InputWord, typename OutputWord>
    void bind_pres_to_pres(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(), [](Presentation<InputWord> const& p) {
        return to<Presentation<OutputWord>>(p);
      });
    }

    template <typename InputWord, typename OutputWord>
    void bind_pres_func_to_pres(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(),
            [](Presentation<InputWord> const&                        p,
               std::function<typename Presentation<OutputWord>::letter_type(
                   typename Presentation<InputWord>::letter_type)>&& f) {
              return to<Presentation<OutputWord>>(p, f);
            });
    }

    template <typename Word, typename Rewriter>
    void bind_kb_to_pres(py::module& m) {
      m.def("to_presentation", [](KnuthBendix<Word, Rewriter>& kb) {
        return to<Presentation>(kb);
      });
    }

    template <typename WordIn, typename WordOut, typename Rewriter>
    void bind_kb_to_pres_with_word(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(), [](KnuthBendix<WordIn, Rewriter>& kb) {
        return to<Presentation<WordOut>>(kb);
      });
    }

    template <typename Word>
    void bind_fp_to_pres(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(),
            [](FroidurePinBase& fp) { return to<Presentation<Word>>(fp); });
    }

    template <typename PresIn, typename WordOut>
    void bind_stephen_to_pres(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(),
            [](Stephen<PresIn>& s) { return to<Presentation<WordOut>>(s); });
    }

    ////////////////////////////////////////////////////////////////////////////
    // For when WordIn == WordOut (return reference)
    ////////////////////////////////////////////////////////////////////////////

    template <typename Word>
    void bind_kambites_to_pres_same_word(py::module&        m,
                                         std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(
          fn_name.c_str(),
          [](Kambites<Word>& k) -> Presentation<Word> const& {
            return to<Presentation<Word>>(k);
          },
          py::return_value_policy::reference_internal);
    }

    template <typename Word>
    void bind_congruence_to_pres_same_word(py::module&        m,
                                           std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(
          fn_name.c_str(),
          [](Congruence<Word>& c) -> Presentation<Word> const& {
            return to<Presentation<Word>>(c);
          },
          py::return_value_policy::reference_internal);
    }

    template <typename Word>
    void bind_todd_coxeter_to_pres_same_word(py::module&        m,
                                             std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(),
            [](ToddCoxeter<Word>& tc) -> Presentation<Word> const& {
              return to<Presentation<Word>>(tc);
            });
    }

    ////////////////////////////////////////////////////////////////////////////
    // For when WordIn != WordOut (return value)
    ////////////////////////////////////////////////////////////////////////////

    template <typename WordIn, typename WordOut>
    void bind_kambites_to_pres_diff_word(py::module&        m,
                                         std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(),
            [](Kambites<WordIn>& k) { return to<Presentation<WordOut>>(k); });
    }

    template <typename WordIn, typename WordOut>
    void bind_congruence_to_pres_diff_word(py::module&        m,
                                           std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(),
            [](Congruence<WordIn>& c) { return to<Presentation<WordOut>>(c); });
    }

    template <typename WordIn, typename WordOut>
    void bind_todd_coxeter_to_pres_diff_word(py::module&        m,
                                             std::string const& name) {
      std::string fn_name = std::string("to_presentation_") + name;
      m.def(fn_name.c_str(), [](ToddCoxeter<WordIn>& tc) {
        return to<Presentation<WordOut>>(tc);
      });
    }

    ////////////////////////////////////////////////////////////////////////////
    // For InversePresentation
    ////////////////////////////////////////////////////////////////////////////

    template <typename Word>
    void bind_pres_to_inv_pres(py::module& m) {
      m.def("to_inverse_presentation", [](Presentation<Word> const& p) {
        return to<InversePresentation>(p);
      });
    }

    template <typename InputWord, typename OutputWord>
    void bind_inv_pres_to_inv_pres(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_inverse_presentation_") + name;
      m.def(fn_name.c_str(), [](InversePresentation<InputWord> const& ip) {
        return to<InversePresentation<OutputWord>>(ip);
      });
    }

    template <typename InputWord, typename OutputWord>
    void bind_inv_pres_func_to_inv_pres(py::module&        m,
                                        std::string const& name) {
      std::string fn_name = std::string("to_inverse_presentation_") + name;
      m.def(fn_name.c_str(),
            [](InversePresentation<InputWord> const& ip,
               std::function<
                   typename InversePresentation<OutputWord>::letter_type(
                       typename InversePresentation<InputWord>::letter_type)>&&
                   f) { return to<InversePresentation<OutputWord>>(ip, f); });
    }

  }  // namespace

  void init_to_present(py::module& m) {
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

    ////////////////////////////////////////////////////////////////////////////
    // to<Presentation>
    ////////////////////////////////////////////////////////////////////////////

    // From Presentation
    bind_pres_to_pres<std::string, word_type>(m, "word");
    bind_pres_to_pres<word_type, word_type>(m, "word");
    bind_pres_to_pres<word_type, std::string>(m, "string");
    bind_pres_to_pres<std::string, std::string>(m, "string");

    // From Presentation + function
    bind_pres_func_to_pres<std::string, word_type>(m, "word");
    bind_pres_func_to_pres<word_type, word_type>(m, "word");
    bind_pres_func_to_pres<word_type, std::string>(m, "string");
    bind_pres_func_to_pres<std::string, std::string>(m, "string");

    // From KnuthBendix
    bind_kb_to_pres<std::string, LenLexSet>(m);
    bind_kb_to_pres<std::string, LenLexTrie>(m);
    bind_kb_to_pres<word_type, LenLexSet>(m);
    bind_kb_to_pres<word_type, LenLexTrie>(m);

    bind_kb_to_pres_with_word<std::string, std::string, LenLexSet>(m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, LenLexTrie>(m,
                                                                    "string");
    bind_kb_to_pres_with_word<word_type, std::string, LenLexSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, LenLexTrie>(m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, LenLexSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, LenLexTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, LenLexSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, LenLexTrie>(m, "word");

    bind_kb_to_pres<std::string, RPOSet>(m);
    bind_kb_to_pres<std::string, RPOTrie>(m);
    bind_kb_to_pres<word_type, RPOSet>(m);
    bind_kb_to_pres<word_type, RPOTrie>(m);

    bind_kb_to_pres<std::string, RevRPOSet>(m);
    bind_kb_to_pres<std::string, RevRPOTrie>(m);
    bind_kb_to_pres<word_type, RevRPOSet>(m);
    bind_kb_to_pres<word_type, RevRPOTrie>(m);

    bind_kb_to_pres<std::string, LenWtLexSet>(m);
    bind_kb_to_pres<std::string, LenWtLexTrie>(m);
    bind_kb_to_pres<word_type, LenWtLexSet>(m);
    bind_kb_to_pres<word_type, LenWtLexTrie>(m);

    bind_kb_to_pres<std::string, RevLenLexSet>(m);
    bind_kb_to_pres<std::string, RevLenLexTrie>(m);
    bind_kb_to_pres<word_type, RevLenLexSet>(m);
    bind_kb_to_pres<word_type, RevLenLexTrie>(m);

    bind_kb_to_pres<std::string, RevLenWtLexSet>(m);
    bind_kb_to_pres<std::string, RevLenWtLexTrie>(m);
    bind_kb_to_pres<word_type, RevLenWtLexSet>(m);
    bind_kb_to_pres<word_type, RevLenWtLexTrie>(m);

    bind_kb_to_pres<std::string, RevWrSet>(m);
    bind_kb_to_pres<std::string, RevWrTrie>(m);
    bind_kb_to_pres<word_type, RevWrSet>(m);
    bind_kb_to_pres<word_type, RevWrTrie>(m);

    bind_kb_to_pres<std::string, RevWtLenLexSet>(m);
    bind_kb_to_pres<std::string, RevWtLenLexTrie>(m);
    bind_kb_to_pres<word_type, RevWtLenLexSet>(m);
    bind_kb_to_pres<word_type, RevWtLenLexTrie>(m);

    bind_kb_to_pres<std::string, WrSet>(m);
    bind_kb_to_pres<std::string, WrTrie>(m);
    bind_kb_to_pres<word_type, WrSet>(m);
    bind_kb_to_pres<word_type, WrTrie>(m);

    bind_kb_to_pres<std::string, WtLenLexSet>(m);
    bind_kb_to_pres<std::string, WtLenLexTrie>(m);
    bind_kb_to_pres<word_type, WtLenLexSet>(m);
    bind_kb_to_pres<word_type, WtLenLexTrie>(m);

    bind_kb_to_pres_with_word<std::string, std::string, RPOSet>(m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, RPOTrie>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RPOSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RPOTrie>(m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, RPOSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, RPOTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RPOSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RPOTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, RevRPOSet>(m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, RevRPOTrie>(m,
                                                                    "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevRPOSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevRPOTrie>(m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, RevRPOSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, RevRPOTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevRPOSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevRPOTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, LenWtLexSet>(m,
                                                                     "string");
    bind_kb_to_pres_with_word<std::string, std::string, LenWtLexTrie>(m,
                                                                      "string");
    bind_kb_to_pres_with_word<word_type, std::string, LenWtLexSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, LenWtLexTrie>(m,
                                                                    "string");
    bind_kb_to_pres_with_word<std::string, word_type, LenWtLexSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, LenWtLexTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, LenWtLexSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, LenWtLexTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, RevLenLexSet>(m,
                                                                      "string");
    bind_kb_to_pres_with_word<std::string, std::string, RevLenLexTrie>(
        m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevLenLexSet>(m,
                                                                    "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevLenLexTrie>(m,
                                                                     "string");
    bind_kb_to_pres_with_word<std::string, word_type, RevLenLexSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, RevLenLexTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevLenLexSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevLenLexTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, RevLenWtLexSet>(
        m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, RevLenWtLexTrie>(
        m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevLenWtLexSet>(m,
                                                                      "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevLenWtLexTrie>(
        m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, RevLenWtLexSet>(m,
                                                                      "word");
    bind_kb_to_pres_with_word<std::string, word_type, RevLenWtLexTrie>(m,
                                                                       "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevLenWtLexSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevLenWtLexTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, RevWrSet>(m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, RevWrTrie>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevWrSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevWrTrie>(m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, RevWrSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, RevWrTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevWrSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevWrTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, RevWtLenLexSet>(
        m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, RevWtLenLexTrie>(
        m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevWtLenLexSet>(m,
                                                                      "string");
    bind_kb_to_pres_with_word<word_type, std::string, RevWtLenLexTrie>(
        m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, RevWtLenLexSet>(m,
                                                                      "word");
    bind_kb_to_pres_with_word<std::string, word_type, RevWtLenLexTrie>(m,
                                                                       "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevWtLenLexSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, RevWtLenLexTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, WrSet>(m, "string");
    bind_kb_to_pres_with_word<std::string, std::string, WrTrie>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, WrSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, WrTrie>(m, "string");
    bind_kb_to_pres_with_word<std::string, word_type, WrSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, WrTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, WrSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, WrTrie>(m, "word");

    bind_kb_to_pres_with_word<std::string, std::string, WtLenLexSet>(m,
                                                                     "string");
    bind_kb_to_pres_with_word<std::string, std::string, WtLenLexTrie>(m,
                                                                      "string");
    bind_kb_to_pres_with_word<word_type, std::string, WtLenLexSet>(m, "string");
    bind_kb_to_pres_with_word<word_type, std::string, WtLenLexTrie>(m,
                                                                    "string");
    bind_kb_to_pres_with_word<std::string, word_type, WtLenLexSet>(m, "word");
    bind_kb_to_pres_with_word<std::string, word_type, WtLenLexTrie>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, WtLenLexSet>(m, "word");
    bind_kb_to_pres_with_word<word_type, word_type, WtLenLexTrie>(m, "word");

    // From FroidurePin
    bind_fp_to_pres<std::string>(m, "string");
    bind_fp_to_pres<word_type>(m, "word");

    // From Kambites
    bind_kambites_to_pres_same_word<std::string>(m, "string");
    bind_kambites_to_pres_same_word<word_type>(m, "word");
    bind_kambites_to_pres_diff_word<std::string, word_type>(m, "word");
    bind_kambites_to_pres_diff_word<word_type, std::string>(m, "string");
    bind_kambites_to_pres_diff_word<detail::MultiView<std::string>, word_type>(
        m, "word");
    bind_kambites_to_pres_diff_word<detail::MultiView<std::string>,
                                    std::string>(m, "string");

    // From Congruence
    bind_congruence_to_pres_same_word<std::string>(m, "string");
    bind_congruence_to_pres_same_word<word_type>(m, "word");
    bind_congruence_to_pres_diff_word<word_type, std::string>(m, "string");
    bind_congruence_to_pres_diff_word<std::string, word_type>(m, "word");

    // From Stephen
    bind_stephen_to_pres<Presentation<word_type>, word_type>(m, "word");
    bind_stephen_to_pres<Presentation<word_type>, std::string>(m, "string");
    bind_stephen_to_pres<InversePresentation<word_type>, word_type>(m, "word");
    bind_stephen_to_pres<InversePresentation<word_type>, std::string>(m,
                                                                      "string");

    // From ToddCoxeter
    bind_todd_coxeter_to_pres_same_word<std::string>(m, "string");
    bind_todd_coxeter_to_pres_same_word<word_type>(m, "word");
    bind_todd_coxeter_to_pres_diff_word<word_type, std::string>(m, "string");
    bind_todd_coxeter_to_pres_diff_word<std::string, word_type>(m, "word");

    ////////////////////////////////////////////////////////////////////////////
    // to<InversePresentation>
    ////////////////////////////////////////////////////////////////////////////

    // From Presentation
    bind_pres_to_inv_pres<std::string>(m);
    bind_pres_to_inv_pres<word_type>(m);

    // From InversePresentation
    bind_inv_pres_to_inv_pres<std::string, word_type>(m, "word");
    bind_inv_pres_to_inv_pres<word_type, word_type>(m, "word");
    bind_inv_pres_to_inv_pres<word_type, std::string>(m, "string");
    bind_inv_pres_to_inv_pres<std::string, std::string>(m, "string");

    // From InversePresentation + function
    bind_inv_pres_func_to_inv_pres<std::string, word_type>(m, "word");
    bind_inv_pres_func_to_inv_pres<word_type, word_type>(m, "word");
    bind_inv_pres_func_to_inv_pres<word_type, std::string>(m, "string");
    bind_inv_pres_func_to_inv_pres<std::string, std::string>(m, "string");
  }

}  // namespace libsemigroups
