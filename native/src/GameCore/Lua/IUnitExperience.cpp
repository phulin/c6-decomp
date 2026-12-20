#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce39d0
const char * IUnitExperience::GetTypeName() { return "Unit::Experience"; }

// Linux XP2 RVA 0x2ce4280
void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce4290
int32 IUnitExperience::lGetExperiencePoints(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperiencePoints);
}

// Linux XP2 RVA 0x2ce42a0
int32 IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperienceForNextLevel);
}

// Linux XP2 RVA 0x2ce42b0
int32 IUnitExperience::lChangeExperience(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::ChangeExperience);
}

// Linux XP2 RVA 0x2ce42c0
int32 IUnitExperience::lSetExperienceLocked(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::SetExperienceLocked);
}

// Linux XP2 RVA 0x2ce42d0
int32 IUnitExperience::lHasPromotion(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::HasPromotion);
}

// Linux XP2 RVA 0x2ce42e0
int32 IUnitExperience::lSetPromotion(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::SetPromotion);
}

} // namespace GameCore::Lua
