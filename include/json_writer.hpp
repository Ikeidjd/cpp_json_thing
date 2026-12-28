#pragma once

#include <iostream>
#include <string_view>
#include <vector>
#include <map>
#include <variant>
#include <type_traits>
#include <meta>

namespace json {
    class Writer;

    template<typename T>
    void write(Writer& writer, const T& t);

    class Writer {
    private:
        std::ostream& out;
        bool comma;

        void process_comma();

    public:
        Writer(const Writer&) = delete;
        Writer(Writer&&) = delete;

        Writer(std::ostream& out = std::cout);

        void write_null();
        void write_bool(bool b);
        void write_number(double number);
        void write_string(std::string_view s);

        void begin_array();
        void end_array();

        void begin_object();
        void end_object();

        template<typename V>
        inline void write_kv(std::string_view k, const V& v) {
            write_string(k);
            out << ": ";
            comma = false;
            write(*this, v);
        }
    };

    template<typename T>
    inline void write(Writer& writer, const T& t) {
        using namespace std::meta;

        if constexpr (std::is_same_v<T, std::nullptr_t> || std::is_same_v<T, std::nullopt_t> || std::is_same_v<T, std::monostate>) {
            writer.write_null();
        } else if constexpr (std::is_same_v<T, bool>) {
            writer.write_bool(t);
        } else if constexpr (std::is_integral_v<T> || std::is_floating_point_v<T>) {
            writer.write_number(static_cast<double>(t));
        } else if constexpr (std::is_convertible_v<T, std::string_view>) {
            writer.write_string(std::string_view(t));
        } else if constexpr (is_enum_type(^^T)) {
            static constexpr auto enumerators = std::define_static_array(enumerators_of(^^T));

            template for (constexpr auto enumerator : enumerators) {
                if (extract<T>(enumerator) == t) {
                    writer.write_string(identifier_of(enumerator));
                    return;
                }
            }

            write(writer, static_cast<std::underlying_type_t<T>>(t));
        } else if constexpr (is_class_type(^^T)) {
            writer.begin_object();

            static constexpr auto members = std::define_static_array(nonstatic_data_members_of(^^T, access_context::current()));
            template for (constexpr auto field : members) {
                writer.write_kv(identifier_of(field), t.[:field:]);
            }

            writer.end_object();
        } else {
            consteval { throw std::meta::exception("cannot convert type to json.", ^^T); }
        }
    }

    template<typename T>
    inline void write(Writer& writer, const std::optional<T>& opt) {
        if (opt) {
            write(writer, *opt);
        } else {
            writer.write_null();
        }
    }

    template<typename T, typename A>
    inline void write(Writer& writer, const std::vector<T, A>& arr) {
        writer.begin_array();

        for (const auto& t : arr) {
            write(writer, t);
        }

        writer.end_array();
    }

    template<typename K, typename V, typename C, typename A>
    inline void write(Writer& writer, const std::map<K, V, C, A>& arr) {
        writer.begin_object();

        for (const auto& [k, v] : arr) {
            writer.write_kv(k, v);
        }

        writer.end_object();
    }

    template<typename... Args>
    inline void write(Writer& writer, const std::variant<Args...>& v) {
        static constexpr auto args = std::define_static_array(std::meta::template_arguments_of(^^std::variant<Args...>));

        template for (constexpr auto arg : args) {
            if (std::holds_alternative<typename [:arg:]>(v)) {
                write(writer, std::get<typename [:arg:]>(v));
                return;
            }
        }
    }

    template<typename T>
    inline void write(std::ostream& out, const T& t) {
        Writer writer(out);
        write(writer, t);
    }

    template<typename T>
    inline void write(const T& t) {
        write(std::cout, t);
    }
}
