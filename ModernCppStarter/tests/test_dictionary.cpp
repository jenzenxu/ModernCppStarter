#include <iostream>
#include <string>
#include <cassert>
#include <dictionary/dictionary.hpp>

int main() {
    try {
        // Use fully-qualified name to avoid ambiguity
        dictionary::dictionary<std::string, std::string> d;

        // Insert and size
        d.insert("one", "1");
        if (d.size() != 1) { std::cerr << "size expected 1\n"; return 1; }

        // operator[] and at
        d["two"] = "2";
        if (d.at("two") != "2") { std::cerr << "at/two mismatch\n"; return 1; }

        // contains and find
        if (!d.contains("one")) { std::cerr << "contains one failed\n"; return 1; }
        if (d.contains("none")) { std::cerr << "contains none should be false\n"; return 1; }

        // iterate and count
        int cnt = 0;
        for (const auto& p : d) {
            (void)p;
            ++cnt;
        }
        if (cnt != static_cast<int>(d.size())) { std::cerr << "iterate count mismatch\n"; return 1; }

        // erase
        d.erase("one");
        if (d.contains("one")) { std::cerr << "erase failed\n"; return 1; }

        // to_string should not crash
        auto s = d.to_string();
        (void)s;

    } catch (const std::exception& e) {
        std::cerr << "exception: " << e.what() << "\n";
        return 1;
    }

    std::cout << "test_dictionary: PASS\n";
    return 0;
}
