from conan import ConanFile


class WebSocketDemoConan(ConanFile):
    name = "websocket-demo"
    version = "1.0.0"
    package_type = "application"

    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def requirements(self):
        self.requires("crowcpp-crow/1.3.2")
