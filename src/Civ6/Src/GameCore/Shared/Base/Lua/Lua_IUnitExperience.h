#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Experience; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnitExperience : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience> {
public:
    // XP2 declaration 0x2ce3fc0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce4280
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ce39d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce4290
    static int32 lGetExperiencePoints(lua_State * L);
    // XP2 declaration 0x2ce42a0
    static int32 lGetExperienceForNextLevel(lua_State * L);
    // XP2 declaration 0x2ce42b0
    static int32 lChangeExperience(lua_State * L);
    // XP2 declaration 0x2ce42c0
    static int32 lSetExperienceLocked(lua_State * L);
    // XP2 declaration 0x2ce42d0
    static int32 lHasPromotion(lua_State * L);
    // XP2 declaration 0x2ce42e0
    static int32 lSetPromotion(lua_State * L);
    // XP2 declaration 0x2ce42f0
    static int32 lChangeStoredPromotions(lua_State * L);
    // XP2 declaration 0x2ce4300
    static int32 lCanPromote(lua_State * L);
    // XP2 declaration 0x2ce4190
    static int32 lGetVeteranName(lua_State * L);
    // XP2 declaration 0x2ce41d0
    static int32 lSetVeteranName(lua_State * L);
};

inline const char * IUnitExperience::GetTypeName() { return "Unit::Experience"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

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
