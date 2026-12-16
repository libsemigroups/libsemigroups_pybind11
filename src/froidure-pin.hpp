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

// This file exists so that we can split calls to the function
// bind_froidure_pin_* into multiple translation units, to decrease build times.

#ifndef SRC_FROIDURE_PIN_HPP_
#define SRC_FROIDURE_PIN_HPP_

#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include <libsemigroups/detail/tce.hpp>
#include <libsemigroups/froidure-pin.hpp>

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "kbe.hpp"
#include "main.hpp"

namespace libsemigroups {
  // Functionality that doesn't depend on the Element type is bound by this
  // function
  template <typename FroidurePin_>
  void
  bind_froidure_pin_core(py::module&                                m,
                         py::class_<FroidurePin_, FroidurePinBase>& thing) {
    thing.def("__repr__",
              [](FroidurePin_ const& x) { return to_human_readable_repr(x); });

    thing.def("__copy__", [](FroidurePin_ const& self) {
      return std::make_unique<FroidurePin_>(self);
    });

    thing.def(
        "init",
        [](FroidurePin_& self) -> FroidurePin_& { return self.init(); },
        R"pbdoc(
:sig=(self: FroidurePin) -> FroidurePin:

Reinitialize a :any:`FroidurePin` object.

This function re-initializes a :any:`FroidurePin` object so that it is in
the same state as if it had just been default constructed.

:returns: *self*.
:rtype: FroidurePin
)pbdoc");

    thing.def(
        "copy",
        [](FroidurePin_ const& self) {
          return std::make_unique<FroidurePin_>(self);
        },
        R"pbdoc(
:sig=(self: FroidurePin) -> FroidurePin:

Copy a :any:`FroidurePin` object.

:returns: A copy.
:rtype: FroidurePin
)pbdoc");

    thing.def(
        "position_of_generator",
        [](FroidurePinBase const& self, size_t i) {
          return self.position_of_generator(i);
        },
        py::arg("i"),
        R"pbdoc(
:sig=(self: FroidurePin, i: int) -> int:

Returns the position of the generator with specified index.

In many cases :any:`FroidurePin.current_position` called with argument *i* will
return *i*, examples of when this will not be the case are:

* there are duplicate generators;
* :any:`FroidurePin.add_generators` was called after the semigroup was
  already partially enumerated.

:param i: the index of the generator.
:type i: int

:returns: The position of the generator with index *i*.
:rtype: int

:raises LibsemigroupsError:
  if *i* is greater than or equal to :any:`FroidurePin.number_of_generators`.

:complexity: Constant.
)pbdoc");

    thing.def("fast_product",
              py::overload_cast<typename FroidurePin_::element_index_type,
                                typename FroidurePin_::element_index_type>(
                  &FroidurePin_::fast_product, py::const_),
              py::arg("i"),
              py::arg("j"),
              R"pbdoc(
:sig=(self: FroidurePin, i: int, j: int) -> int:

Multiply elements via their indices.

This function returns the position of the product of the element with
index *i* and the element with index *j*.

This function either:

* follows the path in the right or left Cayley graph from *i* to *j*,
  whichever is shorter using :any:`froidure_pin.product_by_reduction`; or

* multiplies the elements in positions *i* and *j* together;

whichever is better.

For example, if the complexity of the multiplication is linear and *self* is
a semigroup of transformations of degree 20, and the shortest paths in the left
and right Cayley graphs from *i* to *j* are of length 100 and 1131, then it is
better to just multiply the transformations together.

:param i: the index of the first element to multiply.
:type i: int

:param j: the index of the second element to multiply.
:type j: int

:returns: The index of the product.
:rtype: int

:raises LibsemigroupsError:
    if *i* or *j* is greater than or equal to
    :any:`FroidurePin.current_size`.
)pbdoc");

    thing.def("is_finite",
              py::overload_cast<>(&FroidurePin_::is_finite, py::const_),
              R"pbdoc(
:sig=(self: FroidurePin) -> tril:

Check finiteness.

This function returns :any:`tril.true` if the semigroup represented by *self*
is finite, :any:`tril.false` if it is infinite, and :any:`tril.unknown` if it
is not known. For some types of elements, such as matrices over the integers,
for example, it is undecidable, in general, if the semigroup generated by these
elements is finite or infinite. On the other hand, for other types, such as
transformation, the semigroup is always finite.

:returns:
   If the :any:`FroidurePin` object is finite, or not finite, or it isn't possible to
   answer this question without performing a full enumeration.
:rtype:
   tril
)pbdoc");

    thing.def("is_idempotent",
              py::overload_cast<typename FroidurePin_::element_index_type>(
                  &FroidurePin_::is_idempotent),
              py::arg("i"),
              R"pbdoc(
:sig=(self: FroidurePin, i: int) -> bool:

Check if an element is an idempotent via its index.

This function returns ``True`` if the element in position *i* is an
idempotent and ``False`` if it is not.

:param i: the index of the element.
:type i: int

:returns: A value of type ``bool``.
:rtype: bool

:raises LibsemigroupsError:
  if *i* is greater than or equal to the size of the :any:`FroidurePin`
  instance.
)pbdoc");

    thing.def(
        "number_of_generators",
        py::overload_cast<>(&FroidurePin_::number_of_generators, py::const_),
        R"pbdoc(
:sig=(self: FroidurePin) -> int:

Returns the number of generators.

This function returns the number of generators of a :any:`FroidurePin` instance.

:returns:
   The number of generators.
:rtype:
   int
)pbdoc");

    thing.def("number_of_idempotents",
              py::overload_cast<>(&FroidurePin_::number_of_idempotents),
              R"pbdoc(
:sig=(self: FroidurePin) -> int:

Returns the number of idempotents.

This function returns the number of idempotents in the semigroup represented by
a :any:`FroidurePin` instance. Calling this function triggers a full enumeration.

:returns:
   The number of idempotents.
:rtype:
   int
)pbdoc");

    thing.def("reserve",
              py::overload_cast<size_t>(&FroidurePin_::reserve),
              py::arg("val"),
              R"pbdoc(
:sig=(self: FroidurePin, val: int) -> FroidurePin:

Requests the given capacity for elements.

The parameter *val* is also used to initialise certain data members of a
:any:`FroidurePin` instance. If you know a good upper bound for the size of
your semigroup, then it might be a good idea to call this function with that
upper bound as an argument; this can significantly improve the performance of
the :any:`Runner.run` function, and consequently every other function too.

:param val: the number of elements to reserve space for.
:type val: int

:returns: *self*.
:rtype: FroidurePin
)pbdoc");

    thing.def("to_sorted_position",
              py::overload_cast<typename FroidurePin_::element_index_type>(
                  &FroidurePin_::to_sorted_position),
              py::arg("i"),
              R"pbdoc(
:sig=(self: FroidurePin, i: int) -> int | Undefined:

Returns the sorted index of an element via its index.

This function returns the position of the element with index *i* when the
elements are sorted, or :any:`UNDEFINED` if *i* is greater than
:any:`FroidurePin.size`.

:param i: the index of the element.
:type i: int

:returns: The sorted position of the element with position *i*.
:rtype: int | Undefined
 )pbdoc");

    ////////////////////////////////////////////////////////////////////////
    // Helper functions
    ////////////////////////////////////////////////////////////////////////

    m.def(
        "froidure_pin_current_position",
        [](FroidurePinBase const& fpb, word_type const& w) {
          return from_int(froidure_pin::current_position(fpb, w));
        },
        py::arg("fpb"),
        py::arg("w"),
        R"pbdoc(
:sig=(fp: FroidurePin, w: list[int]) -> int | Undefined:
:only-document-once:

Returns the position corresponding to a word.

This function returns the position in *fp* corresponding to the word
*w* (in the generators). No enumeration is performed, and :any:`UNDEFINED`
is returned if the position of the element corresponding to *w* cannot be
determined.

:param fp: the :any:`FroidurePin` instance.
:type fp: FroidurePin

:param w: a word in the generators.
:type w: list[int]

:returns: The current position of the element represented by a word.
:rtype: int | Undefined

:raises LibsemigroupsError:
    if *w* contains a value that is not strictly less than
    :any:`FroidurePin.number_of_generators`.

:complexity: :math:`O(n)` where :math:`n` is the length of the word *w*.
  )pbdoc");

    m.def(
        "froidure_pin_equal_to",
        [](FroidurePin_& fp, word_type const& x, word_type const& y) {
          return froidure_pin::equal_to(fp, x, y);
        },
        py::arg("fp"),
        py::arg("x"),
        py::arg("y"),
        R"pbdoc(
:sig=(fp: FroidurePin, x: list[int], y: list[int]) -> bool:
:only-document-once:

Check equality of words in the generators.

This function returns ``True`` if the parameters *x* and *y* represent the same
element of *fp* and ``False`` otherwise.

:param fp: the :any:`FroidurePin` instance.
:type fp: FroidurePin

:param x: the first word for comparison.
:type x: list[int]

:param y: the second word for comparison.
:type y: list[int]

:returns: Whether or not the words *x* and *y* represent the same element.
:rtype: bool

:raises LibsemigroupsError:
    if *x* or *y* contains any value that is not strictly less than
    :any:`FroidurePin.number_of_generators`.

.. note::
    No enumeration of *fp* is triggered by calls to this function.)pbdoc");

    // Documented in the Element overload.
    m.def(
        "froidure_pin_factorisation",
        [](FroidurePinBase& fpb, FroidurePinBase::element_index_type pos) {
          return froidure_pin::factorisation(fpb, pos);
        },
        py::arg("fpb"),
        py::arg("pos"),
        R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
:only-document-once:

Returns a word containing a factorisation (in the generators) of an
element.

This function returns a word in the generators that equals the given element
*x*. The key difference between this function and :any:`minimal_factorisation`,
is that the resulting factorisation may not be minimal.

:param fp: the :any:`FroidurePin` instance.
:type fp: FroidurePin

:param x: a possible element, or index of element, to factorise.
:type x: Element | int

:returns: A word in the generators which evaluates to *x*.
:rtype: list[int]

:raises LibsemigroupsError:
  if *x* is an ``Element`` and *x* does not belong to *fp*.

:raises LibsemigroupsError:
  if *x* is an :any:`int` and *x* is greater than or equal to :any:`FroidurePin.size`.

)pbdoc");

    m.def(
        "froidure_pin_minimal_factorisation",
        [](FroidurePin_& fp, size_t i) {
          return froidure_pin::minimal_factorisation(fp, i);
        },
        py::arg("fp"),
        py::arg("i"),
        R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
:only-document-once:
Returns a word containing a minimal factorisation (in the generators)
of an element.

This function returns the short-lex minimum word (if any) in the generators
that evaluates to *x*.

:param fp: the :any:`FroidurePin` instance.
:type fp: FroidurePin

:param x: a possible element, or index of element, to factorise.
:type x: Element | int

:returns: A word in the generators that evaluates to *x*.
:rtype: list[int]

:raises LibsemigroupsError:
  if *x* is an ``Element`` and *x* does not belong to *fp*.

:raises LibsemigroupsError:
  if *x* is an :any:`int` and *x* is greater than or equal to :any:`FroidurePin.size`.
)pbdoc");

    m.def(
        "froidure_pin_position",
        [](FroidurePin_& fp, word_type const& w) {
          return froidure_pin::position(fp, w);
        },
        py::arg("fp"),
        py::arg("w"),
        R"pbdoc(
:sig=(fp: FroidurePin, w: list[int]) -> int:
:only-document-once:

Returns the position corresponding to a word.

This function returns the position in *fp* corresponding to the word *w*. A
full enumeration is triggered by calls to this function.

:param fp: the :any:`FroidurePin` instance.
:type fp: FroidurePin

:param w: a word in the generators.
:type w: list[int]

:returns: The position of the element represented by a word.
:rtype: int

:raises LibsemigroupsError:
    if *w* contains any values that are not strictly less than
    :any:`FroidurePin.number_of_generators`.

:complexity: :math:`O(n)` where :math:`n` is the length of the word *w*.)pbdoc");
  }  // bind_froidure_pin_core

  template <typename FroidurePin_>
  auto from_element(FroidurePin_ const&                    fp,
                    typename FroidurePin_::const_reference x) {
    return ElementStateful<FroidurePin_>(x, fp.state().get());
  }

  template <typename FroidurePin_,
            typename Range,
            typename = std::enable_if_t<rx::is_input_range<Range>::value>>
  auto from_element(FroidurePin_ const& fp, Range r) {
    auto rr
        = r | rx::transform([&fp](typename FroidurePin_::const_reference x) {
            return from_element(fp, x);
          });
    return py::make_iterator(rx::begin(rr), rx::end(rr));
  }

  template <typename FroidurePin_, typename Iterator>
  auto from_element(FroidurePin_ const& fp, Iterator first, Iterator last) {
    return from_element(fp, rx::iterator_range(first, last));
  }

  template <typename FroidurePin_>
  typename FroidurePin_::const_reference
  to_element(ElementStateful<FroidurePin_> const& x) {
    return x.element;
  }

  template <typename FroidurePin_>
  auto to_element(std::vector<ElementStateful<FroidurePin_>> const& vec) {
    std::vector<typename FroidurePin_::element_type> copy;
    for (auto const& x : vec) {
      copy.push_back(x.element);
    }
    return copy;
  }

  template <typename FroidurePin_,
            typename Word,
            typename = std::enable_if_t<std::is_same_v<std::string, Word>
                                        || std::is_same_v<word_type, Word>>>
  typename FroidurePin_::element_type to_element(FroidurePin_ const& fp,
                                                 Word const&         x) {
    return typename FroidurePin_::element_type(*fp.state().get(), x);
  }

  template <typename FroidurePin_,
            typename Word,
            typename = std::enable_if_t<!std::is_integral_v<Word>>>
  std::vector<typename FroidurePin_::element_type>
  to_element(FroidurePin_ const& fp, std::vector<Word> const& vec) {
    std::vector<typename FroidurePin_::element_type> copy;
    for (auto const& x : vec) {
      copy.push_back(to_element(fp, x));
    }
    return copy;
  }

  template <typename Element>
  void bind_froidure_pin_stateful(py::module& m, std::string const& name) {
    using FroidurePin_ = FroidurePin<Element>;

    static_assert(!std::is_void_v<typename FroidurePin_::state_type>);

    std::string pyclass_name = std::string("FroidurePin") + name;
    py::class_<FroidurePin_, FroidurePinBase> thing(m, pyclass_name.c_str());

    bind_froidure_pin_core(m, thing);

    if constexpr (!std::is_same_v<detail::TCE, Element>) {
      // TODO implement for TCE also
      using Word = typename Element::native_word_type;
      thing.def(
          py::init([](std::vector<ElementStateful<FroidurePin_>> const& gens) {
            using state_type       = typename FroidurePin_::state_type;
            auto         real_gens = to_element(gens);
            FroidurePin_ result(
                std::make_shared<state_type>(*gens[0].state_ptr));
            result.add_generators(real_gens.begin(), real_gens.end());
            return result;
          }));

      thing.def(
          "__getitem__",
          [](FroidurePin_& self, size_t i) {
            return from_element(self, self.at(i));
          },
          py::is_operator());

      thing.def("__iter__", [](FroidurePin_& self) {
        self.run();
        return from_element(self, self.begin(), self.end());
      });

      thing.def("add_generator",
                [](FroidurePin_&                        self,
                   ElementStateful<FroidurePin_> const& x) -> FroidurePin_& {
                  return self.add_generator(to_element(x));
                });

      thing.def("add_generator",
                [](FroidurePin_& self, Word const& x) -> FroidurePin_& {
                  return self.add_generator(to_element(self, x));
                });

      thing.def("add_generators",
                [](FroidurePin_&                                     self,
                   std::vector<ElementStateful<FroidurePin_>> const& gens)
                    -> FroidurePin_& {
                  froidure_pin::add_generators(self, to_element(gens));
                  return self;
                });

      thing.def("add_generators",
                [](FroidurePin_&            self,
                   std::vector<Word> const& gens) -> FroidurePin_& {
                  froidure_pin::add_generators(self, to_element(self, gens));
                  return self;
                });

      thing.def("closure",
                [](FroidurePin_&                                     self,
                   std::vector<ElementStateful<FroidurePin_>> const& gens)
                    -> FroidurePin_& {
                  froidure_pin::closure(self, to_element(gens));
                  return self;
                });

      thing.def("closure",
                [](FroidurePin_&            self,
                   std::vector<Word> const& gens) -> FroidurePin_& {
                  froidure_pin::closure(self, to_element(self, gens));
                  return self;
                });

      thing.def("contains",
                [](FroidurePin_& self, ElementStateful<FroidurePin_> const& x) {
                  return self.contains(to_element(x));
                });

      thing.def("contains", [](FroidurePin_& self, Word const& x) {
        return self.contains(to_element(self, x));
      });

      thing.def("copy_add_generators",
                [](FroidurePin_&                                     self,
                   std::vector<ElementStateful<FroidurePin_>> const& gens)
                    -> FroidurePin_ {
                  return froidure_pin::copy_add_generators(self,
                                                           to_element(gens));
                });

      thing.def("copy_add_generators",
                [](FroidurePin_&            self,
                   std::vector<Word> const& gens) -> FroidurePin_ {
                  return froidure_pin::copy_add_generators(
                      self, to_element(self, gens));
                });

      thing.def("copy_closure",
                [](FroidurePin_&                                     self,
                   std::vector<ElementStateful<FroidurePin_>> const& gens)
                    -> FroidurePin_ {
                  return froidure_pin::copy_closure(self, to_element(gens));
                });

      thing.def("copy_closure",
                [](FroidurePin_&            self,
                   std::vector<Word> const& gens) -> FroidurePin_ {
                  return froidure_pin::copy_closure(self,
                                                    to_element(self, gens));
                });

      thing.def("current_elements", [](FroidurePin_ const& self) {
        return from_element(self, self.begin(), self.end());
      });

      thing.def(
          "current_position",
          [](FroidurePin_ const& self, ElementStateful<FroidurePin_> const& x) {
            return from_int(self.current_position(to_element(x)));
          });

      thing.def("current_position", [](FroidurePin_& self, Word const& x) {
        return from_int(self.current_position(to_element(self, x)));
      });

      thing.def("generator", [](FroidurePin_ const& self, size_t i) {
        return from_element(self, self.generator(i));
      });

      thing.def("idempotents", [](FroidurePin_& self) {
        return from_element(
            self, self.cbegin_idempotents(), self.cend_idempotents());
      });

      thing.def("init",
                [](FroidurePin_&                                     self,
                   std::vector<ElementStateful<FroidurePin_>> const& gens)
                    -> FroidurePin_& {
                  return froidure_pin::init(self, to_element(gens));
                });

      thing.def("init",
                [](FroidurePin_&            self,
                   std::vector<Word> const& gens) -> FroidurePin_& {
                  return froidure_pin::init(self, to_element(self, gens));
                });

      thing.def("position",
                [](FroidurePin_& self, ElementStateful<FroidurePin_> const& x) {
                  return self.position(to_element(x));
                });

      thing.def("position", [](FroidurePin_& self, Word const& x) {
        return self.position(to_element(self, x));
      });

      thing.def("sorted_at", [](FroidurePin_& self, size_t i) {
        return from_element(self, self.sorted_at(i));
      });

      thing.def("sorted_position",
                [](FroidurePin_& self, ElementStateful<FroidurePin_> const& x) {
                  return self.sorted_position(to_element(x));
                });

      thing.def("sorted_position", [](FroidurePin_& self, Word const& x) {
        return self.sorted_position(to_element(self, x));
      });

      thing.def("sorted_elements", [](FroidurePin_& self) {
        return from_element(self, self.cbegin_sorted(), self.cend_sorted());
      });

      ////////////////////////////////////////////////////////////////////////
      // Helpers
      ////////////////////////////////////////////////////////////////////////

      m.def(
          "froidure_pin_factorisation",
          [](FroidurePin_& fp, ElementStateful<FroidurePin_> const& x) {
            return froidure_pin::factorisation(fp, to_element(x));
          },
          R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
)pbdoc");

      m.def(
          "froidure_pin_factorisation",
          [](FroidurePin_& fp, Word const& x) {
            return froidure_pin::factorisation(fp, to_element(fp, x));
          },
          R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
)pbdoc");

      m.def(
          "froidure_pin_minimal_factorisation",
          [](FroidurePin_& fp, ElementStateful<FroidurePin_> const& x) {
            return froidure_pin::minimal_factorisation(fp, to_element(x));
          },
          R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
)pbdoc");

      m.def(
          "froidure_pin_minimal_factorisation",
          [](FroidurePin_& fp, Word const& x) {
            return froidure_pin::minimal_factorisation(fp, to_element(fp, x));
          },
          R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
)pbdoc");

      m.def("froidure_pin_to_element",
            [](FroidurePin_& fp, word_type const& w) {
              return from_element(fp, froidure_pin::to_element(fp, w));
            });
    }
  }  // bind_froidure_pin_stateful

  // Keep the two groups of five orders in separate translation units.
  void bind_froidure_pin_kbe_1(py::module& m);
  void bind_froidure_pin_kbe_2(py::module& m);
}  // namespace libsemigroups

#endif  // SRC_FROIDURE_PIN_HPP_
