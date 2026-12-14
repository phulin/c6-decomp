
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Trade
// XP2 pending 0x27eeda0
GameCore::Cache::Player::Trade::Trade(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27eeda0: mov    QWORD PTR [rdi],rsi
    0x27eeda3: add    rdi,0x8
    0x27eeda7: jmp    1f58f70 <GameCore::PlayerTrade::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27eeda0";
}
// XP2 pending 0x27eedb0
GameCore::Cache::Player::Trade::~Trade() {
    /* XP2 assembly
    0x27eedb0: add    rdi,0x8
    0x27eedb4: jmp    1f7c8a0 <GameCore::PlayerTrade::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27eedb0";
}
// XP2 pending 0x27eedc0
void GameCore::Cache::Player::Trade::Initialize(const GameCore::Player::Trade * pkTrade, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27eedc0: xor    edx,edx
    0x27eedc2: xor    ecx,ecx
    0x27eedc4: jmp    1e27210 <GameCore::Cache::Player::Trade::Update(GameCore::Player::Trade const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27eedc0";
}
// XP2 pending 0x27eee50
void GameCore::Cache::Player::Trade::Uninitialize() {
    /* XP2 assembly
    0x27eee50: ret
    */
    throw "TODO: reconstruct 0x27eee50";
}
// XP2 pending 0x27eedd0
void GameCore::Cache::Player::Trade::Update(const GameCore::Player::Trade * pkTrade, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27eedd0: push   r15
    0x27eedd2: push   r14
    0x27eedd4: push   rbx
    0x27eedd5: sub    rsp,0x40
    0x27eedd9: mov    r14,rsi
    0x27eeddc: mov    rbx,rdi
    0x27eeddf: test   ecx,ecx
    0x27eede1: je     27eee1b
    0x27eede3: mov    r15,rsp
    0x27eede6: mov    rdi,r15
    0x27eede9: call   1f58f70 <GameCore::PlayerTrade::Reflection::Variants1::Variants1()@plt>
    0x27eedee: xorps  xmm0,xmm0
    0x27eedf1: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x27eedf6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x27eedfb: movaps XMMWORD PTR [rsp],xmm0
    0x27eedff: mov    QWORD PTR [rsp+0x30],0x0
    0x27eee08: mov    rdi,r14
    0x27eee0b: mov    rsi,r15
    0x27eee0e: call   1e73160 <GameCore::Cache::Player::Trade::Fill(GameCore::Player::Trade const*, GameCore::PlayerTrade::Reflection::Variants1*)@plt>
    0x27eee13: mov    rdi,rsp
    0x27eee16: call   1f7c8a0 <GameCore::PlayerTrade::Reflection::Variants1::~Variants1()@plt>
    0x27eee1b: add    rbx,0x8
    0x27eee1f: mov    rdi,r14
    0x27eee22: mov    rsi,rbx
    0x27eee25: call   1e73160 <GameCore::Cache::Player::Trade::Fill(GameCore::Player::Trade const*, GameCore::PlayerTrade::Reflection::Variants1*)@plt>
    0x27eee2a: add    rsp,0x40
    0x27eee2e: pop    rbx
    0x27eee2f: pop    r14
    0x27eee31: pop    r15
    0x27eee33: ret
    0x27eee34: mov    rbx,rax
    0x27eee37: mov    rdi,rsp
    0x27eee3a: call   1f7c8a0 <GameCore::PlayerTrade::Reflection::Variants1::~Variants1()@plt>
    0x27eee3f: mov    rdi,rbx
    0x27eee42: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27eedd0";
}
// XP2 pending 0x27eef20
void GameCore::Cache::Player::Trade::Update(const GameCore::Cache::PlayerTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27eef20: add    rsi,0x8
    0x27eef24: add    rdi,0x8
    0x27eef28: jmp    1e87720 <GameCore::PlayerTrade::Reflection::Variants1::operator=(GameCore::PlayerTrade::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27eef20";
}
// XP2 pending 0x27eef30
int GameCore::Cache::Player::Trade::GetNumOutgoingRoutes() const {
    /* XP2 assembly
    0x27eef30: mov    eax,DWORD PTR [rdi+0x8]
    0x27eef33: ret
    */
    throw "TODO: reconstruct 0x27eef30";
}
// XP2 pending 0x27eef40
int GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity() const {
    /* XP2 assembly
    0x27eef40: mov    eax,DWORD PTR [rdi+0xc]
    0x27eef43: ret
    */
    throw "TODO: reconstruct 0x27eef40";
}
// XP2 pending 0x27eef50
int GameCore::Cache::Player::Trade::CalcFavorPerTurnFromTradePartners() const {
    /* XP2 assembly
    0x27eef50: mov    eax,DWORD PTR [rdi+0x10]
    0x27eef53: ret
    */
    throw "TODO: reconstruct 0x27eef50";
}
// XP2 pending 0x27eef60
int GameCore::Cache::Player::Trade::GetLandRangeRefuel() const {
    /* XP2 assembly
    0x27eef60: mov    eax,DWORD PTR [rdi+0x14]
    0x27eef63: ret
    */
    throw "TODO: reconstruct 0x27eef60";
}
// XP2 pending 0x27eef70
int GameCore::Cache::Player::Trade::GetWaterRangeRefuel() const {
    /* XP2 assembly
    0x27eef70: mov    eax,DWORD PTR [rdi+0x18]
    0x27eef73: ret
    */
    throw "TODO: reconstruct 0x27eef70";
}
// XP2 pending 0x27eef80
GameCore::FixedPoint GameCore::Cache::Player::Trade::GetInternationalYieldModifier(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x27eef80: push   rbp
    0x27eef81: push   r14
    0x27eef83: push   rbx
    0x27eef84: mov    ebp,edx
    0x27eef86: mov    rbx,rsi
    0x27eef89: mov    r14,rdi
    0x27eef8c: add    rbx,0x20
    0x27eef90: mov    rdi,rbx
    0x27eef93: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x27eef98: cmp    eax,ebp
    0x27eef9a: jbe    27eefb3
    0x27eef9c: mov    rdi,rbx
    0x27eef9f: mov    esi,ebp
    0x27eefa1: call   1f2c560 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27eefa6: mov    rdi,r14
    0x27eefa9: mov    rsi,rax
    0x27eefac: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27eefb1: jmp    27eefc0
    0x27eefb3: mov    esi,0x1
    0x27eefb8: mov    rdi,r14
    0x27eefbb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27eefc0: mov    rax,r14
    0x27eefc3: pop    rbx
    0x27eefc4: pop    r14
    0x27eefc6: pop    rbp
    0x27eefc7: ret
    */
    throw "TODO: reconstruct 0x27eef80";
}
// XP2 pending 0x27eee60
void GameCore::Cache::Player::Trade::Fill(const GameCore::Player::Trade * pkTrade, GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27eee60: push   rbp
    0x27eee61: push   r15
    0x27eee63: push   r14
    0x27eee65: push   r12
    0x27eee67: push   rbx
    0x27eee68: sub    rsp,0x10
    0x27eee6c: mov    r15,rsi
    0x27eee6f: mov    r14,rdi
    0x27eee72: call   1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x27eee77: mov    DWORD PTR [r15],eax
    0x27eee7a: mov    rdi,r14
    0x27eee7d: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x27eee82: mov    DWORD PTR [r15+0x4],eax
    0x27eee86: mov    rdi,r14
    0x27eee89: call   1fb9638 <GameCore::Player::Trade::CalcFavorPerTurnFromTradePartners() const@plt>
    0x27eee8e: mov    DWORD PTR [r15+0x8],eax
    0x27eee92: mov    rdi,r14
    0x27eee95: call   1e2bef0 <GameCore::Player::Trade::GetLandRangeRefuel() const@plt>
    0x27eee9a: mov    DWORD PTR [r15+0xc],eax
    0x27eee9e: mov    rdi,r14
    0x27eeea1: call   1f61bc0 <GameCore::Player::Trade::GetWaterRangeRefuel() const@plt>
    0x27eeea6: mov    DWORD PTR [r15+0x10],eax
    0x27eeeaa: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x27eeeaf: mov    rdi,rax
    0x27eeeb2: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x27eeeb7: mov    r12d,eax
    0x27eeeba: add    r15,0x18
    0x27eeebe: mov    rdi,r15
    0x27eeec1: mov    esi,r12d
    0x27eeec4: call   1fa2410 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int)@plt>
    0x27eeec9: test   r12d,r12d
    0x27eeecc: je     27eef0a
    0x27eeece: xor    ebx,ebx
    0x27eeed0: lea    rbp,[rsp+0x8]
    0x27eeed5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27eeee0: mov    rdi,rbp
    0x27eeee3: mov    rsi,r14
    0x27eeee6: mov    edx,ebx
    0x27eeee8: call   1f93390 <GameCore::Player::Trade::GetInternationalYieldModifier(GameCore::YieldTypes) const@plt>
    0x27eeeed: mov    rdi,r15
    0x27eeef0: mov    esi,ebx
    0x27eeef2: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x27eeef7: mov    rdi,rax
    0x27eeefa: mov    rsi,rbp
    0x27eeefd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27eef02: add    ebx,0x1
    0x27eef05: cmp    r12d,ebx
    0x27eef08: jne    27eeee0
    0x27eef0a: add    rsp,0x10
    0x27eef0e: pop    rbx
    0x27eef0f: pop    r12
    0x27eef11: pop    r14
    0x27eef13: pop    r15
    0x27eef15: pop    rbp
    0x27eef16: ret
    */
    throw "TODO: reconstruct 0x27eee60";
}
#endif // XP2 scaffold
