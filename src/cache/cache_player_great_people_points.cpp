
#if 0 // XP2 scaffold
// GameCore::Cache::Player::GreatPeoplePoints
// XP2 pending 0x27dadb0
GameCore::Cache::Player::GreatPeoplePoints::GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27dadb0: mov    QWORD PTR [rdi],rsi
    0x27dadb3: add    rdi,0x8
    0x27dadb7: jmp    1e16460 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27dadb0";
}
// XP2 pending 0x27dadc0
GameCore::Cache::Player::GreatPeoplePoints::~GreatPeoplePoints() {
    /* XP2 assembly
    0x27dadc0: add    rdi,0x8
    0x27dadc4: jmp    1e383b0 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27dadc0";
}
// XP2 pending 0x27dadd0
void GameCore::Cache::Player::GreatPeoplePoints::Initialize(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27dadd0: xor    edx,edx
    0x27dadd2: xor    ecx,ecx
    0x27dadd4: jmp    1f0fc80 <GameCore::Cache::Player::GreatPeoplePoints::Update(GameCore::Player::GreatPeoplePoints const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27dadd0";
}
// XP2 pending 0x27dae50
void GameCore::Cache::Player::GreatPeoplePoints::Uninitialize() {
    /* XP2 assembly
    0x27dae50: ret
    */
    throw "TODO: reconstruct 0x27dae50";
}
// XP2 pending 0x27dade0
void GameCore::Cache::Player::GreatPeoplePoints::Update(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27dade0: push   r15
    0x27dade2: push   r14
    0x27dade4: push   rbx
    0x27dade5: sub    rsp,0x30
    0x27dade9: mov    r14,rsi
    0x27dadec: mov    rbx,rdi
    0x27dadef: test   ecx,ecx
    0x27dadf1: je     27dae13
    0x27dadf3: mov    r15,rsp
    0x27dadf6: mov    rdi,r15
    0x27dadf9: call   1e16460 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::Variants1()@plt>
    0x27dadfe: xor    edx,edx
    0x27dae00: mov    rdi,r14
    0x27dae03: mov    rsi,r15
    0x27dae06: call   1e96000 <GameCore::Cache::Player::GreatPeoplePoints::Fill(GameCore::Player::GreatPeoplePoints const*, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1*, bool)@plt>
    0x27dae0b: mov    rdi,rsp
    0x27dae0e: call   1e383b0 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::~Variants1()@plt>
    0x27dae13: add    rbx,0x8
    0x27dae17: xor    edx,edx
    0x27dae19: mov    rdi,r14
    0x27dae1c: mov    rsi,rbx
    0x27dae1f: call   1e96000 <GameCore::Cache::Player::GreatPeoplePoints::Fill(GameCore::Player::GreatPeoplePoints const*, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1*, bool)@plt>
    0x27dae24: add    rsp,0x30
    0x27dae28: pop    rbx
    0x27dae29: pop    r14
    0x27dae2b: pop    r15
    0x27dae2d: ret
    0x27dae2e: mov    rbx,rax
    0x27dae31: mov    rdi,rsp
    0x27dae34: call   1e383b0 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::~Variants1()@plt>
    0x27dae39: mov    rdi,rbx
    0x27dae3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27dade0";
}
// XP2 pending 0x27daf30
void GameCore::Cache::Player::GreatPeoplePoints::Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27daf30: add    rsi,0x8
    0x27daf34: add    rdi,0x8
    0x27daf38: jmp    1ebd0f0 <GameCore::PlayerGreatPeoplePoints::Reflection::Variants1::operator=(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27daf30";
}
// XP2 pending 0x27daf40
GameCore::FixedPoint GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    /* XP2 assembly
    0x27daf40: push   rbx
    0x27daf41: mov    rbx,rdi
    0x27daf44: lea    rdi,[rsi+0x8]
    0x27daf48: movsxd rsi,edx
    0x27daf4b: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27daf50: mov    rdi,rbx
    0x27daf53: mov    rsi,rax
    0x27daf56: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27daf5b: mov    rax,rbx
    0x27daf5e: pop    rbx
    0x27daf5f: ret
    */
    throw "TODO: reconstruct 0x27daf40";
}
// XP2 pending 0x27daf60
GameCore::FixedPoint GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    /* XP2 assembly
    0x27daf60: push   rbx
    0x27daf61: mov    rbx,rdi
    0x27daf64: lea    rdi,[rsi+0x20]
    0x27daf68: movsxd rsi,edx
    0x27daf6b: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27daf70: mov    rdi,rbx
    0x27daf73: mov    rsi,rax
    0x27daf76: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27daf7b: mov    rax,rbx
    0x27daf7e: pop    rbx
    0x27daf7f: ret
    */
    throw "TODO: reconstruct 0x27daf60";
}
// XP2 pending 0x27daf80
bool GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x27daf80: push   rbx
    0x27daf81: mov    ebx,esi
    0x27daf83: mov    rdi,QWORD PTR [rdi]
    0x27daf86: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27daf8b: mov    edi,eax
    0x27daf8d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27daf92: mov    rdi,rax
    0x27daf95: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x27daf9a: mov    rdi,rax
    0x27daf9d: mov    esi,ebx
    0x27daf9f: pop    rbx
    0x27dafa0: jmp    1ee1870 <GameCore::Player::GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27daf80";
}
// XP2 pending 0x27dae60
void GameCore::Cache::Player::GreatPeoplePoints::Fill(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27dae60: push   rbp
    0x27dae61: push   r15
    0x27dae63: push   r14
    0x27dae65: push   r13
    0x27dae67: push   r12
    0x27dae69: push   rbx
    0x27dae6a: push   rax
    0x27dae6b: mov    r14,rsi
    0x27dae6e: mov    r12,rdi
    0x27dae71: lea    rdi,[r12+0xa8]
    0x27dae79: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x27dae7e: mov    ebx,eax
    0x27dae80: mov    r15,rsp
    0x27dae83: xor    esi,esi
    0x27dae85: mov    rdi,r15
    0x27dae88: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27dae8d: mov    rdi,r14
    0x27dae90: mov    esi,ebx
    0x27dae92: mov    rdx,r15
    0x27dae95: call   1eb8ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x27dae9a: lea    r15,[r14+0x18]
    0x27dae9e: mov    r13,rsp
    0x27daea1: xor    esi,esi
    0x27daea3: mov    rdi,r13
    0x27daea6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27daeab: mov    rdi,r15
    0x27daeae: mov    esi,ebx
    0x27daeb0: mov    rdx,r13
    0x27daeb3: call   1eb8ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x27daeb8: test   ebx,ebx
    0x27daeba: jle    27daf1f
    0x27daebc: mov    ebp,ebx
    0x27daebe: xor    ebx,ebx
    0x27daec0: mov    r13,rsp
    0x27daec3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27daed0: mov    rdi,r13
    0x27daed3: mov    rsi,r12
    0x27daed6: mov    edx,ebx
    0x27daed8: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x27daedd: mov    rdi,r14
    0x27daee0: mov    rsi,rbx
    0x27daee3: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27daee8: mov    rdi,rax
    0x27daeeb: mov    rsi,r13
    0x27daeee: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27daef3: mov    rdi,r13
    0x27daef6: mov    rsi,r12
    0x27daef9: mov    edx,ebx
    0x27daefb: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x27daf00: mov    rdi,r15
    0x27daf03: mov    rsi,rbx
    0x27daf06: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27daf0b: mov    rdi,rax
    0x27daf0e: mov    rsi,r13
    0x27daf11: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27daf16: add    rbx,0x1
    0x27daf1a: cmp    rbp,rbx
    0x27daf1d: jne    27daed0
    0x27daf1f: add    rsp,0x8
    0x27daf23: pop    rbx
    0x27daf24: pop    r12
    0x27daf26: pop    r13
    0x27daf28: pop    r14
    0x27daf2a: pop    r15
    0x27daf2c: pop    rbp
    0x27daf2d: ret
    */
    throw "TODO: reconstruct 0x27dae60";
}
#endif // XP2 scaffold
