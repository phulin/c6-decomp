#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Quests { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IQuestsManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager> {
public:
    // XP2 declaration 0x2cdf600
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cdf640
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdf650
    static int32 lHasActiveQuestFromPlayer(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IQuestsManager::GetTypeName() { return "QuestsManager"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
namespace GameCore::Lua {
inline void IQuestsManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Quests::Manager::HasActiveQuestFromPlayer);
}
}
