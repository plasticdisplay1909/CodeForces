
#pragma once

#include <cstdint>
#include <string>
#include <utility>

#include "niyu/lexer/token_type.hpp"

namespace niyu {

//  =========================================================================================================
/*  ---------------------------         Source Location           -------------------------------------------
    Represents the position of a token in the source file.
    Line and column numbers are 1-based.
*/
//  =========================================================================================================

struct SourceLocation {
    std::uint32_t line = 1;
    std::uint32_t column = 1;

    // Allows direct comparison of two source locations.
    friend bool operator==(const SourceLocation&, const SourceLocation&) = default;
};


// ============================================================
// TOKEN STRUCTURE
// ============================================================
// Represents an individual lexical token produced by the lexer.
//
// Each token contains:
//   - type:     Category of the token.
//   - lexeme:   Exact source text represented by the token.
//   - location: Starting position of the token in the source.
//
// String and character literal lexemes retain their original
// source spelling, including quotation marks.

struct Token {
    // Token category; defaults to EndOfFile.
    TokenType type = TokenType::EndOfFile;

    // Exact source text of the token.
    std::string lexeme;

    // Starting position of the token in the source file.
    SourceLocation location;


    // Default constructor.
    Token() = default;

    // Constructs a token from its category, source text and location.
    // std::move avoids an unnecessary string copy.
    Token(TokenType t, std::string text, SourceLocation loc)
        : type(t), lexeme(std::move(text)), location(loc) {}


    // TOKEN CHECKS

    // Checks whether the token matches the specified category.
    bool is(TokenType t) const noexcept {
        return type == t;
    }

    // Checks whether the token represents the end of input.
    bool is_eof() const noexcept {
        return type == TokenType::EndOfFile;
    }

    // Checks whether the token represents a lexical error.
    bool is_error() const noexcept {
        return type == TokenType::Error;
    }


    // DEBUG REPRESENTATION
    std::string to_string() const;


    // Allows direct comparison of two tokens
    friend bool operator==(const Token&, const Token&) = default;
};

}  // namespace niyu
