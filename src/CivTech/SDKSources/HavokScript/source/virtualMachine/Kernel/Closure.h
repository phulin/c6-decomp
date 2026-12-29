#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks { struct HashTable; }
namespace hks { class InternString; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryChunk.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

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

struct HksObject;
namespace hks { struct HashTable; }
namespace hks { struct Method; }
namespace hks { class UpValue; }
struct hksInstruction;

namespace hks {

struct HksClosure : public hks::ChunkHeader {
    struct MethodCache;
    hks::Method * m_method;
    hks::HashTable * m_env;
    hksByte m_mayHaveUpvalues;
    #pragma pack(push, 1)
    struct MethodCache {
        const HksObject * consts;
        const hksInstruction * inst;
        hksUshort16 m_numRegisters;
        hksByte m_flags;
        hksByte num_params;
    };
    #pragma pack(pop)
    hks::HksClosure::MethodCache m_cache;
    hks::UpValue * m_upvalues[1];
};

} // namespace hks
