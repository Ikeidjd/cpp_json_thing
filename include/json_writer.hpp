#pragma once

#include <iostream>
#include <meta>

namespace json {
    class Writer;

    template<typename T>
    concept is_writable = requires(T t, Writer writer) {
        { t.write_json(writer) } -> std::same_as<void>;
    };

    template<typename T>
    concept is_printable = requires(T t) {
        { std::cout << t } -> std::same_as<std::ostream&>;
    };

    class Writer {
    private:
        std::ostream& out;
        bool comma;

        template<typename T>
        inline void _write(const T& t) {
            if constexpr (std::is_convertible<T, std::string_view>()) {
                _write(std::string_view(t));
            } else if constexpr (is_writable<T>) {
                t.write_json(*this);
            } else if constexpr (is_printable<T>) {
                out << t;
            } else {
                consteval { throw std::meta::exception("Can't write type as json.", ^^T, std::source_location::current()); }
            }
        }

        template<typename T>
        inline void _write(const std::optional<T>& opt) {
            if (opt) {
                _write(*opt);
            } else {
                out << "null";
            }
        }

        template<typename T, typename A>
        inline void _write(const std::vector<T, A>& arr) {
            out << "[ ";
            comma = false;

            for (const auto& t : arr) {
                write(t);
            }

            out << " ]";
            comma = true;
        }

    public:
        Writer() = delete;
        Writer(const Writer&) = delete;
        Writer(Writer&&) = delete;

        Writer(std::ostream& out);

        void begin_object();
        void end_object();

        template<typename T>
        inline void write(const T& t) {
            if (comma) {
                out << ", ";
            } else {
                comma = true;
            }

            _write(t);
        }

        template<typename V>
        inline void write_kv(const std::string& k, const V& v) {
            write(k);
            out << ": ";
            comma = false;
            write(v);
        }
    };

    template<>
    inline void Writer::_write(const bool& b) {
        out << (b ? "true" : "false");
    }

    template<>
    inline void Writer::_write(const std::string_view& s) {
        out << '"' << s << '"';
    }
}
