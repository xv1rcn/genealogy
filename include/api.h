#pragma once

#include <crow.h>

#include "data_manager.h"

void register_api_post_person(crow::SimpleApp &app, DataManager &db);
void register_api_get_person(crow::SimpleApp &app, DataManager &db);
void register_api_patch_person(crow::SimpleApp &app, DataManager &db);
void register_api_delete_person(crow::SimpleApp &app, DataManager &db);
void register_api_put_parenthood(crow::SimpleApp &app, DataManager &db);
void register_api_put_marriage(crow::SimpleApp &app, DataManager &db);
void register_api_get_person_all(crow::SimpleApp &app, DataManager &db);

void register_api_routes(crow::SimpleApp &app, DataManager &db);
