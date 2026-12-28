#pragma once
#include "GameCore/Lua/IUnitExperience.hpp"
namespace GameCore::Lua {
inline const char * IUnitExperience::GetTypeName() { return "Unit::Experience"; }
}
#include "lua_State.hpp"
#include "GameCore/Unit/Experience.hpp"
namespace GameCore::Lua {
inline void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lGetExperiencePoints(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperiencePoints);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperienceForNextLevel);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lChangeExperience(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::ChangeExperience);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lSetExperienceLocked(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::SetExperienceLocked);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lHasPromotion(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::HasPromotion);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lSetPromotion(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Experience::SetPromotion);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lCanPromote(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::Experience::CanPromote);
}
}
namespace GameCore::Lua {
inline int32 IUnitExperience::lChangeStoredPromotions(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::ChangeStoredPromotions);
}
}
