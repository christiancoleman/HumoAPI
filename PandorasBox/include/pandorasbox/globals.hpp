#pragma once

#include <pandorasbox/core.hpp>

namespace pandorasbox::globals {

    /**
     * @return A handle representing the project DLL. Usually obtained from DllMain.
     */
    PANDORASBOX_API(HMODULE) get_self_handle();

    PANDORASBOX_API(String) get_project_name(bool validate = true);

    PANDORASBOX_API(void) init_globals(HMODULE handle, String name);

}
