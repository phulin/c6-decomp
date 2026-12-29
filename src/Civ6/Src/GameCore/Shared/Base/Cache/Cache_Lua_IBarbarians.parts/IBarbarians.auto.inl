#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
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
