#pragma once

#include <pandorasbox/core.hpp>

namespace pandorasbox::patcher {

    PANDORASBOX_API(uintptr_t) find_pattern_address(
        uintptr_t base_address,
        size_t scan_size,
        const String& name,
        const String& pattern
    );

    PANDORASBOX_API(uintptr_t) find_pattern_address(
        const MODULEINFO& process_info,
        const String& name,
        const String& pattern
    );

}
