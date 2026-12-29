#include <string>
#include <sstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <cctype>

bool hadError = false;

enum class TokenType {
  // Single-character tokens.
  LEFT_BRACE, RIGHT_BRACE, SEMICOLON,

  // One or two character tokens.
  BANG, BANG_EQUAL,
  EQUAL, EQUAL_EQUAL,
  LESS, LESS_EQUAL,
  GREATER, GREATER_EQUAL,

  // Literals.
    // IDENTIFIER, STRING, 
  NUMBER,

  // Keywords.
  IF, ELSE, PRINT, VARIABLE, END
};

// std::unordered_map<int, std::string> errorList;

// type        lexeme   literal   line
// VARIABLE    "$x"     null      1
// ASSIGN      "="      null      1
// NUMBER      "5"      5         1
// SEMICOLON   ";"      null      1
// IF          "IF"     null      1
// EQ_EQ       "=="     null      1

std::string typeName(TokenType type) {
    switch (type) {
        case TokenType::LEFT_BRACE:    return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE:   return "RIGHT_BRACE";
        case TokenType::SEMICOLON:     return "SEMICOLON";
        case TokenType::BANG:          return "BANG";
        case TokenType::BANG_EQUAL:    return "BANG_EQUAL";
        case TokenType::EQUAL:         return "EQUAL";
        case TokenType::EQUAL_EQUAL:   return "EQUAL_EQUAL";
        case TokenType::LESS:          return "LESS";
        case TokenType::LESS_EQUAL:    return "LESS_EQUAL";
        case TokenType::GREATER:       return "GREATER";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::NUMBER:        return "NUMBER";
        case TokenType::VARIABLE:      return "VARIABLE";
        case TokenType::IF:            return "IF";
        case TokenType::PRINT:         return "PRINT";
        case TokenType::END:           return "END";
    }
    return "UNKNOWN";
}

class Token {
public:
    TokenType type;
    std::string lexeme;
    std::string literal;
    int line;
    Token(TokenType type, std::string lexeme, std::string literal, int line) {
        this->type = type;
        this->lexeme = lexeme;
        this->literal = literal;
        this->line = line;
    };

    std::string toString() const {
        // build and return ONE line from type, lexeme, literal, line
        // (type needs your typeName() helper to become text)
        return "type: "+ typeName(type) + " | " + "lexeme: " + lexeme + " | " + "literal: " + literal + " | " + "line: " + std::to_string(line);
    }
};

void error(int line, const std::string& message) {
    std::cerr << "[line " << line << "] Error: " << message << std::endl;
    hadError = true;
}

class Lexer {
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    int line = 1;  

    static inline const std::unordered_map<std::string, TokenType> keywords = {
        {"if", TokenType::IF},
        {"print", TokenType::PRINT},
        {"else", TokenType::ELSE}
    };
    
public:
    Lexer(std::string source) {
        this->source = source;
    }
    char advance() {
        return source[current++];
    }

    void addToken(TokenType type) {
        addToken(type, "");
    }

    void addToken(TokenType type, std::string literal) {
        std::string text = source.substr(start, current - start);
        tokens.push_back(Token(type, text, literal, line));
    }

    char peek() {
        if (isAtEnd()) {
            return '\0';
        }
        return source.at(current);
    }

    bool isAlphaNumeric(char c) {
        return std::isalpha(c) || std::isdigit(c);
    }

    bool match(char expected) {
        if (isAtEnd()) return false;
        if (source[current] != expected) return false;

        current++;
        return true;
    }

    bool isDigit(char c) {
        return c >= '0' && c <= '9';
    } 

    void number() {
        while (isDigit(peek())) advance();
        addToken(TokenType::NUMBER, source.substr(start, current - start));
    }

    void keyword() {
        while (isAlphaNumeric(peek())) advance();
        std::string text = source.substr(start, current - start);
        auto it = keywords.find(text);
        if (it == keywords.end()){
            error(line, "Unknown word '" + text + "'");
        } else {
            addToken(it->second);
        }
    }

    void scanToken() {
        char c = advance();
        switch (c) {
            // single char
            case '$': 
                while (isAlphaNumeric(peek())) {
                    advance();
                }
                addToken(TokenType::VARIABLE); 
                break;
            case '{': 
                addToken(TokenType::LEFT_BRACE); 
                break;
            case '}': 
                addToken(TokenType::RIGHT_BRACE); 
                break;
            case ';': 
                addToken(TokenType::SEMICOLON); 
                break;

            // 2 or more char
            case '!':
                addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
                break;
            case '=':
                addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
                break;
            case '<':
                addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
                break;
            case '>':
                addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
                break;

            // whitespace
            case ' ':
            case '\r':
            case '\t':
                // Ignore whitespace.
                break;
            case '\n': 
                line++; 
                break;

            default:
                if (isDigit(c)) {
                    number();
                } else if (std::isalpha(c)) {
                    keyword();
                } else {
                    error(line, std::string("Unexpected character '") + c + "'");
                }
                break;
        }
    }

    bool isAtEnd() {
        return current >= source.length();
    }

    std::vector<Token> scanTokens()
    {
        while (!isAtEnd())
        {
            // We are at the beginning of the next lexeme.
            start = current;
            scanToken();
        }

        tokens.push_back(Token(TokenType::END, "", "", line));

        return tokens;
    }
};

void run(std::string source) {

    // LEXER

    Lexer lexer = Lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();

    for (const Token& token : tokens) {
        std::cout << token.toString() << std::endl;
    }
}

int main() {
    std::string source = "$x = 5@;\n if $x == 5 \n{ pritn 10; }";

    run(source);

    if (hadError) {
        return 65;
    }

    return 0;
}

