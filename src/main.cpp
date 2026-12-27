#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <optional>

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

    void write_json(json::Writer& json) const {
        json.begin_object();
            json.write_kv("name", name);
            json.write_kv("count", count);
            json.write_kv("durability", durability);
        json.end_object();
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

    void write_json(json::Writer& json) const {
        json.begin_object();
            json.write_kv("name", name);
            json.write_kv("godmode", godmode);
            json.write_kv("armor", armor);
            json.write_kv("inventory", inventory);
        json.end_object();
    }
};

static std::string read_entire_file(const std::string& file_path) {
    std::ifstream file(file_path, std::ios_base::binary);
    std::stringstream sstr;
    sstr << file.rdbuf();
    return sstr.str();
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: json <filepath>\n";
        return -1;
    }

    json::Parser parser(read_entire_file(argv[1]));
    auto opt = parser.parse<Player>();

    json::Writer writer(std::cout);
    writer.write(opt);

    std::cout << "\n";
    return 0;
}
