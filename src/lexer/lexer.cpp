#include "niyu/lexer/lexer.hpp"

#include <utility>

namespace niyu {

namespace {

// Control characters are written as numeric codes on purpose
// (project rule: no backslash characters in source).
constexpr char kNul = static_cast<char>(0);
constexpr char kTab = static_cast<char>(9);
constexpr char kNewline = static_cast<char>(10);
constexpr char kVTab = static_cast<char>(11);
constexpr char kFormFeed = static_cast<char>(12);
constexpr char kCarriageReturn = static_cast<char>(13);
constexpr char kBackslash = static_cast<char>(92);
constexpr char kSingleQuote = static_cast<char>(39);
constexpr char kDoubleQuote = static_cast<char>(34);

bool is_digit(char c) noexcept { return c >= '0' && c <= '9'; }

bool is_ident_start(char c) noexcept {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool is_ident_part(char c) noexcept { return is_ident_start(c) || is_digit(c); }

bool is_space(char c) noexcept {
    return c == ' ' || c == kTab || c == kNewline || c == kCarriageReturn ||
           c == kVTab || c == kFormFeed;
}

// Characters allowed after a backslash: n t r 0 backslash " '
bool is_valid_escape(char c) noexcept {
    return c == 'n' || c == 't' || c == 'r' || c == '0' ||
           c == kBackslash || c == kDoubleQuote || c == kSingleQuote;
}

bool is_continuation_byte(char c) noexcept {
    return (static_cast<unsigned char>(c) & 0xC0) == 0x80;
}

}  // namespace

Lexer::Lexer(std::string source) : source_(std::move(source)) {}

char Lexer::peek() const noexcept { return peek_at(0); }

char Lexer::peek_at(std::size_t offset) const noexcept {
    return pos_ + offset < source_.size() ? source_[pos_ + offset] : kNul;
}

char Lexer::advance() noexcept {
    const char c = source_[pos_++];
    if (c == kNewline) {
        ++line_;
        column_ = 1;
    } else {
        ++column_;
    }
    return c;
}

bool Lexer::match(char expected) noexcept {
    if (at_end() || source_[pos_] != expected) return false;
    advance();
    return true;
}

Token Lexer::make_token(TokenType type) const {
    return Token(type, source_.substr(start_, pos_ - start_), start_loc_);
}

void Lexer::report(SourceLocation where, const std::string& message) {
    diagnostics_.push_back({where, message});
}

Token Lexer::error_token(const std::string& message) {
    report(start_loc_, message);
    return make_token(TokenType::Error);
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    for (;;) {
        tokens.push_back(next_token());
        if (tokens.back().is_eof()) break;
    }
    return tokens;
}

std::optional<Token> Lexer::skip_trivia() {
    while (!at_end()) {
        const char c = peek();
        if (is_space(c)) {
            advance();
        } else if (c == '/' && peek_at(1) == '/') {
            while (!at_end() && peek() != kNewline) advance();
        } else if (c == '/' && peek_at(1) == '*') {
            start_ = pos_;
            start_loc_ = {line_, column_};
            advance();
            advance();
            bool closed = false;
            while (!at_end()) {
                if (peek() == '*' && peek_at(1) == '/') {
                    advance();
                    advance();
                    closed = true;
                    break;
                }
                advance();
            }
            if (!closed) return error_token("unterminated block comment");
        } else {
            break;
        }
    }
    return std::nullopt;
}

Token Lexer::next_token() {
    if (auto error = skip_trivia()) return *error;

    start_ = pos_;
    start_loc_ = {line_, column_};
    if (at_end()) return Token(TokenType::EndOfFile, "", start_loc_);

    const char c = advance();
    if (is_ident_start(c)) return identifier();
    if (is_digit(c)) return number();

    switch (c) {
        case kDoubleQuote:  return string_literal();
        case kSingleQuote:  return char_literal();
        case '(': return make_token(TokenType::LParen);
        case ')': return make_token(TokenType::RParen);
        case '{': return make_token(TokenType::LBrace);
        case '}': return make_token(TokenType::RBrace);
        case '[': return make_token(TokenType::LBracket);
        case ']': return make_token(TokenType::RBracket);
        case ',': return make_token(TokenType::Comma);
        case ';': return make_token(TokenType::Semicolon);
        case ':': return make_token(TokenType::Colon);
        case '.': return make_token(TokenType::Dot);
        case '+':
            return make_token(match('=') ? TokenType::PlusAssign : TokenType::Plus);
        case '-':
            if (match('>')) return make_token(TokenType::Arrow);
            return make_token(match('=') ? TokenType::MinusAssign : TokenType::Minus);
        case '*':
            return make_token(match('=') ? TokenType::StarAssign : TokenType::Star);
        case '/':
            return make_token(match('=') ? TokenType::SlashAssign : TokenType::Slash);
        case '%':
            return make_token(match('=') ? TokenType::PercentAssign : TokenType::Percent);
        case '=':
            return make_token(match('=') ? TokenType::EqualEqual : TokenType::Assign);
        case '!':
            return make_token(match('=') ? TokenType::BangEqual : TokenType::Bang);
        case '<':
            return make_token(match('=') ? TokenType::LessEqual : TokenType::Less);
        case '>':
            return make_token(match('=') ? TokenType::GreaterEqual : TokenType::Greater);
        case '&':
            if (match('&')) return make_token(TokenType::AmpAmp);
            return error_token("unexpected '&' (did you mean '&&'?)");
        case '|':
            if (match('|')) return make_token(TokenType::PipePipe);
            return error_token("unexpected '|' (did you mean '||'?)");
        default:
            return invalid_character(c);
    }
}

Token Lexer::identifier() {
    while (is_ident_part(peek())) advance();
    const std::string text = source_.substr(start_, pos_ - start_);
    if (const auto keyword = keyword_lookup(text)) return make_token(*keyword);
    return make_token(TokenType::Identifier);
}

Token Lexer::number() {
    while (is_digit(peek())) advance();

    bool is_float = false;
    if (peek() == '.' && is_digit(peek_at(1))) {
        is_float = true;
        advance();
        while (is_digit(peek())) advance();
    }

    if (peek() == 'e' || peek() == 'E') {
        const bool signed_exp = peek_at(1) == '+' || peek_at(1) == '-';
        const std::size_t digit_offset = signed_exp ? 2 : 1;
        if (is_digit(peek_at(digit_offset))) {
            is_float = true;
            for (std::size_t i = 0; i < digit_offset; ++i) advance();
            while (is_digit(peek())) advance();
        } else {
            for (std::size_t i = 0; i < digit_offset; ++i) advance();
            return error_token("malformed exponent in number literal");
        }
    }

    if (is_ident_start(peek())) {
        while (is_ident_part(peek())) advance();
        return error_token("invalid suffix on number literal");
    }
    return make_token(is_float ? TokenType::FloatLiteral : TokenType::IntLiteral);
}

Token Lexer::string_literal() {
    bool bad_escape = false;
    while (!at_end() && peek() != kDoubleQuote && peek() != kNewline) {
        if (peek() == kBackslash) {
            const SourceLocation escape_loc{line_, column_};
            advance();
            if (at_end() || peek() == kNewline) break;
            if (!is_valid_escape(peek())) {
                report(escape_loc, "invalid escape sequence in string literal");
                bad_escape = true;
            }
        }
        advance();
    }
    if (at_end() || peek() == kNewline) {
        return error_token("unterminated string literal");
    }
    advance();  // closing quote
    return make_token(bad_escape ? TokenType::Error : TokenType::StringLiteral);
}

Token Lexer::char_literal() {
    if (at_end() || peek() == kNewline) {
        return error_token("unterminated character literal");
    }
    if (peek() == kSingleQuote) {
        advance();
        return error_token("empty character literal");
    }

    bool bad_escape = false;
    if (peek() == kBackslash) {
        const SourceLocation escape_loc{line_, column_};
        advance();
        if (at_end() || peek() == kNewline) {
            return error_token("unterminated character literal");
        }
        if (!is_valid_escape(peek())) {
            report(escape_loc, "invalid escape sequence in character literal");
            bad_escape = true;
        }
    }
    advance();  // the character itself (or the escape letter)

    if (peek() != kSingleQuote) {
        while (!at_end() && peek() != kNewline && peek() != kSingleQuote) advance();
        if (peek() == kSingleQuote) {
            advance();
            return error_token("character literal contains more than one character");
        }
        return error_token("unterminated character literal");
    }
    advance();  // closing quote
    return make_token(bad_escape ? TokenType::Error : TokenType::CharLiteral);
}

Token Lexer::invalid_character(char c) {
    // Keep a multi-byte UTF-8 character together as one error token.
    while (is_continuation_byte(peek())) advance();

    const auto code = static_cast<unsigned char>(c);
    if (code >= 32 && code < 127) {
        return error_token(std::string("unexpected character '") + c + "'");
    }
    return error_token("unexpected character (code " + std::to_string(code) + ")");
}

}  // namespace niyu
