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

// C++ stl headers....
#include <memory>  // for make_unique
#include <string>

// libsemigroups headers
#include <libsemigroups/bipart.hpp>
#include <libsemigroups/bmat8.hpp>
#include <libsemigroups/detail/ke.hpp>
#include <libsemigroups/froidure-pin.hpp>
#include <libsemigroups/hpcombi.hpp>
#include <libsemigroups/matrix.hpp>
#include <libsemigroups/pbr.hpp>
#include <libsemigroups/transf.hpp>

// pybind11....
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <type_traits>

// libsemigroups_pybind11....
#include "froidure-pin.hpp"
#include "main.hpp"  // for init_froidure_pin

namespace libsemigroups {
  namespace py = pybind11;

  namespace {

    template <typename Element>
    void bind_froidure_pin_stateless(py::module& m, std::string const& name) {
      using FroidurePin_ = FroidurePin<Element>;

      static_assert(std::is_void_v<typename FroidurePin_::state_type>);

      std::string pyclass_name = std::string("FroidurePin") + name;
      py::class_<FroidurePin_, FroidurePinBase> thing(
          m,
          pyclass_name.c_str(),
          // To change the top-level signature of a class, :sig=...: should be
          // specified here in the class docstring. This is most likely the
          // desired behaviour if a constructor is not overloaded.
          // If the constructor is overloaded and the signature of an
          // individual overload is to be changed, :sig=...: should be
          // specified in the docstring of that py::init function.
          R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> None:

Class implementing the Froidure-Pin algorithm.

A :any:`FroidurePin` instance represents a semigroup or monoid defined by a
collection of generators such as transformations, partial permutations, or
matrices.

In the following documentation the type of the elements of the semigroup
represented by a :any:`FroidurePin` instance is denoted by ``Element``.

The class :any:`FroidurePin` implements the Froidure-Pin algorithm as described
in the article :cite:`Froidure1997aa`. A :any:`FroidurePin` instance is defined
by a generating set, and the main function is :any:`Runner.run`, which
implements the Froidure-Pin Algorithm. If :any:`Runner.run` is invoked and
:any:`Runner.finished` returns ``True``, then the size :any:`FroidurePin.size`,
the left and right Cayley graphs :any:`FroidurePin.left_cayley_graph` and
:any:`FroidurePin.right_cayley_graph` are determined, and a confluent
terminating presentation :any:`froidure_pin.rules` for the semigroup is known.

.. seealso:: :any:`Runner`.

.. |name| replace:: :any:`FroidurePin`

.. include:: ../../_static/runner_non_inherit.rst
)pbdoc");

      bind_froidure_pin_core(m, thing);

      // thing.attr("Element") = py::class_<Element>(m);
      thing.def("__getitem__",
                py::overload_cast<typename FroidurePin_::element_index_type>(
                    &FroidurePin_::at),
                py::is_operator());
      thing.def("__iter__", [](FroidurePin_& self) {
        self.run();
        return py::make_iterator(self.begin(), self.end());
      });

      thing.def(
          "current_elements",
          [](FroidurePin_ const& self) {
            return py::make_iterator(self.begin(), self.end());
          },
          R"pbdoc(
:sig=(self: FroidurePin) -> collections.abc.Iterator[Element]:

Returns an iterator yielding the so-far enumerated elements.

This function returns an iterator yielding the so-far enumerated elements.
Calling this function does not trigger any enumeration.

:param self: the :any:`FroidurePin` instance.
:type self: FroidurePin

:returns: An iterator yielding the so-far enumerated elements.
:rtype: collections.abc.Iterator[Element]
)pbdoc");

      thing.def(py::init([](std::vector<Element> const& gens) {
                  return make<FroidurePin>(gens);
                }),
                py::arg("gens"),
                R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> None:

Construct from a list of generators.

This function constructs a :any:`FroidurePin` instance with generators
in the list *gens*.

:param gens: the list of generators.
:type gens: list[Element]

:raises LibsemigroupsError: if the generators do not all have the same degree.
)pbdoc");

      // This function should really throw a ValueError if the degree of x is
      // incompatible with the existing degree, but this doesn't get detected
      // at the Python level, so a LibsemigroupsError is thrown instead. It
      // would be possible to intercept this, but it probably isn't worth the
      // effort.

      thing.def("add_generator",
                py::overload_cast<typename FroidurePin_::const_reference>(
                    &FroidurePin_::add_generator),
                py::arg("x"),
                R"pbdoc(
:sig=(self: FroidurePin, x: Element) -> FroidurePin:

Add a copy of an element to the generators.

This function can be used to add new generators to an existing
:any:`FroidurePin` instance in such a way that any previously enumerated data
is preserved and not recomputed, or copied. This can be faster than recomputing
the semigroup generated by the old generators and the new generators. This
function changes the semigroup in-place, thereby invalidating possibly
previously known data about the semigroup, such as the left or right Cayley
graphs, number of idempotents, and so on.

The generator in *x* is added regardless of whether or not it is already an
element of the semigroup. After calling this function the generator *x* will be
the generator with the largest index. There can be duplicate generators and
although they do not count as distinct elements, they do count as distinct
generators.

The :any:`FroidurePin` instance is returned in a state where all of the
previously enumerated elements which had been multiplied by all of the old
generators, have now been multiplied by all of the old and new generators. This
means that after this function is called the semigroup might contain many more
elements than before (whether it is fully enumerating or not).

:param x: the generator to add.
:type x: Element

:returns: *self*.
:rtype: FroidurePin

:raises LibsemigroupsError:
   if the degree of *x* is incompatible with the existing degree (if any).

:raises TypeError:
   if *x* is not of the same type as the existing generators (if any).
)pbdoc");

      thing.def(
          "add_generators",
          [](FroidurePin_&               self,
             std::vector<Element> const& gens) -> FroidurePin_& {
            froidure_pin::add_generators(self, gens);
            return self;
          },
          py::arg("gens"),
          R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> FroidurePin:

Add a list of generators.

See :any:`add_generator` for a detailed description.

:param gens: the list of generators.
:type gens: list[Element]

:returns: *self*.
:rtype: FroidurePin

:raises TypeError:
   if *gens* is not a list.

:raises TypeError:
   if any item in *gens* is not of the same type as the existing generators (if any).

:raises LibsemigroupsError:
   if the degree of any item in *gens* is incompatible with the existing degree (if any).
)pbdoc");

      thing.def(
          "current_position",
          [](FroidurePin_ const& self, Element const& x) {
            return from_int(self.current_position(x));
          },
          py::arg("x").noconvert(),
          R"pbdoc(
:sig=(self: FroidurePin, x: Element) -> int | Undefined:

Find the position of an element with no enumeration.

This function returns the position of the element *x* in the semigroup if it
is already known to belong to the semigroup or :any:`UNDEFINED`. This
function finds the position of the element *x* if it is already known to belong
to a :any:`FroidurePin` instance, and :any:`UNDEFINED` if not. If a
:any:`FroidurePin` instance is not yet fully enumerated, then this function
may return :any:`UNDEFINED` when *x* does belong to the fully enumerated instance.

:param x: a possible element.
:type x: Element

:returns:
    The position of *x* if it belongs to a :any:`FroidurePin` instance and
    :any:`UNDEFINED` if not.
:rtype: int | Undefined

.. seealso::  :any:`position` and :any:`sorted_position`.
)pbdoc");

      thing.def(
          "idempotents",
          [](FroidurePin_& self) {
            return py::make_iterator(self.cbegin_idempotents(),
                                     self.cend_idempotents());
          },
          R"pbdoc(
:sig=(self: FroidurePin) -> collections.abc.Iterator[Element]:

Returns an iterator yielding the idempotents.

If ``next`` is called on the returned iterator, then it yields the first
idempotent in the semigroup, and every subsequent call to ``next`` yields
the next idempotent.

:returns:
   An iterator yielding the idempotents.
:rtype:
   collections.abc.Iterator[Element]
)pbdoc");

      thing.def(
          "sorted_elements",
          [](FroidurePin_& self) {
            return py::make_iterator(self.cbegin_sorted(), self.cend_sorted());
          },
          R"pbdoc(
:sig=(self: FroidurePin) -> collections.abc.Iterator[Element]:

Returns an iterator yielding the sorted elements of a :any:`FroidurePin`
instance.

:returns:
  An iterator yielding the sorted elements.
:rtype:
  collections.abc.Iterator[Element]
)pbdoc");

      thing.def(
          "closure",
          [](FroidurePin_&               self,
             std::vector<Element> const& gens) -> FroidurePin_& {
            froidure_pin::closure(self, gens);
            return self;
          },
          py::arg("gens"),
          R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> FroidurePin:

Add non-redundant generators in list.

This function differs from :any:`FroidurePin.add_generators` in that it
tries to add the new generators one by one, and only adds those generators that
are not products of existing generators (including any new generators that were
added before). The generators are added in the order they occur in *gens*.

This function changes a :any:`FroidurePin` instance in-place, thereby invalidating
some previously computed information, such as the left or right Cayley graphs,
or number of idempotents, for example.

:param gens: the list of generators.
:type gens: list[Element]

:returns: *self*.
:rtype: FroidurePin

:raises LibsemigroupsError:
    if any of the elements in *gens* do not have degree compatible with any
    existing elements of the :any:`FroidurePin` instance.

:raises LibsemigroupsError:
    if the elements in *gens* do not all have the same degree.
)pbdoc");

      thing.def("contains",
                py::overload_cast<typename FroidurePin_::const_reference>(
                    &FroidurePin_::contains),
                py::arg("x"),
                R"pbdoc(
:sig=(self: FroidurePin, x: Element) -> bool:

Test membership of an element.

This function returns ``True`` if *x* belongs to a :any:`FroidurePin`
instance and ``False`` if it does not.

:param x: a possible element.
:type x: Element

:returns:
  Whether or not the element *x* is contained in a :any:`FroidurePin`
  instance.
:rtype: bool
      )pbdoc");

      thing.def(
          "copy_add_generators",
          [](FroidurePin_&               self,
             std::vector<Element> const& gens) -> FroidurePin_ {
            return froidure_pin::copy_add_generators(self, gens);
          },
          py::arg("gens"),
          R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> FroidurePin:

Copy and add a list of generators.

This function is equivalent to copying a :any:`FroidurePin`
instance and then calling :any:`FroidurePin.add_generators` on the copy.
But this function avoids copying the parts of the initial instance that are
immediately invalidated by :any:`FroidurePin.add_generators`.

:param gens: the list of generators.
:type gens: list[Element]

:returns:
   A new :any:`FroidurePin` instance by value generated by the generators of
   *self* and *gens*.
:rtype:
   FroidurePin

:raises LibsemigroupsError:
    if any of the elements in *gens* do not have degree compatible with any
    existing elements of the :any:`FroidurePin` instance.

:raises LibsemigroupsError:
    if the elements in *gens* do not all have the same degree.
)pbdoc");

      thing.def(
          "copy_closure",
          [](FroidurePin_&               self,
             std::vector<Element> const& gens) -> FroidurePin_ {
            return froidure_pin::copy_closure(self, gens);
          },
          py::arg("gens"),
          R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> FroidurePin:

Copy and add non-redundant generators.

This function is equivalent to copying a :any:`FroidurePin`
instance and then calling :any:`closure` on the copy. But this function
avoids copying the parts of the initial :any:`FroidurePin` instance that are
immediately discarded by :any:`closure`.

:param gens: the list of generators.
:type gens: list[Element]

:returns:
   A new :any:`FroidurePin` instance by value generated by the generators of
   *self* and the non-redundant generators in *gens*.
:rtype:
   FroidurePin

:raises LibsemigroupsError:
    if any of the elements in *gens* do not have degree compatible with any
    existing elements of the :any:`FroidurePin` instance.

:raises LibsemigroupsError:
    if the elements in *gens* do not all have the same degree.
)pbdoc");

      thing.def(
          "generator",
          [](FroidurePin_ const& self, size_t i) -> Element const& {
            return self.generator(i);
          },
          py::return_value_policy::reference_internal,
          py::arg("i"),
          R"pbdoc(
:sig=(self: FroidurePin, i: int) -> Element:

Returns the generator with specified index.

This function returns the generator with index *i*, where the order
is that in which the generators were added at construction, or via
:any:`init`, :any:`add_generator`, :any:`add_generators`,
:any:`closure`, :any:`copy_closure`, or :any:`copy_add_generators`.

:param i: the index of a generator.
:type i: int

:returns: The generator with given index.
:rtype: Element

:raises LibsemigroupsError:
  if *i* is greater than or equal to :any:`number_of_generators()`.
)pbdoc");

      thing.def(
          "init",
          [](FroidurePin_&               self,
             std::vector<Element> const& gens) -> FroidurePin_& {
            FroidurePin_::throw_if_inconsistent_degree(gens.cbegin(),
                                                       gens.cend());
            return froidure_pin::init(self, gens);
          },
          py::arg("gens"),
          R"pbdoc(
:sig=(self: FroidurePin, gens: list[Element]) -> FroidurePin:

Reinitialize a :any:`FroidurePin` object from a list of generators.

This function re-initializes a :any:`FroidurePin` object so that it is
in the same state as if it had just been constructed from *gens*.

:param gens: the generators.
:type gens: list[Element]

:returns: *self*.
:rtype: FroidurePin

:raises LibsemigroupsError:
    if the elements in *gens* do not all have the same degree.
)pbdoc");

      thing.def(
          "position",
          [](FroidurePin_& self, Element const& x) { return self.position(x); },
          py::arg("x"),
          R"pbdoc(
:sig=(self: FroidurePin, x: Element) -> int | Undefined:

Find the position of an element with enumeration if necessary.

This function returns the position of *x* in a :any:`FroidurePin` instance, or
:any:`UNDEFINED` if *x* is not an element.

:param x: a possible element.
:type x: Element

:returns: The position of *x*.
:rtype: int | Undefined

.. seealso::  :any:`current_position` and :any:`sorted_position`.
)pbdoc");

      thing.def(
          "sorted_at",
          [](FroidurePin_& self, size_t i) -> Element const& {
            return self.sorted_at(i);
          },
          py::return_value_policy::reference_internal,
          py::arg("i"),
          R"pbdoc(
:sig=(self: FroidurePin, i: int) -> Element:

Access element specified by sorted index with bound checks.

This function triggers a full enumeration, and the parameter *i* is
the index when the elements are sorted.

:param i: the sorted index of the element to access.
:type i: int

:returns: The element with index *i* (if any).
:rtype: Element

:raises LibsemigroupsError:
  if *i* is greater than or equal to the return value of
  :any:`FroidurePin.size`.
)pbdoc");

      thing.def("sorted_position",
                py::overload_cast<typename FroidurePin_::const_reference>(
                    &FroidurePin_::sorted_position),
                py::arg("x"),
                R"pbdoc(
:sig=(self: FroidurePin, x: Element) -> int | Undefined:

Returns the sorted index of an element.

This function returns the position of *x* in the elements of a
:any:`FroidurePin` when they are sorted, or :any:`UNDEFINED`
if *x* is not an element.

:param x: a possible element.
:type x: Element

:returns: The position of *x* in the sorted list of elements.
:rtype: int | Undefined

.. seealso::  :any:`current_position` and :any:`position`.
)pbdoc");

      ////////////////////////////////////////////////////////////////////////
      // Helper functions
      ////////////////////////////////////////////////////////////////////////

      // Documented in the size_t overload.
      m.def(
          "froidure_pin_factorisation",
          [](FroidurePin_& fp, Element const& x) {
            return froidure_pin::factorisation(fp, x);
          },
          py::arg("fp"),
          py::arg("x"),
          R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
)pbdoc");

      m.def(
          "froidure_pin_minimal_factorisation",
          [](FroidurePin_& fp, Element const& x) {
            return froidure_pin::minimal_factorisation(fp, x);
          },
          py::arg("fp"),
          py::arg("x"),
          R"pbdoc(
:sig=(fp: FroidurePin, x: Element | int) -> list[int]:
)pbdoc");

      m.def(
          "froidure_pin_to_element",
          [](FroidurePin_& fp, word_type const& w) -> Element const& {
            return froidure_pin::to_element(fp, w);
          },
          py::return_value_policy::reference_internal,
          py::arg("fp"),
          py::arg("w").noconvert(),
          R"pbdoc(
:sig=(fp: FroidurePin, w: list[int]) -> Element:
:only-document-once:

Convert a word in the generators to an element.

This function returns the element of *fp* obtained by evaluating *w*.

:param fp: the :any:`FroidurePin` instance.
:type fp: FroidurePin

:param w: the word in the generators to evaluate.
:type w: list[int]

:returns: The element of *fp* corresponding to the word *w*.
:rtype: Element

:raises LibsemigroupsError:
  if *w* is not a valid word in the generators, i.e. if it contains a value
  greater than or equal to the number of generators.

.. note::
  No enumeration of *fp* is triggered by calls to this function.

.. seealso::  :any:`current_position`.
)pbdoc");
    }  // bind_froidure_pin_stateless
  }    // namespace

  void init_froidure_pin(py::module& m) {
    bind_froidure_pin_stateless<Transf<0, uint8_t>>(m, "Transf1");
    bind_froidure_pin_stateless<Transf<0, uint16_t>>(m, "Transf2");
    bind_froidure_pin_stateless<Transf<0, uint32_t>>(m, "Transf4");

    bind_froidure_pin_stateless<PPerm<0, uint8_t>>(m, "PPerm1");
    bind_froidure_pin_stateless<PPerm<0, uint16_t>>(m, "PPerm2");
    bind_froidure_pin_stateless<PPerm<0, uint32_t>>(m, "PPerm4");

    bind_froidure_pin_stateless<Perm<0, uint8_t>>(m, "Perm1");
    bind_froidure_pin_stateless<Perm<0, uint16_t>>(m, "Perm2");
    bind_froidure_pin_stateless<Perm<0, uint32_t>>(m, "Perm4");

    bind_froidure_pin_stateless<Bipartition>(m, "Bipartition");
    bind_froidure_pin_stateless<PBR>(m, "PBR");

    bind_froidure_pin_stateless<BMat8>(m, "BMat8");
    bind_froidure_pin_stateless<BMat<>>(m, "BMat");
    bind_froidure_pin_stateless<IntMat<0, 0, int64_t>>(m, "IntMat");
    bind_froidure_pin_stateless<MaxPlusMat<0, 0, int64_t>>(m, "MaxPlusMat");
    bind_froidure_pin_stateless<MinPlusMat<0, 0, int64_t>>(m, "MinPlusMat");
    bind_froidure_pin_stateless<ProjMaxPlusMat<0, 0, int64_t>>(
        m, "ProjMaxPlusMat");
    bind_froidure_pin_stateless<MaxPlusTruncMat<0, 0, 0, int64_t>>(
        m, "MaxPlusTruncMat");
    bind_froidure_pin_stateless<MinPlusTruncMat<0, 0, 0, int64_t>>(
        m, "MinPlusTruncMat");
    bind_froidure_pin_stateless<NTPMat<0, 0, 0, 0, int64_t>>(m, "NTPMat");

    bind_froidure_pin_kbe_1(m);
    bind_froidure_pin_kbe_2(m);

    bind_froidure_pin_stateful<detail::KE<std::string>>(m, "KEString");
    bind_froidure_pin_stateful<detail::KE<detail::MultiView<std::string>>>(
        m, "KEMultiViewString");
    bind_froidure_pin_stateful<detail::KE<word_type>>(
        m, "KEWord");  // codespell:ignore keword

    bind_froidure_pin_stateful<detail::TCE>(m, "TCE");

#ifdef LIBSEMIGROUPS_HPCOMBI_ENABLED
    bind_froidure_pin_stateless<HPCombi::BMat8>(m, "HPCombiBMat8");
    bind_froidure_pin_stateless<HPCombi::PPerm16>(m, "HPCombiPPerm16");
    bind_froidure_pin_stateless<HPCombi::PTransf16>(m, "HPCombiPTransf16");
    bind_froidure_pin_stateless<HPCombi::Perm16>(m, "HPCombiPerm16");
    bind_froidure_pin_stateless<HPCombi::Transf16>(m, "HPCombiTransf16");
#endif
  }
}  // namespace libsemigroups
