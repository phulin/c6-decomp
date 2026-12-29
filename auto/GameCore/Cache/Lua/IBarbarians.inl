#pragma once
#include "GameCore/Cache/Lua/IBarbarians.hpp"
#include "lua_State.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Barbarian/Manager.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
namespace GameCore::Cache::Lua {
inline void IBarbarians::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IBarbarians::GetTypeName() { return "CacheBarbarians"; }
}
namespace GameCore::Cache::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void IBarbarians::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IBarbarians.cpp"),
            26, 51, 0) IBarbarians());
    }
}
}
