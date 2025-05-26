#pragma once

#include <pandorasbox/core.hpp>

namespace pandorasbox::paths {

    /**
     * @return An std::path instance representing the directory containing this DLL
     */
    PANDORASBOX_API(Path) get_self_path();

    PANDORASBOX_API(Path) get_config_path();

    PANDORASBOX_API(Path) get_cache_path();

    PANDORASBOX_API(Path) get_log_path();

    PANDORASBOX_API(Path) get_ca_key_path();

    PANDORASBOX_API(Path) get_ca_cert_path();

    PANDORASBOX_API(Path) get_cache_dir();

    PANDORASBOX_API(Path) get_user_dir();

}
