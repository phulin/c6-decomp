#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class GreatPeoplePoints; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerGreatPeoplePoints : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints> {
public:
    // XP2 declaration 0x2cda0d0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cda280
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd62b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cda290
    static int32 lGetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda190
    static int32 lSetPointsTotal(lua_State * L);
    // XP2 declaration 0x2cda220
    static int32 lChangePointsTotal(lua_State * L);
    // XP2 declaration 0x2cda2a0
    static int32 lCalculatePointsPerTurn(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IPlayerGreatPeoplePoints::GetTypeName() { return "PlayerGreatPeoplePoints"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
namespace GameCore::Lua {
inline void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn);
}
}
namespace GameCore::Lua {
inline int32 IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::GreatPeoplePoints::GetPointsTotal);
}
}
