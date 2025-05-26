#pragma once

#include <pandorasbox/core.hpp>
#include <pandorasbox/io.hpp>
#include <pandorasbox/logger.hpp>
#include <pandorasbox/paths.hpp>
#include <pandorasbox/util.hpp>

namespace pandorasbox::config {

    template<class Config>
    PANDORASBOX_API(Config) parse(Path config_path) {
        if (not exists(config_path)) {
            return Config();
        }

        try {
            const auto config_str = pandorasbox::io::read_file(config_path);

            const auto config = Json::parse(config_str).get<Config>();

            LOG_DEBUG("Parsed config:\n{}", Json(config).dump(2))

            return config;
        } catch (const Exception& e) {
            util::panic("Error parsing config file: {}", e.what());
        }
    }

    template<class Config>
    PANDORASBOX_API(Config) parse() {
        return parse<Config>(pandorasbox::paths::get_config_path());
    }
}
