#include <httplib.h>
#include <nlohmann/json.hpp>
#include <iostream>

int main() {
    httplib::Server svr;

    if (!svr.set_mount_point("/", "public")) { 
        std::cerr << "Failed to mount ./public — make sure the folder exists.\n";
        return 1;
    }

    svr.Get("/api/hello", [](const httplib::Request&, httplib::Response& res) {
        nlohmann::json j{{"message", "Hello, World!(Printed from .cpp)"}};
        res.set_content(j.dump(), "application/json");
    });

    std::cout << "Open: http://localhost:8080/\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}