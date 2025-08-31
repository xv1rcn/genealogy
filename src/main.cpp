#include <crow.h>

#include "api.h"
#include "data_manager.h"
#include "static.h"

int main() {
    crow::SimpleApp app;
    DataManager db("sqlite3.db");

    register_api_routes(app, db);
    register_static_routes(app);

    app.port(4000).run();
    return 0;
}
