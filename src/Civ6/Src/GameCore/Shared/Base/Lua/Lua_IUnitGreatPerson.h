#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class GreatPerson; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson> {
public:
    // XP2 declaration 0x2ce4660
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce4790
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ce39e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce47a0
    static int32 lGetIndividual(lua_State * L);
    // XP2 declaration 0x2ce47b0
    static int32 lGetClass(lua_State * L);
    // XP2 declaration 0x2ce47c0
    static int32 lGetActionCharges(lua_State * L);
    // XP2 declaration 0x2ce4720
    static int32 lGetIndividualHash(lua_State * L);
};

inline const char * IUnitGreatPerson::GetTypeName() { return "Unit::GreatPerson"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

namespace GameCore::Lua {
inline int32 IUnitGreatPerson::lGetIndividual(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetIndividual);
}
}
namespace GameCore::Lua {
inline int32 IUnitGreatPerson::lGetClass(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetClass);
}
}
namespace GameCore::Lua {
inline int32 IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetActionCharges);
}
}
