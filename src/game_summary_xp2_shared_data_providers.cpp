
#if 0 // XP2 scaffold
// GameCore::GameSummary::XP2PlayerDataProvider
// XP2 pending 0x2dd1940
GameCore::GameSummary::XP2PlayerDataProvider::~XP2PlayerDataProvider() {
    /* XP2 assembly
    0x2dd1940: push   rbx
    0x2dd1941: mov    rbx,rdi
    0x2dd1944: call   1ed04c0 <GameCore::GameSummary::TurnDataProvider::~TurnDataProvider()@plt>
    0x2dd1949: mov    rdi,rbx
    0x2dd194c: pop    rbx
    0x2dd194d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dd1940";
}
// XP2 pending 0x2dd19d0
GameCore::GameSummary::XP2PlayerDataProvider::XP2PlayerDataProvider() {
    /* XP2 assembly
    0x2dd19d0: push   rbx
    0x2dd19d1: mov    rbx,rdi
    0x2dd19d4: call   1f6e210 <GameCore::GameSummary::TurnDataProvider::TurnDataProvider()@plt>
    0x2dd19d9: mov    rax,QWORD PTR [rip+0xd358a0]        # 3b07280 <vtable for GameCore::GameSummary::XP2PlayerDataProvider+0x28b0>
    0x2dd19e0: add    rax,0x10
    0x2dd19e4: mov    QWORD PTR [rbx],rax
    0x2dd19e7: pop    rbx
    0x2dd19e8: ret
    */
    throw "TODO: reconstruct 0x2dd19d0";
}
// XP2 pending 0x2dd17f0
bool GameCore::GameSummary::XP2PlayerDataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2dd17f0: mov    al,0x1
    0x2dd17f2: ret
    */
    throw "TODO: reconstruct 0x2dd17f0";
}
// XP2 pending 0x2dd1800
void GameCore::GameSummary::XP2PlayerDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int turn) {
    /* XP2 assembly
    0x2dd1800: push   rbp
    0x2dd1801: push   r15
    0x2dd1803: push   r14
    0x2dd1805: push   r13
    0x2dd1807: push   r12
    0x2dd1809: push   rbx
    0x2dd180a: sub    rsp,0x18
    0x2dd180e: mov    r14d,edx
    0x2dd1811: mov    r15,rsi
    0x2dd1814: call   1e9b7a0 <GameCore::GameSummary::TurnDataProvider::GetGameSummary()@plt>
    0x2dd1819: mov    rbp,rax
    0x2dd181c: mov    rdi,rbp
    0x2dd181f: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2dd1824: mov    r13,rax
    0x2dd1827: mov    rdi,r15
    0x2dd182a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd182f: mov    ebx,eax
    0x2dd1831: mov    rdi,rbp
    0x2dd1834: mov    esi,ebx
    0x2dd1836: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2dd183b: mov    ebp,eax
    0x2dd183d: mov    edi,ebx
    0x2dd183f: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2dd1844: mov    rdi,rax
    0x2dd1847: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x2dd184c: mov    r12d,eax
    0x2dd184f: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2dd1854: xor    edx,edx
    0x2dd1856: mov    rdi,rax
    0x2dd1859: mov    esi,ebx
    0x2dd185b: call   1f5f7f0 <GameCore::Game::Climate::Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const@plt>
    0x2dd1860: mov    DWORD PTR [rsp+0x4],eax
    0x2dd1864: lea    rsi,[rip+0x18fbb7]        # 2f61422 <RecycledIDContainerVersion_Current+0xc2>
    0x2dd186b: mov    rdi,r13
    0x2dd186e: mov    edx,ebp
    0x2dd1870: mov    ecx,r14d
    0x2dd1873: mov    r8d,r12d
    0x2dd1876: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2dd187b: mov    rdi,r15
    0x2dd187e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2dd1883: lea    rbx,[rsp+0x10]
    0x2dd1888: mov    rdi,rbx
    0x2dd188b: mov    rsi,rax
    0x2dd188e: call   1e01440 <GameCore::Player::Stats::GetScienceVictoryPoints() const@plt>
    0x2dd1893: mov    rdi,rbx
    0x2dd1896: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2dd189b: lea    rsi,[rip+0x1ca91c]        # 2f9c1be <typeinfo name for GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*)#1}+0x8e>
    0x2dd18a2: mov    rdi,r13
    0x2dd18a5: mov    edx,ebp
    0x2dd18a7: mov    ecx,r14d
    0x2dd18aa: mov    r8d,eax
    0x2dd18ad: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2dd18b2: mov    rdi,r15
    0x2dd18b5: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2dd18ba: mov    rdi,rax
    0x2dd18bd: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x2dd18c2: lea    rbx,[rsp+0x8]
    0x2dd18c7: mov    rdi,rbx
    0x2dd18ca: mov    rsi,rax
    0x2dd18cd: call   1e59960 <TrackedValue::Value() const@plt>
    0x2dd18d2: mov    rdi,rbx
    0x2dd18d5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2dd18da: lea    rsi,[rip+0x1ca8e7]        # 2f9c1c8 <typeinfo name for GameCore::Message::Slot<GameCore::Game::SecretSocietyManager, void, GameCore::Player::Instance const*, GameCore::Player::Instance const*>(GameCore::Game::SecretSocietyManager*, void (GameCore::Game::SecretSocietyManager::*)(GameCore::Player::Instance const*, GameCore::Player::Instance const*))::{lambda(GameCore::Player::Instance const*, GameCore::Player::Instance const*)#1}+0x98>
    0x2dd18e1: mov    rdi,r13
    0x2dd18e4: mov    edx,ebp
    0x2dd18e6: mov    ecx,r14d
    0x2dd18e9: mov    r8d,eax
    0x2dd18ec: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2dd18f1: lea    rsi,[rip+0x185cc5]        # 2f575bd <typeinfo name for GameCore::Player::Congress+0x3bd>
    0x2dd18f8: mov    rdi,r13
    0x2dd18fb: mov    edx,ebp
    0x2dd18fd: mov    ecx,r14d
    0x2dd1900: mov    r8d,DWORD PTR [rsp+0x4]
    0x2dd1905: call   1e5e960 <GameCore::GameSummary::Repository::SetDataSetValue(char const*, int, int, int)@plt>
    0x2dd190a: add    rsp,0x18
    0x2dd190e: pop    rbx
    0x2dd190f: pop    r12
    0x2dd1911: pop    r13
    0x2dd1913: pop    r14
    0x2dd1915: pop    r15
    0x2dd1917: pop    rbp
    0x2dd1918: ret
    */
    throw "TODO: reconstruct 0x2dd1800";
}
// XP2 pending 0x2dd1920
void GameCore::GameSummary::XP2PlayerDataProvider::CollectCityTurnData(GameCore::City::Instance & city, int turn) {
    /* XP2 assembly
    0x2dd1920: ret
    */
    throw "TODO: reconstruct 0x2dd1920";
}
#endif // XP2 scaffold
