#pragma once
#include "json_document.h"
#include <functional>

namespace recovered::json_document {

// Event numbers observed at the callback boundary. The spelling is analytical.
enum class Event : uint8_t {
    ObjectBegin=0, ObjectEnd=1, ArrayBegin=2, ArrayEnd=3, Key=4, Value=5
};

// Read-only adapter for a synthetic predicate. A reference is valid only for
// this invocation. Children of a completed container are indices into doc.
// UNSURE: the x86 callback receives mutable storage, including a shared sentinel.
// User code changing that storage and exceptions across the ABI are not modeled.
using Predicate=std::function<bool(uint32_t depth,Event event,const Node& value,
                                  const Document& doc)>;
Parsed readFiltered(std::string_view input,const Predicate& accept,
                    bool strict=true,bool comments=false);

} // namespace recovered::json_document
