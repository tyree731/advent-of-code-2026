aoc_common_inc = include_directories('include')
aoc_common_lib = static_library(
  'aoc-common',
  'src/input.cpp',
  include_directories: aoc_common_inc,
  override_options: target_opts,
)
aoc_common_dep = declare_dependency(
  link_with: aoc_common_lib,
  include_directories: aoc_common_inc,
)

aoc_common_tests = executable(
  'aoc-common-tests',
  'tests/input_test.cpp',
  dependencies: [
    aoc_common_dep,
    dependency('catch2-with-main', default_options: ['tests=false']),
  ],
  override_options: target_opts,
)
test('aoc-common', aoc_common_tests)
