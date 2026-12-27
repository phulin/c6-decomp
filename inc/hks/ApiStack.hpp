#pragma once

#include "Libraries.hpp"

struct HksObject;

#include "hksUint32.hpp"

namespace hks {

struct ApiStack {
    HksObject * top;
    HksObject * base;
    HksObject * alloc_top;
    HksObject * bottom;
    hksUint32 size() const;
    hksUint32 allocatedSize() const;
};

} // namespace hks
