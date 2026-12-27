#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <charconv>

namespace json {
    class Parser {
    private:
        std::string data;
        size_t i;
        struct Token {
            enum class Type {
                ERROR,
                KEYWORD,
                NUMBER,
                STRING,
                COMMA,
                COLON,
                LBRACKET,
                RBRACKET,
                LBRACE,
                RBRACE,
                END,
            } type;
            std::string_view text;
        } token;

        char cur_char();
        void advance_char();
        bool matches_char(char c);
        void skip_whitespace();

        void lex_next_token();

        void lex_keyword();
        void lex_number();
        void lex_string();

        template<typename T>
        inline std::optional<T> _parse() {
            return T::parse_json(*this);
        }

        template<typename Number>
        inline std::optional<Number> _parse_number() {
            lex_next_token();
            if (token.type != Token::Type::NUMBER) return std::nullopt;

            Number out;
            auto result = std::from_chars(token.text.data(), token.text.data() + token.text.size(), out);

            if (result.ec == std::errc::invalid_argument) return std::nullopt;
            if (result.ec == std::errc::result_out_of_range) return std::nullopt;
            if (result.ptr != token.text.data() + token.text.size()) return std::nullopt;

            return out;
        }

    public:
        Parser() = delete;
        Parser(const Parser&) = delete;
        Parser(Parser&&) = delete;

        Parser(const std::string& data);
        Parser(std::string&& data);

        template<typename T>
        inline std::optional<T> parse() {
            // std::cout << "type: " << typeid(T).name() << "\n";
            return _parse<T>();
        }

        template<typename T>
        inline std::optional<std::optional<T>> parse_nullable() {
            size_t start = i;
            lex_next_token();
            if (token.type == Token::Type::ERROR) return std::nullopt;

            std::optional<T> out;
            if (token.type == Token::Type::KEYWORD && token.text == "null") {
                out = std::nullopt;
            } else {
                i = start;
                out = _parse<T>();
                if (!out) return std::nullopt;
            }

            return out;
        }

        template<typename T>
        inline std::optional<std::vector<T>> parse_array() {
            if (!begin_array()) return std::nullopt;

            std::vector<T> arr;
            while (token.type != Token::Type::RBRACKET) {
                auto opt = parse<T>();
                if (!opt) return std::nullopt;

                arr.push_back(*opt);

                size_t start = i;
                lex_next_token();

                if (token.type != Token::Type::COMMA) {
                    i = start;
                    break;
                }
            }

            if (!end_array()) return std::nullopt;

            return arr;
        }

        template<typename T>
        inline std::optional<std::map<std::string, T>> parse_object() {
            if (!begin_object()) return std::nullopt;

            std::map<std::string, T> obj;
            while (auto key = parse_key()) {
                auto val = parse<T>();
                if (!val) return std::nullopt;

                obj[key] = val;
            }

            if (!end_object()) return std::nullopt;

            return obj;
        }

        bool begin_array();
        bool end_array();

        bool begin_object();
        bool end_object();
        std::optional<std::string> parse_key();
    };

    template<>
    inline std::optional<bool> Parser::_parse<bool>() {
        lex_next_token();
        if (token.type != Token::Type::KEYWORD) return std::nullopt;

        if (token.text == "true") return true;
        if (token.text == "false") return false;

        return std::nullopt;
    }

    template<>
    inline std::optional<short> Parser::_parse<short>() {
        return _parse_number<short>();
    }

    template<>
    inline std::optional<int> Parser::_parse<int>() {
        return _parse_number<int>();
    }

    template<>
    inline std::optional<long> Parser::_parse<long>() {
        return _parse_number<long>();
    }

    template<>
    inline std::optional<long long> Parser::_parse<long long>() {
        return _parse_number<long long>();
    }

    template<>
    inline std::optional<unsigned short> Parser::_parse<unsigned short>() {
        return _parse_number<unsigned short>();
    }

    template<>
    inline std::optional<unsigned int> Parser::_parse<unsigned int>() {
        return _parse_number<unsigned int>();
    }

    template<>
    inline std::optional<unsigned long> Parser::_parse<unsigned long>() {
        return _parse_number<unsigned long>();
    }

    template<>
    inline std::optional<unsigned long long> Parser::_parse<unsigned long long>() {
        return _parse_number<unsigned long long>();
    }

    template<>
    inline std::optional<float> Parser::_parse<float>() {
        return _parse_number<float>();
    }

    template<>
    inline std::optional<double> Parser::_parse<double>() {
        return _parse_number<double>();
    }

    template<>
    inline std::optional<long double> Parser::_parse<long double>() {
        return _parse_number<long double>();
    }

    template<>
    inline std::optional<std::string> Parser::_parse<std::string>() {
        lex_next_token();
        if (token.type != Token::Type::STRING) return std::nullopt;
        return std::string(token.text);
    }
}
