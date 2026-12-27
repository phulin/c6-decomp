#pragma once

#include "Libraries.hpp"

namespace hks { struct HashTable; }
namespace hks { struct Metatable; }
struct lua_State;

#include "hks/ChunkHeader.hpp"
#include "hksSize.hpp"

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
