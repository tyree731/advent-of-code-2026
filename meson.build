project(
  'advent-of-code-2026',
  'cpp',
  meson_version: '>=1.3.0',
  default_options: ['cpp_std=c++23'],
)

subdir('libs/aoc-common')

days = [
  'day01',
  'day02',
]
foreach day : days
  subdir('days' / day)
endforeach
