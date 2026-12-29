//
// libsemigroups - C++ library for semigroups and monoids
// Copyright (C) 2026 James D. Mitchell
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

// libsemigroups headers
#include <libsemigroups/alphabet.hpp>

// pybind11....
#include <pybind11/operators.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

// libsemigroups_pybind11....
#include "main.hpp"  // for init_alphabet

namespace py = pybind11;

namespace libsemigroups {

  namespace {
    template <typename Word>
    void bind_alphabet(py::module& m, std::string name) {
      using Alphabet_ = Alphabet<Word>;

      using size_type          = typename Alphabet_::size_type;
      using native_word_type   = typename Alphabet_::native_word_type;
      using native_letter_type = typename Alphabet_::native_letter_type;

      py::class_<Alphabet_> thing(m,
                                  name.c_str(),
                                  R"pbdoc(
Class for storing and indexing an alphabet.

An :any:`Alphabet` object stores an ordered list of distinct letters and
maintains a map from each letter to its position in that list. The order of the
letters is significant: it is the order used by :any:`letter` and
:any:`Alphabet.index`.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> list(a)
  ['a', 'b', 'c']
  >>> a.index("b")
  1)pbdoc");

      ////////////////////////////////////////////////////////////////////////
      // Operators
      ////////////////////////////////////////////////////////////////////////

      thing.def("__repr__", [](Alphabet_ const& thing) {
        return to_human_readable_repr(thing);
      });

      thing.def("__str__", [](Alphabet_ const& self) {
        return to_input_string(self, "[]");
      });

      thing.def("__len__", py::overload_cast<>(&Alphabet_::size, py::const_));

      thing.def("__copy__", [](Alphabet_ const& self) {
        return std::make_unique<Alphabet_>(self);
      });

      thing.def(
          "__iter__",
          [](Alphabet_ const& self) {
            return py::make_iterator(self.letters().begin(),
                                     self.letters().end());
          },
          py::keep_alive<0, 1>());

      thing.def(py::self == py::self);
      thing.def(py::self != py::self);

      ////////////////////////////////////////////////////////////////////////
      // Constructors + initializers
      ////////////////////////////////////////////////////////////////////////

      thing.def(py::init<>(), R"pbdoc(
:sig=(self: Alphabet, *, word: type) -> None:
::only-document-once:
Create an empty alphabet.

This function creates an empty alphabet.

:Keyword Arguments:
  * **word** (*type*) -- the type of words to use. Must be either ``str`` or
    ``list[int]``.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet(word=str).empty()
  True
  >>> Alphabet(word=list[int]).empty()
  True)pbdoc");

      thing.def(
          "init",
          [](Alphabet_& self) -> Alphabet_& { return self.init(); },
          R"pbdoc(
:sig=(self: Alphabet) -> Alphabet:

Remove all letters.

This function clears the alphabet, putting it back into the state it would be in
if it was newly created.

:returns: ``self``.
:rtype: Alphabet

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> a.init() is a
  True
  >>> a.empty()
  True
)pbdoc");

      thing.def(py::init<native_word_type const&>(), R"pbdoc(
:sig=(self: Alphabet, letters: str | list[int]) -> None:
::only-document-once:
Create from letters.

This function creates an alphabet with the letters in *letters*.

:param letters: the alphabet.
:type letters: str | list[int]

:raises LibsemigroupsError:  if there are duplicate letters in *letters*.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").letters()
  'abc'
  >>> Alphabet([0, 2]).letters()
  [0, 2]
)pbdoc");

      thing.def(
          "init",
          [](Alphabet_& self, native_word_type const& letters) -> Alphabet_& {
            return self.init(letters);
          },
          py::arg("letters"),
          R"pbdoc(
:sig=(self: Alphabet, letters: str | list[int]) -> Alphabet:

Re-initialize from letters.

This function sets the alphabet to be the letters in *letters*.

:param letters: the alphabet.
:type letters: str | list[int]

:returns: ``self``.
:rtype: Alphabet

:raises LibsemigroupsError:  if there are duplicate letters in *letters*.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> a.init("de") is a
  True
  >>> a.letters()
  'de'
)pbdoc");

      thing.def(py::init<size_type>(), R"pbdoc(
:sig=(self: Alphabet, n: int, *, word: type) -> None:
::only-document-once:

Create an alphabet by size.

This function creates an alphabet containing the first *n* human-readable
letters if the keyword argument *word* is ``str`` and the integers in the interval :math:`[0, n)` if *word* is ``list[int]``.

:param n: the size of the alphabet.
:type n: int

:Keyword Arguments:
  * **word** (*type*) -- the type of words to use. Must be either ``str`` or
    ``list[int]``.

:raises LibsemigroupsError:
  if the value of *n* is greater than the maximum number of supported
  letters.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet(3, word=str).letters()
  'abc'
  >>> Alphabet(3, word=list[int]).letters()
  [0, 1, 2]
)pbdoc");

      thing.def(
          "init",
          [](Alphabet_& self, size_type n) -> Alphabet_& {
            return self.init(n);
          },
          py::arg("n"),
          R"pbdoc(
:sig=(self: Alphabet, n: int) -> Alphabet:

Re-initialize the alphabet by size.

This function replaces the alphabet by the first *n* human-readable letters.

:param n: the size of the alphabet.
:type n: int

:returns: ``self``.
:rtype: Alphabet

:raises LibsemigroupsError:
  if the value of *n* is greater than the maximum number of supported
  letters.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> a.init(2) is a
  True
  >>> a.letters()
  'ab'
)pbdoc");

      thing.def(
          "copy",
          [](Alphabet_ const& self) {
            return std::make_unique<Alphabet_>(self);
          },
          R"pbdoc(
:sig=(self: Alphabet) -> Alphabet:

Copy a :any:`Alphabet` object.

:returns: A copy.
:rtype: Alphabet

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> b = a.copy()
  >>> b == a
  True
  >>> b is a
  False
)pbdoc");

      ////////////////////////////////////////////////////////////////////////
      // Mem fns
      ////////////////////////////////////////////////////////////////////////

      thing.def("add_letter",
                py::overload_cast<native_letter_type>(&Alphabet_::add_letter),
                py::arg("x"),
                R"pbdoc(
:sig=(self: Alphabet, x: str | int) -> Alphabet:

Add a letter.

This function adds the letter *x* to the alphabet.

:param x: the letter to add.
:type x: str | int

:returns: ``self``.
:rtype: Alphabet

:raises LibsemigroupsError:  if *x* is in :any:`letters`.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("ab")
  >>> a.add_letter("c") is a
  True
  >>> a.letters()
  'abc'
)pbdoc");

      thing.def("contains",
                py::overload_cast<native_letter_type>(&Alphabet_::contains,
                                                      py::const_),
                py::arg("x"),
                R"pbdoc(
:sig=(self: Alphabet, x: str | int) -> bool:

Check if a letter belongs to the alphabet or not.

This function checks whether *x* belongs to the alphabet.

:param x: the letter to check.
:type x: str | int

:returns: Whether or not *x* belongs to the alphabet.
:rtype: bool

:complexity: Constant on average, worst case linear in the size of the alphabet.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> a.contains("a")
  True
  >>> a.contains("d")
  False
)pbdoc");

      thing.def("empty",
                py::overload_cast<>(&Alphabet_::empty, py::const_),
                R"pbdoc(
:sig=(self: Alphabet) -> bool:

Check if the alphabet is empty.

This function returns ``True`` if the alphabet contains no letters, and
``False`` otherwise.

:returns: Whether or not the alphabet is empty.
:rtype: bool

:complexity: Constant.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet(word=str).empty()
  True
  >>> Alphabet("abc").empty()
  False
)pbdoc");

      thing.def(
          "index",
          py::overload_cast<native_letter_type>(&Alphabet_::index, py::const_),
          py::arg("x"),
          R"pbdoc(
:sig=(self: Alphabet, x: str | int) -> int:

Return the index of a letter in the alphabet.

After checking that *x* is in the alphabet, this function returns the index
of *x* in the alphabet.

:param x: the possible letter to check.
:type x: str | int

:returns: The index of *x* in the alphabet.
:rtype: int

:raises LibsemigroupsError:  if ``x`` does not belong to the alphabet.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").index("b")
  1
  >>> Alphabet([4, 2]).index(2)
  1
)pbdoc");

      thing.def("letter",
                py::overload_cast<size_type>(&Alphabet_::letter, py::const_),
                py::arg("i"),
                R"pbdoc(
:sig=(self: Alphabet, i: int) -> str | int:

Return a letter in the alphabet by index.

After checking that *i* is in the range :math:`[0, n)`, where :math:`n` is
the length of the alphabet, this function returns the letter with index *i*.

:param i: the index.
:type i: int

:returns: The letter with index *i*.
:rtype: str | int

:raises LibsemigroupsError:  if *i* is not in the range :math:`[0, n)`.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").letter(2)
  'c'
  >>> Alphabet([4, 2]).letter(0)
  4
)pbdoc");

      thing.def("letters",
                py::overload_cast<>(&Alphabet_::letters, py::const_),
                R"pbdoc(
:sig=(self: Alphabet) -> str | list[int]:
Return the letters of the alphabet.

This function returns the letters of the alphabet.

:returns: The letters of the alphabet.
:rtype: str | list[int]

:complexity: Constant.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").letters()
  'abc'
  >>> Alphabet([0, 2]).letters()
  [0, 2]
)pbdoc");

      // The next function is static in C++ but can't be here because the python
      // Alphabet class doesn't know the C++ type it wraps until the instance of
      // that C++ type exists.
      thing.def("number_of_letter_values",
                &Alphabet_::number_of_letter_values,
                R"pbdoc(
Returns the number of distinct values the letters of the alphabet can have.

This function returns: the number of distinct values that the letters in an
alphabet can have if that value can be represented by the C++ integer type
``size_t``; or the maximum value of a ``size_t`` if not. For example, for
64-bit ``size_t`` the value returned by this function is :math:`2 ^{64} - 1`.

:returns: The number of distinct values supported by the alphabet.
:rtype: int

:complexity: Constant.

.. note::
  The value returned by this function is system dependent, and may not match
  the values in the example below.

.. code-block:: pycon

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").number_of_letter_values()
  256
  >>> Alphabet([0, 2]).number_of_letter_values()
  2305843009213693951
)pbdoc");

      thing.def(
          "max_size",
          [](Alphabet_ const& alphabet) { return alphabet.max_size(); },
          R"pbdoc(
:sig=(self: Alphabet) -> int:
Returns the maximum size that an alphabet of the same type as *alphabet* can
have.

This function returns the maximum size of an alphabet with the same type of
letters as *self*..

:returns: The maximum size of an alphabet with the same type of letters as *self*.
:rtype: int

:complexity: Constant.

.. note::
  The value returned by this function is system dependent, and may not match
  the values in the example below.

.. code-block:: pycon

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").max_size()
  256
  >>> Alphabet([0, 2]).max_size()
  2305843009213693951
)pbdoc");

      thing.def(
          "remove_letter",
          py::overload_cast<native_letter_type>(&Alphabet_::remove_letter),
          py::arg("x"),
          R"pbdoc(
:sig=(self: Alphabet, x: str | int) -> Alphabet:

Remove a letter.

This function removes the letter *x* from the alphabet.

:param x: the letter to remove.
:type x: str | int

:returns: ``self``.
:rtype: Alphabet

:raises LibsemigroupsError:  if *x* is not in :any`letters`.

:complexity:
  Average case: linear in the length of the alphabet, worst case: quadratic in
  the length of the alphabet.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> a = Alphabet("abc")
  >>> a.remove_letter("b") is a
  True
  >>> a.letters()
  'ac'
)pbdoc");

      thing.def(
          "throw_if_duplicate_letters",
          [](Alphabet_ const& self) {
            return self.throw_if_duplicate_letters();
          },
          R"pbdoc(
:sig=(self: Alphabet) -> None:

Check if the alphabet contains duplicates.

This function checks if the alphabet contains duplicates..

:raises LibsemigroupsError:  if there are duplicate letters in the alphabet.

:complexity: Linear in the length of the alphabet.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").throw_if_duplicate_letters() is None
  True)pbdoc");
      //       thing.def(
      //           "throw_if_letter_not_in_alphabet",
      //           [](Alphabet_ const& self, Iterator1 first, Iterator2 last) {
      //             return self.throw_if_letter_not_in_alphabet(first, last);
      //           },
      //           py::arg("first"),
      //           py::arg("last"),
      //           R"pbdoc(
      // Check if every letter in a range belongs to the alphabet.
      //
      // :param first: iterator pointing at the first letter to check.
      // :type first: Iterator1
      //
      // :param last: iterator pointing one beyond the last letter to check.
      // :type last: Iterator2
      // Checks whether every letter in the range ``[first, last)`` belongs to
      // the alphabet.
      //
      // :raises LibsemigroupsError:  if any letter in ``[first, last)`` does
      // not belong to the alphabet.
      //
      // :complexity: Linear in the length of the range on average, worst case
      // proportional to the product of the length of the range and the size of
      // the alphabet.
      //
      // Example
      // -------
      //
      // .. doctest:: python
      //
      //   >>> from libsemigroups_pybind11 import Alphabet
      //   >>> Alphabet("abc").throw_if_letter_not_in_alphabet("a") is None
      //   True)pbdoc");
      thing.def(
          "throw_if_letter_not_in_alphabet",
          [](Alphabet_ const& self, native_letter_type x) {
            return self.throw_if_letter_not_in_alphabet(x);
          },
          py::arg("x"),
          R"pbdoc(
:sig=(self: Alphabet, x : str | int) -> None:

Check if a letter belongs to the alphabet or not.

This function checks whether or not *x* belongs to the alphabet.

:param x: the letter to check.
:type x: str | int

:raises LibsemigroupsError:  if *x* does not belong to the alphabet.

:complexity: Constant on average, worst case linear in the size of the alphabet.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet
  >>> Alphabet("abc").throw_if_letter_not_in_alphabet("a") is None
  True)pbdoc");

      ////////////////////////////////////////////////////////////////////////
      // Helpers in libsemigroups namespace
      ////////////////////////////////////////////////////////////////////////

      m.def(
          "validate",
          [](Alphabet<Word> const& alphabet) { return validate(alphabet); },
          py::arg("alphabet"),
          R"pbdoc(
:sig=(alphabet: Alphabet) -> None:
::only-document-once:

Check if an alphabet is valid.

This function checks whether the parameter *alphabet* is valid.

:param alphabet: the alphabet to validate.
:type alphabet: Alphabet

:raises LibsemigroupsError:  if *alphabet* contains duplicate letters.

:complexity: Linear in the size of *alphabet*.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet, alphabet
  >>> alphabet.validate(Alphabet("abc")) is None
  True)pbdoc");

      ////////////////////////////////////////////////////////////////////////
      // Helpers in alphabet namespace
      ////////////////////////////////////////////////////////////////////////

      m.def(
          "alphabet_first_unused_letter",
          [](Alphabet<Word> const& alphabet) {
            return alphabet::first_unused_letter(alphabet);
          },
          py::arg("alphabet"),
          R"pbdoc(
:sig=(alphabet: Alphabet) -> str | int:
::only-document-once:

Return the first letter not in the alphabet.

This function returns ``words.human_readable_letter(i)``, where ``i`` is the
least possible value such that the returned letter does not belong to
*alphabet*.

:param alphabet: the alphabet.
:type alphabet: Alphabet

:returns: The first unused letter.
:rtype: str | int

:raises LibsemigroupsError:
  if ``alphabet`` already contains the maximum possible number of supported
  letters.

.. doctest:: python

  >>> from libsemigroups_pybind11 import Alphabet, alphabet
  >>> alphabet.first_unused_letter(Alphabet("abc"))
  'd'
)pbdoc");

      m.def(
          "alphabet_is_normalized",
          [](Alphabet<Word> const& alphabet) {
            return alphabet::is_normalized(alphabet);
          },
          py::arg("alphabet"),
          R"pbdoc(
:sig=(alphabet: Alphabet) -> bool:
:only-document-once:

Check if an alphabet is normalized.

This function returns ``True`` if *alphabet* is ``0`` to
``alphabet.size() - 1`` and ``False`` otherwise.

:param alphabet: the alphabet to check.
:type alphabet: Alphabet

:returns: Whether or not ``alphabet`` is normalized.
:rtype: bool

.. seealso::  :any:`can_be_normalized`.

.. doctest:: python

    >>> from libsemigroups_pybind11 import Alphabet, alphabet
    >>> alphabet.is_normalized(Alphabet("\0\1\2"))
    True
    >>> alphabet.is_normalized(Alphabet("abc"))
    False
    >>> alphabet.is_normalized(Alphabet([0, 1, 2]))
    True
    >>> alphabet.is_normalized(Alphabet([2, 0, 1]))
    False
)pbdoc");

      m.def(
          "alphabet_can_be_normalized",
          [](Alphabet<Word> const& alphabet) {
            return alphabet::can_be_normalized(alphabet);
          },
          py::arg("alphabet"),
          R"pbdoc(
:sig=(alphabet: Alphabet) -> bool:
:only-document-once:

Check if an alphabet can be normalized.

This function returns ``True`` if *alphabet* can be normalized (i.e. that
it's alphabet can be converted to ``0`` to ``alphabet.size() - 1`` ) and
``False`` otherwise. An alphabet fails to be normalizable if its size exceeds
the maximum value that its letter type supports.

:param alphabet: the alphabet to check.
:type alphabet: Alphabet

:returns: Whether or not ``alphabet`` can be normalized.
:rtype: bool

.. note::
  The value returned by this function is system dependent, and may not match
  the values in the example below.

.. seealso::  :any:`is_normalized`.

.. code-block:: pycon

    >>> from libsemigroups_pybind11 import Alphabet, alphabet
    >>> alphabet.can_be_normalized(Alphabet("\0\1\2"))
    True
    >>> alphabet.can_be_normalized(Alphabet(129, word=str))
    False
)pbdoc");

      m.def(
          "alphabet_add_letter",
          [](Alphabet<Word>& alphabet) {
            return alphabet::add_letter(alphabet);
          },
          py::arg("alphabet"),
          R"pbdoc(
:sig=(alphabet: Alphabet) -> str | list[int]:
:only-document-once:

Add a letter.

Adds the first letter not in *alphabet* and returns the added letter. The added
letter is the value returned by :any:`first_unused_letter` before the alphabet
is modified.

:param alphabet: the alphabet.
:type alphabet: Alphabet

:returns: The letter added.
:rtype: str | list[int]

:raises LibsemigroupsError:
  if *alphabet* already has size :any:`Alphabet.max_size`.

.. doctest:: python

    >>> from libsemigroups_pybind11 import Alphabet, alphabet
    >>> alphabet.add_letter(Alphabet("abc"))
    'd'
    >>> alphabet.add_letter(Alphabet([1, 2, 3]))
    0
)pbdoc");
    }  // bind_alphabet

    template <typename InputWord, typename OutputWord>
    void bind_to_alphabet(py::module& m, std::string const& name) {
      std::string fn_name = std::string("to_alphabet_") + name;
      // NOTE: the following prevents the _cxx_obj of a python Alphabet from
      // being copied here, but doesn't prevent the python Alphabet itself from
      // being copied.
      using Result = std::conditional_t<std::is_same_v<InputWord, OutputWord>,
                                        Alphabet<OutputWord> const&,
                                        Alphabet<OutputWord>>;

      m.def(fn_name.c_str(), [](Alphabet<InputWord> const& p) -> Result {
        return to<Alphabet<OutputWord>>(p);
      });
    }
  }  // namespace

  void init_alphabet(py::module& m) {
    bind_alphabet<std::string>(m, "AlphabetString");
    bind_alphabet<word_type>(m, "AlphabetWord");

    bind_to_alphabet<std::string, std::string>(m, "string");
    bind_to_alphabet<word_type, std::string>(m, "string");
    bind_to_alphabet<std::string, word_type>(m, "word");
    bind_to_alphabet<word_type, word_type>(m, "word");
  }
}  // namespace libsemigroups
