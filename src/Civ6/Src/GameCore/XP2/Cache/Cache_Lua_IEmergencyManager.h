#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IEmergencyManager : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager> {
public:
    // XP2 declaration 0x27824d0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2785d50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27861e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2782560
    static int32 lGetEmergencyInfoTable(lua_State * L);
    // XP2 declaration 0x2784090
    static int32 lGetNextBlockingEmergency(lua_State * L);
    // XP2 declaration 0x27841a0
    static int32 lGetSingleEmergency(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IEmergencyManager::GetTypeName() { return "CacheEmergencyManager"; }
}
