#include "niyu/lexer/token_type.hpp"

#include <array>
#include <cstddef>
#include <string>

namespace niyu {
    namespace {
        struct TokenInfo {
            const char* name;       // Human readable format
            const char* text;       // Fixed source code spelling
        };

        // Number of valid token category
        constexpr std::size_t kTokenCount = static_cast <std::size_t>(TokenType::Count);
    }
}