
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Governors
// XP2 pending 0x27d7800
GameCore::Cache::Player::Governors::Governors(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27d7800: mov    QWORD PTR [rdi],rsi
    0x27d7803: add    rdi,0x8
    0x27d7807: jmp    1e0bf50 <GameCore::Cache::Player::Governors::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27d7800";
}
// XP2 pending 0x27d7810
GameCore::Cache::Player::Governors::~Governors() {
    /* XP2 assembly
    0x27d7810: add    rdi,0x8
    0x27d7814: jmp    1f341a0 <GameCore::Cache::Player::Governors::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27d7810";
}
// XP2 pending 0x27d7820
void GameCore::Cache::Player::Governors::Initialize(const GameCore::Player::Governors * pkGovernors, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27d7820: xor    ecx,ecx
    0x27d7822: jmp    1f61830 <GameCore::Cache::Player::Governors::Update(GameCore::Player::Governors const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27d7820";
}
// XP2 pending 0x27d7850
void GameCore::Cache::Player::Governors::Uninitialize() {
    /* XP2 assembly
    0x27d7850: push   rbx
    0x27d7851: mov    rbx,rdi
    0x27d7854: lea    rdi,[rbx+0x8]
    0x27d7858: call   1e881d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::clear()@plt>
    0x27d785d: mov    QWORD PTR [rbx+0x28],0x0
    0x27d7865: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x27d786c: mov    WORD PTR [rbx+0x34],0x0
    0x27d7872: pop    rbx
    0x27d7873: ret
    */
    throw "TODO: reconstruct 0x27d7850";
}
// XP2 pending 0x27d7830
void GameCore::Cache::Player::Governors::Update(const GameCore::Player::Governors * pkGovernors, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27d7830: lea    rax,[rdi+0x8]
    0x27d7834: xor    edx,edx
    0x27d7836: mov    rdi,rsi
    0x27d7839: mov    rsi,rax
    0x27d783c: jmp    1f78ad0 <GameCore::Cache::Player::Governors::Fill(GameCore::Player::Governors const*, GameCore::Cache::Player::Governors::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x27d7830";
}
// XP2 pending 0x27d79b0
void GameCore::Cache::Player::Governors::Update(const GameCore::Cache::PlayerGovernors::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27d79b0: add    rsi,0x8
    0x27d79b4: add    rdi,0x8
    0x27d79b8: jmp    1e66940 <GameCore::Cache::Player::Governors::Values::operator=(GameCore::Cache::Player::Governors::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x27d79b0";
}
// XP2 pending 0x27a4940
bool GameCore::Cache::Player::Governors::CanAppoint() const {
    /* XP2 assembly
    0x27a4940: mov    al,BYTE PTR [rdi+0x34]
    0x27a4943: ret
    */
    throw "TODO: reconstruct 0x27a4940";
}
// XP2 pending 0x27d7a20
bool GameCore::Cache::Player::Governors::CanAppointGovernor(GameCore::HashID eGovernorHash) const {
    /* XP2 assembly
    0x27d7a20: push   rbp
    0x27d7a21: push   r14
    0x27d7a23: push   rbx
    0x27d7a24: mov    ebx,esi
    0x27d7a26: mov    r14,rdi
    0x27d7a29: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7a2e: mov    rcx,QWORD PTR [rax]
    0x27d7a31: mov    rdi,rax
    0x27d7a34: call   QWORD PTR [rcx+0x40]
    0x27d7a37: mov    edi,ebx
    0x27d7a39: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d7a3e: mov    ebp,eax
    0x27d7a40: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27d7a45: mov    rbx,rax
    0x27d7a48: mov    rdi,QWORD PTR [r14]
    0x27d7a4b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7a50: mov    rdi,rbx
    0x27d7a53: mov    esi,eax
    0x27d7a55: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27d7a5a: mov    rdi,rax
    0x27d7a5d: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x27d7a62: mov    rdi,rax
    0x27d7a65: mov    esi,ebp
    0x27d7a67: call   1ef8ca0 <GameCore::Player::Governors::CanAppointGovernor(GameCore::GovernorTypes) const@plt>
    0x27d7a6c: mov    ebx,eax
    0x27d7a6e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7a73: mov    rcx,QWORD PTR [rax]
    0x27d7a76: mov    rdi,rax
    0x27d7a79: call   QWORD PTR [rcx+0x38]
    0x27d7a7c: mov    eax,ebx
    0x27d7a7e: pop    rbx
    0x27d7a7f: pop    r14
    0x27d7a81: pop    rbp
    0x27d7a82: ret
    */
    throw "TODO: reconstruct 0x27d7a20";
}
// XP2 pending 0x27d7a90
bool GameCore::Cache::Player::Governors::CanEverAppointGovernor(GameCore::HashID eGovernorHash) const {
    /* XP2 assembly
    0x27d7a90: push   rbp
    0x27d7a91: push   r14
    0x27d7a93: push   rbx
    0x27d7a94: mov    ebx,esi
    0x27d7a96: mov    r14,rdi
    0x27d7a99: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7a9e: mov    rcx,QWORD PTR [rax]
    0x27d7aa1: mov    rdi,rax
    0x27d7aa4: call   QWORD PTR [rcx+0x40]
    0x27d7aa7: mov    edi,ebx
    0x27d7aa9: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d7aae: mov    ebp,eax
    0x27d7ab0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27d7ab5: mov    rbx,rax
    0x27d7ab8: mov    rdi,QWORD PTR [r14]
    0x27d7abb: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7ac0: mov    rdi,rbx
    0x27d7ac3: mov    esi,eax
    0x27d7ac5: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27d7aca: mov    rdi,rax
    0x27d7acd: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x27d7ad2: mov    rdi,rax
    0x27d7ad5: mov    esi,ebp
    0x27d7ad7: call   1f16770 <GameCore::Player::Governors::CanEverAppointGovernor(GameCore::GovernorTypes) const@plt>
    0x27d7adc: mov    ebx,eax
    0x27d7ade: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7ae3: mov    rcx,QWORD PTR [rax]
    0x27d7ae6: mov    rdi,rax
    0x27d7ae9: call   QWORD PTR [rcx+0x38]
    0x27d7aec: mov    eax,ebx
    0x27d7aee: pop    rbx
    0x27d7aef: pop    r14
    0x27d7af1: pop    rbp
    0x27d7af2: ret
    */
    throw "TODO: reconstruct 0x27d7a90";
}
// XP2 pending 0x27a4950
bool GameCore::Cache::Player::Governors::CanPromote() const {
    /* XP2 assembly
    0x27a4950: mov    al,BYTE PTR [rdi+0x35]
    0x27a4953: ret
    */
    throw "TODO: reconstruct 0x27a4950";
}
// XP2 pending 0x27d7b00
bool GameCore::Cache::Player::Governors::CanPromoteGovernor(GameCore::HashID eGovernorHash) const {
    /* XP2 assembly
    0x27d7b00: push   rbp
    0x27d7b01: push   r14
    0x27d7b03: push   rbx
    0x27d7b04: mov    ebx,esi
    0x27d7b06: mov    r14,rdi
    0x27d7b09: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7b0e: mov    rcx,QWORD PTR [rax]
    0x27d7b11: mov    rdi,rax
    0x27d7b14: call   QWORD PTR [rcx+0x40]
    0x27d7b17: mov    edi,ebx
    0x27d7b19: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d7b1e: mov    ebp,eax
    0x27d7b20: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27d7b25: mov    rbx,rax
    0x27d7b28: mov    rdi,QWORD PTR [r14]
    0x27d7b2b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7b30: mov    rdi,rbx
    0x27d7b33: mov    esi,eax
    0x27d7b35: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27d7b3a: mov    rdi,rax
    0x27d7b3d: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x27d7b42: mov    rdi,rax
    0x27d7b45: mov    esi,ebp
    0x27d7b47: call   1f1a790 <GameCore::Player::Governors::CanPromoteGovernor(GameCore::GovernorTypes) const@plt>
    0x27d7b4c: mov    ebx,eax
    0x27d7b4e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7b53: mov    rcx,QWORD PTR [rax]
    0x27d7b56: mov    rdi,rax
    0x27d7b59: call   QWORD PTR [rcx+0x38]
    0x27d7b5c: mov    eax,ebx
    0x27d7b5e: pop    rbx
    0x27d7b5f: pop    r14
    0x27d7b61: pop    rbp
    0x27d7b62: ret
    */
    throw "TODO: reconstruct 0x27d7b00";
}
// XP2 pending 0x27d7b70
bool GameCore::Cache::Player::Governors::CanEarnPromotion(GameCore::HashID eGovernorHash, GameCore::HashID ePromotionHash) const {
    /* XP2 assembly
    0x27d7b70: push   rbp
    0x27d7b71: push   r15
    0x27d7b73: push   r14
    0x27d7b75: push   rbx
    0x27d7b76: push   rax
    0x27d7b77: mov    ebp,edx
    0x27d7b79: mov    ebx,esi
    0x27d7b7b: mov    r15,rdi
    0x27d7b7e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7b83: mov    rcx,QWORD PTR [rax]
    0x27d7b86: mov    rdi,rax
    0x27d7b89: call   QWORD PTR [rcx+0x40]
    0x27d7b8c: mov    edi,ebx
    0x27d7b8e: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d7b93: mov    r14d,eax
    0x27d7b96: mov    edi,ebp
    0x27d7b98: call   1e1bff0 <GameCore::GovernorPromotionTypes GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(GameCore::HashID)@plt>
    0x27d7b9d: mov    ebp,eax
    0x27d7b9f: cmp    ebp,0xffffffff
    0x27d7ba2: je     27d7bd7
    0x27d7ba4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27d7ba9: mov    rbx,rax
    0x27d7bac: mov    rdi,QWORD PTR [r15]
    0x27d7baf: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7bb4: mov    rdi,rbx
    0x27d7bb7: mov    esi,eax
    0x27d7bb9: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27d7bbe: mov    rdi,rax
    0x27d7bc1: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x27d7bc6: mov    rdi,rax
    0x27d7bc9: mov    esi,r14d
    0x27d7bcc: mov    edx,ebp
    0x27d7bce: call   1eb7710 <GameCore::Player::Governors::CanEarnPromotion(GameCore::GovernorTypes, GameCore::GovernorPromotionTypes) const@plt>
    0x27d7bd3: mov    ebx,eax
    0x27d7bd5: jmp    27d7bd9
    0x27d7bd7: xor    ebx,ebx
    0x27d7bd9: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7bde: mov    rcx,QWORD PTR [rax]
    0x27d7be1: mov    rdi,rax
    0x27d7be4: call   QWORD PTR [rcx+0x38]
    0x27d7be7: mov    eax,ebx
    0x27d7be9: add    rsp,0x8
    0x27d7bed: pop    rbx
    0x27d7bee: pop    r14
    0x27d7bf0: pop    r15
    0x27d7bf2: pop    rbp
    0x27d7bf3: ret
    */
    throw "TODO: reconstruct 0x27d7b70";
}
// XP2 pending 0x27d79c0
bool GameCore::Cache::Player::Governors::HasGovernor(GameCore::HashID eGovernorHash) const {
    /* XP2 assembly
    0x27d79c0: push   rbp
    0x27d79c1: push   r14
    0x27d79c3: push   rbx
    0x27d79c4: mov    rbx,rdi
    0x27d79c7: mov    edi,esi
    0x27d79c9: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d79ce: mov    r14d,eax
    0x27d79d1: add    rbx,0x8
    0x27d79d5: mov    rdi,rbx
    0x27d79d8: call   1f51710 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::begin() const@plt>
    0x27d79dd: mov    rbp,rax
    0x27d79e0: mov    rdi,rbx
    0x27d79e3: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d79e8: cmp    rbp,rax
    0x27d79eb: je     27d7a0e
    0x27d79ed: nop    DWORD PTR [rax]
    0x27d79f0: mov    rdi,rbp
    0x27d79f3: call   1fb97a8 <GameCore::Cache::Governor::Instance::GetType() const@plt>
    0x27d79f8: cmp    eax,r14d
    0x27d79fb: je     27d7a12
    0x27d79fd: add    rbp,0x58
    0x27d7a01: mov    rdi,rbx
    0x27d7a04: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7a09: cmp    rbp,rax
    0x27d7a0c: jne    27d79f0
    0x27d7a0e: xor    eax,eax
    0x27d7a10: jmp    27d7a14
    0x27d7a12: mov    al,0x1
    0x27d7a14: pop    rbx
    0x27d7a15: pop    r14
    0x27d7a17: pop    rbp
    0x27d7a18: ret
    */
    throw "TODO: reconstruct 0x27d79c0";
}
// XP2 pending 0x27d7c00
const GameCore::Cache::Governor::Instance * GameCore::Cache::Player::Governors::GetAssignedGovernor(GameCore::Cache::City::Instance * pkCity) const {
    /* XP2 assembly
    0x27d7c00: push   r15
    0x27d7c02: push   r14
    0x27d7c04: push   r13
    0x27d7c06: push   r12
    0x27d7c08: push   rbx
    0x27d7c09: sub    rsp,0x10
    0x27d7c0d: mov    r14,rsi
    0x27d7c10: mov    r15,rdi
    0x27d7c13: add    r15,0x8
    0x27d7c17: mov    rdi,r15
    0x27d7c1a: call   1f51710 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::begin() const@plt>
    0x27d7c1f: mov    rbx,rax
    0x27d7c22: mov    rdi,r15
    0x27d7c25: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7c2a: cmp    rbx,rax
    0x27d7c2d: je     27d7c76
    0x27d7c2f: lea    r12,[rsp+0x8]
    0x27d7c34: mov    r13,rsp
    0x27d7c37: nop    WORD PTR [rax+rax*1+0x0]
    0x27d7c40: mov    rdi,r12
    0x27d7c43: mov    rsi,rbx
    0x27d7c46: call   1e85610 <GameCore::Cache::Governor::Instance::GetAssignedCityID() const@plt>
    0x27d7c4b: mov    rdi,r13
    0x27d7c4e: mov    rsi,r14
    0x27d7c51: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27d7c56: mov    rdi,r12
    0x27d7c59: mov    rsi,r13
    0x27d7c5c: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x27d7c61: test   al,al
    0x27d7c63: jne    27d7c78
    0x27d7c65: add    rbx,0x58
    0x27d7c69: mov    rdi,r15
    0x27d7c6c: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7c71: cmp    rbx,rax
    0x27d7c74: jne    27d7c40
    0x27d7c76: xor    ebx,ebx
    0x27d7c78: mov    rax,rbx
    0x27d7c7b: add    rsp,0x10
    0x27d7c7f: pop    rbx
    0x27d7c80: pop    r12
    0x27d7c82: pop    r13
    0x27d7c84: pop    r14
    0x27d7c86: pop    r15
    0x27d7c88: ret
    */
    throw "TODO: reconstruct 0x27d7c00";
}
// XP2 pending 0x27d7c90
const GameCore::Cache::City::Instance * GameCore::Cache::Player::Governors::GetAssignedCity(GameCore::Cache::Governor::Instance * pkGovernor) const {
    /* XP2 assembly
    0x27d7c90: push   rbx
    0x27d7c91: sub    rsp,0x10
    0x27d7c95: test   rsi,rsi
    0x27d7c98: je     27d7cb4
    0x27d7c9a: lea    rbx,[rsp+0x8]
    0x27d7c9f: mov    rdi,rbx
    0x27d7ca2: call   1e85610 <GameCore::Cache::Governor::Instance::GetAssignedCityID() const@plt>
    0x27d7ca7: mov    rdi,rbx
    0x27d7caa: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27d7caf: test   rax,rax
    0x27d7cb2: jne    27d7cb6
    0x27d7cb4: xor    eax,eax
    0x27d7cb6: add    rsp,0x10
    0x27d7cba: pop    rbx
    0x27d7cbb: ret
    */
    throw "TODO: reconstruct 0x27d7c90";
}
// XP2 pending 0x27a48e0
int GameCore::Cache::Player::Governors::GetGovernorPoints() const {
    /* XP2 assembly
    0x27a48e0: mov    eax,DWORD PTR [rdi+0x28]
    0x27a48e3: ret
    */
    throw "TODO: reconstruct 0x27a48e0";
}
// XP2 pending 0x27a4960
int GameCore::Cache::Player::Governors::GetGovernorPointsSpent() const {
    /* XP2 assembly
    0x27a4960: mov    eax,DWORD PTR [rdi+0x2c]
    0x27a4963: ret
    */
    throw "TODO: reconstruct 0x27a4960";
}
// XP2 pending 0x27d7d10
bool GameCore::Cache::Player::Governors::IsGovernorEstablished(GameCore::Cache::Governor::Instance * pkGovernor) const {
    /* XP2 assembly
    0x27d7d10: test   rsi,rsi
    0x27d7d13: je     27d7d1d
    0x27d7d15: mov    rdi,rsi
    0x27d7d18: jmp    1fb9368 <GameCore::Cache::Governor::Instance::IsEstablished() const@plt>
    0x27d7d1d: xor    eax,eax
    0x27d7d1f: ret
    */
    throw "TODO: reconstruct 0x27d7d10";
}
// XP2 pending 0x27d7d20
bool GameCore::Cache::Player::Governors::CanAssignGovernor(GameCore::HashID eGovernorHash, GameCore::Cache::City::Instance * pkCity, GameCore::Player::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x27d7d20: push   rbp
    0x27d7d21: push   r15
    0x27d7d23: push   r14
    0x27d7d25: push   r13
    0x27d7d27: push   r12
    0x27d7d29: push   rbx
    0x27d7d2a: sub    rsp,0x28
    0x27d7d2e: mov    QWORD PTR [rsp+0x18],rcx
    0x27d7d33: mov    QWORD PTR [rsp+0x8],rdx
    0x27d7d38: mov    ebp,esi
    0x27d7d3a: mov    r14,rdi
    0x27d7d3d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7d42: mov    rcx,QWORD PTR [rax]
    0x27d7d45: mov    rdi,rax
    0x27d7d48: call   QWORD PTR [rcx+0x40]
    0x27d7d4b: mov    edi,ebp
    0x27d7d4d: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d7d52: mov    r12d,eax
    0x27d7d55: mov    QWORD PTR [rsp+0x10],r14
    0x27d7d5a: lea    rbx,[r14+0x8]
    0x27d7d5e: mov    rdi,rbx
    0x27d7d61: call   1f51710 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::begin() const@plt>
    0x27d7d66: mov    r14,rax
    0x27d7d69: mov    rdi,rbx
    0x27d7d6c: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7d71: xor    ebp,ebp
    0x27d7d73: cmp    r14,rax
    0x27d7d76: jne    27d7d91
    0x27d7d78: jmp    27d7dee
    0x27d7d7a: nop    WORD PTR [rax+rax*1+0x0]
    0x27d7d80: add    r14,0x58
    0x27d7d84: mov    rdi,rbx
    0x27d7d87: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7d8c: cmp    r14,rax
    0x27d7d8f: je     27d7dee
    0x27d7d91: mov    rdi,r14
    0x27d7d94: call   1fb97a8 <GameCore::Cache::Governor::Instance::GetType() const@plt>
    0x27d7d99: cmp    QWORD PTR [rsp+0x8],0x0
    0x27d7d9f: je     27d7d80
    0x27d7da1: cmp    eax,r12d
    0x27d7da4: jne    27d7d80
    0x27d7da6: mov    rax,QWORD PTR [rsp+0x10]
    0x27d7dab: mov    rdi,QWORD PTR [rax]
    0x27d7dae: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7db3: mov    edi,eax
    0x27d7db5: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x27d7dba: mov    r15,rax
    0x27d7dbd: lea    r13,[rsp+0x20]
    0x27d7dc2: mov    rdi,r13
    0x27d7dc5: mov    rsi,QWORD PTR [rsp+0x8]
    0x27d7dca: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27d7dcf: mov    rdi,r15
    0x27d7dd2: mov    esi,r12d
    0x27d7dd5: mov    rdx,r13
    0x27d7dd8: mov    rcx,QWORD PTR [rsp+0x18]
    0x27d7ddd: call   1f07fd0 <GameCore::Player::Governors::CanAssignGovernor(GameCore::GovernorTypes, GameCore::Player::CityID, Data::TypedVariantMap*) const@plt>
    0x27d7de2: mov    cl,0x1
    0x27d7de4: test   al,al
    0x27d7de6: jne    27d7dea
    0x27d7de8: mov    ecx,ebp
    0x27d7dea: mov    ebp,ecx
    0x27d7dec: jmp    27d7d80
    0x27d7dee: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7df3: mov    rcx,QWORD PTR [rax]
    0x27d7df6: mov    rdi,rax
    0x27d7df9: call   QWORD PTR [rcx+0x38]
    0x27d7dfc: and    bpl,0x1
    0x27d7e00: mov    eax,ebp
    0x27d7e02: add    rsp,0x28
    0x27d7e06: pop    rbx
    0x27d7e07: pop    r12
    0x27d7e09: pop    r13
    0x27d7e0b: pop    r14
    0x27d7e0d: pop    r15
    0x27d7e0f: pop    rbp
    0x27d7e10: ret
    */
    throw "TODO: reconstruct 0x27d7d20";
}
// XP2 pending 0x27d7e20
const GameCore::Cache::Governor::Instance * GameCore::Cache::Player::Governors::GetGovernor(GameCore::HashID eGovernorHash) const {
    /* XP2 assembly
    0x27d7e20: push   rbp
    0x27d7e21: push   r14
    0x27d7e23: push   rbx
    0x27d7e24: mov    r14,rdi
    0x27d7e27: mov    edi,esi
    0x27d7e29: call   1f2c430 <GameCore::GovernorTypes GameCore::Types::GetIndexT<GameCore::GovernorTypes>(GameCore::HashID)@plt>
    0x27d7e2e: mov    ebp,eax
    0x27d7e30: add    r14,0x8
    0x27d7e34: mov    rdi,r14
    0x27d7e37: call   1f51710 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::begin() const@plt>
    0x27d7e3c: mov    rbx,rax
    0x27d7e3f: jmp    27d7e54
    0x27d7e41: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27d7e50: add    rbx,0x58
    0x27d7e54: mov    rdi,r14
    0x27d7e57: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7e5c: cmp    rbx,rax
    0x27d7e5f: je     27d7e6f
    0x27d7e61: mov    rdi,rbx
    0x27d7e64: call   1fb97a8 <GameCore::Cache::Governor::Instance::GetType() const@plt>
    0x27d7e69: cmp    eax,ebp
    0x27d7e6b: jne    27d7e50
    0x27d7e6d: jmp    27d7e71
    0x27d7e6f: xor    ebx,ebx
    0x27d7e71: mov    rax,rbx
    0x27d7e74: pop    rbx
    0x27d7e75: pop    r14
    0x27d7e77: pop    rbp
    0x27d7e78: ret
    */
    throw "TODO: reconstruct 0x27d7e20";
}
// XP2 pending 0x27d7e80
bool GameCore::Cache::Player::Governors::GetGovernorList(eastl::vector<const GameCore::Cache::Governor::Instance *, eastl::allocator> * pGovernorList) const {
    /* XP2 assembly
    0x27d7e80: push   r15
    0x27d7e82: push   r14
    0x27d7e84: push   r12
    0x27d7e86: push   rbx
    0x27d7e87: push   rax
    0x27d7e88: mov    r14,rsi
    0x27d7e8b: mov    r12,rdi
    0x27d7e8e: add    r12,0x8
    0x27d7e92: mov    rdi,r12
    0x27d7e95: call   1f51710 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::begin() const@plt>
    0x27d7e9a: mov    r15,rax
    0x27d7e9d: mov    QWORD PTR [rsp],r15
    0x27d7ea1: mov    rdi,r12
    0x27d7ea4: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7ea9: cmp    r15,rax
    0x27d7eac: je     27d7ee4
    0x27d7eae: mov    r15,rsp
    0x27d7eb1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27d7ec0: mov    rdi,r14
    0x27d7ec3: mov    rsi,r15
    0x27d7ec6: call   1e01e20 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::push_back(GameCore::Cache::Governor::Instance const* const&)@plt>
    0x27d7ecb: mov    rbx,QWORD PTR [rsp]
    0x27d7ecf: add    rbx,0x58
    0x27d7ed3: mov    QWORD PTR [rsp],rbx
    0x27d7ed7: mov    rdi,r12
    0x27d7eda: call   1f079d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::end() const@plt>
    0x27d7edf: cmp    rbx,rax
    0x27d7ee2: jne    27d7ec0
    0x27d7ee4: mov    rdi,r14
    0x27d7ee7: call   1e293c0 <eastl::vector<GameCore::Cache::Governor::Instance const*, eastl::allocator>::size() const@plt>
    0x27d7eec: test   eax,eax
    0x27d7eee: setne  al
    0x27d7ef1: add    rsp,0x8
    0x27d7ef5: pop    rbx
    0x27d7ef6: pop    r12
    0x27d7ef8: pop    r14
    0x27d7efa: pop    r15
    0x27d7efc: ret
    */
    throw "TODO: reconstruct 0x27d7e80";
}
// XP2 pending 0x27d7cc0
int GameCore::Cache::Player::Governors::GetTurnsToEstablish(GameCore::HashID eGovernorHash) const {
    /* XP2 assembly
    0x27d7cc0: push   rbp
    0x27d7cc1: push   rbx
    0x27d7cc2: push   rax
    0x27d7cc3: mov    DWORD PTR [rsp],esi
    0x27d7cc6: call   1fb92a8 <GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished() const@plt>
    0x27d7ccb: mov    ebp,eax
    0x27d7ccd: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x27d7cd2: mov    rbx,rax
    0x27d7cd5: mov    rdi,rsp
    0x27d7cd8: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x27d7cdd: mov    rdi,rbx
    0x27d7ce0: mov    esi,eax
    0x27d7ce2: call   1f23680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::Find(unsigned int) const@plt>
    0x27d7ce7: test   rax,rax
    0x27d7cea: je     27d7d00
    0x27d7cec: imul   ebx,ebp,0x64
    0x27d7cef: mov    rdi,rax
    0x27d7cf2: call   1e68960 <GameCore::Definition::Governor::GetTransitionStrength() const@plt>
    0x27d7cf7: mov    ecx,eax
    0x27d7cf9: mov    eax,ebx
    0x27d7cfb: cdq
    0x27d7cfc: idiv   ecx
    0x27d7cfe: jmp    27d7d05
    0x27d7d00: mov    eax,0xffffffff
    0x27d7d05: add    rsp,0x8
    0x27d7d09: pop    rbx
    0x27d7d0a: pop    rbp
    0x27d7d0b: ret
    */
    throw "TODO: reconstruct 0x27d7cc0";
}
// XP2 pending 0x27a49c0
const int GameCore::Cache::Player::Governors::GetBaseTurnsUntilEstablished() const {
    /* XP2 assembly
    0x27a49c0: mov    eax,DWORD PTR [rdi+0x30]
    0x27a49c3: ret
    */
    throw "TODO: reconstruct 0x27a49c0";
}
// XP2 pending 0x27d7f00
bool GameCore::Cache::Player::Governors::HasTitleBeenConsidered() const {
    /* XP2 assembly
    0x27d7f00: push   rax
    0x27d7f01: mov    rdi,QWORD PTR [rdi]
    0x27d7f04: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7f09: mov    edi,eax
    0x27d7f0b: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x27d7f10: mov    rdi,rax
    0x27d7f13: pop    rax
    0x27d7f14: jmp    1f672f0 <GameCore::Player::Governors::HasTitleBeenConsidered() const@plt>
    */
    throw "TODO: reconstruct 0x27d7f00";
}
// XP2 pending 0x27d7f20
void GameCore::Cache::Player::Governors::SetTitleConsidered(bool bConsidered) {
    /* XP2 assembly
    0x27d7f20: push   rbx
    0x27d7f21: mov    ebx,esi
    0x27d7f23: mov    rdi,QWORD PTR [rdi]
    0x27d7f26: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7f2b: mov    edi,eax
    0x27d7f2d: call   1f02000 <GameCore::Player::Governors::Edit(GameCore::PlayerTypes)@plt>
    0x27d7f32: mov    rdi,rax
    0x27d7f35: mov    esi,ebx
    0x27d7f37: pop    rbx
    0x27d7f38: jmp    1f0a700 <GameCore::Player::Governors::SetTitleConsidered(bool)@plt>
    */
    throw "TODO: reconstruct 0x27d7f20";
}
// XP2 pending 0x27d7f40
GameCore::HashID GameCore::Cache::Player::Governors::GetSecretSociety() const {
    /* XP2 assembly
    0x27d7f40: push   rbx
    0x27d7f41: sub    rsp,0x10
    0x27d7f45: mov    rbx,rdi
    0x27d7f48: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7f4d: mov    rcx,QWORD PTR [rax]
    0x27d7f50: mov    rdi,rax
    0x27d7f53: call   QWORD PTR [rcx+0x40]
    0x27d7f56: mov    rdi,QWORD PTR [rbx]
    0x27d7f59: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7f5e: mov    edi,eax
    0x27d7f60: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x27d7f65: mov    rdi,rax
    0x27d7f68: call   1f5dbe0 <GameCore::Player::Governors::GetSecretSociety() const@plt>
    0x27d7f6d: mov    rdi,rsp
    0x27d7f70: mov    esi,eax
    0x27d7f72: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x27d7f77: mov    edi,DWORD PTR [rsp]
    0x27d7f7a: call   1f50ce0 <unsigned int GameCore::Types::GetHashT<GameCore::SecretSocietyTypes>(GameCore::HashID)@plt>
    0x27d7f7f: lea    rdi,[rsp+0x8]
    0x27d7f84: mov    esi,eax
    0x27d7f86: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27d7f8b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7f90: mov    rcx,QWORD PTR [rax]
    0x27d7f93: mov    rdi,rax
    0x27d7f96: call   QWORD PTR [rcx+0x38]
    0x27d7f99: mov    eax,DWORD PTR [rsp+0x8]
    0x27d7f9d: add    rsp,0x10
    0x27d7fa1: pop    rbx
    0x27d7fa2: ret
    */
    throw "TODO: reconstruct 0x27d7f40";
}
// XP2 pending 0x27d7fb0
bool GameCore::Cache::Player::Governors::IsAwareOfSecretSociety(GameCore::HashID eSecretSocietyHash) const {
    /* XP2 assembly
    0x27d7fb0: push   r14
    0x27d7fb2: push   rbx
    0x27d7fb3: push   rax
    0x27d7fb4: mov    ebx,esi
    0x27d7fb6: mov    r14,rdi
    0x27d7fb9: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7fbe: mov    rcx,QWORD PTR [rax]
    0x27d7fc1: mov    rdi,rax
    0x27d7fc4: call   QWORD PTR [rcx+0x40]
    0x27d7fc7: mov    edi,ebx
    0x27d7fc9: call   1e52a80 <GameCore::SecretSocietyTypes GameCore::Types::GetIndexT<GameCore::SecretSocietyTypes>(GameCore::HashID)@plt>
    0x27d7fce: mov    ebx,eax
    0x27d7fd0: mov    rdi,QWORD PTR [r14]
    0x27d7fd3: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27d7fd8: mov    edi,eax
    0x27d7fda: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x27d7fdf: mov    rdi,rax
    0x27d7fe2: mov    esi,ebx
    0x27d7fe4: call   1e30b80 <GameCore::Player::Governors::IsAwareOfSecretSociety(GameCore::SecretSocietyTypes) const@plt>
    0x27d7fe9: mov    ebx,eax
    0x27d7feb: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27d7ff0: mov    rcx,QWORD PTR [rax]
    0x27d7ff3: mov    rdi,rax
    0x27d7ff6: call   QWORD PTR [rcx+0x38]
    0x27d7ff9: mov    eax,ebx
    0x27d7ffb: add    rsp,0x8
    0x27d7fff: pop    rbx
    0x27d8000: pop    r14
    0x27d8002: ret
    */
    throw "TODO: reconstruct 0x27d7fb0";
}
// XP2 pending 0x27d7890
void GameCore::Cache::Player::Governors::Fill(const GameCore::Player::Governors * pkGovernors, GameCore::Cache::Player::Governors::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27d7890: push   r15
    0x27d7892: push   r14
    0x27d7894: push   r13
    0x27d7896: push   r12
    0x27d7898: push   rbx
    0x27d7899: sub    rsp,0x60
    0x27d789d: mov    r15,rsi
    0x27d78a0: mov    r14,rdi
    0x27d78a3: mov    rdi,r15
    0x27d78a6: call   1e881d0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::clear()@plt>
    0x27d78ab: lea    r12,[r14+0x18]
    0x27d78af: mov    rdi,r12
    0x27d78b2: call   1e1ec50 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::Begin() const@plt>
    0x27d78b7: mov    QWORD PTR [rsp],rax
    0x27d78bb: mov    rdi,r12
    0x27d78be: call   1e4d410 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::End() const@plt>
    0x27d78c3: mov    QWORD PTR [rsp+0x8],rax
    0x27d78c8: mov    rdi,rsp
    0x27d78cb: lea    rsi,[rsp+0x8]
    0x27d78d0: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27d78d5: test   al,al
    0x27d78d7: je     27d7949
    0x27d78d9: lea    rbx,[rsp+0x8]
    0x27d78de: mov    r13,rsp
    0x27d78e1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27d78f0: mov    rdi,rbx
    0x27d78f3: call   1f6bc50 <GameCore::Cache::Governor::Instance::Instance()@plt>
    0x27d78f8: mov    rdi,r13
    0x27d78fb: call   1f3bb00 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27d7900: mov    edx,0x1
    0x27d7905: mov    rdi,rbx
    0x27d7908: mov    rsi,rax
    0x27d790b: call   1f483d0 <GameCore::Cache::Governor::Instance::Initialize(GameCore::Governor::Instance const*, bool)@plt>
    0x27d7910: mov    rdi,r15
    0x27d7913: mov    rsi,rbx
    0x27d7916: call   1e11da0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::push_back(GameCore::Cache::Governor::Instance const&)@plt>
    0x27d791b: mov    rdi,rbx
    0x27d791e: call   1f25630 <GameCore::Cache::Governor::Instance::~Instance()@plt>
    0x27d7923: xor    esi,esi
    0x27d7925: mov    rdi,r13
    0x27d7928: call   1ed8030 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x27d792d: mov    rdi,r12
    0x27d7930: call   1e4d410 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::End() const@plt>
    0x27d7935: mov    QWORD PTR [rsp+0x8],rax
    0x27d793a: mov    rdi,r13
    0x27d793d: mov    rsi,rbx
    0x27d7940: call   1fa57d0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27d7945: test   al,al
    0x27d7947: jne    27d78f0
    0x27d7949: mov    rdi,r14
    0x27d794c: call   1fb88e8 <GameCore::Player::Governors::GetGovernorPoints() const@plt>
    0x27d7951: mov    DWORD PTR [r15+0x20],eax
    0x27d7955: mov    rdi,r14
    0x27d7958: call   1fb9320 <GameCore::Player::Governors::GetGovernorPointsSpent() const@plt>
    0x27d795d: mov    DWORD PTR [r15+0x24],eax
    0x27d7961: mov    rdi,r14
    0x27d7964: call   1e67980 <GameCore::Player::Governors::CanAppoint() const@plt>
    0x27d7969: mov    BYTE PTR [r15+0x2c],al
    0x27d796d: mov    rdi,r14
    0x27d7970: call   1f31c60 <GameCore::Player::Governors::CanPromote() const@plt>
    0x27d7975: mov    BYTE PTR [r15+0x2d],al
    0x27d7979: mov    rdi,r14
    0x27d797c: call   1ef9f70 <GameCore::Player::Governors::GetBaseTurnsUntilEstablished() const@plt>
    0x27d7981: mov    DWORD PTR [r15+0x28],eax
    0x27d7985: add    rsp,0x60
    0x27d7989: pop    rbx
    0x27d798a: pop    r12
    0x27d798c: pop    r13
    0x27d798e: pop    r14
    0x27d7990: pop    r15
    0x27d7992: ret
    0x27d7993: mov    rbx,rax
    0x27d7996: lea    rdi,[rsp+0x8]
    0x27d799b: call   1f25630 <GameCore::Cache::Governor::Instance::~Instance()@plt>
    0x27d79a0: mov    rdi,rbx
    0x27d79a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d7890";
}
// XP2 pending 0x27d7880
void GameCore::Cache::Player::Governors::Check(const GameCore::Player::Governors * pkGovernors, const GameCore::Cache::Player::Governors::Values & kValues) {
    /* XP2 assembly
    0x27d7880: ret
    */
    throw "TODO: reconstruct 0x27d7880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Governors::Values
// XP2 pending 0x27d8010
GameCore::Cache::Player::Governors::Values::Values() {
    /* XP2 assembly
    0x27d8010: jmp    1f6bca0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x27d8010";
}
// XP2 pending 0x27d8020
GameCore::Cache::Player::Governors::Values::~Values() {
    /* XP2 assembly
    0x27d8020: jmp    1f7eec0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27d8020";
}
// XP2 pending 0x27d8050
GameCore::Cache::Player::Governors::Values & GameCore::Cache::Player::Governors::Values::operator=(const GameCore::Cache::Player::Governors::Values &) {
    /* XP2 assembly
    0x27d8050: push   r14
    0x27d8052: push   rbx
    0x27d8053: push   rax
    0x27d8054: mov    r14,rsi
    0x27d8057: mov    rbx,rdi
    0x27d805a: call   1e65ff0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::operator=(eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator> const&)@plt>
    0x27d805f: mov    rax,QWORD PTR [r14+0x20]
    0x27d8063: mov    rcx,QWORD PTR [r14+0x26]
    0x27d8067: mov    QWORD PTR [rbx+0x20],rax
    0x27d806b: mov    QWORD PTR [rbx+0x26],rcx
    0x27d806f: mov    rax,rbx
    0x27d8072: add    rsp,0x8
    0x27d8076: pop    rbx
    0x27d8077: pop    r14
    0x27d8079: ret
    */
    throw "TODO: reconstruct 0x27d8050";
}
// XP2 pending 0x27d99a0
GameCore::Cache::Player::Governors::Values::Values(GameCore::Cache::Player::Governors::Values &&) {
    /* XP2 assembly
    0x27d99a0: push   r14
    0x27d99a2: push   rbx
    0x27d99a3: push   rax
    0x27d99a4: mov    rbx,rsi
    0x27d99a7: mov    r14,rdi
    0x27d99aa: call   1ecd520 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::vector(eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>&&)@plt>
    0x27d99af: mov    rax,QWORD PTR [rbx+0x20]
    0x27d99b3: mov    rcx,QWORD PTR [rbx+0x26]
    0x27d99b7: mov    QWORD PTR [r14+0x26],rcx
    0x27d99bb: mov    QWORD PTR [r14+0x20],rax
    0x27d99bf: add    rsp,0x8
    0x27d99c3: pop    rbx
    0x27d99c4: pop    r14
    0x27d99c6: ret
    */
    throw "TODO: reconstruct 0x27d99a0";
}
// XP2 pending 0x27da230
GameCore::Cache::Player::Governors::Values::Values(const GameCore::Cache::Player::Governors::Values &) {
    /* XP2 assembly
    0x27da230: push   r14
    0x27da232: push   rbx
    0x27da233: push   rax
    0x27da234: mov    rbx,rsi
    0x27da237: mov    r14,rdi
    0x27da23a: call   1effef0 <eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>::vector(eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator> const&)@plt>
    0x27da23f: mov    rax,QWORD PTR [rbx+0x20]
    0x27da243: mov    rcx,QWORD PTR [rbx+0x26]
    0x27da247: mov    QWORD PTR [r14+0x26],rcx
    0x27da24b: mov    QWORD PTR [r14+0x20],rax
    0x27da24f: add    rsp,0x8
    0x27da253: pop    rbx
    0x27da254: pop    r14
    0x27da256: ret
    */
    throw "TODO: reconstruct 0x27da230";
}
#endif // XP2 scaffold
