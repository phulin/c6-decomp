
#if 0 // XP2 scaffold
// GameCore::Cache::Quests::Manager
// XP2 pending 0x27f8cc0
GameCore::Cache::Quests::Manager::Manager() {
    /* XP2 assembly
    0x27f8cc0: ret
    */
    throw "TODO: reconstruct 0x27f8cc0";
}
// XP2 pending 0x27f8cd0
GameCore::Cache::Quests::Manager::~Manager() {
    /* XP2 assembly
    0x27f8cd0: ret
    */
    throw "TODO: reconstruct 0x27f8cd0";
}
// XP2 pending 0x27f8ce0
void GameCore::Cache::Quests::Manager::Initialize(const GameCore::Quests::Manager * pkQuestsManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f8ce0: ret
    */
    throw "TODO: reconstruct 0x27f8ce0";
}
// XP2 pending 0x27f8d10
void GameCore::Cache::Quests::Manager::Uninitialize() {
    /* XP2 assembly
    0x27f8d10: ret
    */
    throw "TODO: reconstruct 0x27f8d10";
}
// XP2 pending 0x27f8d20
void GameCore::Cache::Quests::Manager::Update(const GameCore::Quests::Manager * pkQuestsManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f8d20: ret
    */
    throw "TODO: reconstruct 0x27f8d20";
}
// XP2 pending 0x27f8d30
bool GameCore::Cache::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    /* XP2 assembly
    0x27f8d30: push   rbp
    0x27f8d31: push   r14
    0x27f8d33: push   rbx
    0x27f8d34: mov    r14d,ecx
    0x27f8d37: mov    ebp,edx
    0x27f8d39: mov    ebx,esi
    0x27f8d3b: call   1f540b0 <GameCore::Quests::Manager::Get()@plt>
    0x27f8d40: mov    rdi,rax
    0x27f8d43: mov    esi,ebx
    0x27f8d45: mov    edx,ebp
    0x27f8d47: mov    ecx,r14d
    0x27f8d4a: pop    rbx
    0x27f8d4b: pop    r14
    0x27f8d4d: pop    rbp
    0x27f8d4e: jmp    1fb8d08 <GameCore::Quests::Manager::HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27f8d30";
}
// XP2 pending 0x27f8d60
String::Basic GameCore::Cache::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    /* XP2 assembly
    0x27f8d60: push   rbp
    0x27f8d61: push   r15
    0x27f8d63: push   r14
    0x27f8d65: push   rbx
    0x27f8d66: push   rax
    0x27f8d67: mov    r14d,r8d
    0x27f8d6a: mov    r15d,ecx
    0x27f8d6d: mov    ebp,edx
    0x27f8d6f: mov    rbx,rdi
    0x27f8d72: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27f8d77: call   1f540b0 <GameCore::Quests::Manager::Get()@plt>
    0x27f8d7c: mov    rdi,rax
    0x27f8d7f: mov    esi,ebp
    0x27f8d81: mov    edx,r15d
    0x27f8d84: mov    ecx,r14d
    0x27f8d87: mov    r8,rbx
    0x27f8d8a: call   1eca100 <GameCore::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x27f8d8f: mov    rax,rbx
    0x27f8d92: add    rsp,0x8
    0x27f8d96: pop    rbx
    0x27f8d97: pop    r14
    0x27f8d99: pop    r15
    0x27f8d9b: pop    rbp
    0x27f8d9c: ret
    0x27f8d9d: mov    rbp,rax
    0x27f8da0: mov    rdi,rbx
    0x27f8da3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27f8da8: mov    rdi,rbp
    0x27f8dab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f8d60";
}
// XP2 pending 0x27f8db0
String::Basic GameCore::Cache::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    /* XP2 assembly
    0x27f8db0: push   rbp
    0x27f8db1: push   r15
    0x27f8db3: push   r14
    0x27f8db5: push   rbx
    0x27f8db6: push   rax
    0x27f8db7: mov    r14d,r8d
    0x27f8dba: mov    r15d,ecx
    0x27f8dbd: mov    ebp,edx
    0x27f8dbf: mov    rbx,rdi
    0x27f8dc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27f8dc7: call   1f540b0 <GameCore::Quests::Manager::Get()@plt>
    0x27f8dcc: mov    rdi,rax
    0x27f8dcf: mov    esi,ebp
    0x27f8dd1: mov    edx,r15d
    0x27f8dd4: mov    ecx,r14d
    0x27f8dd7: mov    r8,rbx
    0x27f8dda: call   1efac00 <GameCore::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x27f8ddf: mov    rax,rbx
    0x27f8de2: add    rsp,0x8
    0x27f8de6: pop    rbx
    0x27f8de7: pop    r14
    0x27f8de9: pop    r15
    0x27f8deb: pop    rbp
    0x27f8dec: ret
    0x27f8ded: mov    rbp,rax
    0x27f8df0: mov    rdi,rbx
    0x27f8df3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27f8df8: mov    rdi,rbp
    0x27f8dfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f8db0";
}
// XP2 pending 0x27f8e00
String::Basic GameCore::Cache::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) const {
    /* XP2 assembly
    0x27f8e00: push   rbp
    0x27f8e01: push   r15
    0x27f8e03: push   r14
    0x27f8e05: push   rbx
    0x27f8e06: push   rax
    0x27f8e07: mov    r14d,r8d
    0x27f8e0a: mov    r15d,ecx
    0x27f8e0d: mov    ebp,edx
    0x27f8e0f: mov    rbx,rdi
    0x27f8e12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27f8e17: call   1f540b0 <GameCore::Quests::Manager::Get()@plt>
    0x27f8e1c: mov    rdi,rax
    0x27f8e1f: mov    esi,ebp
    0x27f8e21: mov    edx,r15d
    0x27f8e24: mov    ecx,r14d
    0x27f8e27: mov    r8,rbx
    0x27f8e2a: call   1ed37c0 <GameCore::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x27f8e2f: mov    rax,rbx
    0x27f8e32: add    rsp,0x8
    0x27f8e36: pop    rbx
    0x27f8e37: pop    r14
    0x27f8e39: pop    r15
    0x27f8e3b: pop    rbp
    0x27f8e3c: ret
    0x27f8e3d: mov    rbp,rax
    0x27f8e40: mov    rdi,rbx
    0x27f8e43: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27f8e48: mov    rdi,rbp
    0x27f8e4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f8e00";
}
// XP2 pending 0x27f8cf0
void GameCore::Cache::Quests::Manager::Fill(const GameCore::Quests::Manager * pkQuestsManager, GameCore::QuestsManager::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x27f8cf0: ret
    */
    throw "TODO: reconstruct 0x27f8cf0";
}
// XP2 pending 0x27f8d00
void GameCore::Cache::Quests::Manager::Fill(const GameCore::Quests::Manager * pkQuestsManager, GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27f8d00: ret
    */
    throw "TODO: reconstruct 0x27f8d00";
}
#endif // XP2 scaffold
