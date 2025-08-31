#pragma once
/**
 * Regex-based lexer for a + / - calculator with multi-statement support.
 * Tokens:
 *   INT  : [+-]?[0-9]+   (sign allowed only when a value is expected)
 *   OP   : '+' | '-'
 *   END  : ';'            (emitted exactly where semicolons occur)
 *   WS   : whitespace     (skipped)
 */

#include <string>
#include <vector>
#include <regex>
#include <stdexcept>
#include <cstddef>

enum class TokenType { INT, OP, END, START };

inline const char* tokenTypeName(TokenType t) {
    switch (t) {
    case TokenType::INT: return "Integer";
    case TokenType::OP:  return "Operator";
    case TokenType::END: return "Terminator";
    case TokenType::START: return "Start";
    }
    return "?";
}

/** A single lexical token. For INT/OP/END, `lexeme` is the exact matched text. */
struct Token {
    TokenType   type{};
    std::string lexeme;
    std::size_t pos = 0;

    int  val = 0;
    char op = 0;
};

struct LexerError : std::runtime_error { using std::runtime_error::runtime_error; };

class Lexer {
public:
    Lexer();

    // Tokenize an arithmetic input that may contain multiple statements.
    // Returns tokens; each ';' becomes END. No automatic END is added.
    std::vector<Token> analyze(const std::string& input);

private:
    bool try_int();                        // try [+-]?[0-9]+ at current position
    void addToken(const TokenType& t);     // build token from _last and advance _index
    bool match(const std::regex& re);      // regex_search from current pointer into _last
    bool anchored() const;                 // did last match start exactly at _index?
    void error(const char* msg);           // throw with short preview

private:
    const std::string* _expression = nullptr;
    std::size_t _index = 0;
    bool _expecting_value = true;          // start / after OP / after END
    std::vector<Token> _output;
    std::cmatch _last;

    const std::regex _re_ws;               // ^\s+
    const std::regex _re_signed_int;       // ^[+-][0-9]+
    const std::regex _re_int;              // ^[0-9]+
    const std::regex _re_op;               // ^[+-]
    const std::regex _re_end;              // ^;
};


