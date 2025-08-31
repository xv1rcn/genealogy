#pragma once

#include <optional>
#include <string>
#include <vector>

#include <sqlite3.h>

#include "json_vector.h"

struct PersonRecord {
    int id;
    std::string name;
    bool gender;
    std::string birth_date;
    std::string death_date;
    bool deceased;
    json_vector<int> parents;
    json_vector<int> spouses;
    json_vector<int> children;
};

class DataManager {
  public:
    DataManager(const std::string &db_file);
    ~DataManager();

    void set_config(const std::string &key, const std::string &value);
    std::optional<std::string> get_config(const std::string &key);

    int add_person(const PersonRecord &person);
    bool update_person(const PersonRecord &person);
    bool remove_person(int id);
    std::optional<PersonRecord> get_person(int id);
    std::vector<PersonRecord> get_all_persons();

  private:
    sqlite3 *db_ = nullptr;
    void init_tables();
};
