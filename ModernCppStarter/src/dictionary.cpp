#include <dictionary/dictionary.hpp>

// Explicit template instantiations for common types
template class dictionary::dictionary<std::string, std::string>;
template class dictionary::dictionary<std::string, int>;
template class dictionary::dictionary<std::string, double>;
template class dictionary::dictionary<int, std::string>;
template class dictionary::dictionary<int, int>;

// The implementation is primarily in headers, this file provides explicit instantiations