#include <iostream>
#include <vector>
#include <string>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

/**
 * @brief Fetches data from a REST API and handles errors gracefully.
 * 
 * @param url The endpoint URL.
 * @return std::optional<nlohmann::json> The parsed JSON data or nullopt on failure.
 */
[[nodiscard]] std::optional<nlohmann::json> fetch_json(const std::string& url) {
    cpr::Response r = cpr::Get(cpr::Url{url});

    if (r.status_code == 0) {
        std::cerr << "Network Error: " << r.error.message << std::endl;
        return std::nullopt;
    }

    if (r.status_code != 200) {
        std::cerr << "HTTP Error: " << r.status_code << " - " << r.status_line << std::endl;
        return std::nullopt;
    }

    try {
        return nlohmann::json::parse(r.text);
    } catch (const nlohmann::json::parse_error& e) {
        std::cerr << "JSON Parse Error: " << e.what() << std::endl;
        return std::nullopt;
    }
}

/**
 * @brief Displays a list of objects from the restful-api.dev endpoint.
 * 
 * @param json_data The JSON array of objects.
 */
void display_objects(const nlohmann::json& json_data) {
    if (!json_data.is_array()) {
        std::cout << "Data is not an array. Content:\n" << json_data.dump(4) << std::endl;
        return;
    }

    std::cout << "Successfully fetched " << json_data.size() << " objects:\n" << std::endl;

    for (const auto& item : json_data) {
        std::cout << "--- Object ID: " << item.value("id", "N/A") << " ---" << std::endl;
        std::cout << "  Name: " << item.value("name", "N/A") << std::endl;
        
        if (item.contains("data") && !item["data"].is_null()) {
            std::cout << "  Details:" << std::endl;
            for (auto it = item["data"].begin(); it != item["data"].end(); ++it) {
                std::cout << "    " << it.key() << ": " << it.value() << std::endl;
            }
        }
        std::cout << std::endl;
    }
}

int main() {
    const std::string url = "https://api.restful-api.dev/objects/";

    auto data = fetch_json(url);

    if (data) {
        display_objects(*data);
    } else {
        return 1;
    }

    return 0;
}
