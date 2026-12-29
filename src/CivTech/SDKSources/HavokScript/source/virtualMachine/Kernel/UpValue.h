#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryChunk.h"

namespace hks {

class UpValue : public hks::ChunkHeader {
public:
    HksObject m_storage;
    HksObject * loc;
    hks::UpValue * m_next;
    void close(lua_State *);
};

} // namespace hks
