#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Experience; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitExperience : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience> {
public:
    // XP2 declaration 0x27b04f0
    static void Register(lua_State * L);
    // XP2 declaration 0x27b0570
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27b0560
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af6a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b06c0
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27b06f0
    static int32 lGetExperiencePoints(lua_State * L);
    // XP2 declaration 0x27b0720
    static int32 lGetExperienceForNextLevel(lua_State * L);
    // XP2 declaration 0x27b0750
    static int32 lGetLevel(lua_State * L);
    // XP2 declaration 0x27b0780
    static int32 lHasPromotion(lua_State * L);
    // XP2 declaration 0x27b07d0
    static int32 lGetPromotions(lua_State * L);
    // XP2 declaration 0x27b08a0
    static int32 lGetVeteranName(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * IUnitExperience::GetTypeName() { return "CacheUnitExperience"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
