#pragma once

#include <pandorasbox/core.hpp>

namespace pandorasbox::http_client {

    PANDORASBOX_API(Json) get_json(const String& url);

    PANDORASBOX_API(Json) post_json(const String& url, Json json);

    PANDORASBOX_API(String) head_etag(const String& url);

    PANDORASBOX_API(String) download_file(const String& url, const Path& destination);

}
