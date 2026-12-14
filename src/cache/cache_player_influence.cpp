
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Influence
// XP2 pending 0x27de5b0
GameCore::Cache::Player::Influence::Influence(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27de5b0: mov    QWORD PTR [rdi],rsi
    0x27de5b3: add    rdi,0x8
    0x27de5b7: jmp    1f53de0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27de5b0";
}
// XP2 pending 0x27de5c0
GameCore::Cache::Player::Influence::~Influence() {
    /* XP2 assembly
    0x27de5c0: ret
    */
    throw "TODO: reconstruct 0x27de5c0";
}
// XP2 pending 0x27de5d0
void GameCore::Cache::Player::Influence::Initialize(const GameCore::Player::Influence * pkInfluence, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27de5d0: xor    edx,edx
    0x27de5d2: xor    ecx,ecx
    0x27de5d4: jmp    1f7a020 <GameCore::Cache::Player::Influence::Update(GameCore::Player::Influence const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27de5d0";
}
// XP2 pending 0x27de630
void GameCore::Cache::Player::Influence::Uninitialize() {
    /* XP2 assembly
    0x27de630: ret
    */
    throw "TODO: reconstruct 0x27de630";
}
// XP2 pending 0x27de5e0
void GameCore::Cache::Player::Influence::Update(const GameCore::Player::Influence * pkInfluence, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27de5e0: push   r15
    0x27de5e2: push   r14
    0x27de5e4: push   rbx
    0x27de5e5: sub    rsp,0x170
    0x27de5ec: mov    r14,rsi
    0x27de5ef: mov    rbx,rdi
    0x27de5f2: test   ecx,ecx
    0x27de5f4: je     27de60c
    0x27de5f6: mov    r15,rsp
    0x27de5f9: mov    rdi,r15
    0x27de5fc: call   1f53de0 <GameCore::PlayerInfluence::Reflection::Variants1::Variants1()@plt>
    0x27de601: mov    rdi,r14
    0x27de604: mov    rsi,r15
    0x27de607: call   1e5b170 <GameCore::Cache::Player::Influence::Fill(GameCore::Player::Influence const*, GameCore::PlayerInfluence::Reflection::Variants1*)@plt>
    0x27de60c: add    rbx,0x8
    0x27de610: mov    rdi,r14
    0x27de613: mov    rsi,rbx
    0x27de616: call   1e5b170 <GameCore::Cache::Player::Influence::Fill(GameCore::Player::Influence const*, GameCore::PlayerInfluence::Reflection::Variants1*)@plt>
    0x27de61b: add    rsp,0x170
    0x27de622: pop    rbx
    0x27de623: pop    r14
    0x27de625: pop    r15
    0x27de627: ret
    */
    throw "TODO: reconstruct 0x27de5e0";
}
// XP2 pending 0x27de760
void GameCore::Cache::Player::Influence::Update(const GameCore::Cache::PlayerInfluence::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27de760: add    rsi,0x4
    0x27de764: add    rdi,0x8
    0x27de768: jmp    1f33480 <GameCore::PlayerInfluence::Reflection::Variants1::operator=(GameCore::PlayerInfluence::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27de760";
}
// XP2 pending 0x27de770
bool GameCore::Cache::Player::Influence::CanGiveInfluence() const {
    /* XP2 assembly
    0x27de770: mov    al,BYTE PTR [rdi+0x8]
    0x27de773: ret
    */
    throw "TODO: reconstruct 0x27de770";
}
// XP2 pending 0x27de780
bool GameCore::Cache::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes eToPlayer) const {
    /* XP2 assembly
    0x27de780: push   rax
    0x27de781: add    rdi,0x134
    0x27de788: movsxd rsi,esi
    0x27de78b: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x27de790: mov    al,BYTE PTR [rax]
    0x27de792: pop    rcx
    0x27de793: ret
    */
    throw "TODO: reconstruct 0x27de780";
}
// XP2 pending 0x27de7a0
GameCore::FixedPoint GameCore::Cache::Player::Influence::GetPointsEarned() const {
    /* XP2 assembly
    0x27de7a0: push   rbx
    0x27de7a1: mov    rbx,rdi
    0x27de7a4: add    rsi,0xc
    0x27de7a8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27de7ad: mov    rax,rbx
    0x27de7b0: pop    rbx
    0x27de7b1: ret
    */
    throw "TODO: reconstruct 0x27de7a0";
}
// XP2 pending 0x27de7c0
GameCore::FixedPoint GameCore::Cache::Player::Influence::GetPointsPerTurn() const {
    /* XP2 assembly
    0x27de7c0: push   rbx
    0x27de7c1: mov    rbx,rdi
    0x27de7c4: add    rsi,0x10
    0x27de7c8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27de7cd: mov    rax,rbx
    0x27de7d0: pop    rbx
    0x27de7d1: ret
    */
    throw "TODO: reconstruct 0x27de7c0";
}
// XP2 pending 0x27de7e0
int GameCore::Cache::Player::Influence::GetPointsThreshold() const {
    /* XP2 assembly
    0x27de7e0: mov    eax,DWORD PTR [rdi+0x14]
    0x27de7e3: ret
    */
    throw "TODO: reconstruct 0x27de7e0";
}
// XP2 pending 0x27de7f0
int GameCore::Cache::Player::Influence::GetTokensPerThreshold() const {
    /* XP2 assembly
    0x27de7f0: mov    eax,DWORD PTR [rdi+0x18]
    0x27de7f3: ret
    */
    throw "TODO: reconstruct 0x27de7f0";
}
// XP2 pending 0x27de800
int GameCore::Cache::Player::Influence::GetTokensToGive() const {
    /* XP2 assembly
    0x27de800: mov    eax,DWORD PTR [rdi+0x1c]
    0x27de803: ret
    */
    throw "TODO: reconstruct 0x27de800";
}
// XP2 pending 0x27de810
bool GameCore::Cache::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes subjectPlayer) const {
    /* XP2 assembly
    0x27de810: push   rbx
    0x27de811: mov    ebx,esi
    0x27de813: mov    rdi,QWORD PTR [rdi]
    0x27de816: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27de81b: mov    edi,eax
    0x27de81d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27de822: mov    rdi,rax
    0x27de825: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x27de82a: mov    rdi,rax
    0x27de82d: mov    esi,ebx
    0x27de82f: pop    rbx
    0x27de830: jmp    1eaa4d0 <GameCore::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27de810";
}
// XP2 pending 0x27de840
int GameCore::Cache::Player::Influence::GetLevyMilitaryCost(GameCore::PlayerTypes subjectPlayer) const {
    /* XP2 assembly
    0x27de840: push   rbx
    0x27de841: mov    ebx,esi
    0x27de843: mov    rdi,QWORD PTR [rdi]
    0x27de846: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27de84b: mov    edi,eax
    0x27de84d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27de852: mov    rdi,rax
    0x27de855: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x27de85a: mov    rdi,rax
    0x27de85d: mov    esi,ebx
    0x27de85f: pop    rbx
    0x27de860: jmp    1f83f80 <GameCore::Player::Influence::GetLevyMilitaryCost(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27de840";
}
// XP2 pending 0x27de870
bool GameCore::Cache::Player::Influence::IsGivingTokensConsidered() const {
    /* XP2 assembly
    0x27de870: push   rax
    0x27de871: mov    rdi,QWORD PTR [rdi]
    0x27de874: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27de879: mov    edi,eax
    0x27de87b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27de880: mov    rdi,rax
    0x27de883: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x27de888: mov    rdi,rax
    0x27de88b: pop    rax
    0x27de88c: jmp    1e00a20 <GameCore::Player::Influence::IsGivingTokensConsidered() const@plt>
    */
    throw "TODO: reconstruct 0x27de870";
}
// XP2 pending 0x27de8a0
void GameCore::Cache::Player::Influence::SetGivingTokensConsidered(bool bConsidered) {
    /* XP2 assembly
    0x27de8a0: push   rbx
    0x27de8a1: mov    ebx,esi
    0x27de8a3: mov    rdi,QWORD PTR [rdi]
    0x27de8a6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27de8ab: mov    edi,eax
    0x27de8ad: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27de8b2: mov    rdi,rax
    0x27de8b5: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x27de8ba: mov    rdi,rax
    0x27de8bd: mov    esi,ebx
    0x27de8bf: pop    rbx
    0x27de8c0: jmp    1f1c510 <GameCore::Player::Influence::SetGivingTokensConsidered(bool)@plt>
    */
    throw "TODO: reconstruct 0x27de8a0";
}
// XP2 pending 0x27de8d0
bool GameCore::Cache::Player::Influence::CanReceiveInfluence() const {
    /* XP2 assembly
    0x27de8d0: mov    al,BYTE PTR [rdi+0x9]
    0x27de8d3: ret
    */
    throw "TODO: reconstruct 0x27de8d0";
}
// XP2 pending 0x27de8e0
GameCore::PlayerTypes GameCore::Cache::Player::Influence::GetSuzerain() const {
    /* XP2 assembly
    0x27de8e0: mov    eax,DWORD PTR [rdi+0x20]
    0x27de8e3: ret
    */
    throw "TODO: reconstruct 0x27de8e0";
}
// XP2 pending 0x27de8f0
bool GameCore::Cache::Player::Influence::IsSuzerainUniqueBonusDisabled() const {
    /* XP2 assembly
    0x27de8f0: mov    al,BYTE PTR [rdi+0x24]
    0x27de8f3: ret
    */
    throw "TODO: reconstruct 0x27de8f0";
}
// XP2 pending 0x27de900
int GameCore::Cache::Player::Influence::GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const {
    /* XP2 assembly
    0x27de900: push   rax
    0x27de901: add    rdi,0x34
    0x27de905: movsxd rsi,esi
    0x27de908: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x27de90d: mov    eax,DWORD PTR [rax]
    0x27de90f: pop    rcx
    0x27de910: ret
    */
    throw "TODO: reconstruct 0x27de900";
}
// XP2 pending 0x27de920
int GameCore::Cache::Player::Influence::GetMostTokensReceived() const {
    /* XP2 assembly
    0x27de920: mov    eax,DWORD PTR [rdi+0x28]
    0x27de923: ret
    */
    throw "TODO: reconstruct 0x27de920";
}
// XP2 pending 0x27de930
int GameCore::Cache::Player::Influence::GetLevyTurnCounter() const {
    /* XP2 assembly
    0x27de930: mov    eax,DWORD PTR [rdi+0x2c]
    0x27de933: ret
    */
    throw "TODO: reconstruct 0x27de930";
}
// XP2 pending 0x27de940
int GameCore::Cache::Player::Influence::GetLevyTurnLimit() const {
    /* XP2 assembly
    0x27de940: mov    eax,DWORD PTR [rdi+0x30]
    0x27de943: ret
    */
    throw "TODO: reconstruct 0x27de940";
}
// XP2 pending 0x27de640
void GameCore::Cache::Player::Influence::Fill(const GameCore::Player::Influence * pkInfluence, GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27de640: push   rbp
    0x27de641: push   r15
    0x27de643: push   r14
    0x27de645: push   r12
    0x27de647: push   rbx
    0x27de648: sub    rsp,0x10
    0x27de64c: mov    r14,rsi
    0x27de64f: mov    r12,rdi
    0x27de652: call   1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x27de657: mov    BYTE PTR [r14],al
    0x27de65a: lea    rbx,[rsp+0x8]
    0x27de65f: mov    rdi,rbx
    0x27de662: mov    rsi,r12
    0x27de665: call   1fb8a00 <GameCore::Player::Influence::GetPointsEarned() const@plt>
    0x27de66a: lea    rdi,[r14+0x4]
    0x27de66e: mov    rsi,rbx
    0x27de671: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27de676: mov    rbx,rsp
    0x27de679: mov    rdi,rbx
    0x27de67c: mov    rsi,r12
    0x27de67f: call   1fb9218 <GameCore::Player::Influence::GetPointsPerTurn() const@plt>
    0x27de684: lea    rdi,[r14+0x8]
    0x27de688: mov    rsi,rbx
    0x27de68b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27de690: mov    rdi,r12
    0x27de693: call   1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x27de698: mov    DWORD PTR [r14+0xc],eax
    0x27de69c: mov    rdi,r12
    0x27de69f: call   1fb94e0 <GameCore::Player::Influence::GetTokensPerThreshold() const@plt>
    0x27de6a4: mov    DWORD PTR [r14+0x10],eax
    0x27de6a8: mov    rdi,r12
    0x27de6ab: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x27de6b0: mov    DWORD PTR [r14+0x14],eax
    0x27de6b4: mov    rdi,r12
    0x27de6b7: call   1fb8c58 <GameCore::Player::Influence::CanReceiveInfluence() const@plt>
    0x27de6bc: mov    BYTE PTR [r14+0x1],al
    0x27de6c0: mov    rdi,r12
    0x27de6c3: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x27de6c8: mov    DWORD PTR [r14+0x18],eax
    0x27de6cc: mov    rdi,r12
    0x27de6cf: call   1f83250 <GameCore::Player::Influence::IsSuzerainUniqueBonusDisabled() const@plt>
    0x27de6d4: mov    BYTE PTR [r14+0x1c],al
    0x27de6d8: mov    rdi,r12
    0x27de6db: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x27de6e0: mov    DWORD PTR [r14+0x20],eax
    0x27de6e4: mov    rdi,r12
    0x27de6e7: call   1e66250 <GameCore::Player::Influence::GetLevyTurnCounter() const@plt>
    0x27de6ec: mov    DWORD PTR [r14+0x24],eax
    0x27de6f0: mov    rdi,r12
    0x27de6f3: call   1ec58c0 <GameCore::Player::Influence::GetLevyTurnLimit() const@plt>
    0x27de6f8: mov    DWORD PTR [r14+0x28],eax
    0x27de6fc: lea    r15,[r14+0x2c]
    0x27de700: add    r14,0x12c
    0x27de707: xor    ebx,ebx
    0x27de709: nop    DWORD PTR [rax+0x0]
    0x27de710: mov    rdi,r12
    0x27de713: mov    esi,ebx
    0x27de715: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x27de71a: mov    ebp,eax
    0x27de71c: mov    rdi,r15
    0x27de71f: mov    rsi,rbx
    0x27de722: call   1f760e0 <Types::StaticArray<int, 64ul>::operator[](unsigned long)@plt>
    0x27de727: mov    DWORD PTR [rax],ebp
    0x27de729: mov    rdi,r12
    0x27de72c: mov    esi,ebx
    0x27de72e: call   1e52220 <GameCore::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes) const@plt>
    0x27de733: mov    ebp,eax
    0x27de735: mov    rdi,r14
    0x27de738: mov    rsi,rbx
    0x27de73b: call   1f5d0b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long)@plt>
    0x27de740: mov    BYTE PTR [rax],bpl
    0x27de743: add    rbx,0x1
    0x27de747: cmp    rbx,0x40
    0x27de74b: jne    27de710
    0x27de74d: add    rsp,0x10
    0x27de751: pop    rbx
    0x27de752: pop    r12
    0x27de754: pop    r14
    0x27de756: pop    r15
    0x27de758: pop    rbp
    0x27de759: ret
    */
    throw "TODO: reconstruct 0x27de640";
}
#endif // XP2 scaffold
