#include "json_parser.hpp"

#include <iostream>

#include <ctype.h>
#include <assert.h>

const char* tt[] = {
    "ERROR",
    "KEYWORD",
    "NUMBER",
    "STRING",
    "COMMA",
    "COLON",
    "LBRACKET",
    "RBRACKET",
    "LBRACE",
    "RBRACE",
    "END",
};

namespace json {
    char Parser::cur_char() {
        return i < data.size() ? data[i] : '\0';
    }

    void Parser::advance_char() {
        i++;
    }

    bool Parser::matches_char(char c) {
        if (cur_char() != c) return false;

        advance_char();
        return true;
    }

    void Parser::skip_whitespace() {
        while (isspace(cur_char())) {
            advance_char();
        }
    }

    void Parser::lex_next_token() {
        if (token.type == Token::Type::ERROR) return;

        skip_whitespace();

        switch (cur_char()) {
            case ',': {
                token.type = Token::Type::COMMA;
            } break;
            case ':': {
                token.type = Token::Type::COLON;
            } break;
            case '[': {
                token.type = Token::Type::LBRACKET;
            } break;
            case ']': {
                token.type = Token::Type::RBRACKET;
            } break;
            case '{': {
                token.type = Token::Type::LBRACE;
            } break;
            case '}': {
                token.type = Token::Type::RBRACE;
            } break;
            default: {
                token.type = Token::Type::ERROR;

                if (cur_char() == '"') {
                    lex_string();
                } else if (isalpha(cur_char())) {
                    lex_keyword();
                } else if (isdigit(cur_char())) {
                    lex_number();
                }

                // std::cout << tt[(int) token.type] << " " << token.text << "\n";
                return;
            }
        }

        token.text = std::string_view(data).substr(i, 1);
        advance_char();
        // std::cout << tt[(int) token.type] << " " << token.text << "\n";
        return;
    }

    void Parser::lex_keyword() {
        if (!isalpha(cur_char())) return;

        size_t start = i;

        while (isalpha(cur_char())) {
            advance_char();
        }

        token.type = Token::Type::KEYWORD;
        token.text = std::string_view(data).substr(start, i - start);
        return;
    }

    void Parser::lex_number() {
        if (!isdigit(cur_char())) return;

        size_t start = i;

        while (isdigit(cur_char())) {
            advance_char();
        }

        if (matches_char('.')) {
            if (!isdigit(cur_char())) return;

            while (isdigit(cur_char())) {
                advance_char();
            }
        }

        token.type = Token::Type::NUMBER;
        token.text = std::string_view(data).substr(start, i - start);
        return;
    }

    void Parser::lex_string() {
        // TODO: escape sequences
        if (!matches_char('"')) return;

        size_t start = i;

        while (!matches_char('"')) {
            if (matches_char('\n') || matches_char('\r')) return;
            advance_char();
        }

        token.type = Token::Type::STRING;
        token.text = std::string_view(data).substr(start, i - start - 1);
        return;
    }

    Parser::Parser(const std::string& data) : Parser(std::string(data)) {}

    Parser::Parser(std::string&& data) : data(std::move(data)), i(0), token(Token::Type::END, "") {}

    bool Parser::begin_array() {
        lex_next_token();
        return token.type == Token::Type::LBRACKET;
    }

    bool Parser::end_array() {
        lex_next_token();
        return token.type == Token::Type::RBRACKET;
    }

    bool Parser::begin_object() {
        lex_next_token();
        return token.type == Token::Type::LBRACE;
    }

    bool Parser::end_object() {
        lex_next_token();
        return token.type == Token::Type::RBRACE;
    }

    std::optional<std::string> Parser::parse_key() {
        if (token.type != Token::Type::LBRACE) {
            size_t start = i;
            lex_next_token();

            if (token.type != Token::Type::COMMA) {
                i = start;
                return std::nullopt;
            }
        }

        auto opt = parse<std::string>();
        if (!opt) return std::nullopt;

        lex_next_token();
        if (token.type != Token::Type::COLON) return std::nullopt;

        return opt;
    }
}
