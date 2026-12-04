# Solution code shared by the executable and the tests (everything except main())
solution_lib = static_library(
  day + '-solution',
  'src/solution.cpp',
  dependencies: aoc_common_dep,
  override_options: target_opts,
)

executable(
  day,
  'src/main.cpp',
  link_with: solution_lib,
  dependencies: aoc_common_dep,
  override_options: target_opts,
)

solution_tests = executable(
  day + '-tests',
  'tests/solution_test.cpp',
  link_with: solution_lib,
  include_directories: include_directories('src'),
  dependencies: [aoc_common_dep, catch2_dep],
  override_options: target_opts,
)
test(day, solution_tests)
