
#if 0 // XP2 scaffold
// GameCore::Lua::IQuestsManager
// XP2 pending 0x2cdf600
void GameCore::Lua::IQuestsManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdf600: push   rbp
    0x2cdf601: push   rbx
    0x2cdf602: push   rax
    0x2cdf603: mov    ebp,esi
    0x2cdf605: mov    rbx,rdi
    0x2cdf608: mov    rsi,QWORD PTR [rip+0xe2e369]        # 3b0d978 <GameCore::Lua::IQuestsManager::lHasActiveQuestFromPlayer(lua_State*)+0xe2e328>
    0x2cdf60f: lea    rcx,[rip+0x2339e2]        # 2f12ff8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xa8>
    0x2cdf616: xor    edx,edx
    0x2cdf618: xor    r8d,r8d
    0x2cdf61b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf620: lea    rdx,[rip+0x2339d2]        # 2f12ff9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>+0xa9>
    0x2cdf627: mov    rdi,rbx
    0x2cdf62a: mov    esi,ebp
    0x2cdf62c: add    rsp,0x8
    0x2cdf630: pop    rbx
    0x2cdf631: pop    rbp
    0x2cdf632: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdf600";
}
// XP2 pending 0x2cdf640
void GameCore::Lua::IQuestsManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdf640: jmp    1e96290 <GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdf640";
}
// XP2 pending 0x2cb55d0
const char * GameCore::Lua::IQuestsManager::GetTypeName() {
    /* XP2 assembly
    0x2cb55d0: lea    rax,[rip+0x257d1a]        # 2f0d2f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4a1>
    0x2cb55d7: ret
    */
    throw "TODO: reconstruct 0x2cb55d0";
}
// XP2 pending 0x2cdf650
int32 GameCore::Lua::IQuestsManager::lHasActiveQuestFromPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cdf650: mov    rsi,QWORD PTR [rip+0xe2ffb1]        # 3b0f608 <GameCore::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const+0x1467e38>
    0x2cdf657: xor    edx,edx
    0x2cdf659: jmp    1f83a90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State*, bool (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdf650";
}
#endif // XP2 scaffold
