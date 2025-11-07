# 项目架构概览

仓库主要目录：

- `include/`：公共头文件。
  - `dictionary/` 下有：`dictionary.hpp`, `hash_table.hpp`, `iterator.hpp`, `traits.hpp`。
- `src/`：实现文件（如 `dictionary.cpp`、`main.cpp`）。
- `tests/`：单元/样例测试（`test_dictionary.cpp`, `test_hash_table.cpp`）。
- `examples/`：使用示例（`example_usage.cpp`）。
- `build/`：CMake 生成的构建目录（包含 Visual Studio 解决方案等）。
- `docs/`：本地文档源（用于 mkdocs）。

模块关系（简要）：
- `dictionary` 提供基于模板的字典接口，内部使用哈希表实现。
- `hash_table` 提供哈希表实现细节，包括冲突处理和迭代器支持。

建议阅读顺序：
1. `include/dictionary/dictionary.hpp`（接口）
2. `include/dictionary/hash_table.hpp`（实现细节）
3. `examples/example_usage.cpp`（示例）

