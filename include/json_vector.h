#pragma once

#include <initializer_list>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include <crow.h>

template <typename T> struct json_traits;

template <> struct json_traits<int> {
    static bool match(const crow::json::rvalue &v) {
        return v.t() == crow::json::type::Number;
    }
    static int get(const crow::json::rvalue &v) { return v.i(); }
};

template <> struct json_traits<double> {
    static bool match(const crow::json::rvalue &v) {
        return v.t() == crow::json::type::Number;
    }
    static double get(const crow::json::rvalue &v) { return v.d(); }
};

template <> struct json_traits<std::string> {
    static bool match(const crow::json::rvalue &v) {
        return v.t() == crow::json::type::String;
    }
    static std::string get(const crow::json::rvalue &v) {
        return std::string(v.s());
    }
};

template <> struct json_traits<bool> {
    static bool match(const crow::json::rvalue &v) {
        return v.t() == crow::json::type::True ||
               v.t() == crow::json::type::False;
    }
    static bool get(const crow::json::rvalue &v) {
        return v.t() == crow::json::type::True;
    }
};

template <typename T> class json_vector : public std::vector<T> {
  public:
    using std::vector<T>::vector;
    using std::vector<T>::operator=;

    json_vector() = default;
    json_vector(const std::initializer_list<T> &il) : std::vector<T>(il) {}
    json_vector(const std::vector<T> &v) : std::vector<T>(v) {}
    json_vector(const crow::json::rvalue &json) { *this = from_json(json); }

    operator crow::json::wvalue() const { return to_json(); }

    static json_vector<T> from_json(const crow::json::rvalue &json) {
        json_vector<T> res;
        if (json.t() == crow::json::type::List) {
            for (const auto &v : json) {
                if (json_traits<T>::match(v))
                    res.push_back(json_traits<T>::get(v));
            }
        }
        return res;
    }

    crow::json::wvalue to_json() const {
        crow::json::wvalue::list arr;
        for (const auto &v : *this) {
            arr.push_back(v);
        }
        return crow::json::wvalue(arr);
    }
};
