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

#include <libsemigroups/forest.hpp>         // for Forest
#include <libsemigroups/to-word-graph.hpp>  // for to
#include <libsemigroups/word-graph.hpp>     // for WordGraph

#include <pybind11/pybind11.h>

#include "main.hpp"  // for init_to_word_graph

namespace libsemigroups {
  void init_to_word_graph(pybind11::module& m) {
    m.def("to_word_graph",
          [](Forest const& forest) { return to<WordGraph>(forest); });
  }
}  // namespace libsemigroups
