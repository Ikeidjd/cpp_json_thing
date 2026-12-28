#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <optional>
#include <expected>

#include "json.hpp"

struct Item {
    std::string name;
    int count;
    std::optional<float> durability;

    static std::optional<Item> parse_json(json::Parser& json) {
        if (!json.begin_object()) return std::nullopt;

        std::optional<decltype(name)> name;
        std::optional<decltype(count)> count;
        std::optional<decltype(durability)> durability;

        while (auto key = json.parse_key()) {
            if (key == "name") {
                name = json.parse<std::string>();
                if (!name) return std::nullopt;
            } else if (key == "count") {
                count = json.parse<int>();
                if (!count) return std::nullopt;
            } else if (key == "durability") {
                durability = json.parse_nullable<float>();
                if (!durability) return std::nullopt;
            } else {
                return std::nullopt;
            }
        }

        if (!json.end_object() || !name || !count || !durability) return std::nullopt;

        return Item {
            .name = *name,
            .count = *count,
            .durability = *durability,
        };
    }
};

struct Player {
    std::vector<Item> inventory;
    std::string name;
    std::optional<Item> armor;
    bool godmode;

    static std::optional<Player> parse_json(json::Parser& json) {
        std::optional<decltype(inventory)> inventory;
        std::optional<decltype(name)> name;
        std::optional<decltype(armor)> armor;
        std::optional<decltype(godmode)> godmode;

        json.begin_object();

        while (auto key = json.parse_key()) {
            if (key == "inventory") {
                inventory = json.parse_array<Item>();
                if (!inventory) return std::nullopt;
            } else if (key == "name") {
                name = json.parse<std::string>();
                if (!name) return std::nullopt;
            } else if (key == "armor") {
                armor = json.parse_nullable<Item>();
                if (!armor) return std::nullopt;
            } else if (key == "godmode") {
                godmode = json.parse<bool>();
                if (!godmode) return std::nullopt;
            } else {
                return std::nullopt;
            }
        }

        if (!json.end_object() || !inventory || !name || !armor || !godmode) return std::nullopt;

        return Player {
            .inventory = *inventory,
            .name = *name,
            .armor = *armor,
            .godmode = *godmode,
        };
    }
};

std::string read_entire_file(const std::string& file_path) {
    std::ifstream file(file_path, std::ios_base::binary);
    std::stringstream sstr;
    sstr << file.rdbuf();
    return sstr.str();
}

enum A {
    AA,
    AB,
    AC,
    AD,
};

enum class B {
    BA,
    BB,
    BC,
    BD,
};

struct Thing {
    std::vector<A> a;
    std::vector<B> b;
    std::vector<const char*> x;
    std::vector<std::vector<int>> i;
};

// Custom behavior is supported
namespace json {
    void write(Writer& writer, const Thing& thing) {
        writer.begin_array();

        size_t length = std::max({ thing.a.size(), thing.x.size(), thing.i.size() }) + 1;

        for (size_t i = 0; i < length; i++) {
            writer.begin_object();

            if (i < thing.a.size()) {
                writer.write_kv("a", thing.a[i]);
            } else {
                writer.write_kv("a", "");
            }

            if (i < thing.b.size()) {
                writer.write_kv("b", thing.b[i]);
            } else {
                writer.write_kv("b", nullptr);
            }

            if (i < thing.x.size()) {
                writer.write_kv("x", thing.x[i]);
            } else {
                writer.write_kv("x", std::nullopt);
            }

            auto opt = i < thing.i.size() ? std::optional(thing.i[i]) : std::nullopt;
            writer.write_kv("i", opt);

            writer.end_object();
        }

        writer.end_array();
    }
}

int main(int argc, char** argv) {
    if (argc == 1) {
        Thing t = {
            { AA, AB, AC, AD },
            { B::BA, B::BB, B::BC, B::BD },
            { "YO", "YA", "OY", "AY", "YY" },
            { {}, { 10 }, { 20, 30 }, { 40, 50, 60 }, { 70, 80, 90, 100 } },
        };

        json::write(std::cout, t);
    } else if (argc == 2) {
        json::Parser parser(read_entire_file(argv[1]));
        auto opt = parser.parse<Player>();

        json::write(opt);

        std::cout << "\n";
    } else {
        std::cerr << "Usage: json <filepath>\n";
        return -1;
    }

    return 0;
}
