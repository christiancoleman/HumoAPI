#include <core/api.hpp>
#include <pandorasbox/logger.hpp>
#include <pandorasbox/http_client.hpp>
#include <fstream>
#include <sstream>
#include <optional>

namespace api {

	struct SteamResponse {
		uint32_t success = 0;
		Vector<DLC> dlcs;

		NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(SteamResponse, success, dlcs) // NOLINT(misc-const-correctness)
	};

	std::optional<Vector<DLC>> fetch_dlcs_from_github(AppId_t app_id) noexcept {
		try {
			const auto* url =
				"https://raw.githubusercontent.com/acidicoala/public-entitlements/main/steam/v2/dlc.json";
			const auto json = pandorasbox::http_client::get_json(url);
			const auto response = json.get<AppDlcNameMap>();

			return DLC::get_dlcs_from_apps(response, app_id);
		} catch (const Json::exception& e) {
			LOG_ERROR("Failed to fetch dlc list from GitHub: {}", e.what())
			return std::nullopt;
		}
	}
	
	std::optional<Vector<DLC>> fetch_dlcs_from_disk(AppId_t app_id) noexcept {
		try {
			const char* filename = "res/external/public-entitlements/main/steam/v2/dlc.json";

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
			const auto response = json.get<AppDlcNameMap>();

			return DLC::get_dlcs_from_apps(response, app_id);
		} catch (const Json::exception& e) {
			LOG_ERROR("Failed to parse JSON:", e.what());
			return std::nullopt;
		}
	}

	std::optional<Vector<DLC>> fetch_dlcs_from_steam(AppId_t app_id) noexcept {
		try {
			// TODO: Communicate directly with Steam servers.
			// ref.: https://github.com/SteamRE/SteamKit
			const auto url = fmt::format("https://store.steampowered.com/dlc/{}/ajaxgetdlclist", app_id);
			const auto json = pandorasbox::http_client::get_json(url);

			const auto response = json.get<SteamResponse>();

			if (response.success != 1) {
				throw std::runtime_error("Web API responded with 'success' != 1");
			}

			return response.dlcs;
		} catch (const Exception& e) {
			LOG_ERROR("Failed to fetch dlc list from Steam: {}", e.what())
			return std::nullopt;
		}
	}

}
