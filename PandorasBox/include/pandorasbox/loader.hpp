#pragma once

#include <pandorasbox/core.hpp>

namespace pandorasbox::loader {

    PANDORASBOX_API(Path) get_module_dir(const HMODULE& handle);

    PANDORASBOX_API(Map<String, String>) get_export_map(const HMODULE& library, bool undecorate = false);

    PANDORASBOX_API(String) get_decorated_function(const HMODULE& library, const String& function_name);

    PANDORASBOX_API(HMODULE) load_original_library(const Path& self_path, const String& orig_library_name);

}
