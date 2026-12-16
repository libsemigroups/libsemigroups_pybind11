# Copyright (c) 2021-2024 J. D. Mitchell + Maria Tsalakou
#
# Distributed under the terms of the GPL license version 3.
#
# The full license is in the file LICENSE, distributed with this software.
# pylint: disable=import-error

"""This package provides a python interface to the C++ library libsemigroups
(libsemigroups.rtfd.io).
"""

import distutils.errors  # pylint: disable=deprecated-module
import glob
import os
import platform
import sys
from pathlib import Path
from typing import Any

import pkgconfig
from pybind11.setup_helpers import (
    ParallelCompile,
    Pybind11Extension,
    build_ext,
    has_flag,
    tmp_chdir,
)
from setuptools import setup

sys.path.append(os.path.abspath(os.path.dirname(__file__)))

from build_tools.packaging_helpers import (  # pylint: disable=wrong-import-position
    validate_libsemigroups,
)

# Setuptools checks the extension as a whole, while ParallelCompile checks
# individual object files. Both need to know about the shared templates.
_BINDING_HEADERS = {
    "src/froidure-pin.cpp": "src/froidure-pin.hpp",
    "src/froidure-pin-kbe-1.cpp": "src/froidure-pin.hpp",
    "src/froidure-pin-kbe-2.cpp": "src/froidure-pin.hpp",
    "src/knuth-bendix-1.cpp": "src/knuth-bendix.hpp",
    "src/knuth-bendix-2.cpp": "src/knuth-bendix.hpp",
}


def needs_recompile(obj: str, src: str) -> bool:
    """Rebuild if the source or its shared binding template has changed."""
    modified = os.path.getmtime(obj)
    header = _BINDING_HEADERS.get(src)
    return os.path.getmtime(src) > modified or (
        header is not None and os.path.getmtime(header) > modified
    )


ParallelCompile("NPY_NUM_BUILD_JOBS", needs_recompile=needs_recompile).install()

validate_libsemigroups()

libsemigroups_info = pkgconfig.parse("libsemigroups")
extra_libs = set(libsemigroups_info["libraries"])
extra_libs.remove("semigroups")
include_dirs = set(libsemigroups_info["include_dirs"])
for lib in extra_libs:
    include_dirs.update(set(pkgconfig.parse(lib)["include_dirs"]))
include_dirs = sorted(list(include_dirs))

print("Include directories are:")
print(include_dirs)

print("Library directories args are:")
print(libsemigroups_info["library_dirs"])


def get_arch():
    """Simple function to return the architecture, namely, x86 or not"""
    arch = platform.machine().lower()
    if arch in {"x86_64", "amd64", "i386", "i686"}:
        return "x86"
    if arch in {"arm64", "aarch64", "armv7l", "armv6l"}:
        return "arm"
    return arch


def get_macro_value(compiler: Any, macro: str, include_directories: list[str]) -> bool:
    """Check the value of a libsemigroups C++ preprocessor macro"""

    with tmp_chdir():
        fname = Path("macro-check.cpp")
        file_text = f"""
        #include <libsemigroups/config.hpp>
        int main () {{
            static_assert({macro});
            return 0;
        }}
        """
        fname.write_text(file_text, encoding="utf-8")

        try:
            compiler.compile([str(fname)], include_dirs=include_directories)
        except distutils.errors.CompileError:
            return False
        return True


class LibsemigroupsBuildExt(build_ext):
    # pylint: disable=too-few-public-methods
    """Class conditionally add compile flags"""

    def build_extensions(self):
        """Adds compile flags before calling build_extensions in build_ext"""
        compiler = self.compiler
        hpcombi_enabled = get_macro_value(compiler, "LIBSEMIGROUPS_HPCOMBI_ENABLED", include_dirs)

        if hpcombi_enabled:
            for flag in ("-flax-vector-conversions", "-mavx"):
                if has_flag(compiler, flag):
                    print(f"Compiler supports '{flag}' flag, adding it to 'extra_compile_args'")
                    for ext in self.extensions:
                        ext.extra_compile_args += [flag]
                else:
                    print(
                        f"Compiler does not support '{flag}' flag, not adding it to "
                        "'extra_compile_args'"
                    )

            if get_arch() == "arm" and (
                any(x.startswith("gcc") for x in compiler.compiler)
                or any(x.startswith("g++") for x in compiler.compiler_cxx)
            ):
                print(
                    "Compiler is gcc, and architecture is arm, adding '-fpermissive' to "
                    "'extra_compile_args'"
                )
                for ext in self.extensions:
                    ext.extra_compile_args += ["-fpermissive"]

        for ext in self.extensions:
            print(f"'extra_compile_args' for '{ext.name}' are:")
            print(ext.extra_compile_args)

        super().build_extensions()


ext_modules = [
    Pybind11Extension(
        "_libsemigroups_pybind11",
        glob.glob("src/*.cpp"),
        depends=sorted(set(_BINDING_HEADERS.values())),
        include_dirs=include_dirs,
        library_dirs=libsemigroups_info["library_dirs"],
        language="c++",
        libraries=["semigroups"],
    )
]

setup(ext_modules=ext_modules, cmdclass={"build_ext": LibsemigroupsBuildExt})
