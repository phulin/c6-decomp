#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks { struct CallSite; }

namespace hks {

using ErrorHandler = hks::CallSite *;

} // namespace hks

struct HksObject;

#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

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

struct hksInstruction;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

namespace hks {

struct DebugHook {
    lua_Hook m_callback;
    hksInt32 m_mask;
    hksInt32 m_count;
    hksInt32 m_counter;
    bool m_inuse;
    const hksInstruction * m_prevPC;
};

} // namespace hks

struct lua_State;

namespace hks {

struct RuntimeProfileData {
    struct Stats;
    struct Stats {
        hksUint64 hksTime;
        hksUint64 callbackTime;
        hksUint64 gcTime;
        hksUint64 cFinalizerTime;
        hksUint64 compilerTime;
        hksUint32 hkssTimeSamples;
        hksUint32 callbackTimeSamples;
        hksUint32 gcTimeSamples;
        hksUint32 compilerTimeSamples;
        hksUint32 num_newuserdata;
        hksUint32 num_tablerehash;
        hksUint32 num_pushstring;
        hksUint32 num_pushcfunction;
        hksUint32 num_newtables;
    };
    hksInt64 stackDepth;
    hksInt64 callbackDepth;
    hksUint64 lastTimer;
    hks::RuntimeProfileData::Stats frameStats;
    hksUint64 gcStartTime;
    hksUint64 finalizerStartTime;
    hksUint64 compilerStartTime;
    hksUint64 compilerStartGCTime;
    hksUint64 compilerStartGCFinalizerTime;
    hksUint64 compilerCallbackStartTime;
    hksInt64 compilerDepth;
    void * outFile;
    lua_State * rootState;
};

} // namespace hks

namespace hks { class StructProto; }

namespace hks {

struct ProtoList {
    hks::StructProto ** m_protoList;
    hksUshort16 m_protoSize;
    hksUshort16 m_protoAllocSize;
};

} // namespace hks

namespace LuaPlus { class LuaObject; }
namespace hks { class DebugInstance; }
namespace hks { struct HashTable; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/HksBytecodeEndianness.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/HksBytecodeSharingMode.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryChunk.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/GarbageCollector.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryManager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/String/StaticString.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/String/InternString.h"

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

namespace hks { struct HksGlobal; }
namespace hks { class InternString; }
namespace hks { class UpValue; }

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/HksError.hpp"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Kernel/CallStack.h"

struct lua_State : public hks::ChunkHeader {
    enum Status { NEW = 1, RUNNING = 2, YIELDED = 3, DEAD_ERROR = 4, };
    hks::HksGlobal * m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue * pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::ErrorHandler m_callsites;
    hksInt32 m_numberOfCCalls;
    void * m_context;
    hks::InternString * m_name;
    lua_State * m_next;
    lua_State * m_nextStateStack;
    lua_State::Status m_status;
    HksError m_error;
    hks::DebugHook m_debugHook;
};
