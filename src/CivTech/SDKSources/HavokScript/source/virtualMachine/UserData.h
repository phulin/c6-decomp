#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks { struct HashTable; }
namespace hks { struct Metatable; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryChunk.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

namespace hks {

struct UserData : public hks::ChunkHeader {
    hks::HashTable * m_env;
    hks::Metatable * m_meta;
private:
    char m_data[8];
public:
    hksSize getAllocatedSize() const;
    hksSize getPayloadSize() const;
    // XP2 declaration 0x276df70
    void * getData();
    static hks::UserData * Create(lua_State *, hksSize);
};

} // namespace hks

// Linux XP2 RVA 0x276df70
inline void* hks::UserData::getData() {
    return m_data;
}
