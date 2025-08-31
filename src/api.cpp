#include <algorithm>

#include <crow.h>

#include "api.h"
#include "data_manager.h"

void register_api_post_person(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person")
        .methods("POST"_method)([&](const crow::request &req) {
            auto json = crow::json::load(req.body);
            if (!json || !json.has("name") || !json.has("gender")) {
                return crow::response(400, "Missing required fields");
            }
            PersonRecord p;
            p.name = json["name"].s();
            p.gender = (json["gender"].s() == "female");
            p.birth_date = json.has("birth_date")
                               ? std::string(json["birth_date"].s())
                               : std::string("");
            p.death_date = json.has("death_date")
                               ? std::string(json["death_date"].s())
                               : std::string("");
            p.deceased = json.has("deceased") ? json["deceased"].b() : false;
            int id = db.add_person(p);
            crow::json::wvalue response;
            response["id"] = id;
            return crow::response(response);
        });
}

void register_api_get_person(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person")([&](const crow::request &req) {
        auto id_str = req.url_params.get("id");
        if (!id_str) {
            return crow::response(400, "Missing person id");
        }
        int id = std::atoi(id_str);
        if (id <= 0) {
            return crow::response(400, "Invalid id");
        }
        auto person = db.get_person(id);
        if (!person) {
            return crow::response(404, "Member not found");
        }
        crow::json::wvalue j;
        j["id"] = person->id;
        j["name"] = person->name;
        j["gender"] = person->gender ? "female" : "male";
        j["birth_date"] = person->birth_date;
        j["death_date"] = person->death_date;
        j["deceased"] = static_cast<crow::json::wvalue>(person->deceased);
        j["parents"] = static_cast<crow::json::wvalue>(person->parents);
        j["spouses"] = static_cast<crow::json::wvalue>(person->spouses);
        j["children"] = static_cast<crow::json::wvalue>(person->children);
        return crow::response(j);
    });
}

void register_api_patch_person(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person")
        .methods("PATCH"_method)([&](const crow::request &req) {
            auto id_str = req.url_params.get("id");
            if (!id_str) {
                return crow::response(400, "Missing person id");
            }
            int id = std::atoi(id_str);
            if (id <= 0) {
                return crow::response(400, "Invalid id");
            }
            auto person = db.get_person(id);
            if (!person) {
                return crow::response(404, "Member not found");
            }
            auto json = crow::json::load(req.body);
            if (!json) {
                return crow::response(400, "Invalid JSON");
            }
            PersonRecord p = *person;
            if (json.has("name"))
                p.name = json["name"].s();
            if (json.has("gender"))
                p.gender = (json["gender"].s() == "female");
            if (json.has("birth_date"))
                p.birth_date = json["birth_date"].s();
            if (json.has("death_date"))
                p.death_date = json["death_date"].s();
            if (json.has("deceased"))
                p.deceased = json["deceased"].b();
            bool success = db.update_person(p);
            return success ? crow::response(200)
                           : crow::response(400, "Update failed");
        });
}

void register_api_delete_person(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person")
        .methods("DELETE"_method)([&](const crow::request &req) {
            auto id_str = req.url_params.get("id");
            if (!id_str) {
                return crow::response(400, "Missing person id");
            }
            int id = std::atoi(id_str);
            if (id <= 0) {
                return crow::response(400, "Invalid id");
            }
            bool success = db.remove_person(id);
            return success ? crow::response(200)
                           : crow::response(404, "Member not found");
        });
}

void register_api_put_parenthood(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person/parenthood")
        .methods("PUT"_method)([&](const crow::request &req) {
            auto parent_str = req.url_params.get("parent");
            auto child_str = req.url_params.get("child");
            if (!parent_str || !child_str) {
                return crow::response(400, "Missing parent or child id");
            }
            int parent_id = std::atoi(parent_str);
            int child_id = std::atoi(child_str);
            if (parent_id <= 0 || child_id <= 0) {
                return crow::response(400, "Invalid id");
            }
            auto parent = db.get_person(parent_id);
            auto child = db.get_person(child_id);
            if (!parent || !child) {
                return crow::response(404, "Parent or child not found");
            }
            if (std::find(child->parents.begin(), child->parents.end(),
                          parent_id) == child->parents.end()) {
                child->parents.push_back(parent_id);
            }
            if (std::find(parent->children.begin(), parent->children.end(),
                          child_id) == parent->children.end()) {
                parent->children.push_back(child_id);
            }
            bool ok1 = db.update_person(*child);
            bool ok2 = db.update_person(*parent);
            if (ok1 && ok2) {
                return crow::response(200);
            } else {
                return crow::response(500, "Failed to update parenthood");
            }
        });
}

void register_api_delete_parenthood(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person/parenthood")
        .methods("DELETE"_method)([&](const crow::request &req) {
            auto parent_str = req.url_params.get("parent");
            auto child_str = req.url_params.get("child");
            if (!parent_str || !child_str) {
                return crow::response(400, "Missing parent or child id");
            }
            int parent_id = std::atoi(parent_str);
            int child_id = std::atoi(child_str);
            if (parent_id <= 0 || child_id <= 0) {
                return crow::response(400, "Invalid id");
            }
            auto parent = db.get_person(parent_id);
            auto child = db.get_person(child_id);
            if (!parent || !child) {
                return crow::response(404, "Parent or child not found");
            }
            child->parents.erase(std::remove(child->parents.begin(),
                                             child->parents.end(), parent_id),
                                 child->parents.end());
            parent->children.erase(std::remove(parent->children.begin(),
                                               parent->children.end(),
                                               child_id),
                                   parent->children.end());
            bool ok1 = db.update_person(*child);
            bool ok2 = db.update_person(*parent);
            if (ok1 && ok2) {
                return crow::response(200);
            } else {
                return crow::response(500, "Failed to delete parenthood");
            }
        });
}

void register_api_put_marriage(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person/marriage")
        .methods("PUT"_method)([&](const crow::request &req) {
            auto spouse1_str = req.url_params.get("spouse1");
            auto spouse2_str = req.url_params.get("spouse2");
            if (!spouse1_str || !spouse2_str) {
                return crow::response(400, "Missing spouse id");
            }
            int spouse1_id = std::atoi(spouse1_str);
            int spouse2_id = std::atoi(spouse2_str);
            if (spouse1_id <= 0 || spouse2_id <= 0) {
                return crow::response(400, "Invalid id");
            }
            auto spouse1 = db.get_person(spouse1_id);
            auto spouse2 = db.get_person(spouse2_id);
            if (!spouse1 || !spouse2) {
                return crow::response(404, "Spouse not found");
            }
            if (std::find(spouse1->spouses.begin(), spouse1->spouses.end(),
                          spouse2_id) == spouse1->spouses.end()) {
                spouse1->spouses.push_back(spouse2_id);
            }
            if (std::find(spouse2->spouses.begin(), spouse2->spouses.end(),
                          spouse1_id) == spouse2->spouses.end()) {
                spouse2->spouses.push_back(spouse1_id);
            }
            bool ok1 = db.update_person(*spouse1);
            bool ok2 = db.update_person(*spouse2);
            if (ok1 && ok2) {
                return crow::response(200);
            } else {
                return crow::response(500, "Failed to update marriage");
            }
        });
}

void register_api_delete_marriage(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person/marriage")
        .methods("DELETE"_method)([&](const crow::request &req) {
            auto spouse1_str = req.url_params.get("spouse1");
            auto spouse2_str = req.url_params.get("spouse2");
            if (!spouse1_str || !spouse2_str) {
                return crow::response(400, "Missing spouse id");
            }
            int spouse1_id = std::atoi(spouse1_str);
            int spouse2_id = std::atoi(spouse2_str);
            if (spouse1_id <= 0 || spouse2_id <= 0) {
                return crow::response(400, "Invalid id");
            }
            auto spouse1 = db.get_person(spouse1_id);
            auto spouse2 = db.get_person(spouse2_id);
            if (!spouse1 || !spouse2) {
                return crow::response(404, "Spouse not found");
            }
            spouse1->spouses.erase(std::remove(spouse1->spouses.begin(),
                                               spouse1->spouses.end(),
                                               spouse2_id),
                                   spouse1->spouses.end());
            spouse2->spouses.erase(std::remove(spouse2->spouses.begin(),
                                               spouse2->spouses.end(),
                                               spouse1_id),
                                   spouse2->spouses.end());
            bool ok1 = db.update_person(*spouse1);
            bool ok2 = db.update_person(*spouse2);
            if (ok1 && ok2) {
                return crow::response(200);
            } else {
                return crow::response(500, "Failed to delete marriage");
            }
        });
}

void register_api_get_person_all(crow::SimpleApp &app, DataManager &db) {
    CROW_ROUTE(app, "/api/person/all")([&]() {
        auto members = db.get_all_persons();
        crow::json::wvalue::list members_json;
        for (const auto &person : members) {
            crow::json::wvalue j;
            j["id"] = person.id;
            j["name"] = person.name;
            j["gender"] = person.gender ? "female" : "male";
            j["birth_date"] = person.birth_date;
            j["death_date"] = person.death_date;
            j["deceased"] = static_cast<crow::json::wvalue>(person.deceased);
            j["parents"] = static_cast<crow::json::wvalue>(person.parents);
            j["spouses"] = static_cast<crow::json::wvalue>(person.spouses);
            j["children"] = static_cast<crow::json::wvalue>(person.children);
            members_json.push_back(j);
        }
        crow::json::wvalue response;
        response["members"] = std::move(members_json);
        return crow::response(response);
    });
}

void register_api_routes(crow::SimpleApp &app, DataManager &db) {
    register_api_post_person(app, db);
    register_api_get_person(app, db);
    register_api_patch_person(app, db);
    register_api_delete_person(app, db);
    register_api_put_parenthood(app, db);
    register_api_delete_parenthood(app, db);
    register_api_put_marriage(app, db);
    register_api_delete_marriage(app, db);
    register_api_get_person_all(app, db);
}