//
// libsemigroups_pybind11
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

#include <cstddef>  // for size_t

#include <libsemigroups/exception.hpp>  // for LIBSEMIGROUPS_EXCEPTION
#include <libsemigroups/knuth-bendix-iterator.hpp>  // for KnuthBendixIterator

#include <pybind11/pybind11.h>  // for make_iterator, module

#include "main.hpp"  // for init_knuth_bendix_iterator

namespace libsemigroups {
  namespace py = pybind11;

  void init_knuth_bendix_iterator(py::module& m) {
    m.def(
        "KnuthBendixIterator",
        [](KnuthBendixIterator::value_type const& p,
           size_t                                 max_depth,
           size_t                                 max_queue_size) {
          p.throw_if_bad_alphabet_or_rules();
          if (p.rules.size() / 2 > max_queue_size) {
            LIBSEMIGROUPS_EXCEPTION(
                "expected max_queue_size to be at least the number of input "
                "rules, but found {} < {}",
                max_queue_size,
                p.rules.size() / 2);
          }
          return py::make_iterator(
              begin_knuth_bendix_iterator(p, max_depth, max_queue_size),
              end_knuth_bendix_iterator(p, max_depth, max_queue_size));
        },
        py::arg("p"),
        py::arg("max_depth"),
        py::arg("max_queue_size"),
        R"pbdoc(
:sig=(p: Presentation, max_depth: int, max_queue_size: int) -> collections.abc.Iterator[Presentation]:
Return an iterator over confluent rewriting systems of a presentation.

The backtracking Knuth-Bendix algorithm searches a copy of *p*. Each result
refers to the same presentation, which is updated when the iterator advances.
Use :any:`Presentation.copy` to retain an independent result.

:param p: the input presentation, with string words.
:type p: Presentation
:param max_depth: the maximum number of rewriting steps permitted per word.
:type max_depth: int
:param max_queue_size: the maximum number of rules stored while processing the
   presentation, including the input rules and pending critical pairs.
:type max_queue_size: int

:returns: An iterator over the confluent rewriting systems found by the search.
:rtype: collections.abc.Iterator[Presentation]

:raises LibsemigroupsError: if the alphabet or rules of *p* are invalid, or if
   *max_queue_size* is less than the number of input rules.
:raises TypeError: if *p* does not use string words, or if either bound is not
   a non-negative integer representable by the underlying C++ size type.

.. doctest::

   >>> from libsemigroups_pybind11 import KnuthBendixIterator, Presentation, presentation
   >>> p = Presentation("ab")
   >>> presentation.add_rule(p, "a", "b")
   >>> it = KnuthBendixIterator(p, max_depth=100, max_queue_size=10)
   >>> [list(q.rules) for q in it]
   [['a', 'b'], ['b', 'a']]
)pbdoc");
  }
}  // namespace libsemigroups
