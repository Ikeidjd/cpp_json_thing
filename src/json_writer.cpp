#include "json_writer.hpp"

namespace json {
    Writer::Writer(std::ostream& out) : out(out), comma(false) {}

    void Writer::begin_object() {
        out << "{ ";
        comma = false;
    }

    void Writer::end_object() {
        out << " }";
        comma = true;
    }
}
