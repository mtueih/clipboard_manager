# clipboard_manager

![Platform](https://img.shields.io/badge/Platform-Windows-blue)
[![C Standard](https://img.shields.io/badge/C-C99/C11/C17/C23-blue.svg)](https://zh.cppreference.com/c)
[![CMake](https://img.shields.io/badge/CMake-3.21+-green.svg)](https://cmake.org/)
[![GitHub License](https://img.shields.io/github/license/mtueih/clipboard_manager)](LICENSE)
[![CMake: Build & Test](https://github.com/mtueih/clipboard_manager/actions/workflows/cmake-build-and-test.yml/badge.svg)](https://github.com/mtueih/clipboard_manager/actions/workflows/cmake-build-and-test.yml)

## 安装

**环境要求**：

- CMake 3.21 或更高版本。

**依赖**（由 CMake 自身通过 [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) 处理，不用手动安装。）：

- [`dynamic_string`](https://github.com/mtueih/dynamic_string)（仅在单元测试中使用）。

```bash
# 克隆仓库。
git clone https://github.com/mtueih/clipboard_manager.git
cd clipboard_manager

# 配置并安装。
cmake . -B build -DCLIPBOARD_MANAGER_INSTALL=ON -DBUILD_TESTING=OFF
cmake --build build
cmake --install build
```

### CPM.cmake

**环境要求**：

- [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake)。

在 CMakeLists.txt 中添加以下内容：

```cmake
include(${PROJECT_SOURCE_DIR}/cmake/CPM.cmake)

CPMAddPackage(
	NAME clipboard_manager
	GITHUB_REPOSITORY mtueih/clipboard_manager
	GIT_TAG v0.1.0
	OPTIONS "CLIPBOARD_MANAGER_INSTALL OFF" "BUILD_TESTING OFF"
)
```

## 使用

### CMake

在 `CMakeLists.txt` 中添加以下内容：

```cmake
find_package(clipboard_manager REQUIRED)

target_link_libraries(your_target PRIVATE clipboard_manager::clipboard_manager)
```

## 许可协议

本项目采用 [GNU 通用公共许可证 v3.0](https://www.gnu.org/licenses/gpl-3.0.html) 授权——详情请参阅 [LICENSE](LICENSE) 文件。
