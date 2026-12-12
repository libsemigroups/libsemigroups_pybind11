//
// libsemigroups_pybind11
// Copyright (C) 2024 James D. Mitchell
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

#include "cong-common.hpp"  // for doc

// C++ stl headers....
#include <memory>  // for make_unique
#include <string_view>
#include <type_traits>
#include <vector>

// libsemigroups headers
#include <libsemigroups/cong.hpp>
#include <libsemigroups/kambites.hpp>
#include <libsemigroups/knuth-bendix.hpp>
#include <libsemigroups/todd-coxeter.hpp>
#include <libsemigroups/types.hpp>

#include <libsemigroups/detail/cong-common-class.hpp>

// pybind11....
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "constants.hpp"
#include "main.hpp"  // for init_detail_cong_common

namespace libsemigroups {
  namespace py = pybind11;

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

  template <typename Thing>
  using MultiView = detail::MultiView<Thing>;

  // Alias required because macros don't play well with commas.
  using KnuthBendixStringLenLexTrie = KnuthBendix<std::string, LenLexTrie>;
  using KnuthBendixStringLenLexSet  = KnuthBendix<std::string, LenLexSet>;
  using KnuthBendixWordLenLexTrie   = KnuthBendix<word_type, LenLexTrie>;
  using KnuthBendixWordLenLexSet    = KnuthBendix<word_type, LenLexSet>;

  using KnuthBendixStringRPOTrie = KnuthBendix<std::string, RPOTrie>;
  using KnuthBendixStringRPOSet  = KnuthBendix<std::string, RPOSet>;
  using KnuthBendixWordRPOTrie   = KnuthBendix<word_type, RPOTrie>;
  using KnuthBendixWordRPOSet    = KnuthBendix<word_type, RPOSet>;

  using KnuthBendixStringRevRPOTrie = KnuthBendix<std::string, RevRPOTrie>;
  using KnuthBendixStringRevRPOSet  = KnuthBendix<std::string, RevRPOSet>;
  using KnuthBendixWordRevRPOTrie   = KnuthBendix<word_type, RevRPOTrie>;
  using KnuthBendixWordRevRPOSet    = KnuthBendix<word_type, RevRPOSet>;

  using KnuthBendixStringLenWtLexTrie = KnuthBendix<std::string, LenWtLexTrie>;
  using KnuthBendixStringLenWtLexSet  = KnuthBendix<std::string, LenWtLexSet>;
  using KnuthBendixWordLenWtLexTrie   = KnuthBendix<word_type, LenWtLexTrie>;
  using KnuthBendixWordLenWtLexSet    = KnuthBendix<word_type, LenWtLexSet>;

  using KnuthBendixStringRevLenLexTrie
      = KnuthBendix<std::string, RevLenLexTrie>;
  using KnuthBendixStringRevLenLexSet = KnuthBendix<std::string, RevLenLexSet>;
  using KnuthBendixWordRevLenLexTrie  = KnuthBendix<word_type, RevLenLexTrie>;
  using KnuthBendixWordRevLenLexSet   = KnuthBendix<word_type, RevLenLexSet>;

  using KnuthBendixStringRevLenWtLexTrie
      = KnuthBendix<std::string, RevLenWtLexTrie>;
  using KnuthBendixStringRevLenWtLexSet
      = KnuthBendix<std::string, RevLenWtLexSet>;
  using KnuthBendixWordRevLenWtLexTrie
      = KnuthBendix<word_type, RevLenWtLexTrie>;
  using KnuthBendixWordRevLenWtLexSet = KnuthBendix<word_type, RevLenWtLexSet>;

  using KnuthBendixStringRevWrTrie = KnuthBendix<std::string, RevWrTrie>;
  using KnuthBendixStringRevWrSet  = KnuthBendix<std::string, RevWrSet>;
  using KnuthBendixWordRevWrTrie   = KnuthBendix<word_type, RevWrTrie>;
  using KnuthBendixWordRevWrSet    = KnuthBendix<word_type, RevWrSet>;

  using KnuthBendixStringRevWtLenLexTrie
      = KnuthBendix<std::string, RevWtLenLexTrie>;
  using KnuthBendixStringRevWtLenLexSet
      = KnuthBendix<std::string, RevWtLenLexSet>;
  using KnuthBendixWordRevWtLenLexTrie
      = KnuthBendix<word_type, RevWtLenLexTrie>;
  using KnuthBendixWordRevWtLenLexSet = KnuthBendix<word_type, RevWtLenLexSet>;

  using KnuthBendixStringWrTrie = KnuthBendix<std::string, WrTrie>;
  using KnuthBendixStringWrSet  = KnuthBendix<std::string, WrSet>;
  using KnuthBendixWordWrTrie   = KnuthBendix<word_type, WrTrie>;
  using KnuthBendixWordWrSet    = KnuthBendix<word_type, WrSet>;

  using KnuthBendixStringWtLenLexTrie = KnuthBendix<std::string, WtLenLexTrie>;
  using KnuthBendixStringWtLenLexSet  = KnuthBendix<std::string, WtLenLexSet>;
  using KnuthBendixWordWtLenLexTrie   = KnuthBendix<word_type, WtLenLexTrie>;
  using KnuthBendixWordWtLenLexSet    = KnuthBendix<word_type, WtLenLexSet>;

  ////////////////////////////////////////////////////////////////////////
  // Implementation helpers
  ////////////////////////////////////////////////////////////////////////

  namespace {
    using std::literals::string_view_literals::operator""sv;

    // 100% thread unsafe!!
    char const* make_doc(char const*      fmt_string,
                         std::string_view name,
                         doc              extra_doc) {
      using fmt::literals::operator""_a;

      static auto const only_doc_once = ":only-document-once:"sv;

      static std::string result;
      result.clear();

      fmt::format_to(std::back_inserter(result),
                     fmt_string,
                     "detail"_a           = extra_doc.detail,
                     "example"_a          = extra_doc.example,
                     "extra_kwargs"_a     = extra_doc.extra_kwargs,
                     "extra_kwargs_doc"_a = extra_doc.extra_kwargs_doc,
                     "name"_a             = name,
                     "only_document_once"_a
                     = extra_doc.only_document_once ? only_doc_once : "",
                     "raises"_a = extra_doc.raises,
                     "var"_a    = extra_doc.var);
      return result.c_str();
    }
  }  // namespace

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_construct_default(py::class_<Thing, ThingBase>& thing,
                             std::string_view              name,
                             doc                           extra_doc) {
    thing.def(py::init<>(),
              make_doc(R"pbdoc(
:sig=(word: type{extra_kwargs}) -> None:
{only_document_once}

Default constructor.

This function default constructs an uninitialised :any:`{name}` instance.

:Keyword Arguments:
    * **word** (*type*) -- the type of words to use, must be either ``str`` or ``list[int]``{extra_kwargs_doc}

{detail}
)pbdoc",
                       name,
                       extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_CONSTRUCT_DEFAULT(A, B)          \
  template void def_construct_default<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  DEF_CONSTRUCT_DEFAULT(detail::ToddCoxeterImpl, detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_CONSTRUCT_DEFAULT(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_CONSTRUCT_DEFAULT(Kambites<word_type>, detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(Kambites<MultiView<std::string>>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(Kambites<std::string>, detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<LenLexTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<LenLexSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RPOTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RPOSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevRPOTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevRPOSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<LenWtLexTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<LenWtLexSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevLenLexTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevLenLexSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevLenWtLexTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevLenWtLexSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevWrTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevWrSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevWtLenLexTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<RevWtLenLexSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<WrTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<WrSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<WtLenLexTrie>,
                        detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(detail::KnuthBendixImpl<WtLenLexSet>,
                        detail::CongruenceCommon);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringLenLexTrie,
                        detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringLenLexSet,
                        detail::KnuthBendixImpl<LenLexSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordLenLexTrie,
                        detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordLenLexSet,
                        detail::KnuthBendixImpl<LenLexSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRPOTrie,
                        detail::KnuthBendixImpl<RPOTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRPOSet,
                        detail::KnuthBendixImpl<RPOSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRPOTrie,
                        detail::KnuthBendixImpl<RPOTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevRPOTrie,
                        detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevRPOSet,
                        detail::KnuthBendixImpl<RevRPOSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevRPOTrie,
                        detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevRPOSet,
                        detail::KnuthBendixImpl<RevRPOSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringLenWtLexTrie,
                        detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringLenWtLexSet,
                        detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordLenWtLexTrie,
                        detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordLenWtLexSet,
                        detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevLenLexTrie,
                        detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevLenLexSet,
                        detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevLenLexTrie,
                        detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevLenLexSet,
                        detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevLenWtLexTrie,
                        detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevLenWtLexSet,
                        detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevLenWtLexTrie,
                        detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevLenWtLexSet,
                        detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevWrTrie,
                        detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevWrSet,
                        detail::KnuthBendixImpl<RevWrSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevWrTrie,
                        detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevWrSet,
                        detail::KnuthBendixImpl<RevWrSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevWtLenLexTrie,
                        detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringRevWtLenLexSet,
                        detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevWtLenLexTrie,
                        detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordRevWtLenLexSet,
                        detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringWrTrie,
                        detail::KnuthBendixImpl<WrTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringWtLenLexTrie,
                        detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixStringWtLenLexSet,
                        detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordWtLenLexTrie,
                        detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CONSTRUCT_DEFAULT(KnuthBendixWordWtLenLexSet,
                        detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_CONSTRUCT_DEFAULT(Congruence<word_type>, detail::CongruenceCommon);
  DEF_CONSTRUCT_DEFAULT(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_init_default(py::class_<Thing, ThingBase>& thing,
                        std::string_view              name,
                        doc                           extra_doc) {
    thing.def(
        "init",
        [](Thing& self) -> Thing& { return self.init(); },
        make_doc(R"pbdoc(
:sig=(self: {name}) -> {name}:
{only_document_once}

Re-initialize a :any:`{name}` instance.

This function puts a :any:`{name}` instance back into the state that it would
have been in if it had just been newly default constructed.

{detail}

:returns:
  *self*.
:rtype:
    {name})pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_INIT_DEFAULT(A, B) \
  template void def_init_default<A, B>(py::class_<A, B>&, std::string_view, doc)

  DEF_INIT_DEFAULT(detail::ToddCoxeterImpl, detail::CongruenceCommon);

  DEF_INIT_DEFAULT(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_INIT_DEFAULT(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_INIT_DEFAULT(Kambites<word_type>, detail::CongruenceCommon);
  DEF_INIT_DEFAULT(Kambites<MultiView<std::string>>, detail::CongruenceCommon);
  DEF_INIT_DEFAULT(Kambites<std::string>, detail::CongruenceCommon);

  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<LenLexTrie>,
                   detail::CongruenceCommon);
  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<LenLexSet>,
                   detail::CongruenceCommon);

  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<RPOTrie>, detail::CongruenceCommon);
  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<RPOSet>, detail::CongruenceCommon);

  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<RevRPOTrie>,
                   detail::CongruenceCommon);
  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<RevRPOSet>,
                   detail::CongruenceCommon);

  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<RevLenLexTrie>,
                   detail::CongruenceCommon);
  DEF_INIT_DEFAULT(detail::KnuthBendixImpl<RevLenLexSet>,
                   detail::CongruenceCommon);

  DEF_INIT_DEFAULT(KnuthBendixStringLenLexTrie,
                   detail::KnuthBendixImpl<LenLexTrie>);
  DEF_INIT_DEFAULT(KnuthBendixStringLenLexSet,
                   detail::KnuthBendixImpl<LenLexSet>);
  DEF_INIT_DEFAULT(KnuthBendixWordLenLexTrie,
                   detail::KnuthBendixImpl<LenLexTrie>);
  DEF_INIT_DEFAULT(KnuthBendixWordLenLexSet,
                   detail::KnuthBendixImpl<LenLexSet>);

  DEF_INIT_DEFAULT(KnuthBendixStringRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_INIT_DEFAULT(KnuthBendixStringRPOSet, detail::KnuthBendixImpl<RPOSet>);
  DEF_INIT_DEFAULT(KnuthBendixWordRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_INIT_DEFAULT(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_INIT_DEFAULT(KnuthBendixStringRevRPOTrie,
                   detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_INIT_DEFAULT(KnuthBendixStringRevRPOSet,
                   detail::KnuthBendixImpl<RevRPOSet>);
  DEF_INIT_DEFAULT(KnuthBendixWordRevRPOTrie,
                   detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_INIT_DEFAULT(KnuthBendixWordRevRPOSet,
                   detail::KnuthBendixImpl<RevRPOSet>);

  DEF_INIT_DEFAULT(KnuthBendixStringRevLenLexTrie,
                   detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_INIT_DEFAULT(KnuthBendixStringRevLenLexSet,
                   detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_INIT_DEFAULT(KnuthBendixWordRevLenLexTrie,
                   detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_INIT_DEFAULT(KnuthBendixWordRevLenLexSet,
                   detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_INIT_DEFAULT(Congruence<word_type>, detail::CongruenceCommon);
  DEF_INIT_DEFAULT(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_construct_kind_presentation(py::class_<Thing, ThingBase>& thing,
                                       std::string_view              name,
                                       doc extra_doc) {
    using Word = typename Thing::native_word_type;
    thing.def(py::init<congruence_kind, Presentation<Word> const&>(),
              py::arg("knd"),
              py::arg("p"),
              make_doc(R"pbdoc(
:sig=(self: {name}, knd: congruence_kind, p: Presentation{extra_kwargs}) -> None:
{only_document_once}

Construct from :any:`congruence_kind` and :any:`Presentation`.

This function constructs a :any:`{name}` instance representing a congruence
of kind *knd* over the semigroup or monoid defined by the presentation *p*.

{detail}

:param knd: the kind (`onesided` or `twosided`) of the congruence.
:type knd: congruence_kind

:param p: the presentation.
:type p: Presentation

{raises}

:raises LibsemigroupsError: if *p* is not valid.
)pbdoc",
                       name,
                       extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_CONSTRUCT_KIND_PRESENTATION(A, B)          \
  template void def_construct_kind_presentation<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  DEF_CONSTRUCT_KIND_PRESENTATION(detail::ToddCoxeterImpl,
                                  detail::CongruenceCommon);

  DEF_CONSTRUCT_KIND_PRESENTATION(ToddCoxeter<word_type>,
                                  detail::ToddCoxeterImpl);
  DEF_CONSTRUCT_KIND_PRESENTATION(ToddCoxeter<std::string>,
                                  detail::ToddCoxeterImpl);

  DEF_CONSTRUCT_KIND_PRESENTATION(Kambites<word_type>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(Kambites<MultiView<std::string>>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(Kambites<std::string>,
                                  detail::CongruenceCommon);

  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<LenLexTrie>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<LenLexSet>,
                                  detail::CongruenceCommon);

  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringLenLexTrie,
                                  detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringLenLexSet,
                                  detail::KnuthBendixImpl<LenLexSet>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordLenLexTrie,
                                  detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordLenLexSet,
                                  detail::KnuthBendixImpl<LenLexSet>);

  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<RPOTrie>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<RPOSet>,
                                  detail::CongruenceCommon);

  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevRPOTrie>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevRPOSet>,
                                  detail::CongruenceCommon);

  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevLenLexTrie>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevLenLexSet>,
                                  detail::CongruenceCommon);

  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringRPOTrie,
                                  detail::KnuthBendixImpl<RPOTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringRPOSet,
                                  detail::KnuthBendixImpl<RPOSet>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordRPOTrie,
                                  detail::KnuthBendixImpl<RPOTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordRPOSet,
                                  detail::KnuthBendixImpl<RPOSet>);

  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringRevRPOTrie,
                                  detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringRevRPOSet,
                                  detail::KnuthBendixImpl<RevRPOSet>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordRevRPOTrie,
                                  detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordRevRPOSet,
                                  detail::KnuthBendixImpl<RevRPOSet>);

  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringRevLenLexTrie,
                                  detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixStringRevLenLexSet,
                                  detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordRevLenLexTrie,
                                  detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CONSTRUCT_KIND_PRESENTATION(KnuthBendixWordRevLenLexSet,
                                  detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_CONSTRUCT_KIND_PRESENTATION(Congruence<word_type>,
                                  detail::CongruenceCommon);
  DEF_CONSTRUCT_KIND_PRESENTATION(Congruence<std::string>,
                                  detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_init_kind_presentation(py::class_<Thing, ThingBase>& thing,
                                  std::string_view              name,
                                  doc                           extra_doc) {
    using Word = typename Thing::native_word_type;
    thing.def(
        "init",
        [](Thing&                    self,
           congruence_kind           knd,
           Presentation<Word> const& p) -> Thing& { return self.init(knd, p); },
        py::arg("knd"),
        py::arg("p"),
        make_doc(R"pbdoc(
:sig=(self: {name}, knd: congruence_kind, p: Presentation) -> {name}:
{only_document_once}

Re-initialize a :any:`{name}` instance.

This function re-initializes a :any:`{name}` instance as if it
had been newly constructed from *knd* and *p*.

{detail}

:param knd: the kind (`onesided` or `twosided`) of the congruence.
:type knd: :any:`congruence_kind`

:param p: the presentation.
:type p: Presentation

:returns: *self*.
:rtype: {name}

:raises LibsemigroupsError: if *p* is not valid.
{raises}
)pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_INIT_KIND_PRESENTATION(A, B)          \
  template void def_init_kind_presentation<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  DEF_INIT_KIND_PRESENTATION(detail::ToddCoxeterImpl, detail::CongruenceCommon);

  DEF_INIT_KIND_PRESENTATION(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_INIT_KIND_PRESENTATION(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_INIT_KIND_PRESENTATION(Kambites<word_type>, detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(Kambites<MultiView<std::string>>,
                             detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(Kambites<std::string>, detail::CongruenceCommon);

  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<LenLexTrie>,
                             detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<LenLexSet>,
                             detail::CongruenceCommon);

  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringLenLexTrie,
                             detail::KnuthBendixImpl<LenLexTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringLenLexSet,
                             detail::KnuthBendixImpl<LenLexSet>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordLenLexTrie,
                             detail::KnuthBendixImpl<LenLexTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordLenLexSet,
                             detail::KnuthBendixImpl<LenLexSet>);

  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<RPOTrie>,
                             detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<RPOSet>,
                             detail::CongruenceCommon);

  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevRPOTrie>,
                             detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevRPOSet>,
                             detail::CongruenceCommon);

  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevLenLexTrie>,
                             detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(detail::KnuthBendixImpl<RevLenLexSet>,
                             detail::CongruenceCommon);

  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringRPOTrie,
                             detail::KnuthBendixImpl<RPOTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringRPOSet,
                             detail::KnuthBendixImpl<RPOSet>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordRPOTrie,
                             detail::KnuthBendixImpl<RPOTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordRPOSet,
                             detail::KnuthBendixImpl<RPOSet>);

  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringRevRPOTrie,
                             detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringRevRPOSet,
                             detail::KnuthBendixImpl<RevRPOSet>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordRevRPOTrie,
                             detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordRevRPOSet,
                             detail::KnuthBendixImpl<RevRPOSet>);

  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringRevLenLexTrie,
                             detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixStringRevLenLexSet,
                             detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordRevLenLexTrie,
                             detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_INIT_KIND_PRESENTATION(KnuthBendixWordRevLenLexSet,
                             detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_INIT_KIND_PRESENTATION(Congruence<word_type>, detail::CongruenceCommon);
  DEF_INIT_KIND_PRESENTATION(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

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

  template void
      validate_knuth_bendix_order<LenWtLexCmp<Default, false>>(congruence_kind,
                                                               size_t,
                                                               size_t);
  template void validate_knuth_bendix_order<RevLenWtLexCmp<Default, false>>(
      congruence_kind,
      size_t,
      size_t);
  template void
      validate_knuth_bendix_order<RevWrCmp<Default, false>>(congruence_kind,
                                                            size_t,
                                                            size_t);
  template void validate_knuth_bendix_order<RevWtLenLexCmp<Default, false>>(
      congruence_kind,
      size_t,
      size_t);
  template void
      validate_knuth_bendix_order<WrCmp<Default, false>>(congruence_kind,
                                                         size_t,
                                                         size_t);
  template void
      validate_knuth_bendix_order<WtLenLexCmp<Default, false>>(congruence_kind,
                                                               size_t,
                                                               size_t);

  template <typename Thing, typename ThingBase>
  void def_configured_knuth_bendix(py::class_<Thing, ThingBase>& thing) {
    using Order   = typename Thing::reduction_order;
    using Present = Presentation<typename Thing::native_word_type>;

    constexpr bool uses_levels
        = std::is_same_v<Order, WrCmp<Default, false>>
          || std::is_same_v<Order, RevWrCmp<Default, false>>;
    constexpr char const* parameter = uses_levels ? "levels" : "weights";

    auto validate = [](congruence_kind            knd,
                       Present const&             p,
                       std::vector<size_t> const& values) {
      libsemigroups::validate(p);
      if constexpr (std::is_same_v<ThingBase, detail::CongruenceCommon>) {
        if (!alphabet::is_normalized(p.alphabet_v4())) {
          throw py::value_error(
              "the internal presentation must have a normalized alphabet");
        }
      }
      validate_knuth_bendix_order<Order>(
          knd, p.alphabet_v4().size(), values.size());
    };
    auto configuration = [](Thing const& self) {
      auto const& order = self.rewriting_system().order();
      if constexpr (uses_levels) {
        return order.levels();
      } else {
        return order.weights();
      }
    };

    thing.def(py::init([](std::vector<size_t> const& values) {
                auto kb = std::make_unique<Thing>();
                kb->rewriting_system().order().init(values);
                return kb;
              }),
              py::arg(parameter));
    thing.def(py::init([validate](congruence_kind            knd,
                                  Present const&             p,
                                  std::vector<size_t> const& values) {
                validate(knd, p, values);
                return std::make_unique<Thing>(knd, p, values);
              }),
              py::arg("knd"),
              py::arg("p"),
              py::arg(parameter));
    thing.def(
        "init",
        [configuration](Thing& self) -> Thing& {
          auto values = configuration(self);
          self.init();
          self.rewriting_system().order().init(std::move(values));
          return self;
        },
        py::return_value_policy::reference_internal);
    thing.def(
        "init",
        [configuration, validate](
            Thing& self, congruence_kind knd, Present const& p) -> Thing& {
          auto values = configuration(self);
          validate(knd, p, values);
          return self.init(knd, p, std::move(values));
        },
        py::arg("knd"),
        py::arg("p"),
        py::return_value_policy::reference_internal);
    thing.def(
        "init",
        [validate](Thing&                     self,
                   congruence_kind            knd,
                   Present const&             p,
                   std::vector<size_t> const& values) -> Thing& {
          validate(knd, p, values);
          return self.init(knd, p, values);
        },
        py::arg("knd"),
        py::arg("p"),
        py::arg(parameter),
        py::return_value_policy::reference_internal);
  }

#define DEF_CONFIGURED_KNUTH_BENDIX(A, B) \
  template void def_configured_knuth_bendix<A, B>(py::class_<A, B>&)

  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<LenWtLexTrie>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<LenWtLexSet>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringLenWtLexTrie,
                              detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringLenWtLexSet,
                              detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordLenWtLexTrie,
                              detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordLenWtLexSet,
                              detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<RevLenWtLexTrie>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<RevLenWtLexSet>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringRevLenWtLexTrie,
                              detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringRevLenWtLexSet,
                              detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordRevLenWtLexTrie,
                              detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordRevLenWtLexSet,
                              detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<RevWrTrie>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<RevWrSet>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringRevWrTrie,
                              detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringRevWrSet,
                              detail::KnuthBendixImpl<RevWrSet>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordRevWrTrie,
                              detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordRevWrSet,
                              detail::KnuthBendixImpl<RevWrSet>);

  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<RevWtLenLexTrie>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<RevWtLenLexSet>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringRevWtLenLexTrie,
                              detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringRevWtLenLexSet,
                              detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordRevWtLenLexTrie,
                              detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordRevWtLenLexSet,
                              detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<WrTrie>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<WrSet>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringWrTrie,
                              detail::KnuthBendixImpl<WrTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringWrSet,
                              detail::KnuthBendixImpl<WrSet>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordWrTrie,
                              detail::KnuthBendixImpl<WrTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordWrSet,
                              detail::KnuthBendixImpl<WrSet>);

  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<WtLenLexTrie>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(detail::KnuthBendixImpl<WtLenLexSet>,
                              detail::CongruenceCommon);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringWtLenLexTrie,
                              detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixStringWtLenLexSet,
                              detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordWtLenLexTrie,
                              detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CONFIGURED_KNUTH_BENDIX(KnuthBendixWordWtLenLexSet,
                              detail::KnuthBendixImpl<WtLenLexSet>);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_copy(py::class_<Thing, ThingBase>& thing,
                std::string_view              name,
                doc                           extra_doc) {
    thing.def(
        "copy",
        [](Thing const& self) { return std::make_unique<Thing>(self); },
        make_doc(R"pbdoc(
:sig=(self: {name}) -> {name}:
{only_document_once}

Copy a :any:`{name}` object.

{detail}

:returns: A copy.
:rtype: {name})pbdoc",
                 name,
                 extra_doc));

    thing.def("__copy__",
              [](Thing const& self) { return std::make_unique<Thing>(self); });
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_COPY(A, B) \
  template void def_copy<A, B>(py::class_<A, B>&, std::string_view, doc)

  DEF_COPY(detail::ToddCoxeterImpl, detail::CongruenceCommon);

  DEF_COPY(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_COPY(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_COPY(Kambites<word_type>, detail::CongruenceCommon);
  DEF_COPY(Kambites<MultiView<std::string>>, detail::CongruenceCommon);
  DEF_COPY(Kambites<std::string>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<LenLexTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<LenLexSet>, detail::CongruenceCommon);

  DEF_COPY(KnuthBendixStringLenLexTrie, detail::KnuthBendixImpl<LenLexTrie>);
  DEF_COPY(KnuthBendixStringLenLexSet, detail::KnuthBendixImpl<LenLexSet>);
  DEF_COPY(KnuthBendixWordLenLexTrie, detail::KnuthBendixImpl<LenLexTrie>);
  DEF_COPY(KnuthBendixWordLenLexSet, detail::KnuthBendixImpl<LenLexSet>);

  DEF_COPY(detail::KnuthBendixImpl<RPOTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<RPOSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<RevRPOTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<RevRPOSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<LenWtLexTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<LenWtLexSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<RevLenLexTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<RevLenLexSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<RevLenWtLexTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<RevLenWtLexSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<RevWrTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<RevWrSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<RevWtLenLexTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<RevWtLenLexSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<WrTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<WrSet>, detail::CongruenceCommon);

  DEF_COPY(detail::KnuthBendixImpl<WtLenLexTrie>, detail::CongruenceCommon);
  DEF_COPY(detail::KnuthBendixImpl<WtLenLexSet>, detail::CongruenceCommon);

  DEF_COPY(KnuthBendixStringRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_COPY(KnuthBendixStringRPOSet, detail::KnuthBendixImpl<RPOSet>);
  DEF_COPY(KnuthBendixWordRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_COPY(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_COPY(KnuthBendixStringRevRPOTrie, detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_COPY(KnuthBendixStringRevRPOSet, detail::KnuthBendixImpl<RevRPOSet>);
  DEF_COPY(KnuthBendixWordRevRPOTrie, detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_COPY(KnuthBendixWordRevRPOSet, detail::KnuthBendixImpl<RevRPOSet>);

  DEF_COPY(KnuthBendixStringLenWtLexTrie,
           detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_COPY(KnuthBendixStringLenWtLexSet, detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_COPY(KnuthBendixWordLenWtLexTrie, detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_COPY(KnuthBendixWordLenWtLexSet, detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_COPY(KnuthBendixStringRevLenLexTrie,
           detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_COPY(KnuthBendixStringRevLenLexSet,
           detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_COPY(KnuthBendixWordRevLenLexTrie,
           detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_COPY(KnuthBendixWordRevLenLexSet, detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_COPY(KnuthBendixStringRevLenWtLexTrie,
           detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_COPY(KnuthBendixStringRevLenWtLexSet,
           detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_COPY(KnuthBendixWordRevLenWtLexTrie,
           detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_COPY(KnuthBendixWordRevLenWtLexSet,
           detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_COPY(KnuthBendixStringRevWrTrie, detail::KnuthBendixImpl<RevWrTrie>);
  DEF_COPY(KnuthBendixStringRevWrSet, detail::KnuthBendixImpl<RevWrSet>);
  DEF_COPY(KnuthBendixWordRevWrTrie, detail::KnuthBendixImpl<RevWrTrie>);
  DEF_COPY(KnuthBendixWordRevWrSet, detail::KnuthBendixImpl<RevWrSet>);

  DEF_COPY(KnuthBendixStringRevWtLenLexTrie,
           detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_COPY(KnuthBendixStringRevWtLenLexSet,
           detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_COPY(KnuthBendixWordRevWtLenLexTrie,
           detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_COPY(KnuthBendixWordRevWtLenLexSet,
           detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_COPY(KnuthBendixStringWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_COPY(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_COPY(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_COPY(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_COPY(KnuthBendixStringWtLenLexTrie,
           detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_COPY(KnuthBendixStringWtLenLexSet, detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_COPY(KnuthBendixWordWtLenLexTrie, detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_COPY(KnuthBendixWordWtLenLexSet, detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_COPY(Congruence<word_type>, detail::CongruenceCommon);
  DEF_COPY(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_number_of_classes(py::class_<Thing, ThingBase>& thing,
                             std::string_view              name,
                             doc                           extra_doc) {
    thing.def(
        "number_of_classes",
        [](Thing& self) { return from_int(self.number_of_classes()); },
        make_doc(R"pbdoc(
:sig=(self: {name}) -> int | PositiveInfinity:
{only_document_once}

Compute the number of classes in the congruence. This function computes the
number of classes in the congruence represented by a :any:`{name}` instance.

{detail}

:returns:
   The number of congruence classes of a :any:`{name}` instance if this number
   is finite, or :any:`POSITIVE_INFINITY` in some cases if this number is not
   finite.
:rtype:
   int | PositiveInfinity

{raises}
)pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_NUMBER_OF_CLASSES(A, B)          \
  template void def_number_of_classes<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  // Not required for ToddCoxeter<>
  // Not required for KnuthBendix<>

  DEF_NUMBER_OF_CLASSES(detail::ToddCoxeterImpl, detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(Kambites<word_type>, detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(Kambites<MultiView<std::string>>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(Kambites<std::string>, detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<LenLexTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<LenLexSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RPOTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RPOSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevRPOTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevRPOSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<LenWtLexTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<LenWtLexSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevLenLexTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevLenLexSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevLenWtLexTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevLenWtLexSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevWrTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevWrSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevWtLenLexTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<RevWtLenLexSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<WrTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<WrSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<WtLenLexTrie>,
                        detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(detail::KnuthBendixImpl<WtLenLexSet>,
                        detail::CongruenceCommon);

  DEF_NUMBER_OF_CLASSES(Congruence<word_type>, detail::CongruenceCommon);
  DEF_NUMBER_OF_CLASSES(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_add_generating_pair(py::class_<Thing, ThingBase>& thing,
                               std::string_view              name,
                               doc                           extra_doc) {
    using Word = typename Thing::native_word_type;
    thing.def(
        "add_generating_pair",
        [](Thing& self, Word const& u, Word const& v) -> Thing& {
          congruence_common::add_generating_pair(self, u, v);
          return self;
        },
        py::arg("u"),
        py::arg("v"),
        make_doc(
            R"pbdoc(
:sig=(self: {name}, u: list[int] | str, v: list[int] | str) -> {name}:
{only_document_once}

Add a generating pair.

This function adds a generating pair to the congruence represented by a
:any:`{name}` instance.

{detail}

:param u: the first item in the pair.
:type u: list[int] | str

:param v: the second item in the pair.
:type v: list[int] | str

:returns: *self*.
:rtype: {name}

:raises LibsemigroupsError:
  if any of the values in *u* or *v* is out of range, i.e. they do not belong
  to ``presentation().alphabet()`` and :any:`Presentation.throw_if_letter_not_in_alphabet`
  raises.

:raises LibsemigroupsError:  if :any:`Runner.started` returns ``True``.

{raises}
)pbdoc",
            name,
            extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_ADD_GENERATING_PAIR(A, B)          \
  template void def_add_generating_pair<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  DEF_ADD_GENERATING_PAIR(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_ADD_GENERATING_PAIR(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_ADD_GENERATING_PAIR(Kambites<word_type>, detail::CongruenceCommon);
  DEF_ADD_GENERATING_PAIR(Kambites<MultiView<std::string>>,
                          detail::CongruenceCommon);
  DEF_ADD_GENERATING_PAIR(Kambites<std::string>, detail::CongruenceCommon);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringLenLexTrie,
                          detail::KnuthBendixImpl<LenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringLenLexSet,
                          detail::KnuthBendixImpl<LenLexSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordLenLexTrie,
                          detail::KnuthBendixImpl<LenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordLenLexSet,
                          detail::KnuthBendixImpl<LenLexSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRPOTrie,
                          detail::KnuthBendixImpl<RPOTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRPOSet,
                          detail::KnuthBendixImpl<RPOSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRPOTrie,
                          detail::KnuthBendixImpl<RPOTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRPOSet,
                          detail::KnuthBendixImpl<RPOSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevRPOTrie,
                          detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevRPOSet,
                          detail::KnuthBendixImpl<RevRPOSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevRPOTrie,
                          detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevRPOSet,
                          detail::KnuthBendixImpl<RevRPOSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringLenWtLexTrie,
                          detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringLenWtLexSet,
                          detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordLenWtLexTrie,
                          detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordLenWtLexSet,
                          detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevLenLexTrie,
                          detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevLenLexSet,
                          detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevLenLexTrie,
                          detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevLenLexSet,
                          detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevLenWtLexTrie,
                          detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevLenWtLexSet,
                          detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevLenWtLexTrie,
                          detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevLenWtLexSet,
                          detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevWrTrie,
                          detail::KnuthBendixImpl<RevWrTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevWrSet,
                          detail::KnuthBendixImpl<RevWrSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevWrTrie,
                          detail::KnuthBendixImpl<RevWrTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevWrSet,
                          detail::KnuthBendixImpl<RevWrSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevWtLenLexTrie,
                          detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringRevWtLenLexSet,
                          detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevWtLenLexTrie,
                          detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordRevWtLenLexSet,
                          detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringWrTrie,
                          detail::KnuthBendixImpl<WrTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringWrSet,
                          detail::KnuthBendixImpl<WrSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordWrTrie,
                          detail::KnuthBendixImpl<WrTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_ADD_GENERATING_PAIR(KnuthBendixStringWtLenLexTrie,
                          detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixStringWtLenLexSet,
                          detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordWtLenLexTrie,
                          detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_ADD_GENERATING_PAIR(KnuthBendixWordWtLenLexSet,
                          detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_ADD_GENERATING_PAIR(Congruence<word_type>, detail::CongruenceCommon);
  DEF_ADD_GENERATING_PAIR(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_currently_contains(py::class_<Thing, ThingBase>& thing,
                              std::string_view              name,
                              doc                           extra_doc) {
    using Word = typename Thing::native_word_type;
    thing.def(
        "currently_contains",
        [](Thing const& self, Word const& u, Word const& v) {
          return congruence_common::currently_contains(self, u, v);
        },
        py::arg("u"),
        py::arg("v"),
        make_doc(R"pbdoc(
:sig=(self: {name}, u: list[int] | str, v: list[int] | str) -> tril:
{only_document_once}

Check whether a pair of words is already known to belong to the congruence.

This function checks whether or not the words *u* and *v* are already known to
be contained in the congruence represented by a :py:class:`{name}` instance.
This function performs no enumeration, so it is possible for the words to be
contained in the congruence, but that this is not currently known.

:param u: the first word.
:type u: list[int] | str

:param v: the second word.
:type v: list[int] | str

:returns:
    *  :any:`tril.true` if the words are known to belong to the congruence;
    *  :any:`tril.false` if the words are known to not belong to the
       congruence;
    *  :any:`tril.unknown` otherwise.
:rtype: tril

:raises LibsemigroupsError:
  if any of the values in *u* or *v* is out of range, i.e. they do not belong
  to ``presentation().alphabet()`` and :any:`Presentation.throw_if_letter_not_in_alphabet`
  raises.

{raises}
)pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_CURRENTLY_CONTAINS(A, B)          \
  template void def_currently_contains<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  DEF_CURRENTLY_CONTAINS(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_CURRENTLY_CONTAINS(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_CURRENTLY_CONTAINS(Kambites<word_type>, detail::CongruenceCommon);
  DEF_CURRENTLY_CONTAINS(Kambites<MultiView<std::string>>,
                         detail::CongruenceCommon);
  DEF_CURRENTLY_CONTAINS(Kambites<std::string>, detail::CongruenceCommon);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringLenLexTrie,
                         detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringLenLexSet,
                         detail::KnuthBendixImpl<LenLexSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordLenLexTrie,
                         detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordLenLexSet,
                         detail::KnuthBendixImpl<LenLexSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRPOTrie,
                         detail::KnuthBendixImpl<RPOTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRPOSet,
                         detail::KnuthBendixImpl<RPOSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRPOTrie,
                         detail::KnuthBendixImpl<RPOTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRPOSet,
                         detail::KnuthBendixImpl<RPOSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevRPOTrie,
                         detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevRPOSet,
                         detail::KnuthBendixImpl<RevRPOSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevRPOTrie,
                         detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevRPOSet,
                         detail::KnuthBendixImpl<RevRPOSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringLenWtLexTrie,
                         detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringLenWtLexSet,
                         detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordLenWtLexTrie,
                         detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordLenWtLexSet,
                         detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevLenLexTrie,
                         detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevLenLexSet,
                         detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevLenLexTrie,
                         detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevLenLexSet,
                         detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevLenWtLexTrie,
                         detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevLenWtLexSet,
                         detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevLenWtLexTrie,
                         detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevLenWtLexSet,
                         detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevWrTrie,
                         detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevWrSet,
                         detail::KnuthBendixImpl<RevWrSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevWrTrie,
                         detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevWrSet,
                         detail::KnuthBendixImpl<RevWrSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevWtLenLexTrie,
                         detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringRevWtLenLexSet,
                         detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevWtLenLexTrie,
                         detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordRevWtLenLexSet,
                         detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringWrTrie,
                         detail::KnuthBendixImpl<WrTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringWrSet,
                         detail::KnuthBendixImpl<WrSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordWrTrie,
                         detail::KnuthBendixImpl<WrTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_CURRENTLY_CONTAINS(KnuthBendixStringWtLenLexTrie,
                         detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixStringWtLenLexSet,
                         detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordWtLenLexTrie,
                         detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CURRENTLY_CONTAINS(KnuthBendixWordWtLenLexSet,
                         detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_CURRENTLY_CONTAINS(Congruence<word_type>, detail::CongruenceCommon);
  DEF_CURRENTLY_CONTAINS(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_contains(py::class_<Thing, ThingBase>& thing,
                    std::string_view              name,
                    doc                           extra_doc) {
    using Word = typename Thing::native_word_type;

    thing.def(
        "contains",
        [](Thing& self, Word const& u, Word const& v) {
          return congruence_common::contains(self, u, v);
        },
        py::arg("u"),
        py::arg("v"),
        make_doc(R"pbdoc(
:sig=(self: {name}, u: list[int] | str, v: list[int] | str) -> bool:
{only_document_once}

Check containment of a pair of words.

This function checks whether or not the words *u* and *v* are contained in the
congruence represented by a :py:class:`{name}` instance.

:param u: the first word.
:type u: list[int] | str

:param v: the second word.
:type v: list[int] | str

:returns: Whether or not the pair belongs to the congruence.
:rtype: bool

:raises LibsemigroupsError:
  if any of the values in *u* or *v* is out of range, i.e. they do not belong
  to ``presentation().alphabet()`` and :any:`Presentation.throw_if_letter_not_in_alphabet`
  raises.

{raises}
)pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_CONTAINS(A, B) \
  template void def_contains<A, B>(py::class_<A, B>&, std::string_view, doc)

  DEF_CONTAINS(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_CONTAINS(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_CONTAINS(Kambites<word_type>, detail::CongruenceCommon);
  DEF_CONTAINS(Kambites<MultiView<std::string>>, detail::CongruenceCommon);
  DEF_CONTAINS(Kambites<std::string>, detail::CongruenceCommon);

  DEF_CONTAINS(KnuthBendixStringLenLexTrie,
               detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CONTAINS(KnuthBendixStringLenLexSet, detail::KnuthBendixImpl<LenLexSet>);
  DEF_CONTAINS(KnuthBendixWordLenLexTrie, detail::KnuthBendixImpl<LenLexTrie>);
  DEF_CONTAINS(KnuthBendixWordLenLexSet, detail::KnuthBendixImpl<LenLexSet>);

  DEF_CONTAINS(KnuthBendixStringRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_CONTAINS(KnuthBendixStringRPOSet, detail::KnuthBendixImpl<RPOSet>);
  DEF_CONTAINS(KnuthBendixWordRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_CONTAINS(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_CONTAINS(KnuthBendixStringRevRPOTrie,
               detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CONTAINS(KnuthBendixStringRevRPOSet, detail::KnuthBendixImpl<RevRPOSet>);
  DEF_CONTAINS(KnuthBendixWordRevRPOTrie, detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_CONTAINS(KnuthBendixWordRevRPOSet, detail::KnuthBendixImpl<RevRPOSet>);

  DEF_CONTAINS(KnuthBendixStringLenWtLexTrie,
               detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CONTAINS(KnuthBendixStringLenWtLexSet,
               detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_CONTAINS(KnuthBendixWordLenWtLexTrie,
               detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_CONTAINS(KnuthBendixWordLenWtLexSet,
               detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_CONTAINS(KnuthBendixStringRevLenLexTrie,
               detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CONTAINS(KnuthBendixStringRevLenLexSet,
               detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_CONTAINS(KnuthBendixWordRevLenLexTrie,
               detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_CONTAINS(KnuthBendixWordRevLenLexSet,
               detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_CONTAINS(KnuthBendixStringRevLenWtLexTrie,
               detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CONTAINS(KnuthBendixStringRevLenWtLexSet,
               detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_CONTAINS(KnuthBendixWordRevLenWtLexTrie,
               detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_CONTAINS(KnuthBendixWordRevLenWtLexSet,
               detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_CONTAINS(KnuthBendixStringRevWrTrie, detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CONTAINS(KnuthBendixStringRevWrSet, detail::KnuthBendixImpl<RevWrSet>);
  DEF_CONTAINS(KnuthBendixWordRevWrTrie, detail::KnuthBendixImpl<RevWrTrie>);
  DEF_CONTAINS(KnuthBendixWordRevWrSet, detail::KnuthBendixImpl<RevWrSet>);

  DEF_CONTAINS(KnuthBendixStringRevWtLenLexTrie,
               detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CONTAINS(KnuthBendixStringRevWtLenLexSet,
               detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_CONTAINS(KnuthBendixWordRevWtLenLexTrie,
               detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_CONTAINS(KnuthBendixWordRevWtLenLexSet,
               detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_CONTAINS(KnuthBendixStringWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_CONTAINS(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_CONTAINS(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_CONTAINS(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_CONTAINS(KnuthBendixStringWtLenLexTrie,
               detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CONTAINS(KnuthBendixStringWtLenLexSet,
               detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_CONTAINS(KnuthBendixWordWtLenLexTrie,
               detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_CONTAINS(KnuthBendixWordWtLenLexSet,
               detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_CONTAINS(Congruence<word_type>, detail::CongruenceCommon);
  DEF_CONTAINS(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_reduce_no_run(py::class_<Thing, ThingBase>& thing,
                         std::string_view              name,
                         doc                           extra_doc) {
    using Word = typename Thing::native_word_type;
    thing.def(
        "reduce_no_run",
        [](Thing& self, Word const& w) {
          return congruence_common::reduce_no_run(self, w);
        },
        py::arg("w"),
        make_doc(R"pbdoc(
:sig=(self: {name}, w: list[int] | str) -> list[int] | str:
{only_document_once}

Reduce a word.

If :any:`Runner.finished` returns ``True``, then this function returns a
normal form for the input word *w*.

{detail}

:param w: the input word.
:type w: list[int] | str

:returns: A word equivalent to the input word.
:rtype: list[int] | str

:raises LibsemigroupsError:
  if any of the values in *w* is out of range, i.e. they do not belong to
  ``presentation().alphabet()`` and :any:`Presentation.throw_if_letter_not_in_alphabet`
  raises.

{raises})pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_REDUCE_NO_RUN(A, B)          \
  template void def_reduce_no_run<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  DEF_REDUCE_NO_RUN(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_REDUCE_NO_RUN(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_REDUCE_NO_RUN(Kambites<word_type>, detail::CongruenceCommon);
  DEF_REDUCE_NO_RUN(Kambites<MultiView<std::string>>, detail::CongruenceCommon);
  DEF_REDUCE_NO_RUN(Kambites<std::string>, detail::CongruenceCommon);

  DEF_REDUCE_NO_RUN(KnuthBendixStringLenLexTrie,
                    detail::KnuthBendixImpl<LenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringLenLexSet,
                    detail::KnuthBendixImpl<LenLexSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordLenLexTrie,
                    detail::KnuthBendixImpl<LenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordLenLexSet,
                    detail::KnuthBendixImpl<LenLexSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringRPOSet, detail::KnuthBendixImpl<RPOSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringRevRPOTrie,
                    detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringRevRPOSet,
                    detail::KnuthBendixImpl<RevRPOSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevRPOTrie,
                    detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevRPOSet,
                    detail::KnuthBendixImpl<RevRPOSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringLenWtLexTrie,
                    detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringLenWtLexSet,
                    detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordLenWtLexTrie,
                    detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordLenWtLexSet,
                    detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringRevLenLexTrie,
                    detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringRevLenLexSet,
                    detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevLenLexTrie,
                    detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevLenLexSet,
                    detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringRevLenWtLexTrie,
                    detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringRevLenWtLexSet,
                    detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevLenWtLexTrie,
                    detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevLenWtLexSet,
                    detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringRevWrTrie,
                    detail::KnuthBendixImpl<RevWrTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringRevWrSet,
                    detail::KnuthBendixImpl<RevWrSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevWrTrie,
                    detail::KnuthBendixImpl<RevWrTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevWrSet, detail::KnuthBendixImpl<RevWrSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringRevWtLenLexTrie,
                    detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringRevWtLenLexSet,
                    detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevWtLenLexTrie,
                    detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordRevWtLenLexSet,
                    detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_REDUCE_NO_RUN(KnuthBendixStringWtLenLexTrie,
                    detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixStringWtLenLexSet,
                    detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordWtLenLexTrie,
                    detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_REDUCE_NO_RUN(KnuthBendixWordWtLenLexSet,
                    detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_REDUCE_NO_RUN(Congruence<word_type>, detail::CongruenceCommon);
  DEF_REDUCE_NO_RUN(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_reduce(py::class_<Thing, ThingBase>& thing,
                  std::string_view              name,
                  doc                           extra_doc) {
    using Word = typename Thing::native_word_type;
    thing.def(
        "reduce",
        [](Thing& self, Word const& w) {
          return congruence_common::reduce(self, w);
        },
        py::arg("w"),
        make_doc(R"pbdoc(
:sig=(self: {name}, w: list[int] | str) -> list[int] | str:
{only_document_once}

Reduce a word.

This function triggers a full enumeration of an :py:class:`{name}` object and
then reduces the word *w*. As such the returned word is a normal form for the
input word.

{detail}

:param w: the input word.
:type w: list[int] | str

:returns: A normal form for the input word.
:rtype: list[int] | str

:raises LibsemigroupsError:
  if any of the values in *w* is out of range, i.e. they do not belong to
  ``presentation().alphabet()`` and :any:`Presentation.throw_if_letter_not_in_alphabet`
  raises.

{raises}
)pbdoc",
                 name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_REDUCE(A, B) \
  template void def_reduce<A, B>(py::class_<A, B>&, std::string_view, doc)

  DEF_REDUCE(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_REDUCE(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_REDUCE(Kambites<word_type>, detail::CongruenceCommon);
  DEF_REDUCE(Kambites<MultiView<std::string>>, detail::CongruenceCommon);
  DEF_REDUCE(Kambites<std::string>, detail::CongruenceCommon);

  DEF_REDUCE(KnuthBendixStringLenLexTrie, detail::KnuthBendixImpl<LenLexTrie>);
  DEF_REDUCE(KnuthBendixStringLenLexSet, detail::KnuthBendixImpl<LenLexSet>);
  DEF_REDUCE(KnuthBendixWordLenLexTrie, detail::KnuthBendixImpl<LenLexTrie>);
  DEF_REDUCE(KnuthBendixWordLenLexSet, detail::KnuthBendixImpl<LenLexSet>);

  DEF_REDUCE(KnuthBendixStringRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_REDUCE(KnuthBendixStringRPOSet, detail::KnuthBendixImpl<RPOSet>);
  DEF_REDUCE(KnuthBendixWordRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_REDUCE(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_REDUCE(KnuthBendixStringRevRPOTrie, detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_REDUCE(KnuthBendixStringRevRPOSet, detail::KnuthBendixImpl<RevRPOSet>);
  DEF_REDUCE(KnuthBendixWordRevRPOTrie, detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_REDUCE(KnuthBendixWordRevRPOSet, detail::KnuthBendixImpl<RevRPOSet>);

  DEF_REDUCE(KnuthBendixStringLenWtLexTrie,
             detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_REDUCE(KnuthBendixStringLenWtLexSet,
             detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_REDUCE(KnuthBendixWordLenWtLexTrie,
             detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_REDUCE(KnuthBendixWordLenWtLexSet, detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_REDUCE(KnuthBendixStringRevLenLexTrie,
             detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_REDUCE(KnuthBendixStringRevLenLexSet,
             detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_REDUCE(KnuthBendixWordRevLenLexTrie,
             detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_REDUCE(KnuthBendixWordRevLenLexSet,
             detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_REDUCE(KnuthBendixStringRevLenWtLexTrie,
             detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_REDUCE(KnuthBendixStringRevLenWtLexSet,
             detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_REDUCE(KnuthBendixWordRevLenWtLexTrie,
             detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_REDUCE(KnuthBendixWordRevLenWtLexSet,
             detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_REDUCE(KnuthBendixStringRevWrTrie, detail::KnuthBendixImpl<RevWrTrie>);
  DEF_REDUCE(KnuthBendixStringRevWrSet, detail::KnuthBendixImpl<RevWrSet>);
  DEF_REDUCE(KnuthBendixWordRevWrTrie, detail::KnuthBendixImpl<RevWrTrie>);
  DEF_REDUCE(KnuthBendixWordRevWrSet, detail::KnuthBendixImpl<RevWrSet>);

  DEF_REDUCE(KnuthBendixStringRevWtLenLexTrie,
             detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_REDUCE(KnuthBendixStringRevWtLenLexSet,
             detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_REDUCE(KnuthBendixWordRevWtLenLexTrie,
             detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_REDUCE(KnuthBendixWordRevWtLenLexSet,
             detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_REDUCE(KnuthBendixStringWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_REDUCE(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_REDUCE(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_REDUCE(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_REDUCE(KnuthBendixStringWtLenLexTrie,
             detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_REDUCE(KnuthBendixStringWtLenLexSet,
             detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_REDUCE(KnuthBendixWordWtLenLexTrie,
             detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_REDUCE(KnuthBendixWordWtLenLexSet, detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_REDUCE(Congruence<word_type>, detail::CongruenceCommon);
  DEF_REDUCE(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_generating_pairs(py::class_<Thing, ThingBase>& thing,
                            std::string_view              name,
                            doc                           extra_doc) {
    thing.def("generating_pairs",
              &Thing::generating_pairs,
              make_doc(
                  R"pbdoc(
:sig=(self: {name}) -> list[list[int] | str]:
{only_document_once}

Get the generating pairs of the congruence.

This function returns the generating pairs of the congruence as added via
:any:`{name}.add_generating_pair`.

:returns:
   The list of generating pairs.
:rtype:
   list[list[int] | str]
  )pbdoc",
                  name,
                  extra_doc));
  }
  ////////////////////////////////////////////////////////////////////////

#define DEF_GENERATING_PAIRS(A, B)          \
  template void def_generating_pairs<A, B>( \
      py::class_<A, B>&, std::string_view, doc)

  // Not required for detail::ToddCoxeterImpl, it's called
  // internal_generating_pairs
  // Not required for detail::KnuthBendixImpl, it's
  // called internal_generating_pairs

  DEF_GENERATING_PAIRS(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_GENERATING_PAIRS(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_GENERATING_PAIRS(Kambites<word_type>, detail::CongruenceCommon);
  DEF_GENERATING_PAIRS(Kambites<MultiView<std::string>>,
                       detail::CongruenceCommon);
  DEF_GENERATING_PAIRS(Kambites<std::string>, detail::CongruenceCommon);

  DEF_GENERATING_PAIRS(KnuthBendixStringLenLexTrie,
                       detail::KnuthBendixImpl<LenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringLenLexSet,
                       detail::KnuthBendixImpl<LenLexSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordLenLexTrie,
                       detail::KnuthBendixImpl<LenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordLenLexSet,
                       detail::KnuthBendixImpl<LenLexSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringRPOTrie,
                       detail::KnuthBendixImpl<RPOTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringRPOSet,
                       detail::KnuthBendixImpl<RPOSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRPOTrie,
                       detail::KnuthBendixImpl<RPOTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringRevRPOTrie,
                       detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringRevRPOSet,
                       detail::KnuthBendixImpl<RevRPOSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevRPOTrie,
                       detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevRPOSet,
                       detail::KnuthBendixImpl<RevRPOSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringLenWtLexTrie,
                       detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringLenWtLexSet,
                       detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordLenWtLexTrie,
                       detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordLenWtLexSet,
                       detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringRevLenLexTrie,
                       detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringRevLenLexSet,
                       detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevLenLexTrie,
                       detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevLenLexSet,
                       detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringRevLenWtLexTrie,
                       detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringRevLenWtLexSet,
                       detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevLenWtLexTrie,
                       detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevLenWtLexSet,
                       detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringRevWrTrie,
                       detail::KnuthBendixImpl<RevWrTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringRevWrSet,
                       detail::KnuthBendixImpl<RevWrSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevWrTrie,
                       detail::KnuthBendixImpl<RevWrTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevWrSet,
                       detail::KnuthBendixImpl<RevWrSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringRevWtLenLexTrie,
                       detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringRevWtLenLexSet,
                       detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevWtLenLexTrie,
                       detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordRevWtLenLexSet,
                       detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringWrTrie,
                       detail::KnuthBendixImpl<WrTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_GENERATING_PAIRS(KnuthBendixStringWtLenLexTrie,
                       detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixStringWtLenLexSet,
                       detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_GENERATING_PAIRS(KnuthBendixWordWtLenLexTrie,
                       detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_GENERATING_PAIRS(KnuthBendixWordWtLenLexSet,
                       detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_GENERATING_PAIRS(Congruence<word_type>, detail::CongruenceCommon);
  DEF_GENERATING_PAIRS(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing, typename ThingBase>
  void def_presentation(py::class_<Thing, ThingBase>& thing,
                        std::string_view              name,
                        doc                           extra_doc) {
    thing.def("presentation",
              &Thing::presentation,
              make_doc(R"pbdoc(
:sig=(self: {name}) -> Presentation:
{only_document_once}

Get the presentation used to define a :any:`{name}` instance (if any).
If a :any:`{name}` instance is constructed or initialised using a
presentation, then this presentation is returned by this function.

{detail}

:returns:
   The presentation used to construct or initialise a :any:`{name}`
   instance.
:rtype:
   Presentation

{raises}
)pbdoc",
                       name,
                       extra_doc),
              py::return_value_policy::reference_internal);
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_PRESENTATION(A, B) \
  template void def_presentation<A, B>(py::class_<A, B>&, std::string_view, doc)

  // Not required for detail::ToddCoxeterImpl, it's called internal_presentation
  // Not required for detail::KnuthBendixImpl, it's called internal_presentation

  DEF_PRESENTATION(ToddCoxeter<word_type>, detail::ToddCoxeterImpl);
  DEF_PRESENTATION(ToddCoxeter<std::string>, detail::ToddCoxeterImpl);

  DEF_PRESENTATION(Kambites<word_type>, detail::CongruenceCommon);
  DEF_PRESENTATION(Kambites<MultiView<std::string>>, detail::CongruenceCommon);
  DEF_PRESENTATION(Kambites<std::string>, detail::CongruenceCommon);

  DEF_PRESENTATION(KnuthBendixStringLenLexTrie,
                   detail::KnuthBendixImpl<LenLexTrie>);
  DEF_PRESENTATION(KnuthBendixStringLenLexSet,
                   detail::KnuthBendixImpl<LenLexSet>);
  DEF_PRESENTATION(KnuthBendixWordLenLexTrie,
                   detail::KnuthBendixImpl<LenLexTrie>);
  DEF_PRESENTATION(KnuthBendixWordLenLexSet,
                   detail::KnuthBendixImpl<LenLexSet>);

  DEF_PRESENTATION(KnuthBendixStringRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_PRESENTATION(KnuthBendixStringRPOSet, detail::KnuthBendixImpl<RPOSet>);
  DEF_PRESENTATION(KnuthBendixWordRPOTrie, detail::KnuthBendixImpl<RPOTrie>);
  DEF_PRESENTATION(KnuthBendixWordRPOSet, detail::KnuthBendixImpl<RPOSet>);

  DEF_PRESENTATION(KnuthBendixStringRevRPOTrie,
                   detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_PRESENTATION(KnuthBendixStringRevRPOSet,
                   detail::KnuthBendixImpl<RevRPOSet>);
  DEF_PRESENTATION(KnuthBendixWordRevRPOTrie,
                   detail::KnuthBendixImpl<RevRPOTrie>);
  DEF_PRESENTATION(KnuthBendixWordRevRPOSet,
                   detail::KnuthBendixImpl<RevRPOSet>);

  DEF_PRESENTATION(KnuthBendixStringLenWtLexTrie,
                   detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_PRESENTATION(KnuthBendixStringLenWtLexSet,
                   detail::KnuthBendixImpl<LenWtLexSet>);
  DEF_PRESENTATION(KnuthBendixWordLenWtLexTrie,
                   detail::KnuthBendixImpl<LenWtLexTrie>);
  DEF_PRESENTATION(KnuthBendixWordLenWtLexSet,
                   detail::KnuthBendixImpl<LenWtLexSet>);

  DEF_PRESENTATION(KnuthBendixStringRevLenLexTrie,
                   detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_PRESENTATION(KnuthBendixStringRevLenLexSet,
                   detail::KnuthBendixImpl<RevLenLexSet>);
  DEF_PRESENTATION(KnuthBendixWordRevLenLexTrie,
                   detail::KnuthBendixImpl<RevLenLexTrie>);
  DEF_PRESENTATION(KnuthBendixWordRevLenLexSet,
                   detail::KnuthBendixImpl<RevLenLexSet>);

  DEF_PRESENTATION(KnuthBendixStringRevLenWtLexTrie,
                   detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_PRESENTATION(KnuthBendixStringRevLenWtLexSet,
                   detail::KnuthBendixImpl<RevLenWtLexSet>);
  DEF_PRESENTATION(KnuthBendixWordRevLenWtLexTrie,
                   detail::KnuthBendixImpl<RevLenWtLexTrie>);
  DEF_PRESENTATION(KnuthBendixWordRevLenWtLexSet,
                   detail::KnuthBendixImpl<RevLenWtLexSet>);

  DEF_PRESENTATION(KnuthBendixStringRevWrTrie,
                   detail::KnuthBendixImpl<RevWrTrie>);
  DEF_PRESENTATION(KnuthBendixStringRevWrSet,
                   detail::KnuthBendixImpl<RevWrSet>);
  DEF_PRESENTATION(KnuthBendixWordRevWrTrie,
                   detail::KnuthBendixImpl<RevWrTrie>);
  DEF_PRESENTATION(KnuthBendixWordRevWrSet, detail::KnuthBendixImpl<RevWrSet>);

  DEF_PRESENTATION(KnuthBendixStringRevWtLenLexTrie,
                   detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_PRESENTATION(KnuthBendixStringRevWtLenLexSet,
                   detail::KnuthBendixImpl<RevWtLenLexSet>);
  DEF_PRESENTATION(KnuthBendixWordRevWtLenLexTrie,
                   detail::KnuthBendixImpl<RevWtLenLexTrie>);
  DEF_PRESENTATION(KnuthBendixWordRevWtLenLexSet,
                   detail::KnuthBendixImpl<RevWtLenLexSet>);

  DEF_PRESENTATION(KnuthBendixStringWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_PRESENTATION(KnuthBendixStringWrSet, detail::KnuthBendixImpl<WrSet>);
  DEF_PRESENTATION(KnuthBendixWordWrTrie, detail::KnuthBendixImpl<WrTrie>);
  DEF_PRESENTATION(KnuthBendixWordWrSet, detail::KnuthBendixImpl<WrSet>);

  DEF_PRESENTATION(KnuthBendixStringWtLenLexTrie,
                   detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_PRESENTATION(KnuthBendixStringWtLenLexSet,
                   detail::KnuthBendixImpl<WtLenLexSet>);
  DEF_PRESENTATION(KnuthBendixWordWtLenLexTrie,
                   detail::KnuthBendixImpl<WtLenLexTrie>);
  DEF_PRESENTATION(KnuthBendixWordWtLenLexSet,
                   detail::KnuthBendixImpl<WtLenLexSet>);

  DEF_PRESENTATION(Congruence<word_type>, detail::CongruenceCommon);
  DEF_PRESENTATION(Congruence<std::string>, detail::CongruenceCommon);

  ////////////////////////////////////////////////////////////////////////
  // Helpers
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing>
  void def_partition(py::module&      m,
                     std::string_view class_name,
                     std::string_view func_prefix,
                     doc              extra_doc) {
    using Word = typename Thing::native_word_type;

    std::string func_name = fmt::format("{}_partition", func_prefix);
    m.def(
        func_name.c_str(),
        [](Thing& ci, std::vector<Word> const& words) {
          return congruence_common::partition(
              ci, rx::iterator_range(words.begin(), words.end()));
        },
        py::arg(extra_doc.var.data()),
        py::arg("words"),
        make_doc(R"pbdoc(
:sig=({var}: {name}, words: list[list[int] | str]) -> list[list[list[int]]] | list[list[str]]:
{only_document_once}

Partition a list of words.

This function returns the classes in the partition of the words in the input
list *words* induced by the :any:`{name}` instance *{var}*. This function
triggers a full enumeration of *{var}*.

{detail}

:param {var}: the :any:`{name}` instance.
:type {var}: {name}

:param words: the input list of words.
:type words: list[list[int] | str]

:returns: The partitioned list of words.
:rtype: list[list[list[int]]] | list[list[str]]

{raises}
)pbdoc",
                 class_name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_PARTITION(Thing)          \
  template void def_partition<Thing>( \
      py::module&, std::string_view, std::string_view, doc)

  DEF_PARTITION(ToddCoxeter<word_type>);
  DEF_PARTITION(ToddCoxeter<std::string>);

  DEF_PARTITION(Kambites<word_type>);
  DEF_PARTITION(Kambites<MultiView<std::string>>);
  DEF_PARTITION(Kambites<std::string>);

  DEF_PARTITION(KnuthBendixStringLenLexTrie);
  DEF_PARTITION(KnuthBendixStringLenLexSet);
  DEF_PARTITION(KnuthBendixWordLenLexTrie);
  DEF_PARTITION(KnuthBendixWordLenLexSet);

  DEF_PARTITION(KnuthBendixStringRPOTrie);
  DEF_PARTITION(KnuthBendixStringRPOSet);
  DEF_PARTITION(KnuthBendixWordRPOTrie);
  DEF_PARTITION(KnuthBendixWordRPOSet);

  DEF_PARTITION(KnuthBendixStringRevRPOTrie);
  DEF_PARTITION(KnuthBendixStringRevRPOSet);
  DEF_PARTITION(KnuthBendixWordRevRPOTrie);
  DEF_PARTITION(KnuthBendixWordRevRPOSet);

  DEF_PARTITION(KnuthBendixStringLenWtLexTrie);
  DEF_PARTITION(KnuthBendixStringLenWtLexSet);
  DEF_PARTITION(KnuthBendixWordLenWtLexTrie);
  DEF_PARTITION(KnuthBendixWordLenWtLexSet);

  DEF_PARTITION(KnuthBendixStringRevLenLexTrie);
  DEF_PARTITION(KnuthBendixStringRevLenLexSet);
  DEF_PARTITION(KnuthBendixWordRevLenLexTrie);
  DEF_PARTITION(KnuthBendixWordRevLenLexSet);

  DEF_PARTITION(KnuthBendixStringRevLenWtLexTrie);
  DEF_PARTITION(KnuthBendixStringRevLenWtLexSet);
  DEF_PARTITION(KnuthBendixWordRevLenWtLexTrie);
  DEF_PARTITION(KnuthBendixWordRevLenWtLexSet);

  DEF_PARTITION(KnuthBendixStringRevWrTrie);
  DEF_PARTITION(KnuthBendixStringRevWrSet);
  DEF_PARTITION(KnuthBendixWordRevWrTrie);
  DEF_PARTITION(KnuthBendixWordRevWrSet);

  DEF_PARTITION(KnuthBendixStringRevWtLenLexTrie);
  DEF_PARTITION(KnuthBendixStringRevWtLenLexSet);
  DEF_PARTITION(KnuthBendixWordRevWtLenLexTrie);
  DEF_PARTITION(KnuthBendixWordRevWtLenLexSet);

  DEF_PARTITION(KnuthBendixStringWrTrie);
  DEF_PARTITION(KnuthBendixStringWrSet);
  DEF_PARTITION(KnuthBendixWordWrTrie);
  DEF_PARTITION(KnuthBendixWordWrSet);

  DEF_PARTITION(KnuthBendixStringWtLenLexTrie);
  DEF_PARTITION(KnuthBendixStringWtLenLexSet);
  DEF_PARTITION(KnuthBendixWordWtLenLexTrie);
  DEF_PARTITION(KnuthBendixWordWtLenLexSet);

  DEF_PARTITION(Congruence<word_type>);
  DEF_PARTITION(Congruence<std::string>);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing>
  void def_non_trivial_classes(py::module&      m,
                               std::string_view class_name,
                               std::string_view func_prefix,
                               doc              extra_doc) {
    using Word = typename Thing::native_word_type;
    std::string func_name(func_prefix);
    func_name += "_non_trivial_classes";
    m.def(
        func_name.c_str(),
        [](Thing& ci, std::vector<Word> const& words) {
          return congruence_common::non_trivial_classes(
              ci, rx::iterator_range(words.begin(), words.end()));
        },
        py::arg(extra_doc.var.data()),
        py::arg("words"),
        make_doc(
            R"pbdoc(
:sig=({var}: {name}, words: list[list[int] | str]) -> list[list[list[int]]] | list[list[str]]:
{only_document_once}

Find the non-trivial classes in the partition of a list of words.

This function returns the classes with size at least :math:`2` in the
partition of the words in the list *words* induced by the :any:`{name}`
instance *{var}*.

{detail}

:param {var}: the :any:`{name}` instance.
:type {var}: {name}

:param words: the input list of words.
:type words: list[list[int] | str]

:returns: The non-trivial classes in the partition of the input list.
:rtype: list[list[list[int]]] | list[list[str]]

{raises})pbdoc",
            class_name,
            extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_NON_TRIVIAL_CLASSES(Thing)          \
  template void def_non_trivial_classes<Thing>( \
      py::module&, std::string_view, std::string_view, doc)

  DEF_NON_TRIVIAL_CLASSES(ToddCoxeter<word_type>);
  DEF_NON_TRIVIAL_CLASSES(ToddCoxeter<std::string>);

  DEF_NON_TRIVIAL_CLASSES(Kambites<word_type>);
  DEF_NON_TRIVIAL_CLASSES(Kambites<MultiView<std::string>>);
  DEF_NON_TRIVIAL_CLASSES(Kambites<std::string>);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringLenLexSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordLenLexSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRPOTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRPOSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRPOTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRPOSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevRPOTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevRPOSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevRPOTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevRPOSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringLenWtLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringLenWtLexSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordLenWtLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordLenWtLexSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevLenLexSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevLenLexSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevLenWtLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevLenWtLexSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevLenWtLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevLenWtLexSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevWrTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevWrSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevWrTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevWrSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevWtLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringRevWtLenLexSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevWtLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordRevWtLenLexSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringWrTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringWrSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordWrTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordWrSet);

  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringWtLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixStringWtLenLexSet);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordWtLenLexTrie);
  DEF_NON_TRIVIAL_CLASSES(KnuthBendixWordWtLenLexSet);

  DEF_NON_TRIVIAL_CLASSES(Congruence<word_type>);
  DEF_NON_TRIVIAL_CLASSES(Congruence<std::string>);

  ////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////

  template <typename Thing>
  void def_normal_forms(py::module&      m,
                        std::string_view class_name,
                        std::string_view func_prefix,
                        doc              extra_doc) {
    std::string func_name(func_prefix);
    func_name += "_normal_forms";
    m.def(
        func_name.c_str(),
        [](Thing& ci) {
          auto nf = congruence_common::normal_forms(ci);
          return py::make_iterator(rx::begin(nf), rx::end(nf));
        },
        py::arg(extra_doc.var.data()),
        make_doc(R"pbdoc(
:sig=({var}: {name}) -> collections.abc.Iterator[str | list[int]]:
{only_document_once}

Returns an iterator yielding normal forms.

This function returns an iterator yielding normal forms of the classes of
the congruence represented by an instance of :any:`{name}`.

{detail}

:param {var}: the :any:`{name}` instance.
:type {var}: {name}

:returns: An iterator yielding normal forms.
:rtype: collections.abc.Iterator[str | list[int]]

{raises}

{example}
)pbdoc",
                 class_name,
                 extra_doc));
  }

  ////////////////////////////////////////////////////////////////////////

#define DEF_NORMAL_FORMS(Thing)          \
  template void def_normal_forms<Thing>( \
      py::module&, std::string_view, std::string_view, doc)

  DEF_NORMAL_FORMS(ToddCoxeter<word_type>);
  DEF_NORMAL_FORMS(ToddCoxeter<std::string>);

  DEF_NORMAL_FORMS(Kambites<word_type>);
  DEF_NORMAL_FORMS(Kambites<MultiView<std::string>>);
  DEF_NORMAL_FORMS(Kambites<std::string>);

  DEF_NORMAL_FORMS(KnuthBendixStringLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringLenLexSet);
  DEF_NORMAL_FORMS(KnuthBendixWordLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordLenLexSet);

  DEF_NORMAL_FORMS(KnuthBendixStringRPOTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringRPOSet);
  DEF_NORMAL_FORMS(KnuthBendixWordRPOTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordRPOSet);

  DEF_NORMAL_FORMS(KnuthBendixStringRevRPOTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringRevRPOSet);
  DEF_NORMAL_FORMS(KnuthBendixWordRevRPOTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordRevRPOSet);

  DEF_NORMAL_FORMS(KnuthBendixStringLenWtLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringLenWtLexSet);
  DEF_NORMAL_FORMS(KnuthBendixWordLenWtLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordLenWtLexSet);

  DEF_NORMAL_FORMS(KnuthBendixStringRevLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringRevLenLexSet);
  DEF_NORMAL_FORMS(KnuthBendixWordRevLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordRevLenLexSet);

  DEF_NORMAL_FORMS(KnuthBendixStringRevLenWtLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringRevLenWtLexSet);
  DEF_NORMAL_FORMS(KnuthBendixWordRevLenWtLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordRevLenWtLexSet);

  DEF_NORMAL_FORMS(KnuthBendixStringRevWrTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringRevWrSet);
  DEF_NORMAL_FORMS(KnuthBendixWordRevWrTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordRevWrSet);

  DEF_NORMAL_FORMS(KnuthBendixStringRevWtLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringRevWtLenLexSet);
  DEF_NORMAL_FORMS(KnuthBendixWordRevWtLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordRevWtLenLexSet);

  DEF_NORMAL_FORMS(KnuthBendixStringWrTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringWrSet);
  DEF_NORMAL_FORMS(KnuthBendixWordWrTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordWrSet);

  DEF_NORMAL_FORMS(KnuthBendixStringWtLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixStringWtLenLexSet);
  DEF_NORMAL_FORMS(KnuthBendixWordWtLenLexTrie);
  DEF_NORMAL_FORMS(KnuthBendixWordWtLenLexSet);

  // TODO(1) uncomment when implemented in libsemigroups
  // DEF_NORMAL_FORMS(Congruence<word_type>);
  // DEF_NORMAL_FORMS(Congruence<std::string>);

  ////////////////////////////////////////////////////////////////////////
  // The init function for detail::CongruenceCommon
  ////////////////////////////////////////////////////////////////////////

  void init_detail_cong_common(py::module& m) {
    py::class_<detail::CongruenceCommon, Runner> thing(
        m, "detail::CongruenceCommon");

    thing.def(
        "kind",
        [](detail::CongruenceCommon const& self) { return self.kind(); },
        R"pbdoc(
:sig=(self: Congruence | Kambites | KnuthBendix | ToddCoxeter) -> congruence_kind:

The kind of the congruence (1- or 2-sided).

This function returns the kind of the congruence represented by *self*. See
:any:`congruence_kind` for details.

:returns:
   The kind of the congruence (1- or 2-sided).
:rtype:
   congruence_kind

:complexity:
   Constant.
)pbdoc");

    // The following does not appear in the doc, this is intentional.
    thing.def("internal_generating_pairs",
              &detail::CongruenceCommon::internal_generating_pairs);

    thing.def("number_of_generating_pairs",
              &detail::CongruenceCommon::number_of_generating_pairs,
              R"pbdoc(
:sig=(self: Congruence | Kambites | KnuthBendix | ToddCoxeter) -> int:

Returns the number of generating pairs.

This function returns the number of generating pairs of the congruence.

:returns:
   The number of generating pairs.
:rtype:
   int

:complexity:
   Constant.
)pbdoc");
  }  // init_detail_cong_common
}  // namespace libsemigroups
