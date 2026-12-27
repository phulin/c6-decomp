#pragma once

#include "Libraries.hpp"

namespace LuaPlus { class LuaObject; }
namespace hks { class DebugInstance; }
namespace hks { struct HashTable; }
struct lua_State;

#include "HksBytecodeEndianness.hpp"
#include "HksBytecodeSharingMode.hpp"
#include "HksCompilerSettings.hpp"
#include "HksLogFunc.hpp"
#include "HksObject.hpp"
#include "hks/ChunkList.hpp"
#include "hks/GarbageCollector.hpp"
#include "hks/MemoryManager.hpp"
#include "hks/ProtoList.hpp"
#include "hks/RuntimeProfileData.hpp"
#include "hks/StaticStringCache.hpp"
#include "hks/StringTable.hpp"
#include "hksUint32.hpp"
#include "lua_CFunction.hpp"

namespace hks {

struct HksGlobal {
    hks::MemoryManager m_memory;
    hks::GarbageCollector m_collector;
    hks::StringTable m_stringTable;
    HksBytecodeSharingMode m_bytecodeSharingMode;
    hksUint32 m_tableVersionInitializer;
    HksObject m_registry;
    hks::ProtoList m_protoList;
    hks::HashTable * m_structProtoByName;
    hks::ChunkList m_userDataList;
    lua_State * m_root;
    hks::StaticStringCache m_staticStringCache;
    hks::DebugInstance * m_debugger;
    void * m_profiler;
    hks::RuntimeProfileData m_runProfilerData;
    HksCompilerSettings m_compilerSettings;
    lua_CFunction m_panicFunction;
    LuaPlus::LuaObject * m_luaplusObjectList;
    int m_heapAssertionFrequency;
    int m_heapAssertionCount;
    HksLogFunc m_logFunction;
    HksBytecodeEndianness m_bytecodeDumpEndianness;
};

} // namespace hks
