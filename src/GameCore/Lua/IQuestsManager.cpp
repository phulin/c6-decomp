#include "GameCore/Lua/IQuestsManager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf600
void IQuestsManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "HasActiveQuestFromPlayer", lHasActiveQuestFromPlayer);
}

// XP2 pending 0x2cdf650
int32_t IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cdf650: mov    rsi,QWORD PTR [rip+0xe2ffb1]        # 3b0f608 <GameCore::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const+0x1467e38>
    0x2cdf657: xor    edx,edx
    0x2cdf659: jmp    1f83a90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State*, bool (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdf650);
}

// Linux XP2 RVA 0x2cb55d0
const char* IQuestsManager::GetTypeName() { return "QuestsManager"; }

// Linux XP2 RVA 0x2cdf640
void IQuestsManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
