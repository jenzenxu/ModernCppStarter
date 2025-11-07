# 入门：构建与运行

下面以常见的命令行流程说明如何在本仓库构建和运行示例与测试（Windows 环境）：

1. 生成构建目录并使用 CMake（命令行示例）：

   - 使用推荐的现代 CMake 命令：

     ```ps1
     # 在仓库根目录运行（PowerShell）
     cmake -S . -B build
     cmake --build build --config Release
     ```

   - 或者可以直接用 Visual Studio 打开 `build/Dictionary.sln` 并编译。

2. 运行可执行文件或测试：

   - 编译后可在 `build/` 或 `build/x64/Debug`（取决于生成器和配置）找到可执行文件。

3. 生成并预览文档（mkdocs）：

   - 安装依赖（推荐使用虚拟环境）：

     ```ps1
     python -m venv .venv; .\.venv\Scripts\Activate.ps1
     python -m pip install -r requirements.txt
     ```

   - 本地预览（开发服务器，实时刷新）：

     ```ps1
     python -m mkdocs serve
     ```

     在浏览器打开 http://127.0.0.1:8000

   - 生成静态站点（输出到 `site/` 目录）：

     ```ps1
     python -m mkdocs build --clean
     ```

常见问题：
- 如果网络或权限导致 pip 安装失败，建议先激活虚拟环境并重试；或手动安装 `mkdocs` 与 `mkdocs-material`。
- 如果希望在 GitHub Pages 上部署，可将 `site/` 的内容推送到 gh-pages 分支或使用 CI（例如 GitHub Actions）。
