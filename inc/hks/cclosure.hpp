#pragma once

#include "Libraries.hpp"

namespace hks { struct HashTable; }
namespace hks { class InternString; }
struct lua_State;

#include "HksObject.hpp"
#include "hks/ChunkHeader.hpp"
#include "hksBool.hpp"
#include "hksShort16.hpp"
#include "lua_CFunction.hpp"

namespace hks {

struct cclosure : public hks::ChunkHeader {
    lua_CFunction m_function;
    hks::HashTable * m_env;
    hksShort16 m_numUpvalues;
    hksShort16 m_flags;
    hks::InternString * m_name;
    HksObject m_upvalues[1];
    static hks::cclosure * Create(lua_State *, lua_CFunction, int, hksBool, hksBool);
};

} // namespace hks
