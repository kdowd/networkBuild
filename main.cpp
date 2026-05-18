#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

/**
 * @brief Utility to convert a string to lowercase for case-insensitive comparison.
 */
[[nodiscard]] std::string to_lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return s;
}

/**
 * @brief Fetches data from a REST API.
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
 * @brief Displays a single object's details.
 */
void display_single_object(const nlohmann::json& item) {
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

/**
 * @brief Recursively searches for a query string within a JSON value.
 */
bool search_in_json(const nlohmann::json& j, const std::string& lower_query) {
    if (j.is_string()) {
        return to_lower(j.get<std::string>()).find(lower_query) != std::string::npos;
    }
    if (j.is_number()) {
        return std::to_string(j.get<double>()).find(lower_query) != std::string::npos;
    }
    if (j.is_object()) {
        for (auto it = j.begin(); it != j.end(); ++it) {
            if (to_lower(it.key()).find(lower_query) != std::string::npos || 
                search_in_json(it.value(), lower_query)) {
                return true;
            }
        }
    }
    if (j.is_array()) {
        for (const auto& element : j) {
            if (search_in_json(element, lower_query)) return true;
        }
    }
    return false;
}

/**
 * @brief Filters and displays objects based on a search query (Name and Metadata).
 */
void search_and_display(const nlohmann::json& json_data, const std::string& query) {
    if (!json_data.is_array()) return;

    std::string lower_query = to_lower(query);
    bool found = false;

    std::cout << "\nSearching for: '" << query << "'...\n" << std::endl;

    for (const auto& item : json_data) {
        bool match = false;
        
        // 1. Check Name
        if (to_lower(item.value("name", "")).find(lower_query) != std::string::npos) {
            match = true;
        }
        
        // 2. Check Metadata (data field)
        if (!match && item.contains("data") && !item["data"].is_null()) {
            if (search_in_json(item["data"], lower_query)) {
                match = true;
            }
        }

        if (match) {
            display_single_object(item);
            found = true;
        }
    }

    if (!found) {
        std::cout << "No matches found for '" << query << "'." << std::endl;
    }
}

int main() {
    const std::string url = "https://api.restful-api.dev/objects/";

    std::cout << "Fetching latest data from API..." << std::endl;
    auto data = fetch_json(url);

    if (!data) {
        return 1;
    }

    std::string query;
    while (true) {
        std::cout << "\nEnter search term (or 'exit' to quit): ";
        if (!std::getline(std::cin, query) || query == "exit") {
            break;
        }

        if (query.empty()) continue;

        search_and_display(*data, query);
    }

    return 0;
}
