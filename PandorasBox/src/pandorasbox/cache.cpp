#include <pandorasbox/cache.hpp>
#include <pandorasbox/io.hpp>
#include <pandorasbox/logger.hpp>
#include <pandorasbox/paths.hpp>

namespace pandorasbox::cache {

    namespace {
        Json read_cache() {
            return Json::parse(
                io::read_file(
                    pandorasbox::paths::get_cache_path()
                )
            );
        }
    }

    PANDORASBOX_API(Json) get(const String& key, const Json& fallback) {
        const auto cache = read_cache();

        LOG_DEBUG("Cache key: \"{}\". Value: \n{}", key, cache.dump(2))

        if (cache.contains(key)) {
            return cache.at(key);
        }

        return fallback;
    }

    PANDORASBOX_API(bool) put(const String& key, const Json& value) noexcept {
        try {
            static Mutex mutex;
            const MutexLockGuard lock(mutex);

            Json new_cache;
            try {
                new_cache = read_cache();
            } catch (const Exception& e) {
                LOG_WARN("Failed to read cache from disk: {}", e.what())
            }

            new_cache[key] = value;

            io::write_file(pandorasbox::paths::get_cache_path(), new_cache.dump(2));

            return true;
        } catch (const Exception& e) {
            LOG_ERROR("Failed to write cache to disk: {}", e.what())

            return false;
        }
    }

}
