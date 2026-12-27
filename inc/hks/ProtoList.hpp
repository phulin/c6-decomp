#pragma once

#include "Libraries.hpp"

namespace hks { class StructProto; }

#include "hksUshort16.hpp"

namespace hks {

struct ProtoList {
    hks::StructProto ** m_protoList;
    hksUshort16 m_protoSize;
    hksUshort16 m_protoAllocSize;
};

} // namespace hks
