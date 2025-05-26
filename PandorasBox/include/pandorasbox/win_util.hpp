#pragma once

#include <pandorasbox/core.hpp>

#define GET_LAST_ERROR pandorasbox::win_util::get_last_error

namespace pandorasbox::win_util {

    PANDORASBOX_API(PROCESS_INFORMATION) create_process(
        const String& app_name,
        const String& args,
        const Path& working_dir,
        bool show_window
    );

    PANDORASBOX_API(String) format_message(DWORD message_id);

    PANDORASBOX_API(String) get_last_error();

    PANDORASBOX_API(String) get_module_file_name_or_throw(const HMODULE& module_handle);

    PANDORASBOX_API(String) get_module_file_name(const HMODULE& module_handle);

    PANDORASBOX_API(HMODULE) get_module_handle_or_throw(LPCSTR module_name);

    PANDORASBOX_API(HMODULE) get_module_handle(LPCSTR module_name);

    PANDORASBOX_API(MODULEINFO) get_module_info_or_throw(const HMODULE& module_handle);

    PANDORASBOX_API(MODULEINFO) get_module_info(const HMODULE& module_handle);

    PANDORASBOX_API(String) get_module_manifest(const HMODULE& module_handle);

    PANDORASBOX_API(String) get_module_version_or_throw(const HMODULE& module_handle);

    PANDORASBOX_API(String) get_pe_section_data_or_throw(
        const HMODULE& module_handle,
        const String& section_name
    );

    PANDORASBOX_API(String) get_pe_section_data(
        const HMODULE& module_handle,
        const String& section_name
    );

    PANDORASBOX_API(FARPROC) get_proc_address_or_throw(
        const HMODULE& module_handle,
        LPCSTR procedure_name
    );

    PANDORASBOX_API(FARPROC) get_proc_address(const HMODULE& module_handle, LPCSTR procedure_name);

    PANDORASBOX_API(Path) get_system_directory_or_throw();

    PANDORASBOX_API(Path) get_system_directory();

    PANDORASBOX_API(void) free_library_or_throw(const HMODULE& module_handle);

    PANDORASBOX_API(bool) free_library(const HMODULE& module_handle, bool panic_on_fail = false);

    PANDORASBOX_API(HMODULE) load_library_or_throw(const Path& module_path);

    PANDORASBOX_API(HMODULE) load_library(const Path& module_path);

    PANDORASBOX_API(void) register_application_restart();

    PANDORASBOX_API(std::optional<MEMORY_BASIC_INFORMATION>) virtual_query(const void* pointer);

    PANDORASBOX_API(SIZE_T) write_process_memory_or_throw(
        const HANDLE& process, LPVOID address, LPCVOID buffer, SIZE_T size
    );

    SIZE_T write_process_memory(const HANDLE& process, LPVOID address, LPCVOID buffer, SIZE_T size);

}
