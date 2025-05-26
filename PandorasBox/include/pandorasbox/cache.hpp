#pragma once

#include <pandorasbox/core.hpp>

/**
 * This namespace contains utility functions for reading from and writing to cache file on disk.
 * All functions are intended to be safe to call, i.e. they should not throw exceptions.
 */
namespace pandorasbox::cache {

    PANDORASBOX_API(Json) get(const String& key, const Json& value = Json());

    PANDORASBOX_API(bool) put(const String& key, const Json& value) noexcept;

}
