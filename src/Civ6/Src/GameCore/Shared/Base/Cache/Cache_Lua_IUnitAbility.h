#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Ability; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitAbility : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> {
public:
    // XP2 declaration 0x27af740
    static void Register(lua_State * L);
    // XP2 declaration 0x27af7c0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27af7b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af6b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27af800
    static int32 lGetAbilities(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
