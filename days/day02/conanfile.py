from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout


class Day02Recipe(ConanFile):
    name = "day02"
    version = "0.1"
    package_type = "application"
    settings = "os", "compiler", "build_type", "arch"
    requires = "aoc-common/0.1"

    def layout(self):
        cmake_layout(self)

    def generate(self):
        CMakeDeps(self).generate()
        CMakeToolchain(self).generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
