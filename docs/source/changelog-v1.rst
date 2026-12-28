..
    Copyright (c) 2025-2026, J. D. Mitchell

    Distributed under the terms of the GPL license version 3.

    The full license is in the file LICENSE, distributed with this software.

Changelog - version 1
=====================

v1.5.0 (released 29/12/2026)
----------------------------

This release contains many new features, improvements, and bug fixes, many of which are included in the libsemigroups_ v3.7.0 release.

## What's Changed
* cong: modify tests for upstream change by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/399
* Add read-only permission to workflows by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/401
* cong: fix tests for upstream changes by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/412
* Consistent constants by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/419
* Add commutator functions by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/431
* examples: add ``catalan_monoid`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/437
* Dot updates by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/434
* Refactor import behaviour by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/441
* Doc: add missing tables of contents by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/442
* Add missing presentation functions by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/443
* Rename ``parse_relations`` to ``parse`` by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/444
* Add ``to_ace_string`` by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/446
* ``Stephen`` facade by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/445
* Add ``ToddCoxeter`` alphabet order example by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/448
* konieczny: add support for ``MaxPlusTrunc`` matrices by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/452
* Update ``KnuthBendix`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/449
* ``Alphabet`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/456
* Orders using alphabets by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/459
* Use ``to``  instead of constructing ``ToddCoxeter`` from ``WordGraph`` by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/462
* Update output relating to RPO by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/463
* schreier-sims: avoid allocating on stack in ``copy`` and ``__copy__`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/467
* To gap string by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/465
* Add support for ``du_narendran_rusinowitch`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/466
* Add support for ``wr_cmp`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/469
* Add order alphabet doc by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/471
* order: add ``wt_lex_cmp`` + ``wt_lenlex_cmp`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/472
* word-range: shortlex -> lenlex in ``to_human_readable_repr`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/479
* order: add rev_* orders by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/473
* Add order objects by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/474
* Codex/stephen dot improvements by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/481
* Remove detail stuff removed upstream by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/484
* Update rpo and rev_rpo by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/485
* dev: add pre-commit hooks by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/482
* word-graph: remove use of v4 namespace by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/486
* Add missing include to ``paths.cpp`` by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/487
* Fix ``InversePresentation`` keyword argument forwarding by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/488
* Validate ``Presentation`` constructor keyword arguments by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/489
* Avoid temporary objects in copy bindings by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/490
* Fix ``Sims`` deadlocks with Python callbacks in worker threads by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/492
* Label merged fixes as resolved-pending-release by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/494
* docs: add AGENTS.md by @jswent in https://github.com/libsemigroups/libsemigroups_pybind11/pull/497
* Fix inherited ``Reporter`` methods on ``Runner`` subclasses by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/501
* docs: link references to external software by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/491
* Preserve generic arguments and quote strings in conversion type names by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/498
* Suggest return types when conversions fail by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/496
* Codex/presentation rules view by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/505
* doc: fix some minor typos by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/510
* Revert docutils to 0.21.2 and stop Dependabot bumping it by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/526
* Fix word graph test by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/532
* Add Python 3.15 to the CI and project metadata by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/537
* Update CONTRIBUTING.rst to include a section about building from source with ``uv`` by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/536
* ci: make the libsemigroups branch configurable via reusable workflows by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/540
* Determine which version of libsemigroups to use by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/543
* ci: add reusable workflow by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/541
* presentation: fixes for upstream changes by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/545
* Bind ``Forest`` to ``WordGraph`` conversion by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/549
* Document dot ``view`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/556
* Fix issue 555 by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/558
* sims: add support for ``dot_poset`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/559
* presentation-examples: add new presentations from upstream by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/557
* Knuth bendix any order by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/548
* knuth-bendix-iterator: add support by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/547
* Update ``sort_rules``, ``sort_each_rule``, ``are_rules_sorted`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/560
* ci: temporarily disable most of the mac os jobs by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/563
* Add support for ``WordGraph`` helpers ``is_standardized``, ``standardize``, and ``ancestors_of``  by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/562
* Robust overloads by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/564
* reporter: further future proof mem fn by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/567
* Codex/reduce knuth bendix build time by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/566
* knuth-bendix: add missing docs for constructor by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/568
* Bump libsemigroups -> v3.7.0 by @libsemigroups-bot in https://github.com/libsemigroups/libsemigroups_pybind11/pull/569
* knuth-bendix: fix default param for init by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/571
* Fix inverse presentation helpers by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/570
* ``Konieczny`` fixes by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/572
* Return python wrapping objects instead of the underlying C++ objects in ``Stephen``, ``SchreierSims``, and ``Matrix`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/573
* Add missing alphabet features by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/574
* Add missing presentation features by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/575

## New Contributors
* @libsemigroups-bot made their first contribution in https://github.com/libsemigroups/libsemigroups_pybind11/pull/435

**Full Changelog**: https://github.com/libsemigroups/libsemigroups_pybind11/compare/v1.4.4...v1.5.0

v1.4.5 (released 28/11/2026)
----------------------------

This release contains a small number of improvements and bugfixes, including bumping the required version of libsemigroups_ to the latest release (v3.6.2).

v1.4.4 (released 08/05/2026)
----------------------------

This release contains a large number of fixes to the documentation, and some
minor issues in the C++ code were also resolved. 

v1.4.3 (released 16/04/2026)
----------------------------

This a minor release which includes the latest version of libsemigroups_
(v3.5.5), which contains a number of bugfixes, this lead to some corrections to
the doc code examples also. 

v1.4.2 (released 20/03/2026)
----------------------------

This a minor release which contains a number of minor improvements to the
documentation, and some fixes to the return types of the ``ToddCoxeter``
methods related to lookahead and lookbehind.

* Todd coxeter rtypes by @james-d-mitchell in
  https://github.com/libsemigroups/libsemigroups_pybind11/pull/406
* Doc fixes by @james-d-mitchell in
  https://github.com/libsemigroups/libsemigroups_pybind11/pull/407

v1.4.1 (released 17/03/2026)
----------------------------

This a minor release which includes the latest version of libsemigroups_
(v3.5.3), which contains a number of important bugfixes. There are also some
improvements to the documentation. 

v1.4.0 (released 25/02/2026)
----------------------------

This is a minor release including some improvements and new features:

* Update to libsemigroups_ v3.5.0 and add the new features it contains.
* transf: future proof ``__getitem__`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/382
* todd-coxeter: update for changes in libsemigroups by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/388


v1.3.0 (released 18/01/2026)
----------------------------

* Update to libsemigroups_ v3.4.0 and add features introduced there by
  @james-d-mitchell in
  https://github.com/libsemigroups/libsemigroups_pybind11/pull/380

v1.2.0 (released 16/12/2025)
----------------------------

This is a minor release incorporating a number of bugfixes/improvements in
libsemigroups_. Support for HPCombi_ transformation types is also added for the
first time!

* Drop support for Python 3.9 support Python 3.14 by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/335
* Remove ``Union`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/339
* Import file modules in ``__init__`` by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/338
* Sync aho corasick by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/340
* konieczny: add init mem fn by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/349
* word-graph: fix ``follow_path`` return type by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/348
* paths: add helpers by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/350
* Sync ``Forest`` and its helpers with recent changes in libsemigroups_ by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/347
* Sync presentation by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/351
* Sync examples by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/353
* Sync ``to<Presentation>`` upstream enhancements by @jswent in https://github.com/libsemigroups/libsemigroups_pybind11/pull/358
* hpcombi: support ``Vect16`` + ``PTransf16`` + subclasses by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/355
* paths: update for fixes in libsemigroups_ by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/363

New Contributors
~~~~~~~~~~~~~~~~

* @jswent made their first contribution in https://github.com/libsemigroups/libsemigroups_pybind11/pull/359

v1.1.0 (released 30/09/2025)
----------------------------

This is a minor release with a few new features from libsemigroups_ and some bugfixes:

* Throw if bad alphabet or rules by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/317
* Add some missing and features from the ``presentation`` namespace by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/318
* Test default values and ``datetime`` types by @Joseph-Edwards in https://github.com/libsemigroups/libsemigroups_pybind11/pull/324
* Todd coxeter additions by @james-d-mitchell in https://github.com/libsemigroups/libsemigroups_pybind11/pull/328

v1.0.1 (released 13/08/2025)
----------------------------

This is a minor release that adds some missing files to the PyPI source.

v1.0.0 (released 12/08/2025)
----------------------------

This is a major release that significantly expands the API of
|libsemigroups_pybind11| to expose much of the functionality implemented in
version 3 of libsemigroups_. The extent of the changes made in this release
means that it is likely that any code written with earlier versions of
|libsemigroups_pybind11| will no longer work.

The structure of |libsemigroups_pybind11| is very tightly linked to the
structure of libsemigroups_. Therefore, some of the differences between
v0.10.1 and v1.0.0 of |libsemigroups_pybind11| will be related to the
differences between v2 and v3 of libsemigroups_, such as changes to class names
and interfaces. These changes can be found in the
`libsemigroups changelog <https://libsemigroups.github.io/libsemigroups/md_changelog-v3.html>`_.
