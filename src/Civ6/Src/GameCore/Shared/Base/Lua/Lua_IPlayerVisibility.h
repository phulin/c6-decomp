#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Lua { class PlayerReference; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerVisibility : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
public:
    // XP2 declaration 0x2cde770
    static void Register(lua_State * L);
    // XP2 declaration 0x2cde820
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdeed0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cdf260
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cde780
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cdea50
    static int32 lIsVisible(lua_State * L);
    // XP2 declaration 0x2cde9c0
    static int32 lIsRevealed(lua_State * L);
    // XP2 declaration 0x2cdeae0
    static int32 lGetState(lua_State * L);
    // XP2 declaration 0x2cdeb80
    static int32 lChangeVisibilityCount(lua_State * L);
    // XP2 declaration 0x2cdec40
    static int32 lGetVisibilityCount(lua_State * L);
    // XP2 declaration 0x2cdecd0
    static int32 lRevealAllPlots(lua_State * L);
    // XP2 declaration 0x2cded30
    static int32 lAddOutgoingVisibility(lua_State * L);
    // XP2 declaration 0x2cdedc0
    static int32 lRemoveOutgoingVisibility(lua_State * L);
    // XP2 declaration 0x2cdee50
    static int32 lGetNumRevealedHexes(lua_State * L);
};

inline const char * IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
