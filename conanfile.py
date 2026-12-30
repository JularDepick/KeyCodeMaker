from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy, get
import os


class KeyCodeMakerConan(ConanFile):
    name = "keycodemaker"
    version = "1.1.0"
    license = "MIT"
    url = "https://github.com/JularDepick/KeyCodeMaker"
    description = "High-performance batch code/coupon/invite code generator library"
    topics = ("code-generator", "coupon", "invite-code", "batch-processing")
    settings = "os", "compiler", "build_type", "arch"
    options = {
        "shared": [True, False],
        "fPIC": [True, False],
        "with_sqlite": [True, False],
    }
    default_options = {
        "shared": False,
        "fPIC": True,
        "with_sqlite": False,
    }
    exports_sources = "CMakeLists.txt", "ForProject/*", "LICENSE"
    no_copy_source = True

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def configure(self):
        if self.options.shared:
            del self.options.fPIC

    def requirements(self):
        if self.options.with_sqlite:
            self.requires("sqlite3/3.45.0")

    def layout(self):
        cmake_layout(self, src_folder=".")

    def generate(self):
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        copy(self, "LICENSE", src=self.source_folder, dst=os.path.join(self.package_folder, "licenses"))
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["kcm"]
        self.cpp_info.set_property("cmake_file_name", "kcm")
        self.cpp_info.set_property("cmake_target_name", "kcm::kcm")
        if self.options.with_sqlite:
            self.cpp_info.defines.append("KCM_USE_SQLITE")
