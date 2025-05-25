#include <humo_api/humo_api.hpp>

// This header will be populated at build time
#include <linker_exports.h>

EXTERN_C [[maybe_unused]] BOOL WINAPI DllMain(HMODULE module_handle, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        humo_api::init(module_handle);
    } else if (reason == DLL_PROCESS_DETACH) {
        humo_api::shutdown();
    }

    return TRUE;
}
