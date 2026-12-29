#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class Religious; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IAiReligious : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious> {
public:
    // XP2 declaration 0x2ca0310
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca0350
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca04f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca0360
    static int32 lSetFavoredReligion(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
namespace GameCore::Lua {
inline void IAiReligious::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IAiReligious::GetTypeName() { return "AiReligious"; }
}
namespace GameCore::Lua {
inline int32 IAiReligious::lSetFavoredReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Religious::SetFavoredReligion);
}
}
