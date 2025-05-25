#include <core/paths.hpp>
#include <core/globals.hpp>
#include <pandorasbox/loader.hpp>

// TODO: Refactor to PandorasBox
namespace paths {

    Path get_self_path() {
        static const auto path = pandorasbox::loader::get_module_dir(globals::humoapi_handle);
        return path;
    }

    Path get_config_path() {
        static const auto path = get_self_path() / "HumoAPI.config.json";
        return path;
    }

    Path get_cache_path() {
        static const auto path = get_self_path() / "HumoAPI.cache.json";
        return path;
    }

    Path get_log_path() {
        static const auto path = get_self_path() / "HumoAPI.log.log";
        return path;
    }

}
