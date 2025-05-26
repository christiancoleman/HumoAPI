#include <pandorasbox/paths.hpp>
#include <pandorasbox/globals.hpp>
#include <pandorasbox/loader.hpp>
#include <pandorasbox/util.hpp>
#include <pandorasbox/win_util.hpp>

#include <ShlObj.h>

namespace pandorasbox::paths {

    namespace {
        String get_file_name(const String& suffix) {
            return pandorasbox::globals::get_project_name() + suffix;
        }
    }

    PANDORASBOX_API(Path) get_self_path() {
        static const auto self_handle = pandorasbox::globals::get_self_handle();
        static const auto self_path = pandorasbox::loader::get_module_dir(self_handle);
        return self_path;
    }

    PANDORASBOX_API(Path) get_config_path() {
        static const auto path = get_self_path() / get_file_name(".config.json");
        return path;
    }

    PANDORASBOX_API(Path) get_cache_path() {
        static const auto path = get_self_path() / get_file_name(".cache.json");
        return path;
    }

    PANDORASBOX_API(Path) get_log_path() {
        static const auto path = get_self_path() / get_file_name(".log.log");
        return path;
    }

    PANDORASBOX_API(Path) get_ca_key_path() {
        static const auto project_name = pandorasbox::globals::get_project_name();
        static const auto path = get_self_path() / (project_name + ".ca.key");
        return path;
    }

    PANDORASBOX_API(Path) get_ca_cert_path() {
        static const auto project_name = pandorasbox::globals::get_project_name();
        static const auto path = get_self_path() / (project_name + ".ca.crt");
        return path;
    }

    PANDORASBOX_API(Path) get_cache_dir() {
        static const auto path = get_self_path() / "cache";
        create_directories(path);
        return path;
    }

    PANDORASBOX_API(Path) get_user_dir() {
        TCHAR buffer[MAX_PATH];
        if (SHGetSpecialFolderPath(nullptr, buffer, CSIDL_PROFILE, FALSE)) {
            // Path retrieved successfully, so print it out
            return { buffer };
        }

        throw KException("Error retrieving user directory: {}", GET_LAST_ERROR());
    }

}
