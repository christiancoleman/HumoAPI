#include <store_mode/store_api.hpp>
#include <pandorasbox/http_client.hpp>
#include <fstream>
#include <sstream>
#include <optional>

namespace store::api {

	std::optional<StoreConfig> fetch_store_config() noexcept {
		try {
			const String url =
				"https://raw.githubusercontent.com/acidicoala/public-entitlements/main/steam/v2/store_config.json";
			const auto kg_config_json = pandorasbox::http_client::get_json(url);

			return kg_config_json.get<StoreConfig>();
		} catch (const Exception& e) {
			LOG_ERROR("Failed to fetch Store config from GitHub: {}", e.what())
			return std::nullopt;
		}
	}

	std::optional<StoreConfig> fetch_store_config_from_disk(AppId_t app_id) noexcept {
		try {
			const char* filename = "res/external/public-entitlements/main/steam/v2/store_config.json";

			// Open the JSON file
			std::ifstream file(filename);
			if (!file.is_open()) {
				LOG_ERROR("Failed to open file", filename);
				return std::nullopt;
			}

			// Read the entire file into a string
			std::stringstream buffer;
			buffer << file.rdbuf();

			// Parse JSON
			const auto json = Json::parse(buffer.str());
			const auto response = json.get<StoreConfig>();

			return response;
		} catch (const Json::exception& e) {
			LOG_ERROR("Failed to parse JSON:", e.what());
			return std::nullopt;
		}
	}

}