//
// libsemigroups_pybind11
// Copyright (C) 2024 Joseph Edwards, James D. Mitchell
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

// C std headers....
#include <cstddef>  // for size_t

// C++ stl headers....
#include <algorithm>   // for clamp, count, find, remove_if, reverse
#include <functional>  // for function
#include <limits>      // for numeric_limits
#include <memory>      // for make_unique
#include <stdexcept>   // for invalid_argument
#include <string>      // for string, basic_string, oper...
#include <utility>     // for move
#include <vector>      // for vector

// libsemigroups....
#include <libsemigroups/constants.hpp>     // for operator==, UNDEFINED
#include <libsemigroups/exception.hpp>     // for LibsemigroupsException
#include <libsemigroups/order.hpp>         // for LexCmp, LenLexCmp, etc.
#include <libsemigroups/presentation.hpp>  // for Presentation
#include <libsemigroups/ranges.hpp>        // for is_sorted
#include <libsemigroups/types.hpp>         // for word_type
#include <libsemigroups/word-range.hpp>    // for operator+

// pybind11....
#include <pybind11/cast.h>           // for arg
#include <pybind11/detail/common.h>  // for const_, overload_cast, ove...
#include <pybind11/detail/descr.h>   // for operator+
#include <pybind11/functional.h>     // for std::function conversion
#include <pybind11/pybind11.h>       // for class_, init, module
#include <pybind11/pytypes.h>        // for sequence, str_attr_accessor
#include <pybind11/stl.h>            // for std::vector conversion

// libsemigroups_pybind11....
#include "main.hpp"  // for init_present

namespace libsemigroups {
  namespace py = pybind11;

  namespace {
    // Only Presentation.rules creates these non-owning views. The property
    // getter keeps the presentation alive. The reason that we use RulesView
    // and RulesSlice instead of making std::vector<std:vector<std::string>> or
    // std::vector<std::vector<word_type>> pybind11 opaque types is the
    // following. If declaring e.g. std::vector<std:vector<std::string>> opaque,
    // then it has to be opaque in every translation unit, which we don't want
    // (this is apparently a pybind11 requirement). So, instead we use these
    // RulesView and RulesSlice structs. This means that other functions that
    // return std::vector are copied and converted to python lists on every call
    // to that function.
    //
    // AI assistance: OpenAI Codex helped implement and test these bindings.
    template <typename Word>
    class RulesView {
      std::vector<Word>* _rules;

     public:
      explicit RulesView(std::vector<Word>& rules) : _rules(&rules) {}

      std::vector<Word>& vector() const {
        return *_rules;
      }
    };

    struct RulesSlice {
      py::ssize_t start, stop, step, length;

      RulesSlice(py::slice const& slice, size_t size) {
        if (!slice.compute(size, &start, &stop, &step, &length)) {
          throw py::error_already_set();
        }
      }
    };

    template <typename Word>
    std::vector<Word> copy_words(py::iterable const& words) {
      std::vector<Word> result;
      result.reserve(py::len_hint(words));
      for (auto word : words) {
        result.push_back(word.cast<Word>());
      }
      return result;
    }

    template <typename Word>
    void bind_rules_view(py::module& m, std::string const& name) {
      using View   = RulesView<Word>;
      using Vector = std::vector<Word>;
      using Index  = py::ssize_t;

      auto wrap_index = [](Index i, size_t size) {
        if (i < 0) {
          i += static_cast<Index>(size);
        }
        if (i < 0 || static_cast<size_t>(i) >= size) {
          throw py::index_error("list index out of range");
        }
        return i;
      };

      auto equals = [](View const& self, py::object other) {
        if (!py::isinstance<py::sequence>(other)) {
          return false;
        }
        auto const sequence = other.cast<py::sequence>();
        if (sequence.size() != self.vector().size()) {
          return false;
        }
        try {
          for (size_t i = 0; i < sequence.size(); ++i) {
            if (self.vector()[i] != sequence[i].cast<Word>()) {
              return false;
            }
          }
        } catch (py::cast_error const&) {
          return false;
        }
        return true;
      };

      auto compare = [](View const& self, py::object other, int op) {
        if (py::isinstance<RulesView<word_type>>(other)) {
          other = py::cast(other.cast<RulesView<word_type> const&>().vector());
        } else if (py::isinstance<RulesView<std::string>>(other)) {
          other
              = py::cast(other.cast<RulesView<std::string> const&>().vector());
        }
        if (!py::isinstance<py::list>(other)) {
          return py::reinterpret_borrow<py::object>(Py_NotImplemented);
        }
        auto  lhs    = py::cast(self.vector());
        auto* result = PyObject_RichCompare(lhs.ptr(), other.ptr(), op);
        if (result == nullptr) {
          throw py::error_already_set();
        }
        return py::reinterpret_steal<py::object>(result);
      };

      py::class_<View>(m, name.c_str())
          .def("__len__", [](View const& self) { return self.vector().size(); })
          .def("__bool__",
               [](View const& self) { return !self.vector().empty(); })
          .def("__repr__",
               [](View const& self) {
                 return py::repr(py::cast(self.vector()));
               })
          .def("__eq__", equals)
          .def("__ne__",
               [equals](View const& self, py::object other) {
                 return !equals(self, other);
               })
          .def("__lt__",
               [compare](View const& self, py::object other) {
                 return compare(self, other, Py_LT);
               })
          .def("__le__",
               [compare](View const& self, py::object other) {
                 return compare(self, other, Py_LE);
               })
          .def("__gt__",
               [compare](View const& self, py::object other) {
                 return compare(self, other, Py_GT);
               })
          .def("__ge__",
               [compare](View const& self, py::object other) {
                 return compare(self, other, Py_GE);
               })
          .def("__getitem__",
               [wrap_index](View const& self, Index i) -> Word {
                 return self.vector()[wrap_index(i, self.vector().size())];
               })
          .def(
              "__getitem__",
              [](View const& self, py::slice const& slice) {
                RulesSlice indices(slice, self.vector().size());
                Vector     result;
                result.reserve(indices.length);
                for (Index i = 0; i < indices.length; ++i) {
                  result.push_back(
                      self.vector()[indices.start + i * indices.step]);
                }
                return result;
              },
              py::arg("s"))
          .def("__iter__",
               [](py::object self) {
                 // Index-based iteration retains the view and cannot hold a C++
                 // iterator invalidated by replacing or resizing the rules
                 // vector.
                 auto* it = PySeqIter_New(self.ptr());
                 if (it == nullptr) {
                   throw py::error_already_set();
                 }
                 return py::reinterpret_steal<py::iterator>(it);
               })
          .def("__setitem__",
               [wrap_index](View& self, Index i, Word const& word) {
                 self.vector()[wrap_index(i, self.vector().size())] = word;
               })
          .def("__setitem__",
               [](View& self, py::slice const& slice, Vector const& words) {
                 auto&      rules = self.vector();
                 RulesSlice indices(slice, rules.size());
                 if (static_cast<size_t>(indices.length) != words.size()) {
                   if (indices.step == 1) {
                     // An empty slice can have stop < start, so use length.
                     auto first = rules.erase(rules.begin() + indices.start,
                                              rules.begin() + indices.start
                                                  + indices.length);
                     rules.insert(first, words.begin(), words.end());
                     return;
                   }
                   throw std::invalid_argument(
                       fmt::format("attempt to assign sequence of size {} to "
                                   "extended slice of size {}",
                                   words.size(),
                                   indices.length));
                 }
                 for (Index i = 0; i < indices.length; ++i) {
                   rules[indices.start + i * indices.step] = words[i];
                 }
               })
          .def("__delitem__",
               [wrap_index](View& self, Index i) {
                 auto& rules = self.vector();
                 rules.erase(rules.begin() + wrap_index(i, rules.size()));
               })
          .def("__delitem__",
               [](View& self, py::slice const& slice) {
                 auto&      rules = self.vector();
                 RulesSlice indices(slice, rules.size());
                 // Normalizing an empty reverse slice can overflow the index.
                 if (indices.length == 0) {
                   return;
                 }
                 if (indices.step < 0) {
                   indices.start += (indices.length - 1) * indices.step;
                   indices.step = -indices.step;
                 }
                 if (indices.step == 1) {
                   rules.erase(rules.begin() + indices.start,
                               rules.begin() + indices.start + indices.length);
                 } else {
                   // Compact the sliced range once, then erase the gap and
                   // shift the suffix.
                   auto const first = rules.begin() + indices.start;
                   auto const last
                       = first + (indices.length - 1) * indices.step + 1;
                   Index i = 0;
                   rules.erase(std::remove_if(first,
                                              last,
                                              [&](Word const&) {
                                                return i++ % indices.step == 0;
                                              }),
                               last);
                 }
               })
          .def(
              "append",
              [](View& self, Word const& word) {
                self.vector().push_back(word);
              },
              py::arg("x"))
          .def(
              "extend",
              [](View& self, py::iterable const& words) {
                // Copy first: words may be this view, another view of the same
                // presentation, or an iterator over either of them.
                auto  copy  = copy_words<Word>(words);
                auto& rules = self.vector();
                rules.insert(rules.end(), copy.begin(), copy.end());
              },
              py::arg("L"))
          .def(
              "insert",
              [](View& self, Index i, Word const& word) {
                auto&      rules = self.vector();
                auto const size  = static_cast<Index>(rules.size());
                if (i < 0) {
                  i += size;
                }
                i = std::clamp(i, Index{0}, size);
                rules.insert(rules.begin() + i, word);
              },
              py::arg("i"),
              py::arg("x"))
          .def(
              "pop",
              [wrap_index](View& self, Index i) {
                auto& rules = self.vector();
                i           = wrap_index(i, rules.size());
                Word word   = std::move(rules[i]);
                rules.erase(rules.begin() + i);
                return word;
              },
              py::arg("i") = -1)
          .def("clear", [](View& self) { self.vector().clear(); })
          .def("copy", [](View const& self) { return py::cast(self.vector()); })
          .def(
              "index",
              [](View const& self,
                 py::object  value,
                 py::object  start,
                 py::object  stop) {
                return py::cast(self.vector())
                    .attr("index")(value, start, stop);
              },
              py::arg("value"),
              py::arg("start") = 0,
              py::arg("stop")  = std::numeric_limits<Index>::max(),
              py::pos_only())
          .def("reverse",
               [](View& self) {
                 auto& rules = self.vector();
                 std::reverse(rules.begin(), rules.end());
               })
          .def(
              "sort",
              [](View& self, py::object key, py::object reverse) {
                // Python's sort handles stability and arbitrary key objects.
                // Do not overwrite changes made by a key callback.
                auto const original = self.vector();
                auto       sorted   = py::cast(original);
                sorted.attr("sort")(py::arg("key")     = key,
                                    py::arg("reverse") = reverse);
                if (self.vector() != original) {
                  throw py::value_error("list modified during sort");
                }
                self.vector() = sorted.template cast<Vector>();
              },
              py::kw_only(),
              py::arg("key")     = py::none(),
              py::arg("reverse") = false)
          .def(
              "count",
              [](View const& self, Word const& word) {
                auto const& rules = self.vector();
                return std::count(rules.begin(), rules.end(), word);
              },
              py::arg("x"))
          .def(
              "remove",
              [](View& self, Word const& word) {
                auto& rules = self.vector();
                auto  it    = std::find(rules.begin(), rules.end(), word);
                if (it == rules.end()) {
                  throw py::value_error("list.remove(x): x not in list");
                }
                rules.erase(it);
              },
              py::arg("x"))
          .def(
              "__contains__",
              [](View const& self, Word const& word) {
                auto const& rules = self.vector();
                return std::find(rules.begin(), rules.end(), word)
                       != rules.end();
              },
              py::arg("x"))
          .def("__add__",
               [](View const& self, py::object other) {
                 if (!py::isinstance<py::sequence>(other)) {
                   throw py::type_error("unsupported operand type(s) for +");
                 }
                 Vector result(self.vector());
                 auto   other_words
                     = copy_words<Word>(other.cast<py::iterable>());
                 result.insert(
                     result.end(), other_words.begin(), other_words.end());
                 return result;
               })
          .def("__iadd__",
               [](py::object self, py::iterable other) {
                 auto  words = copy_words<Word>(other);
                 auto& rules = self.cast<View&>().vector();
                 rules.insert(rules.end(), words.begin(), words.end());
                 return self;
               })
          .def("__mul__",
               [](View const& self, py::object n) {
                 return py::cast(self.vector()) * n;
               })
          .def("__rmul__",
               [](View const& self, py::object n) {
                 return n * py::cast(self.vector());
               })
          .def("__imul__", [](py::object self, py::object n) {
            auto& rules  = self.cast<View&>().vector();
            auto  result = py::cast(rules);
            result *= n;
            rules = result.template cast<Vector>();
            return self;
          });
    }

    template <typename Word, typename Cmp>
    void bind_libsemigroups_rule_comparisons(py::module& m) {
      m.def("presentation_are_rules_sorted",
            &presentation::are_rules_sorted<Word, Cmp>,
            py::arg("p"),
            py::arg("cmp"));
      m.def("presentation_sort_each_rule",
            &presentation::sort_each_rule<Word, Cmp>,
            py::arg("p"),
            py::arg("cmp"));
      m.def("presentation_sort_rules",
            &presentation::sort_rules<Word, Cmp>,
            py::arg("p"),
            py::arg("cmp"));
    }

    // Python comparators take two words, whereas the whole-rule helpers
    // pass two iterator ranges over the concatenated sides of each rule.
    template <typename Word>
    using WordCmp = std::function<bool(Word const&, Word const&)>;

    template <typename Word>
    auto rule_cmp(WordCmp<Word> const& cmp) {
      return [&cmp](auto f1, auto l1, auto f2, auto l2) {
        return cmp(Word(f1, l1), Word(f2, l2));
      };
    }

    template <typename Word>
    void bind_present(py::module& m, std::string const& name) {
      using Presentation_ = Presentation<Word>;
      using size_type     = typename Presentation_::size_type;

      py::class_<Presentation_> thing(m,
                                      name.c_str(),
                                      R"pbdoc(
Presentations for semigroups and monoids.

This class can be used to construct presentations for semigroups or monoids
and is intended to be used as the input to other algorithms in
|libsemigroups_pybind11|. The idea is to provide a shallow wrapper around a
collection of words of type :ref:`Word<pseudo_word_type_class>`. We refer to
this list of words as the *rules* of the presentation. The :any:`Presentation`
class also provides some checks that the rules really define a presentation,
(i.e. it's consistent with its alphabet), and some related functionality is
available in the module :any:`libsemigroups_pybind11.presentation`.)pbdoc");
      thing.def("__repr__", [](Presentation_ const& p) -> std::string {
        return to_human_readable_repr(p);
      });
      thing.def("__eq__",
                [](Presentation_ const& lhop, Presentation_ rhop) -> bool {
                  return lhop == rhop;
                });

      thing.def_property(
          "rules",
          py::cpp_function(
              [](Presentation_& self) { return RulesView<Word>(self.rules); },
              py::return_value_policy::move,
              py::keep_alive<0, 1>()),
          [](Presentation_& self, std::vector<Word> rules) {
            self.rules = std::move(rules);
          },
          R"pbdoc(
The rules of the presentation.

For technical reasons, this property is not really a Python list, but some
effort has been put into making it behave exactly like a Python list in
many cases.

Use ``list(p.rules)`` or ``p.rules.copy()`` to copy the rules. Slices,
concatenations, and repetition with ``*`` also return ordinary Python lists.
The ``+=`` and ``*=`` operators modify the rules in the presentation.

Individual words in ``p.rules`` are returned as
Python strings or lists; if the type of words in the presentation is
``list[int]``, then changing an integer inside an individual word in
``p.rules`` does not change the rules in the presentation. Assign a whole
word to change a rule.

Slice assignment accepts Python lists and other sequences of words. The
replacement can have a different length when the slice step is ``1`` (the
default), growing or shrinking the rules as needed. For any other step, the
replacement must have the same length as the slice. Assigning to an empty slice
with step ``1`` inserts words at the start of the slice.

The presentation can be checked for validity using
:any:`throw_if_bad_alphabet_or_rules`.

.. doctest::

   >>> from libsemigroups_pybind11 import Presentation
   >>> p = Presentation("ab")
   >>> p.rules = ["aa", "a"]
   >>> rules = p.rules
   >>> rules[0] = "ab"
   >>> p.rules
   ['ab', 'a']
   >>> rules.append("bb")
   >>> p.rules
   ['ab', 'a', 'bb']
   >>> rules[1:2] = ["a", "ba", "b"]
   >>> p.rules
   ['ab', 'a', 'ba', 'b', 'bb']
   >>> rules[1:4] = []
   >>> p.rules
   ['ab', 'bb']
   >>> rules[1:1] = ["aa", "a"]
   >>> p.rules
   ['ab', 'aa', 'a', 'bb']
   >>> rules.index("aa")
   1
   >>> copied = rules.copy()
   >>> rules.reverse()
   >>> p.rules
   ['bb', 'a', 'aa', 'ab']
   >>> rules.sort(key=len)
   >>> p.rules
   ['a', 'bb', 'aa', 'ab']
   >>> rules *= 2
   >>> len(p.rules)
   8
   >>> rules += ["b"]
   >>> p.rules[-1]
   'b'
   >>> copied
   ['ab', 'aa', 'a', 'bb']
   >>> rules[:1] * 2
   ['a', 'a']
)pbdoc");

      // TODO is the doc string used ? If not, delete it
      thing.def(py::init<>(), R"pbdoc(
:sig=(self: Presentation) -> None:
Default constructor.

Constructs an empty presentation with no rules and no alphabet.)pbdoc");

      thing.def(py::init<Alphabet<Word> const&>());
      thing.def(py::init<Word const&>());
      thing.def(py::init<size_t>());

      thing.def(
          "copy",
          [](Presentation_ const& self) {
            return std::make_unique<Presentation_>(self);
          },
          R"pbdoc(
:sig=(self: Presentation) -> Presentation:

Copy a :any:`Presentation` object.

:returns: A copy.
:rtype: Presentation
)pbdoc");

      thing.def("__copy__", [](Presentation_ const& that) {
        return std::make_unique<Presentation_>(that);
      });

      thing.def(
          "alphabet",
          [](Presentation_ const& self) { return self.alphabet(); },
          R"pbdoc(
:sig=(self: Presentation) -> Word:
Return the alphabet of the presentation.

:returns: The alphabet of the presentation.
:rtype: :ref:`Word<pseudo_word_type_class>`

:complexity: Constant.
)pbdoc");
      thing.def(
          "alphabet",
          [](Presentation_& self, size_type n) -> Presentation_& {
            return self.alphabet(n);
          },
          py::arg("n"),
          R"pbdoc(
:sig=(self: Presentation, n: int) -> Presentation:
Set the alphabet by size.

Sets the alphabet to the first :math:`n` values with type
:ref:`Letter<pseudo_letter_type_class>`. For :any:`str`-types, we assume the
order of letters to be ``a-zA-Z0-9``.

:param n: the size of the alphabet.
:type n: int

:returns: *self*.
:rtype: Presentation

:raises LibsemigroupsError:  if the value of *n* is greater than the
  maximum number of letters supported by :ref:`Letter<pseudo_letter_type_class>`.

.. seealso::
      * :any:`throw_if_alphabet_has_duplicates`
      * :any:`throw_if_bad_rules`
      * :any:`throw_if_bad_alphabet_or_rules`
)pbdoc");
      thing.def(
          "alphabet",
          [](Presentation_&                           self,
             typename Presentation_::word_type const& lphbt) -> Presentation_& {
            return self.alphabet(lphbt);
          },
          py::arg("lphbt"),
          R"pbdoc(
:sig=(self: Presentation, lphbt: Word) -> Presentation:
Set the alphabet.

Sets the alphabet to be the letters in *lphbt*.

:param lphbt: the alphabet.
:type lphbt: :ref:`Word<pseudo_word_type_class>`

:returns: *self*.
:rtype: Presentation

:raises LibsemigroupsError:  if there are duplicate letters in *lphbt*.

.. seealso::
      * :any:`throw_if_bad_rules`
      * :any:`throw_if_bad_alphabet_or_rules`

)pbdoc");
      thing.def("alphabet_from_rules",
                py::overload_cast<>(&Presentation_::alphabet_from_rules),
                R"pbdoc(
:sig=(self: Presentation) -> Presentation:

Set the alphabet to be the letters in the rules.

:returns: *self*.
:rtype: Presentation

:complexity: At most :math:`O(mn)` where :math:`m` is the number of rules,
  and :math:`n` is the length of the longest rule.

.. seealso::
      * :any:`throw_if_bad_rules`
      * :any:`throw_if_bad_alphabet_or_rules`

)pbdoc");
      thing.def(
          "contains_empty_word",
          [](Presentation_ const& self) { return self.contains_empty_word(); },
          R"pbdoc(
:sig=(self: Presentation) -> bool:

Return whether the empty word is a valid relation word.

Returns ``True`` if the empty word is a valid relation word, and ``False`` if
the empty word is not a valid relation word.

If the presentation is not allowed to contain the empty word (according
to this function), the presentation may still be isomorphic to a monoid,
but is not given as a quotient of a free monoid.

:returns: Whether the presentation can contain the empty word.
:rtype: bool

:complexity: Constant.

)pbdoc");
      thing.def(
          "contains_empty_word",
          [](Presentation_& self, bool val) -> Presentation_& {
            return self.contains_empty_word(val);
          },
          py::arg("val"),
          R"pbdoc(
:sig=(self: Presentation, val: bool) -> Presentation:

Set whether the empty word is a valid relation word.

Specify whether the empty word should be a valid relation word (corresponding
to *val* being ``True``), or not (corresponding to *val* being ``False``).

If the presentation is not allowed to contain the empty word (according to
the value specified here), the presentation may still be isomorphic to a
monoid, but is not given as a quotient of a free monoid.

:param val: whether the presentation can contain the empty word.
:type val: bool

:returns: *self*.
:rtype: Presentation

:complexity: Constant.
)pbdoc");
      thing.def("in_alphabet",
                py::overload_cast<typename Presentation_::native_letter_type>(
                    &Presentation_::in_alphabet, py::const_),
                py::arg("val"),
                R"pbdoc(
:sig=(self: Presentation, val: Letter) -> bool:

Check if a letter belongs to the alphabet or not.

:param val: the letter to check.
:type val: :ref:`Letter<pseudo_letter_type_class>`

:returns: Whether the letter belongs to the alphabet.
:rtype: bool

:complexity: Constant on average, worst case linear in the size of the
  alphabet.
)pbdoc");
      thing.def("index",
                py::overload_cast<typename Presentation_::native_letter_type>(
                    &Presentation_::index, py::const_),
                py::arg("val"),
                R"pbdoc(
:sig=(self: Presentation, val: Letter) -> int:

Return the index of a letter in the alphabet.

After checking that *val* is in the alphabet, get the index of a letter in
the alphabet.

:param val: the letter.
:type val: :ref:`Letter<pseudo_letter_type_class>`

:returns: The index.
:rtype: int

:raises LibsemigroupsError:  if *val* does not belong to the alphabet.

:complexity: Constant.

)pbdoc");
      thing.def("init",
                py::overload_cast<>(&Presentation_::init),
                R"pbdoc(
:sig=(self: Presentation) -> Presentation:

Remove the alphabet and all rules.

This function clears the alphabet and all rules from the presentation,
putting it back into the state it would be in if it was newly constructed.

:returns: *self*.
:rtype: Presentation
)pbdoc");
      thing.def(
          "letter",
          py::overload_cast<size_type>(&Presentation_::letter, py::const_),
          py::arg("i"),
          R"pbdoc(
:sig=(self: Presentation, i: int) -> Letter:
Get a letter in the alphabet by index.

After checking that *i* is in the range :math:`[0, n)`, where :math:`n` is
the length of the alphabet, this function returns the letter of the alphabet in
position *i*.

:param i: the index.
:type i: int

:returns: The letter.
:rtype: :ref:`Letter<pseudo_letter_type_class>`

:raises LibsemigroupsError:  if *i* is not in the range :math:`[0, n)`.)pbdoc");
      thing.def("throw_if_bad_alphabet_or_rules",
                py::overload_cast<>(
                    &Presentation_::throw_if_bad_alphabet_or_rules, py::const_),
                R"pbdoc(
:sig=(self: Presentation) -> None:

Check if the alphabet and rules are valid.

:raises LibsemigroupsError:  if :any:`throw_if_alphabet_has_duplicates` or
      :any:`throw_if_bad_rules` does.

:complexity:
   Worst case :math:`O(mnp)` where :math:`m` is the length of the longest
   word, :math:`n` is the size of the alphabet and :math:`p` is the number of
   rules.)pbdoc");
      thing.def(
          "throw_if_alphabet_has_duplicates",
          [](Presentation_ const& self) {
            return self.throw_if_alphabet_has_duplicates();
          },
          R"pbdoc(
:sig=(self: Presentation) -> None:

Check if the alphabet is valid.

:raises LibsemigroupsError:  if there are duplicate letters in the alphabet.

:complexity: Linear in the length of the alphabet.)pbdoc");
      thing.def(
          "throw_if_letter_not_in_alphabet",
          [](Presentation_ const& self, typename Word::value_type c) {
            return self.throw_if_letter_not_in_alphabet(c);
          },
          py::arg("c"),
          R"pbdoc(
:sig=(self: Presentation, c: Letter) -> None:

Check if a letter belongs to the alphabet or not.

:param c: the letter to check.
:type c: :ref:`Letter<pseudo_letter_type_class>`

:raises LibsemigroupsError:  if *c* does not belong to the alphabet.

:complexity: Constant on average, worst case linear in the size of the
      alphabet.)pbdoc");

      thing.def(
          "throw_if_letter_not_in_alphabet",
          [](Presentation_ const& self, Word const& w) {
            self.throw_if_letter_not_in_alphabet(w.begin(), w.end());
          },
          py::arg("w"),
          R"pbdoc(
:sig=(self: Presentation, w: Word) -> None:

Check if every letter in a word belongs to the alphabet or not.

:param w: the word to check.
:type w: :ref:`Word<pseudo_word_type_class>`

:raises LibsemigroupsError:  if any letter in *w* does not belong to the alphabet.
)pbdoc");
      thing.def(
          "throw_if_bad_rules",
          py::overload_cast<>(&Presentation_::throw_if_bad_rules, py::const_),
          R"pbdoc(
:sig=(self: Presentation) -> None:

Check if every rule consists of letters belonging to the alphabet.

:raises LibsemigroupsError:  if any word contains a letter not in the
      alphabet.

:complexity: Worst case :math:`O(mnt)` where :math:`m` is the length of the
      longest word, :math:`n` is the size of the alphabet and :math:`t` is the
      number of rules.)pbdoc");
      thing.def(
          "add_generator",
          [](Presentation_& self) { return self.add_generator(); },
          R"pbdoc(
:sig=(self: Presentation) -> Letter:
Add a generator.

Add the first letter not in the alphabet as a generator, and return this letter.

:returns: The letter added to the alphabet.
:rtype: :ref:`Letter<pseudo_letter_type_class>`

)pbdoc");
      thing.def(
          "add_generator",
          [](Presentation_& self, typename Presentation_::letter_type x)
              -> Presentation_& { return self.add_generator(x); },
          py::arg("x"),
          R"pbdoc(
:sig=(self: Presentation, x: Letter) -> Presentation:
Add the letter *x* as a generator.

:param x: the letter to add as a generator.
:type x: :ref:`Letter<pseudo_letter_type_class>`

:returns: *self*.
:rtype: Presentation

:raises LibsemigroupsError:  if *x* is in ``alphabet()``.)pbdoc");
      thing.def(
          "remove_generator",
          [](Presentation_& self, typename Presentation_::letter_type x)
              -> Presentation_& { return self.remove_generator(x); },
          py::arg("x"),
          R"pbdoc(
:sig=(self: Presentation, x: Letter) -> Presentation:

Remove the letter *x* as a generator.

:param x: the letter to remove as a generator.
:type x: :ref:`Letter<pseudo_letter_type_class>`

:returns: *self*.
:rtype: Presentation

:raises LibsemigroupsError: if *x* is not in ``p.alphabet()``.

:complexity: Average case: linear in the length of the alphabet, worst case:
      quadratic in the length of the alphabet.
)pbdoc");

      ////////////////////////////////////////////////////////////////////////
      // Helper functions
      ////////////////////////////////////////////////////////////////////////

      m.def("presentation_add_identity_rules",
            py::overload_cast<Presentation_&,
                              typename Presentation_::native_letter_type>(
                &presentation::add_identity_rules<Word>),
            py::arg("p"),
            py::arg("e"),
            R"pbdoc(
:sig=(p: Presentation, e: Letter) -> None:
:only-document-once:

Add rules for an identity element.

Adds rules of the form :math:`ae = ea = a` for every letter :math:`a` in the
alphabet of *p*, and where :math:`e` is the second parameter.

:param p: the presentation to add rules to.
:type p: Presentation

:param e: the identity element.
:type e: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:  if *e* is not a letter in ``p.alphabet()``.

:complexity: Linear in the number of rules.)pbdoc");

      m.def(
          "presentation_add_inverse_rules",
          [](Presentation_&                      p,
             Word const&                         vals,
             typename Presentation_::letter_type e) {
            presentation::add_inverse_rules(p, vals, e);
          },
          py::arg("p"),
          py::arg("vals"),
          py::arg("e")
          = static_cast<typename Presentation_::letter_type>(UNDEFINED),
          R"pbdoc(
:sig=(p: Presentation, vals: Word, e: Letter = UNDEFINED) -> None:
:only-document-once:

Add rules for inverses.

The letter *a* with index ``i`` in *vals* is the inverse of the letter in
``alphabet()`` with index ``i``. The rules added are :math:`a_ib_i = e` where
the alphabet is :math:`\{a_1, \ldots, a_n\}`; the 2nd parameter *vals* is
:math:`\{b_1, \ldots, b_n\}`; and :math:`e` is the 3rd parameter.

:param p: the presentation to add rules to.
:type p: Presentation

:param vals: the inverses.
:type vals: :ref:`Word<pseudo_word_type_helper>`

:param e: the identity element (defaults to :any:`UNDEFINED`, meaning use the empty word).
:type e: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:
    if the length of *vals* is not equal to ``alphabet().size()``.
:raises LibsemigroupsError:
    if the letters in *vals* are not exactly those in ``alphabet()`` (perhaps in a different order).
:raises LibsemigroupsError:
    if :math:`(a_i ^ {-1}) ^ {-1} = a_i` does not hold for some :math:`i`.
:raises LibsemigroupsError:
    if :math:`e ^ {-1} = e` does not hold.

:complexity:  :math:`O(n)` where :math:`n` is ``p.alphabet().size()``.)pbdoc");
      m.def("presentation_add_involution_rules",
            py::overload_cast<Presentation_&, Word const&>(
                &presentation::add_involution_rules<Word>),
            py::arg("p"),
            py::arg("letters"),
            R"pbdoc(
:sig=(p: Presentation, letters: Word) -> None:
:only-document-once:

Add rules that define involutions.

Adds rules to *p* of the form :math:`a^2 = \varepsilon` for every letter
:math:`a` in *letters*.

:param p: the presentation to add rules to.
:type p: Presentation

:param letters: the letters to add involution rules for.
:type letters: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if any letter in *letters* is not in ``p.alphabet()``, or if
  ``p.contains_empty_word()`` returns ``False``.
)pbdoc");
      m.def(
          "presentation_add_rule",
          [](Presentation_& p, Word const& lhop, Word const& rhop) {
            presentation::add_rule(p, lhop, rhop);
          },
          py::arg("p"),
          py::arg("lhop"),
          py::arg("rhop"),
          R"pbdoc(
:sig=(p: Presentation, lhop: Word, rhop: Word) -> None:
:only-document-once:

Check and add a rule to the presentation.

Adds the rule with left-hand side *lhop* and right-hand side *rhop* to the
rules, after checking that *lhop* and *rhop* consist entirely of letters in the
alphabet of *p*.

:param p: the presentation.
:type p: Presentation

:param lhop: the left-hand side of the rule.
:type lhop: :ref:`Word<pseudo_word_type_helper>`

:param rhop: the right-hand side of the rule.
:type rhop: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:  if *lhop* or *rhop* contains any letters not
  belonging to ``p.alphabet()``.)pbdoc");
      m.def(
          "presentation_add_rules",
          [](Presentation_& p, Presentation_ const& q) {
            presentation::add_rules(p, q);
          },
          R"pbdoc(
:sig=(p: Presentation, q: Presentation) -> None:
:only-document-once:
Add the rules of *q* to *p*.

Before it is added, each rule is validated to check it contains only letters of
the alphabet of *p*. If the :math:`n`th rule causes this function to throw, the
first :math:`n-1` rules will still be added to *p*.

:param p: the presentation to add rules to.
:type p: Presentation

:param q: the presentation to add words from.
:type q: Presentation

:raises LibsemigroupsError:
  if any rule contains any letters not belonging to
  ``p.alphabet()``.)pbdoc");
      m.def("presentation_add_zero_rules",
            py::overload_cast<Presentation_&,
                              typename Presentation_::native_letter_type>(
                &presentation::add_zero_rules<Word>),
            py::arg("p"),
            py::arg("z"),
            R"pbdoc(
:sig=(p: Presentation, z: Letter) -> None:
:only-document-once:
Add rules for a zero element.

Adds rules of the form :math:`az = za = z` for every letter :math:`a` in the
alphabet of *p*, and where :math:`z` is the second parameter.

:param p: the presentation to add rules to.
:type p: Presentation

:param z: the zero element.
:type z: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:  if *z* is not a letter in ``p.alphabet()``.

:complexity: Linear in the number of rules.)pbdoc");
      m.def(
          "presentation_commutator",
          [](Presentation<Word> const& p, Word const& x, Word const& y) {
            return presentation::commutator(p, x, y);
          },
          py::arg("p"),
          py::arg("x"),
          py::arg("y"),
          R"pbdoc(
:sig=(p: Presentation, x: Word, y: Word) -> Word:
:only-document-once:

Return the commutator of two words.

Returns the word :math:`x^{-1}y^{-1}xy`, after attempting to detect inverses
from the rules in *p*, using :any:`try_detect_inverses`.

:param p: the presentation.
:type p: Presentation

:param x: the first word in the commutator.
:type x: :ref:`Word<pseudo_word_type_helper>`

:param y: the second word in the commutator.
:type y: :ref:`Word<pseudo_word_type_helper>`

:returns: The commutator :math:`x^{-1}y^{-1}xy`.
:rtype: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if *x* or *y* contains a letter not belonging to ``p.alphabet()``, if
  :any:`try_detect_inverses` throws, or if *x* or *y* contains a letter for
  which no inverse was detected.
)pbdoc");
      m.def(
          "presentation_commutator",
          [](Presentation<Word> const& p,
             Word const&               x,
             Word const&               y,
             Word const&               inverses) {
            return presentation::commutator(p, x, y, inverses);
          },
          py::arg("p"),
          py::arg("x"),
          py::arg("y"),
          py::arg("inverses"),
          R"pbdoc(
:sig=(p: Presentation, x: Word, y: Word, inverses: Word) -> Word:
:only-document-once:

Return the commutator of two words.

Returns the word :math:`x^{-1}y^{-1}xy`. The letter ``a`` with index ``i`` in
*inverses* is the inverse of the letter in ``p.alphabet()`` with index ``i``.

:param p: the presentation.
:type p: Presentation

:param x: the first word in the commutator.
:type x: :ref:`Word<pseudo_word_type_helper>`

:param y: the second word in the commutator.
:type y: :ref:`Word<pseudo_word_type_helper>`

:param inverses: the inverses of the letters in p.alphabet().
:type inverses: :ref:`Word<pseudo_word_type_helper>`

:returns: The commutator :math:`x^{-1}y^{-1}xy`.
:rtype: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if *inverses* are not valid inverses for ``p.alphabet()``, or if *x* or
  *y* contains a letter not belonging to ``p.alphabet()``.
)pbdoc");
      m.def(
          "presentation_commutator",
          [](Word const& x,
             Word const& y,
             Word const& alphabet,
             Word const& inverses) {
            return presentation::commutator(x, y, alphabet, inverses);
          },
          py::arg("x"),
          py::arg("y"),
          py::arg("alphabet"),
          py::arg("inverses"),
          R"pbdoc(
:sig=(x: Word, y: Word, alphabet: Word, inverses: Word) -> Word:
:only-document-once:

Return the commutator of two words.

Returns the word :math:`x^{-1}y^{-1}xy`. The letter ``a`` with index ``i`` in
*inverses* is the inverse of the letter in *alphabet* with index ``i``.

:param x: the first word in the commutator.
:type x: :ref:`Word<pseudo_word_type_helper>`

:param y: the second word in the commutator.
:type y: :ref:`Word<pseudo_word_type_helper>`

:param alphabet:
  the alphabet, which should be a superset of the letters in x and y.
:type alphabet: :ref:`Word<pseudo_word_type_helper>`

:param inverses: the inverses of the letters in alphabet.
:type inverses: :ref:`Word<pseudo_word_type_helper>`

:returns: The commutator :math:`x^{-1}y^{-1}xy`.
:rtype: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if *alphabet* contains duplicates, if *inverses* are not valid inverses
  for *alphabet*, or if *x* or *y* contains a letter not belonging to
  *alphabet*.
)pbdoc");
      m.def(
          "presentation_add_commutator_rule",
          [](Presentation_&                      p,
             Word const&                         x,
             Word const&                         y,
             Word const&                         alphabet,
             Word const&                         inverses,
             typename Presentation_::letter_type id) {
            presentation::add_commutator_rule(p, x, y, alphabet, inverses, id);
          },
          py::arg("p"),
          py::arg("x"),
          py::arg("y"),
          py::arg("alphabet"),
          py::arg("inverses"),
          py::kw_only(),  // This is so id must be specified by a key-word
          py::arg("id")
          = static_cast<typename Presentation_::letter_type>(UNDEFINED),
          R"pbdoc(
:sig=(p: Presentation, x: Word, y: Word, alphabet: Word, inverses: Word, *, id: Letter = UNDEFINED) -> None:
:only-document-once:

Add a commutator rule.

Adds the rule :math:`x^{-1}y^{-1}xy = id` to *p*. The letter ``a`` with index
``i`` in *inverses* is the inverse of the letter in *alphabet* with index
``i``. If *id* is :any:`UNDEFINED`, then the right-hand side is the empty
word.

:param p: the presentation.
:type p: Presentation

:param x: the first word in the commutator.
:type x: :ref:`Word<pseudo_word_type_helper>`

:param y: the second word in the commutator.
:type y: :ref:`Word<pseudo_word_type_helper>`

:param alphabet:
  the alphabet, which should be a superset of the letters in *x* and *y*.
:type alphabet: :ref:`Word<pseudo_word_type_helper>`

:param inverses: the inverses of the letters in alphabet.
:type inverses: :ref:`Word<pseudo_word_type_helper>`

:param id:
  the identity letter, or :any:`UNDEFINED` for the empty word. This is a
  keyword-only argument.
:type id: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:
  if *alphabet*, *inverses*, *x*, *y*, or *id* contains a letter not
  belonging to ``p.alphabet()``; if *alphabet* contains duplicates; if
  *inverses* are not valid inverses for *alphabet*; or if *x* or *y*
  contains a letter not belonging to *alphabet*.
)pbdoc");
      m.def(
          "presentation_add_commutator_rule",
          [](Presentation_&                      p,
             Word const&                         x,
             Word const&                         y,
             Word const&                         inverses,
             typename Presentation_::letter_type id) {
            presentation::add_commutator_rule(p, x, y, inverses, id);
          },
          py::arg("p"),
          py::arg("x"),
          py::arg("y"),
          py::arg("inverses"),
          py::kw_only(),  // This is so id must be specified by a key-word
          py::arg("id")
          = static_cast<typename Presentation_::letter_type>(UNDEFINED),
          R"pbdoc(
:sig=(p: Presentation, x: Word, y: Word, inverses: Word, *, id: Letter = UNDEFINED) -> None:
:only-document-once:

Add a commutator rule.

Adds the rule :math:`x^{-1}y^{-1}xy = id` to *p*. The letter ``a`` with index
``i`` in *inverses* is the inverse of the letter in ``p.alphabet()`` with
index ``i``. If *id* is :any:`UNDEFINED`, then the right-hand side is the
empty word.

:param p: the presentation.
:type p: Presentation

:param x: the first word in the commutator.
:type x: :ref:`Word<pseudo_word_type_helper>`

:param y: the second word in the commutator.
:type y: :ref:`Word<pseudo_word_type_helper>`

:param inverses: the inverses of the letters in p.alphabet().
:type inverses: :ref:`Word<pseudo_word_type_helper>`

:param id:
  the identity letter, or :any:`UNDEFINED` for the empty word. This is a
  keyword-only argument.
:type id: :ref:`Letter<pseudo_letter_type_helper>`


:raises LibsemigroupsError:
  if *inverses*, *x*, *y*, or *id* contains a letter not belonging to
  ``p.alphabet()``, or if *inverses* are not valid inverses for
  ``p.alphabet()``.
)pbdoc");
      m.def(
          "presentation_add_commutator_rule",
          [](Presentation_&                      p,
             Word const&                         x,
             Word const&                         y,
             typename Presentation_::letter_type id) {
            presentation::add_commutator_rule(p, x, y, id);
          },
          py::arg("p"),
          py::arg("x"),
          py::arg("y"),
          py::kw_only(),  // This is so id must be specified by a key-word
          py::arg("id")
          = static_cast<typename Presentation_::letter_type>(UNDEFINED),
          R"pbdoc(
:sig=(p: Presentation, x: Word, y: Word, *, id: Letter = UNDEFINED) -> None:
:only-document-once:

Add a commutator rule.

Adds the rule :math:`x^{-1}y^{-1}xy = id` to *p*, after attempting to detect
inverses from the rules in *p*, using :any:`try_detect_inverses`. If
*id* is :any:`UNDEFINED`, then the right-hand side is the empty word.

:param p: the presentation.
:type p: Presentation

:param x: the first word in the commutator.
:type x: :ref:`Word<pseudo_word_type_helper>`

:param y: the second word in the commutator.
:type y: :ref:`Word<pseudo_word_type_helper>`

:param id:
  the identity letter, or :any:`UNDEFINED` for the empty word. This is a
  keyword-only argument.
:type id: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:
  if *x*, *y*, or *id* contains a letter not belonging to
  ``p.alphabet()``, if :any:`try_detect_inverses` throws, or if *x* or
  *y* contains a letter for which no inverse was detected.
)pbdoc");
      m.def(
          "presentation_add_commutes_rules",
          [](Presentation_& p, Word const& letters) {
            presentation::add_commutes_rules(p, letters);
          },
          py::arg("p"),
          py::arg("letters"),
          R"pbdoc(
:sig=(p: Presentation, letters: Word) -> None:
:only-document-once:

Add rules so specific letters commute.

Adds rules to *p* of the form :math:`uv = vu` for every pair of letters
:math:`u, v` in *letters*.

:param p: the presentation to add rules to.
:type p: Presentation

:param letters: the collection of letters to add rules for.
:type letters: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if any letter in *letters* is not in ``p.alphabet()``.
)pbdoc");
      m.def(
          "presentation_add_commutes_rules",
          [](Presentation_& p, Word const& letters1, Word const& letters2) {
            presentation::add_commutes_rules(p, letters1, letters2);
          },
          py::arg("p"),
          py::arg("letters1"),
          py::arg("letters2"),
          R"pbdoc(
:sig=(p: Presentation, letters1: Word, letters2: Word) -> None:
:only-document-once:

Add rules so specific letters commute.

Adds rules to *p* of the form :math:`uv = vu` for every letter :math:`u` in
*letters1* and :math:`v` in *letters2*.

:param p: the presentation to add rules to.
:type p: Presentation

:param letters1: the first collection of letters to add rules for.
:type letters1: :ref:`Word<pseudo_word_type_helper>`

:param letters2: the second collection of letters to add rules for.
:type letters2: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if any letter in *letters1* or *letters2* is not in ``p.alphabet()``.
)pbdoc");
      m.def(
          "presentation_add_commutes_rules",
          [](Presentation_& p, Word const& letters, std::vector<Word> words) {
            presentation::add_commutes_rules(p, letters, words);
          },
          py::arg("p"),
          py::arg("letters"),
          py::arg("words"),
          R"pbdoc(
:sig=(p: Presentation, letters: Word, words: list[Word]) -> None:
:only-document-once:

Add rules so specific letters commute.

Adds rules to *p* of the form :math:`uv = vu` for every letter :math:`u` in
*letters* and word :math:`v` in *words*.

:param p: the presentation to add rules to.
:type p: Presentation

:param letters: the collection of letters to add rules for.
:type letters: :ref:`Word<pseudo_word_type_helper>`

:param words: the collection of words to add rules for.
:type words: list[:ref:`Word<pseudo_word_type_helper>`]


:raises LibsemigroupsError:
  if any letter in *letters*, or any letter in any word in *words* is not in
  ``p.alphabet()``.
)pbdoc");
      m.def(
          "presentation_are_rules_sorted",
          [](Presentation_ const& p) {
            return presentation::are_rules_sorted(p);
          },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> bool:
:only-document-once:
Check the rules are sorted relative to lenlex.

Check if the rules :math:`u_1 = v_1, \ldots, u_n = v_n` satisfy
:math:`u_1v_1 < \cdots < u_nv_n` where :math:`<` is lenlex order.

:param p: the presentation to check.
:type p: Presentation

:returns: Whether the rules are sorted.
:rtype: bool

:raises LibsemigroupsError: if ``len(p.rules)`` is odd.

.. seealso::
      * :any:`sort_rules`.
)pbdoc");
      m.def(
          "presentation_change_alphabet",
          [](Presentation_& p, Word const& new_alphabet) {
            presentation::change_alphabet(p, new_alphabet);
          },
          py::arg("p"),
          py::arg("new_alphabet"),
          R"pbdoc(
:sig=(p: Presentation, new_alphabet: Word) -> None:
:only-document-once:
Change or re-order the alphabet.

This function replaces ``p.alphabet()`` with ``new_alphabet``, where possible,
and re-writes the rules in the presentation using the new alphabet.

:param p: the presentation.
:type p: Presentation

:param new_alphabet: the replacement alphabet.
:type new_alphabet: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:  if the size of ``p.alphabet()`` and
  ``new_alphabet`` do not agree.)pbdoc");
      m.def("presentation_contains_rule",
            py::overload_cast<Presentation_ const&, Word const&, Word const&>(
                &presentation::contains_rule<Word>),
            py::arg("p"),
            py::arg("lhs"),
            py::arg("rhs"),
            R"pbdoc(
:sig=(p: Presentation, lhs: Word, rhs: Word) -> bool:
:only-document-once:
Check if a presentation contains a rule.

Checks if the rule with left-hand side *lhs* and right-hand side *rhs* is
contained in *p*.

:param p: the presentation.
:type p: Presentation

:param lhs: the left-hand side of the rule.
:type lhs: :ref:`Word<pseudo_word_type_helper>`

:param rhs: the right-hand side of the rule.
:type rhs: :ref:`Word<pseudo_word_type_helper>`

:returns: Whether the presentation contains the rule.
:rtype: bool

:complexity: Linear in the number of rules.
)pbdoc");
      m.def("presentation_first_unused_letter",
            py::overload_cast<Presentation_ const&>(
                &presentation::first_unused_letter<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> Letter:
:only-document-once:
Return the first letter not in the alphabet of a presentation.

This function returns ``letter(p, i)`` when ``i`` is the least possible value
such that ``!p.in_alphabet(letter(p, i))`` if such a letter exists.

:param p: the presentation.
:type p: Presentation

:returns: The letter.
:rtype: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:  if *p* already has an alphabet of the maximum
  possible size.

)pbdoc");
      m.def("presentation_greedy_reduce_length",
            py::overload_cast<Presentation_&>(
                &presentation::greedy_reduce_length<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Greedily reduce the length of the presentation using
:any:`longest_subword_reducing_length`.

This function repeatedly calls :any:`longest_subword_reducing_length` and
:any:`replace_subword` to introduce a new generator and reduce the length of the
presentation *p* until :any:`longest_subword_reducing_length` returns the empty
word.

:param p: the presentation.
:type p: Presentation

:raises LibsemigroupsError:
  if :any:`longest_subword_reducing_length` or :any:`replace_subword` does.
  )pbdoc");
      m.def("presentation_greedy_reduce_length_and_number_of_gens",
            py::overload_cast<Presentation_&>(
                &presentation::greedy_reduce_length_and_number_of_gens<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Greedily reduce the length and number of generators of the presentation.

This function repeatedly calls :any:`longest_subword_reducing_length` and
:any:`replace_subword` to introduce a new generator to try to reduce the
length of the presentation *p* and the number of generators. This is
done until either :any:`longest_subword_reducing_length` returns the empty
word, or the new length and number of generators is greater than or
equal to that of the presentation in the previous iteration.

In the latter case, the presentation *p* gets restored to the state it
was in after the previous iteration.

:param p: the presentation.
:type p: Presentation

:raises LibsemigroupsError:
  if :any:`longest_subword_reducing_length` or :any:`replace_subword` does.
)pbdoc");
      m.def("presentation_is_strongly_compressible",
            py::overload_cast<Presentation_ const&>(
                &presentation::is_strongly_compressible<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> bool:
:only-document-once:
Return true if the :math:`1`-relation presentation can be strongly compressed.

A :math:`1`-relation presentation is *strongly compressible* if both relation
words start with the same letter and end with the same letter. In other words,
if the alphabet of the presentation *p* is :math:`A` and the relation words are
of the form :math:`aub = avb` where :math:`a, b\in A` (possibly :math:` a = b` )
and :math:`u, v\in A ^ *`, then *p* is strongly compressible.
See `Section 3.2 <https://doi.org/10.1007/s00233-021-10216-8>`_ for details.

:param p: the presentation.
:type p: Presentation

:returns: Whether the presentation is strongly compressible.
:rtype: bool

.. seealso::
      * :any:`strongly_compress`

)pbdoc");
      m.def(
          "presentation_length",
          [](Presentation_ const& p) { return presentation::length(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> int:
:only-document-once:
Return the sum of the lengths of the rules.

:param p: the presentation.
:type p: Presentation

:returns: The length of the presentation.
:rtype: int

)pbdoc");
      m.def(
          "presentation_longest_rule",
          [](Presentation_ const& p) {
            if (p.rules.empty()) {
              LIBSEMIGROUPS_EXCEPTION("expected non-zero number of rules.");
            }
            return std::distance(p.rules.cbegin(),
                                 presentation::longest_rule(p));
          },
          R"pbdoc(
:sig=(p: Presentation) -> int:
:only-document-once:
Return the index of the left-hand side of the longest rule.

Returns the index of the left-hand side of the first rule in the presentation
with maximal length. The *length* of a rule is defined to be the sum of the
lengths of its left-hand and right-hand sides.

:param p: the presentation.
:type p: Presentation

:returns: The index of the rule.
:rtype: int

:raises LibsemigroupsError:  if the length of ``p.rules`` is odd.
)pbdoc");
      m.def(
          "presentation_longest_rule_length",
          [](Presentation_ const& p) {
            if (p.rules.empty()) {
              LIBSEMIGROUPS_EXCEPTION("expected non-zero number of rules.");
            }
            return presentation::longest_rule_length(p);
          },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> int:
:only-document-once:
Return the maximum length of a rule in the presentation.

Returns the maximum length of a rule in the presentation. The *length* of a rule
is defined to be the sum of the lengths of its left-hand and right-hand sides.

:param p: the presentation.
:type p: Presentation

:returns: The maximum length.
:rtype: int

:raises LibsemigroupsError:  if the length of ``p.rules`` is odd.
)pbdoc");
      m.def("presentation_longest_subword_reducing_length",
            py::overload_cast<Presentation_&>(
                &presentation::longest_subword_reducing_length<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> Word:
:only-document-once:
Return the longest common subword of the rules.

If it is possible to find a subword :math:`w` of the rules :math:`u_1 = v_1,
\ldots, u_n = v_n` such that the introduction of a new generator :math:`z` and
the relation :math:`z = w` reduces the :any:`presentation.length` of the
presentation, then this function returns the longest such word :math:`w`.
If no such word can be found, then a word of length :math:`0` is returned.

:param p: the presentation.
:type p: Presentation

:returns: The longest common subword, if it exists.
:rtype: :ref:`Word<pseudo_word_type_helper>`

)pbdoc");
      m.def(
          "presentation_make_semigroup",
          [](Presentation_& p) {
            return from_int(presentation::make_semigroup<Word>(p));
          },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> Letter | Undefined:
:only-document-once:

Convert a monoid presentation to a semigroup presentation.

This function modifies its argument in-place by replacing the empty word in all
relations by a new generator, and the identity rules for that new generator.
If ``p.contains_empty_word()`` is ``False``, then the presentation is not
modified and :any:`UNDEFINED` is returned. If a new generator is added as the
identity, then this generator is returned.

:param p: the presentation.
:type p: Presentation

:returns: The new generator added, if any, and :any:`UNDEFINED` if not.
:rtype: :ref:`Letter<pseudo_letter_type_helper>` | Undefined

:raises LibsemigroupsError:  if :any:`replace_word` or
  :any:`add_identity_rules` does.
)pbdoc");
      m.def("presentation_inverse_alphabet",
            py::overload_cast<InversePresentation<Word> const&>(
                &presentation::inverse_alphabet<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: InversePresentation) -> Word:
:only-document-once:

Return an inverse semigroup generating set.

This function returns an inverse semigroup generating set of the semigroup
defined by an inverse presentation. More specifically, for every letter
:math:`x` in the alphabet of *p*, the returned word contains precisely one of
:math:`x` and :math:`x^{-1}`.

:param p: the inverse presentation.
:type p: InversePresentation

:returns: The inverse semigroup generating set.
:rtype: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if :any:`InversePresentation.throw_if_bad_alphabet_rules_or_inverses` raises
  an exception.

.. doctest::

   >>> from libsemigroups_pybind11 import InversePresentation, presentation
   >>> p = InversePresentation("abcABC").inverses("ABCabc")
   >>> presentation.inverse_alphabet(p)
   'abc'
)pbdoc");
      m.def("presentation_normalize_alphabet",
            py::overload_cast<Presentation_&>(
                &presentation::normalize_alphabet<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation | InversePresentation) -> None:
:only-document-once:
Normalize the alphabet to :math:`\{0, \ldots, n - 1\}`.

Modify the presentation in-place so that the alphabet is :math:`\{0, \ldots,
n - 1\}` (or equivalent) and rewrites the rules to use this alphabet. For an
:any:`InversePresentation`, the inverses are also rewritten. If the alphabet is
already normalized, then no changes are made to the presentation.

:param p: the presentation.
:type p: Presentation | InversePresentation

:raises LibsemigroupsError:
  if the relevant presentation validity check raises an exception on the
  initial presentation.

.. doctest::

   >>> from libsemigroups_pybind11 import InversePresentation, presentation
   >>> p = InversePresentation("xXyY").inverses("XxYy")
   >>> p.rules = ["xyX", "Yx"]
   >>> presentation.normalize_alphabet(p)
   >>> p.alphabet(), p.rules, p.inverses()
   ('\x00\x01\x02\x03', ['\x00\x02\x01', '\x03\x00'], '\x01\x00\x03\x02')
)pbdoc");
      m.def("presentation_reduce_complements",
            py::overload_cast<Presentation_&>(
                &presentation::reduce_complements<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
If there are rules :math:`u = v` and :math:`v = w` where :math:`|w| < |v|`,
then replace :math:`u = v` by :math:`u = w`.

Attempts to reduce the length of the words by finding the equivalence relation
on the relation words generated by the pairs of identical relation words. If
:math:`\{u_1, u_2, \ldots, u_n\}` are the distinct words in an equivalence class
and :math:`u_1` is the short-lex minimum word in the class, then the relation
words are replaced by :math:`u_1 = u_2, u_1 = u_3, \cdots, u_1 = u_n`.
The rules may be reordered by this function even if there are no reductions
found.

:param p: the presentation to add rules to.
:type p: Presentation

:raises LibsemigroupsError:  if ``p.rules.size()`` is odd.)pbdoc");

      m.def("presentation_reduce_to_2_generators",
            py::overload_cast<Presentation_&, size_t>(
                &presentation::reduce_to_2_generators<Word>),
            py::arg("p"),
            py::arg("index") = 0,
            R"pbdoc(
:sig=(p: Presentation, index: int) -> bool:
:only-document-once:
Reduce the number of generators in a one relation presentation to 2.

Reduce the number of generators in a one relation presentation to ``2``.
Returns ``True`` if the one relation presentation *p* has been modified
and ``False`` if not. A one relation presentation is *left cycle-free*
if the relation words start with distinct letters. In other words, if the
alphabet of the presentation *p* is :math:`A` and the relation words are of the
form :math:`au = bv` where :math:`a, b\in A` with :math:`a \neq b` and
:math:`u, v \in A ^ *`, then *p* is left cycle-free.

The word problem for a left cycle-free one relation monoid is solvable if
the word problem for the modified version obtained from this function is
solvable.

:param p: the presentation.
:type p: Presentation

:param index:
  determines the choice of letter to use, ``0`` uses
  ``p.rules[0][0]`` and ``1`` uses ``p.rules[1][0]`` (defaults to: ``0``).
:type index: int

:returns: Whether or not the presentation has been modified.
:rtype: bool

:raises LibsemigroupsError:  if *index* is not ``0`` or ``1``.
)pbdoc");
      m.def("presentation_remove_duplicate_rules",
            py::overload_cast<Presentation_&>(
                &presentation::remove_duplicate_rules<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Remove duplicate rules.

Removes all but one instance of any duplicate rules (if any). Note that rules of
the form :math:`u = v` and :math:`v = u` (if any) are considered duplicates.
Also note that the rules may be reordered by this function even if there are no
duplicate rules.

:param p: the presentation.
:type p: Presentation

:raises LibsemigroupsError:  if ``p.rules.size()`` is odd.

:complexity: Linear in the number of rules.)pbdoc");
      m.def("presentation_remove_redundant_generators",
            py::overload_cast<Presentation_&>(
                &presentation::remove_redundant_generators<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Remove any trivially redundant generators.

If one side of any of the rules in the presentation *p* is a letter ``a`` and
the other side of the rule does not contain ``a``, then this function replaces
every occurrence of ``a`` in every rule by the other side of the rule. This
substitution is performed for every such rule in the presentation; and the
trivial rules (with both sides being identical) are removed. If both sides of a
rule are letters, then the greater letter is replaced by the lesser one.

:param p: the presentation.
:type p: Presentation

:raises LibsemigroupsError:  if ``p.rules.size()`` is odd.)pbdoc");
      m.def("presentation_remove_trivial_rules",
            py::overload_cast<Presentation_&>(
                &presentation::remove_trivial_rules<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Remove rules consisting of identical words.

Removes all instances of rules (if any) where the left-hand side and the
right-hand side are identical.

:param p: the presentation.
:type p: Presentation

:raises LibsemigroupsError:  if ``p.rules.size()`` is odd.

:complexity: Linear in the number of rules.)pbdoc");
      m.def(
          "presentation_replace_subword",
          [](Presentation_& p, Word const& existing, Word const& replacement) {
            return presentation::replace_subword(p, existing, replacement);
          },
          py::arg("p"),
          py::arg("existing"),
          py::arg("replacement"),
          R"pbdoc(
:sig=(p: Presentation, existing: Word, replacement: Word) -> None:
:only-document-once:
Replace non-overlapping instances of a subword by another word.

If *existing* and *replacement* are words, then this function replaces every
non-overlapping instance of *existing* in every rule by *replacement*. The
presentation *p* is changed in-place.

:param p: the presentation.
:type p: Presentation

:param existing: the word to be replaced.
:type existing: :ref:`Word<pseudo_word_type_helper>`

:param replacement: the replacement word.
:type replacement: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:  if *existing* is empty.)pbdoc");
      m.def("presentation_replace_word",
            py::overload_cast<Presentation_&, Word const&, Word const&>(
                &presentation::replace_word<Word>),
            py::arg("p"),
            py::arg("existing"),
            py::arg("replacement"),
            R"pbdoc(
:sig=(p: Presentation, existing: Word, replacement: Word) -> None:
:only-document-once:
Replace instances of a word on either side of a rule by another word.

If *existing* and *replacement* are words, then this function replaces every
instance of *existing* in every rule of the form *existing* :math:`= w` or :math:`w =`
*existing*, with the word *replacement*. The presentation *p* is changed in-place.

:param p: the presentation.
:type p: Presentation

:param existing: the word to be replaced.
:type existing: :ref:`Word<pseudo_word_type_helper>`

:param replacement: the replacement word.
:type replacement: :ref:`Word<pseudo_word_type_helper>`

)pbdoc");
      m.def(
          "presentation_replace_word_with_new_generator",
          [](Presentation_& p, Word const& w) {
            return presentation::replace_word_with_new_generator(p, w);
          },
          py::arg("p"),
          py::arg("w"),
          R"pbdoc(
:sig=(p: Presentation, w: Word) -> Letter:
:only-document-once:
Replace non-overlapping instances of a word with a new generator.

This function replaces every non-overlapping instance (from left to right) of
*w* in every rule, adds a new generator :math:`z`, and the rule :math:`w = z`.
The new generator and rule are added even if *w* is not a subword of any rule.

:param p: the presentation.
:type p: Presentation

:param w: the subword to replace.
:type w: :ref:`Word<pseudo_word_type_helper>`

:returns: The new generator added.
:rtype: :ref:`Letter<pseudo_letter_type_helper>`

:raises LibsemigroupsError:  if *w* is empty.)pbdoc");
      m.def(
          "presentation_reverse",
          [](Presentation<Word>& p) { presentation::reverse(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Reverse every rule.

:param p: the presentation.
:type p: Presentation
)pbdoc");
      m.def(
          "presentation_shortest_rule",
          [](Presentation_ const& p) {
            if (p.rules.empty()) {
              LIBSEMIGROUPS_EXCEPTION("expected non-zero number of rules.");
            }
            return std::distance(p.rules.cbegin(),
                                 presentation::shortest_rule(p));
          },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> int:
:only-document-once:
Return the index of the left-hand side of the shortest rule.

Returns the index of the left-hand side of the first rule in the presentation
with minimal length. The *length* of a rule is defined to be the sum of the
lengths of its left-hand and right-hand sides.

:param p: the presentation.
:type p: Presentation

:returns: The index of the rule.
:rtype: int

:raises LibsemigroupsError:  if the length of ``p.rules`` is odd.
)pbdoc");
      m.def(
          "presentation_shortest_rule_length",
          [](Presentation_ const& p) {
            if (p.rules.empty()) {
              LIBSEMIGROUPS_EXCEPTION("expected non-zero number of rules.");
            }
            return presentation::shortest_rule_length(p);
          },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> int:
:only-document-once:
Return the minimum length of a rule in the presentation.

Returns the minimum length of a rule in the presentation. The *length* of a rule
is defined to be the sum of the lengths of its left-hand and right-hand sides.

:param p: the presentation.
:type p: Presentation

:returns: The length of the shortest rule.
:rtype: int

:raises LibsemigroupsError:  if the length of ``p.rules`` is odd.
)pbdoc");
      m.def(
          "presentation_sort_each_rule",
          [](Presentation_& p) { return presentation::sort_each_rule(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> bool:
:only-document-once:
Sort the left-hand and right-hand side of each rule by lenlex.

Sort each rule :math:`u = v` so that the left-hand side is lenlex greater than
the right-hand side, and return :any:`True` if any of the rules are changed.

:param p: the presentation whose rules should be sorted.
:type p: Presentation

:returns: Whether any of the rules were changed.
:rtype: bool

:raises LibsemigroupsError: if ``len(p.rules)`` is odd.

:complexity: Linear in the number of rules.)pbdoc");
      m.def(
          "presentation_sort_rules",
          [](Presentation_& p) { presentation::sort_rules(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:
Sort all of the rules by lenlex.

Sort the rules :math:`u_1 = v_1, \ldots, u_n = v_n` so that :math:`u_1v_1 <
\cdots < u_nv_n` where :math:`<` is the lenlex order.

:param p: the presentation to sort.
:type p: Presentation

:raises LibsemigroupsError: if ``len(p.rules)`` is odd.)pbdoc");
      m.def("presentation_strongly_compress",
            py::overload_cast<Presentation_&>(
                &presentation::strongly_compress<Word>),
            py::arg("p"),
            R"pbdoc(
:sig=(p: Presentation) -> bool:
:only-document-once:

Strongly compress a one relation presentation.

Strongly compress a one relation presentation. Returns ``True`` if the
one relation presentation *p* has been modified and ``False`` if not. The
word problem is solvable for the input presentation if it is solvable for the
modified version.

:param p: the presentation.
:type p: Presentation

:returns: Whether or not the presentation has been modified.
:rtype: bool

.. seealso::
      * :any:`is_strongly_compressible`

)pbdoc");

      m.def(
          "presentation_to_gap_string",
          [](Presentation_ const& p, std::string const& var_name) {
            return presentation::to_gap_string(p, var_name);
          },
          py::arg("p"),
          py::arg("var_name") = "S",
          R"pbdoc(
:sig=(p: Presentation, var_name: str) -> str:
:only-document-once:

Return the code that would create *p* in GAP_.

This function returns the string of GAP_ code that could be used to create an
object with the same alphabet and rules as *p* in GAP_. Presentations in GAP_
are created by taking quotients of free semigroups or monoids.

:param p: the presentation.
:type p: Presentation

:param var_name: the name of the variable to be used in GAP_ (defaults to ``"S"``).
:type var_name: str

:returns: The GAP_ string.
:rtype: str

.. doctest::

    >>> from libsemigroups_pybind11 import Presentation, presentation
    >>> p = Presentation("ab")
    >>> presentation.add_rule(p, "ab", "ba")
    >>> print(presentation.to_gap_string(p), end="")
    F := FreeSemigroup("a", "b");
    AssignGeneratorVariables(F);;
    R := [
           [a * b, b * a]
         ];
    S := F / R;
)pbdoc");

      m.def(
          "presentation_to_ace_string",
          [](Presentation_ const& p) { return presentation::to_ace_string(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> str:
:only-document-once:
Returns a string containing the content of an ACE_ input file.

This function returns the string of ACE_ :cite:`Havas1999iy` input that could be
used to create an object with the same alphabet and rules as *p*.

:param p: the presentation.
:type p: Presentation

:returns: The ACE_ string.
:rtype: str

:raises LibsemigroupsError: if ``p.alphabet()`` contains any duplicate letters.
:raises LibsemigroupsError: if any of the letters in the alphabet of
  *p* are not lowercase, or do not correspond to a lowercase letter when
  transformed to a string using :any:`words.human_readable_letter`.

.. note::

  ACE_ assumes that presentations are group presentations, where the the alphabet
  consists of lowercase letters, and inverses correspond to the equivalent
  uppercase letters. Therefore, a valid ACE_ presentation may not be a valid
  ``libsemigroups_pybdind11`` :any:`Presentation`; for example, it is possible
  for relations in an ACE_ presentation to contain uppercase letters that are not
  explicitly named as generators, as long as their lowercase counterparts are
  listed as generators.
)pbdoc");
      m.def(
          "presentation_throw_if_bad_inverses",
          [](Presentation_ const& p, Word const& inverses) {
            presentation::throw_if_bad_inverses(p, inverses);
          },
          py::arg("p"),
          py::arg("vals"),
          R"pbdoc(
:sig=(p: Presentation, vals: Word) -> None:
:only-document-once:

Validate if *vals* act as semigroup inverses in *p*.

Check if the values in *vals* act as semigroup inverses for the letters of the
alphabet of *p*. Specifically, it checks that the :math:`i`-th value in *vals*
acts as an inverse for the :math:`i`-th value in ``p.alphabet()``.

Let :math:`x_i` be the :math:`i`-th letter in ``p.alphabet()``, and suppose
that :math:`x_i=v_j` is in the :math:`j`-th position of *vals*. This function
checks that :math:`v_i = x_j`, and therefore that :math:`(x_i^{-1})^{-1} = x_i`.

:param p: the presentation.
:type p: Presentation

:param vals: the values to check if they act as inverses.
:type vals: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
      if the length of *vals* is not the same as the length of
      ``p.alphabet()``.
:raises LibsemigroupsError:
      if *vals* contains letters not in the alphabet.
:raises LibsemigroupsError:
      if *vals* contains duplicate letters.
:raises LibsemigroupsError:
      if the values in *vals* do not serve as semigroup inverses.
)pbdoc");

      m.def(
          "presentation_balance",
          [](Presentation<Word>& p) { presentation::balance(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:

Detect inverses and balance the length of the left-hand and right-hand sides.

This function calls the 3-argument version of ``balance`` where the 2nd and 3rd
arguments are deduced from the rules in the presentation if possible as
follows: the rules of the presentation where one side has length
``2`` and the other has length ``0`` are detected. For any such rule we remember
that the first letter is the inverse of the second and vice versa. If there
are no such rules, then no changes are made. If there are multiple different
such rules and we deduce conflicting values for the inverse of a letter, then
an exception is thrown.

:param p: the presentation.
:type p: Presentation

:raises LibsemigroupsError:
  if :any:`throw_if_bad_alphabet_or_rules` raises an exception.
:raises LibsemigroupsError:
  if conflicting inverses for any letter are detected.)pbdoc");

      m.def(
          "presentation_balance",
          [](Presentation<Word>& p, Word const& inverses) {
            presentation::balance(p, inverses);
          },
          py::arg("p"),
          py::arg("inverses"),
          R"pbdoc(
:sig=(p: Presentation, inverses: Word) -> None:
:only-document-once:

Balance the length of the left-hand and right-hand sides.

This function calls the 3-argument version of :any:`balance` where the 2nd
parameter is defined to be ``p.alphabet()``.

:param p: the presentation.
:type p: Presentation

:param inverses: the inverses of the letters.
:type inverses: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if :any:`throw_if_bad_alphabet_or_rules` raises an exception.

:raises LibsemigroupsError:
  if :any:`throw_if_bad_inverses` raises an exception when called with
  ``p.alphabet()`` and ``inverses``. This function does not check that the
  values in ``inverses`` are actually inverses for the values in
  ``p.alphabet()``, and balances the relations as described in :any:`balance`
  assuming that this is the case.
)pbdoc");

      m.def(
          "presentation_balance",
          [](Presentation<Word>& p, Word const& letters, Word const& inverses) {
            presentation::balance(p, letters, inverses);
          },
          py::arg("p"),
          py::arg("letters"),
          py::arg("inverses"),
          R"pbdoc(
:sig=(p: Presentation, letters: Word, inverses: Word) -> None:
:only-document-once:

Balance the length of the left-hand and right-hand sides.

This function first sorts the sides of each rule so that the larger
side of the rule is on the left. Then for each rule, while the last
letter of the left-hand side is in *letters*, the last letter of the
left-hand side is removed and the corresponding value in *inverses* is
appended to the end of the right-hand side. Next, while the first
letter of the left-hand side is in *letters*, the first letter of the
left-hand side is removed and the corresponding value in *inverses* is
appended to the front of the right-hand side.

:param p: the presentation.
:type p: Presentation

:param letters: the letters that can be replaced in the left-hand side.
:type letters: :ref:`Word<pseudo_word_type_helper>`

:param inverses: the inverses of the letters.
:type inverses: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if :any:`throw_if_bad_alphabet_or_rules` raises an exception.

:raises LibsemigroupsError:
  if :any:`throw_if_bad_inverses` raises an exception when called with
  *letters* and *inverses*. This does not check that the values in *inverses*
  are actually inverses for the values in *letters*, and balances the relations
  as described above.
)pbdoc");

      m.def(
          "presentation_add_cyclic_conjugates",
          [](Presentation<Word>& p, Word const& relator) {
            presentation::add_cyclic_conjugates(p, relator);
          },
          py::arg("p"),
          py::arg("relator"),
          R"pbdoc(
:sig=(p: Presentation, relator: Word) -> None:
:only-document-once:

Add all cyclic permutations of a word as relators in a presentation.

This function adds one rule with left-hand side ``w`` and right-hand side the
empty word to the presentation *p*, for every cyclic permutation ``w`` of
*relator*.

:param p: the presentation.
:type p: Presentation

:param relator: the word.
:type relator: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if *relator* contains any letters not belonging to ``p.alphabet()``.

:raises LibsemigroupsError:  if *p* does not contain the empty word.)pbdoc");
      m.def("presentation_add_idempotent_rules",
            py::overload_cast<Presentation_&, Word const&>(
                &presentation::add_idempotent_rules<Word>),
            py::arg("p"),
            py::arg("letters"),
            R"pbdoc(
:sig=(p: Presentation, letters: Word) -> None:
:only-document-once:
Add rules that define idempotents.

Adds rules to *p* of the form :math:`a^2 = a` for every letter :math:`a` in
*letters*.

:param p: the presentation to add rules to.
:type p: Presentation

:param letters: the letters to make idempotent.
:type letters: :ref:`Word<pseudo_word_type_helper>`

:raises LibsemigroupsError:
  if any letter in *letters* is not in ``p.alphabet()``.
)pbdoc");

      // We do not bind presentation::find_rule because it returns an iterator
      //
      m.def(
          "presentation_index_rule",
          [](Presentation<Word>& p, Word const& lhs, Word const& rhs) {
            return from_int(presentation::index_rule(p, lhs, rhs));
          },
          py::arg("p"),
          py::arg("lhs"),
          py::arg("rhs"),
          R"pbdoc(
:sig=(p: Presentation, lhs: Word, rhs: Word) -> int | Undefined:
:only-document-once:

Returns the index of a rule or :any:`UNDEFINED`.

This function returns the minimum index ``i`` of *lhs* such that ``p.rules[i +
1]`` equals *rhs*; or :any:`UNDEFINED` if there is no such rule.

:param p: the presentation.
:type p: Presentation

:param lhs: the left-hand side of the rule.
:type lhs: :ref:`Word<pseudo_word_type_helper>`

:param rhs: the right-hand side of the rule.
:type rhs: :ref:`Word<pseudo_word_type_helper>`

:returns: The index of the rule or :any:`UNDEFINED`.
:rtype: int | Undefined

:raises LibsemigroupsError:
  if ``p.throw_if_bad_alphabet_or_rules()`` raises an exception.
)pbdoc");

      m.def(
          "presentation_is_normalized",
          [](Presentation<Word>& p) { return presentation::is_normalized(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> bool:
:only-document-once:

Check if the presentation is normalized.

This function returns ``True`` if the :any:`Presentation.alphabet` of *p* is
``0`` to ``p.alphabet().size() - 1`` and ``False`` otherwise.

:param p: the presentation to check.
:type p: Presentation

:returns: Whether or not the presentation *p* is normalized.
:rtype: bool
)pbdoc");

      m.def("presentation_is_rule",
            py::overload_cast<Presentation_ const&, Word const&, Word const&>(
                &presentation::is_rule<Word>),
            py::arg("p"),
            py::arg("lhs"),
            py::arg("rhs"),
            R"pbdoc(
:sig=(p: Presentation, lhs: Word, rhs: Word) -> bool:
:only-document-once:

Check whether a rule belongs to a presentation.

This function returns ``True`` if *lhs* and *rhs* form a rule in *p*.
That is, if *lhs* occurs in an even index position in ``p.rules``
and *rhs* is the next item in ``p.rules``.

:param p: the presentation.
:type p: Presentation

:param lhs: the left-hand side of the rule.
:type lhs: :ref:`Word<pseudo_word_type_helper>`

:param rhs: the right-hand side of the rule.
:type rhs: :ref:`Word<pseudo_word_type_helper>`

:returns: Whether or not *lhs* and *rhs* form a rule in *p*.
:rtype: bool

:raises LibsemigroupsError:
  if :any:`Presentation.throw_if_bad_alphabet_or_rules` raises an exception.
)pbdoc");

      m.def(
          "presentation_try_detect_inverses",
          [](Presentation<Word>& p) {
            return presentation::try_detect_inverses(p);
          },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> tuple[str | list[int], str | list[int]]:
:only-document-once:

Try to detect group inverses.

This function tries to deduce group theoretic inverses defined by the rules of
the presentation *p* as follows: the rules of the presentation where one
side has length 2 and the other has length 0 are detected. For any such rule we
remember that the first letter is a possible inverse of the second. If rules of
the form ``ab=1`` and ``ba=1`` are detected, then ``a`` has inverse ``b`` and
vice versa. If there are multiple different such rules and we deduce
conflicting values for the inverse of a letter, then an exception is
raised.

:param p: the presentation.
:type p: Presentation

:returns:
  A tuple where the first item consists of letters such that an inverse was
  detected; and the second item consists of the inverses such that the item in
  position ``i`` is the inverse of the letter in position ``i``.
:rtype: tuple[str | list[int], str | list[int]]

:raises LibsemigroupsError:
  if :any:`throw_if_bad_alphabet_or_rules` raises an exception.
:raises LibsemigroupsError:
  if conflicting inverses for any letter are detected.)pbdoc");

      bind_libsemigroups_rule_comparisons<Word, LexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, LexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, LenLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, LenLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevLenLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevLenLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RPOCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RPOCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevRPOCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevRPOCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, WrCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, WrCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevWrCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevWrCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, WtLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, WtLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevWtLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevWtLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, WtLenLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, WtLenLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevWtLenLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevWtLenLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, LenWtLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, LenWtLexCmp<Word>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevLenWtLexCmp<>>(m);
      bind_libsemigroups_rule_comparisons<Word, RevLenWtLexCmp<Word>>(m);

      // Register the callable overloads last since the bound comparators
      // also implement __call__.
      m.def(
          "presentation_are_rules_sorted",
          [](Presentation_ const& p, WordCmp<Word> const& cmp) {
            return presentation::are_rules_sorted(p, rule_cmp(cmp));
          },
          py::arg("p"),
          py::arg("cmp").none(false),
          R"pbdoc(
:sig=(p: Presentation, cmp: collections.abc.Callable[[Word, Word], bool]) -> bool:
:only-document-once:
Check whether the rules are sorted according to *cmp*.

For each rule :math:`u = v`, the word compared by *cmp* is the
concatenation :math:`uv`. The order of the two sides is significant.

:param p: the presentation to check.
:type p: Presentation

:param cmp: a comparison object such as :any:`LexCmp`, or a Python callable
            returning ``True`` if its first word precedes its second.
:type cmp: collections.abc.Callable[[:ref:`Word<pseudo_word_type_helper>`, :ref:`Word<pseudo_word_type_helper>`], bool]

:returns: Whether the rules are sorted.
:rtype: bool

:raises LibsemigroupsError: if ``len(p.rules)`` is odd or *cmp* rejects a letter.

.. seealso:: :any:`sort_rules`.
)pbdoc");
      m.def("presentation_sort_each_rule",
            &presentation::sort_each_rule<Word, WordCmp<Word>>,
            py::arg("p"),
            py::arg("cmp").none(false),
            R"pbdoc(
:sig=(p: Presentation, cmp: collections.abc.Callable[[Word, Word], bool]) -> bool:
:only-document-once:
Order the two sides of each rule according to *cmp*.

Swap the sides of each rule :math:`u = v` for which ``cmp(u, v)`` is
``True``. The order of the rules is unchanged.

:param p: the presentation whose rules should be sorted.
:type p: Presentation

:param cmp: a comparison object such as :any:`LexCmp`, or a Python callable
            returning ``True`` if its first word precedes its second.
:type cmp: collections.abc.Callable[[:ref:`Word<pseudo_word_type_helper>`, :ref:`Word<pseudo_word_type_helper>`], bool]

:returns: Whether any of the rules were changed.
:rtype: bool

:raises LibsemigroupsError: if ``len(p.rules)`` is odd or *cmp* rejects a letter.

:complexity: Linear in the number of rules.

.. doctest::

   >>> from libsemigroups_pybind11 import LexCmp, Presentation, presentation
   >>> p = Presentation("ab")
   >>> p.rules = ["aa", "b", "a", "bb"]
   >>> presentation.sort_each_rule(p, LexCmp())
   True
   >>> p.rules
   ['b', 'aa', 'bb', 'a']
)pbdoc");
      m.def(
          "presentation_sort_rules",
          [](Presentation_& p, WordCmp<Word> const& cmp) {
            presentation::sort_rules(p, rule_cmp(cmp));
          },
          py::arg("p"),
          py::arg("cmp").none(false),
          R"pbdoc(
:sig=(p: Presentation, cmp: collections.abc.Callable[[Word, Word], bool]) -> None:
:only-document-once:
Sort the rules in place according to *cmp*.

For each rule :math:`u = v`, *cmp* compares the concatenation :math:`uv`
with the corresponding words of other rules. The two sides of each rule
stay in their original order.

:param p: the presentation to sort.
:type p: Presentation

:param cmp: a comparison object such as :any:`LexCmp`, or a Python callable
            returning ``True`` if its first word precedes its second.
:type cmp: collections.abc.Callable[[:ref:`Word<pseudo_word_type_helper>`, :ref:`Word<pseudo_word_type_helper>`], bool]

:raises LibsemigroupsError: if ``len(p.rules)`` is odd or *cmp* rejects a letter.

.. seealso:: :any:`are_rules_sorted` and :any:`sort_each_rule`.

.. doctest::

   >>> from libsemigroups_pybind11 import LexCmp, Presentation, presentation
   >>> p = Presentation("ab")
   >>> p.rules = ["b", "a", "aa", "b"]
   >>> presentation.are_rules_sorted(p)
   True
   >>> presentation.are_rules_sorted(p, LexCmp())
   False
   >>> presentation.sort_rules(p, cmp=LexCmp())
   >>> p.rules
   ['aa', 'b', 'b', 'a']
   >>> presentation.are_rules_sorted(p, LexCmp())
   True
)pbdoc");

      m.def(
          "presentation_validate",
          [](Presentation<Word> const& p) { return validate(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: Presentation) -> None:
:only-document-once:

Check if a :any:`Presentation` is valid.

This function checks whether if the :any:`Presentation` object *p* is valid,
meaning that the alphabet is valid, there are an even number of rules in
``p.rules``, and no rule contains a letter that doesn't belong to the
alphabet.

:param p: the presentation to validate.
:type p: Presentation

:raises LibsemigroupsError:
  validating the alphabet of the presentation throws;
:raises LibsemigroupsError:
  ``p.rules.size()`` is odd;
:raises LibsemigroupsError:
  any rule in ``p.rules`` contains a letter not in ``p.alphabet()`` ; or
:raises LibsemigroupsError:
  any rule is empty and ``p.contains_empty_word()`` is ``False``.);
)pbdoc");
    }  // bind_present

    template <typename Word>
    void bind_inverse_present(py::module& m, std::string const& name) {
      using InversePresentation_ = InversePresentation<Word>;

      py::class_<InversePresentation_, Presentation<Word>> thing(m,
                                                                 name.c_str(),
                                                                 R"pbdoc(
An implementation of inverse presentations for semigroups or monoids.

This class can be used to construct inverse presentations for semigroups or
monoids and is intended to be used as the input to other algorithms in
|libsemigroups_pybind11|.

This class inherits from :any:`Presentation`.)pbdoc");
      thing.def("__repr__", [](InversePresentation_ const& p) -> std::string {
        return to_human_readable_repr(p);
      });
      thing.def(py::init<Alphabet<Word> const&>());
      thing.def(py::init<Word const&>());
      thing.def(py::init<Alphabet<Word> const&, Alphabet<Word> const&>());
      thing.def(py::init<Word const&, Word const&>());
      thing.def(py::init<size_t>());
      // TODO(v2): not sure why the next one exists
      thing.def(py::init<Presentation<Word> const&>(), R"pbdoc(
:sig=(self: InversePresentation, p: Presentation) -> None:
Construct an InversePresentation from a Presentation.

Construct an :any:`InversePresentation`, initially with empty inverses,
from a :any:`Presentation`.

:param p: the presentation to construct from.
:type p: Presentation
)pbdoc");
      thing.def(py::init<>(), R"pbdoc(
:sig=(self: InversePresentation) -> None:
Default constructor.

Constructs an empty :any:`InversePresentation` with no rules, no alphabet, and
no inverses.)pbdoc");
      thing.def(
          "copy",
          [](InversePresentation_ const& self) {
            return std::make_unique<InversePresentation_>(self);
          },
          R"pbdoc(
:sig=(self: InversePresentation) -> InversePresentation:

Copy a :any:`InversePresentation` object.

:returns: A copy.
:rtype: InversePresentation
)pbdoc");
      thing.def("__copy__", [](InversePresentation_ const& that) {
        return std::make_unique<InversePresentation_>(that);
      });

      thing.def(
          "inverse",
          py::overload_cast<typename InversePresentation_::native_letter_type>(
              &InversePresentation_::inverse, py::const_),
          py::arg("x"),
          R"pbdoc(
:sig=(self: InversePresentation, x: Letter) -> Letter:
Return the inverse of a letter in the alphabet.

Returns the inverse of the letter *x*.

:param x: the letter whose inverse is sought.
:type x: :ref:`Letter<pseudo_letter_type_inv_class>`

:returns: The inverse of *x*.
:rtype: :ref:`Letter<pseudo_letter_type_inv_class>`

:raises LibsemigroupsError:
  if no inverses have been set, or if ``index(x)`` raises an exception.
)pbdoc");
      thing.def(
          "inverses",
          [](InversePresentation_& self) { return self.inverses(); },
          R"pbdoc(
:sig=(self: InversePresentation) -> Word:
Return the inverse of each letter in the alphabet.

Returns the inverse of each letter in the alphabet.

:returns: The inverses.
:rtype: :ref:`Word<pseudo_word_type_inv_class>`
)pbdoc");
      thing.def(
          "inverses",
          [](InversePresentation_&                           self,
             typename InversePresentation_::word_type const& w) {
            return self.inverses(w);
          },
          py::arg("w"),
          R"pbdoc(
:sig=(self: InversePresentation, w: Word) -> InversePresentation:
Set the inverse of each letter in the alphabet.

:param w: a word containing the inverses.
:type w: :ref:`Word<pseudo_word_type_inv_class>`

:returns: *self*.
:rtype: InversePresentation

:raises LibsemigroupsError:
  if the alphabet contains duplicate letters.
:raises LibsemigroupsError:
  if the inverses do not act as semigroup inverses.

.. note::

      Whilst the alphabet is not specified as an argument to this function, it
      is necessary to validate the alphabet here; a specification of inverses
      cannot make sense if the alphabet contains duplicate letters.

.. seealso::

      * :any:`Presentation.throw_if_alphabet_has_duplicates`
      * :any:`presentation.throw_if_bad_inverses`
)pbdoc");
      thing.def(
          "throw_if_bad_alphabet_rules_or_inverses",
          py::overload_cast<>(
              &InversePresentation_::throw_if_bad_alphabet_rules_or_inverses,
              py::const_),
          R"pbdoc(
:sig=(self: InversePresentation) -> None:

Check if the :any:`InversePresentation` is valid.

Check if the :any:`InversePresentation` is valid. Specifically, check that the
alphabet does not contain duplicate letters, that all rules only contain letters
defined in the alphabet, and that the inverses act as semigroup inverses.

:raises LibsemigroupsError:
      if the alphabet contains duplicate letters.
:raises LibsemigroupsError:
      if the rules contain letters not defined in the alphabet.
:raises LibsemigroupsError:
      if the inverses do not act as semigroup inverses.

.. seealso::

      * :any:`Presentation.throw_if_bad_alphabet_or_rules`
      * :any:`presentation.throw_if_bad_inverses`
)pbdoc");

      // NOTE: we add py::prepend() so that the overloads below occur before the
      // overloads above, and hence are selected.

      m.def("presentation_normalize_alphabet",
            py::overload_cast<InversePresentation_&>(
                &presentation::normalize_alphabet<Word>),
            py::arg("p"),
            py::prepend());

      m.def(
          "presentation_change_alphabet",
          [](InversePresentation_& p, Word const& new_alphabet) {
            presentation::change_alphabet(p, new_alphabet);
          },
          py::arg("p"),
          py::arg("new_alphabet"),
          py::prepend());

      m.def(
          "presentation_make_semigroup",
          [](InversePresentation_& p) {
            return from_int(presentation::make_semigroup<Word>(p));
          },
          py::arg("p"),
          py::prepend());

      m.def(
          "presentation_replace_word_with_new_generator",
          [](InversePresentation_& p, Word const& w) {
            return presentation::replace_word_with_new_generator(p, w);
          },
          py::arg("p"),
          py::arg("w"),
          py::prepend());

      m.def("presentation_remove_redundant_generators",
            py::overload_cast<InversePresentation_&>(
                &presentation::remove_redundant_generators<Word>),
            py::arg("p"),
            py::prepend());

      m.def("presentation_greedy_reduce_length",
            py::overload_cast<InversePresentation_&>(
                &presentation::greedy_reduce_length<Word>),
            py::arg("p"),
            py::prepend());

      m.def("presentation_greedy_reduce_length_and_number_of_gens",
            py::overload_cast<InversePresentation_&>(
                &presentation::greedy_reduce_length_and_number_of_gens<Word>),
            py::arg("p"),
            py::prepend());

      m.def(
          "presentation_validate",
          [](InversePresentation<Word> const& p) { return validate(p); },
          py::arg("p"),
          R"pbdoc(
:sig=(p: InversePresentation) -> None:
:only-document-once:

Check if an :any:`InversePresentation` is valid.

This function checks whether if the :any:`InversePresentation` object *p* is
valid, meaning that the alphabet is valid, the inverses are valid, there are an
even number of rules in ``p.rules`` , no rule contains a letter that doesn't
belong to the alphabet.

:param p: the presentation to validate.
:type p: InversePresentation

:raises LibsemigroupsError:
  validating the alphabet of the presentation throws;
:raises LibsemigroupsError:
  the inverses are invalid;
:raises LibsemigroupsError:
  ``p.rules.size()`` is odd;
:raises LibsemigroupsError:
  any rule in ``p.rules`` contains a letter not in ``p.alphabet()`` ; or
:raises LibsemigroupsError:
  any rule is empty and ``p.contains_empty_word()`` is ``False``.);
)pbdoc",
          py::prepend());

      m.def(
          "presentation_invert",
          [](InversePresentation<Word> const& p, Word const& w) {
            return presentation::invert(p, w);
          },
          py::arg("p"),
          py::arg("word"),
          R"pbdoc(
:sig=(p: InversePresentation, word: str | list[int]) -> str | list[int]:
:only-document-once:

Invert a word.

Returns the inverse of *word* according to the inverses specified by *p*.
More precisely, if *word* is :math:`x_1 \cdots x_n`, then the return value
is :math:`x_n^{-1} \cdots x_1^{-1}`.

:param p: the inverse presentation specifying the inverse of every letter.
:type p: InversePresentation

:param word: the word to invert.
:type word: str | list[int]

:returns: The inverse of *word*.
:rtype: str | list[int]

:raises LibsemigroupsError:
  if *p* is not valid, or if *word* contains a letter that does not belong to
  the alphabet of *p*.

.. doctest::

   >>> from libsemigroups_pybind11 import InversePresentation, presentation
   >>> p = InversePresentation("aAbB", "AaBb")
   >>> presentation.invert(p, "abA")
   'aBA'
)pbdoc");

      // NOTE: we cannot at present meaningfully expose the function below since
      // pybind11 will copy any list[int] passed to it, and so the inplace
      // inversion doesn't do anything. We could implement a pure python version
      // that did change its argument, but that'd defeat the purpose since it'd
      // need to copy everything.
      //       m.def(
      //           "presentation_invert_inplace",
      //           [](InversePresentation<Word> const& p, Word& w) {
      //             presentation::invert_inplace(p, w);
      //           },
      //           py::arg("p"),
      //           py::arg("word"),
      //           R"pbdoc(
      // :sig=(p: InversePresentation, w: str | list[int]) -> None:
      // :only-document-once:
      //
      // Invert a word in-place.
      //
      // Replaces *word* with its inverse according to the inverses specified by
      // *p*. More precisely, if *word* is :math:`x_1 \cdots x_n` , then it is
      // replaced by :math:`x_n^{-1} \cdots x_1^{-1}`.
      //
      // :param p: the inverse presentation specifying the inverse of every
      // letter. :type p: InversePresentation
      //
      // :param word: the word to invert.
      // :type word: Word
      //
      // :raises LibsemigroupsError:
      //   if *p* is not valid, or if *word* contains a letter that does not
      //   belong to the alphabet of *p*.
      // )pbdoc");
    }  // bind_inverse_present
  }    // namespace

  void init_present(py::module& m) {
    bind_rules_view<word_type>(m, "RulesWord");
    bind_rules_view<std::string>(m, "RulesString");
    bind_present<word_type>(m, "PresentationWord");
    bind_present<std::string>(m, "PresentationString");
  }

  void init_inverse_present(py::module& m) {
    bind_inverse_present<word_type>(m, "InversePresentationWord");
    bind_inverse_present<std::string>(m, "InversePresentationString");
  }
}  // namespace libsemigroups
