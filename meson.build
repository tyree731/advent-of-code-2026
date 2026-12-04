project(
  'advent-of-code-2026',
  'cpp',
  meson_version: '>=1.3.0',
  default_options: ['cpp_std=c++23', 'warning_level=3'],
)

is_debug = get_option('buildtype').startswith('debug')
target_opts = is_debug ? ['b_sanitize=address,undefined'] : []

catch2_dep = dependency('catch2-with-main', default_options: ['tests=false'])

subdir('libs/aoc-common')

days = [
  'day01',
  'day02',
  'day03',
  'day04',
]
foreach day : days
  subdir('days' / day)
endforeach
