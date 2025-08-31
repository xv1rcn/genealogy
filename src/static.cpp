#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include <crow.h>

#include "static.h"

namespace {
constexpr std::pair<std::string_view, std::string_view> mime_map[] = {
    {".js", "application/javascript; charset=utf-8"},
    {".css", "text/css; charset=utf-8"},
    {".svg", "image/svg+xml"},
    {".html", "text/html; charset=utf-8"},
    {".ico", "image/x-icon"},
    {".json", "application/json; charset=utf-8"},
    {".png", "image/png"},
    {".jpg", "image/jpeg"},
    {".jpeg", "image/jpeg"}};

bool file_exists(const std::filesystem::path &path) {
    return std::filesystem::exists(path) &&
           std::filesystem::is_regular_file(path);
}

std::string_view get_mime_type(const std::string &file_path) {
    for (const auto &[ext, mime] : mime_map) {
        if (file_path.ends_with(ext)) {
            return mime;
        }
    }
    return "application/octet-stream";
}

std::string read_file(const std::filesystem::path &path) {
    std::ifstream file(path, std::ios::binary);
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
} // namespace

void register_static_routes(crow::SimpleApp &app) {
    app.route_dynamic("/").methods("GET"_method)(
        [&](const crow::request &, crow::response &res) {
            std::filesystem::path index_path = "public/index.html";
            if (file_exists(index_path)) {
                res.set_header("Content-Type", "text/html; charset=utf-8");
                res.write(read_file(index_path));
            }
            res.end();
        });

    app.route_dynamic("/<path>").methods("GET"_method)(
        [&](const crow::request &req, crow::response &res, std::string path) {
            std::filesystem::path file_path =
                std::filesystem::path("public") / path;
            if (file_exists(file_path)) {
                res.set_header("Content-Type",
                               std::string(get_mime_type(file_path.string())));
                res.write(read_file(file_path));
                res.end();
            } else {
                res.code = 404;
                res.write("404 Not Found");
                res.end();
            }
        });
}
