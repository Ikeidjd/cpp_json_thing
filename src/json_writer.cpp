#include "json_writer.hpp"

namespace json {
    Writer::Writer(std::ostream& out) : out(out), comma(false) {}

    void Writer::process_comma() {
        if (comma) {
            out << ", ";
        } else {
            comma = true;
        }
    }

    void Writer::write_null() {
        process_comma();
        out << "null";
    }

    void Writer::write_bool(bool b) {
        process_comma();
        out << (b ? "true" : "false");
    }

    void Writer::write_number(double number) {
        process_comma();
        out << number;
    }

    void Writer::write_string(std::string_view s) {
        process_comma();
        out << '"' << s << '"';
    }

    void Writer::begin_array() {
        process_comma();
        out << "[";
        comma = false;
    }

    void Writer::end_array() {
        out << "]";
        comma = true;
    }

    void Writer::begin_object() {
        process_comma();
        out << "{";
        comma = false;
    }

    void Writer::end_object() {
        out << "}";
        comma = true;
    }
}
