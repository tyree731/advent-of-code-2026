from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, CMakeToolchain, cmake_layout


class AocCommonRecipe(ConanFile):
    name = "aoc-common"
    version = "0.1"
    package_type = "static-library"
    settings = "os", "compiler", "build_type", "arch"
    exports_sources = "CMakeLists.txt", "include/*", "src/*", "tests/*"

    def layout(self):
        cmake_layout(self)
        self.cpp.source.includedirs = ["include"]
        self.cpp.build.libdirs = ["."]

    def build_requirements(self):
        self.test_requires("catch2/3.16.1")

    def generate(self):
        CMakeDeps(self).generate()
        tc = CMakeToolchain(self)
        tc.cache_variables["BUILD_TESTING"] = (
            "ON"  # always compile tests; `make test` runs them
        )
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        CMake(self).install()

    def package_info(self):
        self.cpp_info.libs = ["aoc-common"]
