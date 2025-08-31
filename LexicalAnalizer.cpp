#include "LexicalAnalizer.h"
#include <algorithm>
#include <cstdlib>   // std::strtol

using std::regex_constants::optimize;

Lexer::Lexer()
    : _re_ws(R"(^\s+)", optimize)
    , _re_signed_int(R"(^[+-][0-9]+)", optimize)
    , _re_int(R"([0-9]+)", optimize)
    , _re_op(R"(^[+-])", optimize) 
    , _re_end(R"(^;)", optimize) {
}

/**
 * Scan the entire input (which may contain multiple statements).
 * - Each ';' produces an END token and resets `_expecting_value` (new statement begins).
 * - If the final statement lacks ';', no END is emitted and no error is thrown.
 */
std::vector<Token> Lexer::analyze(const std::string& input)
{
    _expression = &input;
    _index = 0;                 // IMPORTANT: reset index at start
    _expecting_value = true;
    _output.clear();

    while (_index < _expression->size())
    {
        // 0) END (semicolon)
        if (match(_re_end) && anchored())
        {
            addToken(TokenType::END);

            // After an END, a new statement starts -> expect a value again.
            _expecting_value = true;
            // Skip any immediate whitespace and keep scanning the rest.
            if (match(_re_ws) && anchored()) _index += _last.length();
            continue;
        }

        // 1) Whitespace
        if (match(_re_ws))
        {
            _index += _last.length();
            continue;
        }


        // 2) Value position -> [+-]?[0-9]+ (sign must be adjacent to digits)
        
        if (_expecting_value)
        {
            if (try_int())
        {
            _expecting_value = false;
            continue;
        }
            error("expected an integer");
        }

        // 3) Operator position
        if (match(_re_op) && anchored())
        {
            addToken(TokenType::OP);
            _expecting_value = true; // after a binary op, a value is expected
            continue;
        }

        

        // 4) Anything else is a lexical error
        error("unexpected character");
    }

    // Reached end-of-input: return whatever was scanned.
    return _output;
}

bool Lexer::try_int()
{
    // Try signed integer first (only valid when _expecting_value is true)
    if (match(_re_signed_int) && anchored())
    {
        addToken(TokenType::INT);
        return true;
    }
    // Then plain integer
    if (match(_re_int) && anchored())
    {
        addToken(TokenType::INT);
        return true;
    }
    return false;
}

void Lexer::addToken(const TokenType& ttype)
{
    Token t;
    t.type = ttype;
    t.lexeme = _last.str();
    t.pos = _index;

    switch (ttype)
    {
    case TokenType::INT:
    {
        const char* begin = t.lexeme.c_str();
        char* endp = nullptr;
        long v = std::strtol(begin, &endp, 10);
        t.val = static_cast<int>(v);
        break;
    }
    case TokenType::OP:
        t.op = t.lexeme.empty() ? '\0' : t.lexeme[0];
        break;
    case TokenType::END:
        break;
    }

    _output.push_back(t);
    _index += _last.length();
}

bool Lexer::match(const std::regex& re)
{
    const char* cur = _expression->c_str() + _index;
    return std::regex_search(cur, _last, re);
}

bool Lexer::anchored() const
{
    return _last.position() == 0;
}

void Lexer::error(const char* msg)
{
    const auto remain = _expression->size() - _index;
    std::string near = _expression->substr(_index, std::min<std::size_t>(12, remain));
    throw LexerError(std::string("lex error at ") + std::to_string(_index) + ": " + msg + " near '" + near + "'");
}
