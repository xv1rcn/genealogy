#include <algorithm>
#include <sstream>
#include <stdexcept>

#include "data_manager.h"
#include "json_vector.h"

DataManager::DataManager(const std::string &db_file) {
    if (sqlite3_open(db_file.c_str(), &db_) != SQLITE_OK) {
        throw std::runtime_error("Failed to open database");
    }
    init_tables();
}

DataManager::~DataManager() {
    if (db_)
        sqlite3_close(db_);
}

void DataManager::init_tables() {
    const char *person_sql = "CREATE TABLE IF NOT EXISTS person ("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "name TEXT, gender INTEGER, birth_date TEXT,"
                             "death_date TEXT, deceased INTEGER,"
                             "parents TEXT, spouses TEXT, children TEXT);";
    const char *config_sql =
        "CREATE TABLE IF NOT EXISTS config (key TEXT PRIMARY KEY, value TEXT);";
    char *err = nullptr;
    if (sqlite3_exec(db_, person_sql, nullptr, nullptr, &err) != SQLITE_OK) {
        std::string msg = err ? err : "";
        sqlite3_free(err);
        throw std::runtime_error("Failed to create person table: " + msg);
    }
    if (sqlite3_exec(db_, config_sql, nullptr, nullptr, &err) != SQLITE_OK) {
        std::string msg = err ? err : "";
        sqlite3_free(err);
        throw std::runtime_error("Failed to create config table: " + msg);
    }
}

void DataManager::set_config(const std::string &key, const std::string &value) {
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db_, "REPLACE INTO config (key, value) VALUES (?, ?);",
                       -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, key.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, value.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

std::optional<std::string> DataManager::get_config(const std::string &key) {
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db_, "SELECT value FROM config WHERE key=?;", -1, &stmt,
                       nullptr);
    sqlite3_bind_text(stmt, 1, key.c_str(), -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmt);
    std::optional<std::string> result;
    if (rc == SQLITE_ROW) {
        result = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0));
    }
    sqlite3_finalize(stmt);
    return result;
}

int DataManager::add_person(const PersonRecord &p) {
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db_,
                       "INSERT INTO person (name, gender, birth_date, "
                       "death_date, deceased, parents, spouses, children)"
                       "VALUES (?, ?, ?, ?, ?, ?, ?, ?);",
                       -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, p.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, p.gender);
    sqlite3_bind_text(stmt, 3, p.birth_date.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, p.death_date.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, p.deceased);
    std::string parents_str = static_cast<crow::json::wvalue>(p.parents).dump();
    sqlite3_bind_text(stmt, 6, parents_str.c_str(), -1, SQLITE_TRANSIENT);
    std::string spouses_str = static_cast<crow::json::wvalue>(p.spouses).dump();
    sqlite3_bind_text(stmt, 7, spouses_str.c_str(), -1, SQLITE_TRANSIENT);
    std::string children_str =
        static_cast<crow::json::wvalue>(p.children).dump();
    sqlite3_bind_text(stmt, 8, children_str.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    int id = (int)sqlite3_last_insert_rowid(db_);
    sqlite3_finalize(stmt);
    return id;
}

bool DataManager::update_person(const PersonRecord &p) {
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db_,
                       "UPDATE person SET name=?, gender=?, birth_date=?, "
                       "death_date=?, deceased=?, parents=?, spouses=?, "
                       "children=? WHERE id=?;",
                       -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, p.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, p.gender);
    sqlite3_bind_text(stmt, 3, p.birth_date.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, p.death_date.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, p.deceased);
    std::string parents_str = static_cast<crow::json::wvalue>(p.parents).dump();
    sqlite3_bind_text(stmt, 6, parents_str.c_str(), -1, SQLITE_TRANSIENT);
    std::string spouses_str = static_cast<crow::json::wvalue>(p.spouses).dump();
    sqlite3_bind_text(stmt, 7, spouses_str.c_str(), -1, SQLITE_TRANSIENT);
    std::string children_str =
        static_cast<crow::json::wvalue>(p.children).dump();
    sqlite3_bind_text(stmt, 8, children_str.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 9, p.id);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}

bool DataManager::remove_person(int id) {
    auto person_opt = get_person(id);
    if (!person_opt)
        return false;
    const PersonRecord &person = *person_opt;
    for (int parent_id : person.parents) {
        auto parent_opt = get_person(parent_id);
        if (parent_opt) {
            PersonRecord parent = *parent_opt;
            parent.children.erase(
                std::remove(parent.children.begin(), parent.children.end(), id),
                parent.children.end());
            update_person(parent);
        }
    }
    for (int spouse_id : person.spouses) {
        auto spouse_opt = get_person(spouse_id);
        if (spouse_opt) {
            PersonRecord spouse = *spouse_opt;
            spouse.spouses.erase(
                std::remove(spouse.spouses.begin(), spouse.spouses.end(), id),
                spouse.spouses.end());
            update_person(spouse);
        }
    }
    for (int child_id : person.children) {
        auto child_opt = get_person(child_id);
        if (child_opt) {
            PersonRecord child = *child_opt;
            child.parents.erase(
                std::remove(child.parents.begin(), child.parents.end(), id),
                child.parents.end());
            update_person(child);
        }
    }
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db_, "DELETE FROM person WHERE id=?;", -1, &stmt,
                       nullptr);
    sqlite3_bind_int(stmt, 1, id);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}

std::optional<PersonRecord> DataManager::get_person(int id) {
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(
        db_,
        "SELECT id, name, gender, birth_date, death_date, deceased,"
        "parents, spouses, children FROM person WHERE id=?;",
        -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, id);
    int rc = sqlite3_step(stmt);
    std::optional<PersonRecord> result;
    if (rc == SQLITE_ROW) {
        PersonRecord p;
        p.id = sqlite3_column_int(stmt, 0);
        p.name = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
        p.gender = sqlite3_column_int(stmt, 2);
        p.birth_date =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 3));
        p.death_date =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 4));
        p.deceased = sqlite3_column_int(stmt, 5);
        const char *parents_cstr =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 6));
        p.parents = (parents_cstr && *parents_cstr)
                        ? json_vector<int>(crow::json::load(parents_cstr))
                        : json_vector<int>{};
        const char *spouses_cstr =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 7));
        p.spouses = (spouses_cstr && *spouses_cstr)
                        ? json_vector<int>(crow::json::load(spouses_cstr))
                        : json_vector<int>{};
        const char *children_cstr =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 8));
        p.children = (children_cstr && *children_cstr)
                         ? json_vector<int>(crow::json::load(children_cstr))
                         : json_vector<int>{};
        result = p;
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<PersonRecord> DataManager::get_all_persons() {
    std::vector<PersonRecord> res;
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(
        db_,
        "SELECT id, name, gender, birth_date, death_date, deceased,"
        "parents, spouses, children FROM person;",
        -1, &stmt, nullptr);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        PersonRecord p;
        p.id = sqlite3_column_int(stmt, 0);
        p.name = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
        p.gender = sqlite3_column_int(stmt, 2);
        p.birth_date =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 3));
        p.death_date =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 4));
        p.deceased = sqlite3_column_int(stmt, 5);
        const char *parents_cstr =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 6));
        p.parents = (parents_cstr && *parents_cstr)
                        ? json_vector<int>(crow::json::load(parents_cstr))
                        : json_vector<int>{};
        const char *spouses_cstr =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 7));
        p.spouses = (spouses_cstr && *spouses_cstr)
                        ? json_vector<int>(crow::json::load(spouses_cstr))
                        : json_vector<int>{};
        const char *children_cstr =
            reinterpret_cast<const char *>(sqlite3_column_text(stmt, 8));
        p.children = (children_cstr && *children_cstr)
                         ? json_vector<int>(crow::json::load(children_cstr))
                         : json_vector<int>{};
        res.push_back(p);
    }
    sqlite3_finalize(stmt);
    return res;
}
