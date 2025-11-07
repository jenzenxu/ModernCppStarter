# API：头文件参考

以下是项目中主要头文件及简要说明：

- `include/dictionary/dictionary.hpp`
  - 字典（dictionary）对外的主要模板类和使用说明。

- `include/dictionary/hash_table.hpp`
  - 哈希表实现：存储、查找、插入、删除等操作的实现细节。

- `include/dictionary/iterator.hpp`
  - 迭代器类型及其行为说明，支持在字典/哈希表上进行范围 for 访问。

- `include/dictionary/traits.hpp`
  - 模板特征（traits）和类型萃取工具，帮助模板推断和约束。

示例（伪代码）：

```cpp
#include "dictionary/dictionary.hpp"

int main(){
    dictionary::Dictionary<std::string, int> dict;
    dict.insert("apple", 3);
    auto v = dict.find("apple");
    if(v) {
        // ...
    }
}
```

欲获取更详细的 API 文档，考虑使用自动化工具（如 Doxygen + mkdocs 集成或 mkdocstrings），这可以作为后续改进。