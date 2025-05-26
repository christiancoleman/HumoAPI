#pragma once

#include <pandorasbox/core.hpp>

#include <spdlog/fmt/fmt.h>

#define KException pandorasbox::util::exception
#define STR pandorasbox::util::to_string
#define WSTR pandorasbox::util::to_wstring

namespace pandorasbox::util {

    PANDORASBOX_API(void) error_box(const String& title, const String& message);

    [[noreturn]] PANDORASBOX_API(void) panic(String message);

    template<typename... Args>
    [[noreturn]] PANDORASBOX_API(void) panic(fmt::format_string<Args...> fmt, Args&& ... args) {
        const auto message = fmt::format(fmt, std::forward<Args>(args)...);

        panic(message);
    }

    PANDORASBOX_API(String) to_string(const WideString& wstr);

    PANDORASBOX_API(WideString) to_wstring(const String& str);

    template<typename... Args>
    PANDORASBOX_API(Exception) exception(fmt::format_string<Args...> fmt, Args&& ...args) {
        return std::runtime_error(fmt::format(fmt, std::forward<Args>(args)...));
    }

    PANDORASBOX_API(bool) is_valid_pointer(const void* pointer);

}
