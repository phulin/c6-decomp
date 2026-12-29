#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Lua { class Table; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameCulture : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture> {
public:
    // XP2 declaration 0x278b370
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278b500
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b360
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278b3b0
    static int32 lGetActiveCivicNodes(lua_State * L);
private:
    // XP2 declaration 0x278b510
    static ::Lua::Table ExposeCivicNode(lua_State * L, const GameCore::Cache::Game::Culture::CivicNode & kCivicNode);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameCulture::GetTypeName() { return "CacheGameCulture"; }
}
