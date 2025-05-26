#include <windows.h>
#include <pandorasbox/globals.hpp>
#include <pandorasbox/util.hpp>

namespace pandorasbox::globals {

    namespace {
        Mutex mutex;
        bool initialized = false;

        HMODULE self_handle = nullptr;
        String project_name = "";

        void validate_initialization() {
            const MutexLockGuard lock(mutex);

            if (!initialized) {
                util::panic("Pandorasbox globals are not initialized.");
            }
        }
    }

    PANDORASBOX_API(HMODULE) get_self_handle() {
        validate_initialization();

        return self_handle;
    }

    PANDORASBOX_API(String) get_project_name(bool validate) {
        // Avoid recursion
        if (validate) {
            validate_initialization();
        }

        return project_name;
    }

    PANDORASBOX_API(void) init_globals(HMODULE handle, String name) {
        const MutexLockGuard lock(mutex);

        self_handle = handle;
        project_name = name;

        initialized = true;

        DisableThreadLibraryCalls(self_handle);
    }

}
