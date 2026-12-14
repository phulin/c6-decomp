
#if 0 // XP2 scaffold
// GameCore::Cache::Governor::Instance
// XP2 pending 0x27d80b0
GameCore::Cache::Governor::Instance::~Instance() {
    /* XP2 assembly
    0x27d80b0: push   rbx
    0x27d80b1: mov    rbx,rdi
    0x27d80b4: lea    rdi,[rbx+0x40]
    0x27d80b8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27d80bd: add    rbx,0x10
    0x27d80c1: mov    rdi,rbx
    0x27d80c4: pop    rbx
    0x27d80c5: jmp    1e90070 <GameCore::Governor::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27d80b0";
}
// XP2 pending 0x27d84e0
GameCore::Cache::Governor::Instance & GameCore::Cache::Governor::Instance::operator=(const GameCore::Cache::Governor::Instance &) {
    /* XP2 assembly
    0x27d84e0: push   r14
    0x27d84e2: push   rbx
    0x27d84e3: push   rax
    0x27d84e4: mov    rbx,rsi
    0x27d84e7: mov    r14,rdi
    0x27d84ea: mov    eax,DWORD PTR [rbx+0x8]
    0x27d84ed: mov    DWORD PTR [r14+0x8],eax
    0x27d84f1: mov    rax,QWORD PTR [rbx]
    0x27d84f4: mov    QWORD PTR [r14],rax
    0x27d84f7: lea    rdi,[r14+0x10]
    0x27d84fb: lea    rsi,[rbx+0x10]
    0x27d84ff: call   1efcda0 <GameCore::Governor::Reflection::Variants1::operator=(GameCore::Governor::Reflection::Variants1 const&)@plt>
    0x27d8504: lea    rdi,[r14+0x40]
    0x27d8508: add    rbx,0x40
    0x27d850c: mov    rsi,rbx
    0x27d850f: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27d8514: mov    rax,r14
    0x27d8517: add    rsp,0x8
    0x27d851b: pop    rbx
    0x27d851c: pop    r14
    0x27d851e: ret
    */
    throw "TODO: reconstruct 0x27d84e0";
}
// XP2 pending 0x27d8660
GameCore::Cache::Governor::Instance::Instance(const GameCore::Cache::Governor::Instance &) {
    /* XP2 assembly
    0x27d8660: push   r15
    0x27d8662: push   r14
    0x27d8664: push   rbx
    0x27d8665: mov    r15,rsi
    0x27d8668: mov    rbx,rdi
    0x27d866b: mov    eax,DWORD PTR [r15+0x8]
    0x27d866f: mov    DWORD PTR [rbx+0x8],eax
    0x27d8672: mov    rax,QWORD PTR [r15]
    0x27d8675: mov    QWORD PTR [rbx],rax
    0x27d8678: lea    r14,[rbx+0x10]
    0x27d867c: lea    rsi,[r15+0x10]
    0x27d8680: mov    rdi,r14
    0x27d8683: call   1eb98d0 <GameCore::Governor::Reflection::Variants1::Variants1(GameCore::Governor::Reflection::Variants1 const&)@plt>
    0x27d8688: add    rbx,0x40
    0x27d868c: add    r15,0x40
    0x27d8690: mov    rdi,rbx
    0x27d8693: mov    rsi,r15
    0x27d8696: call   1f1a6b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27d869b: pop    rbx
    0x27d869c: pop    r14
    0x27d869e: pop    r15
    0x27d86a0: ret
    0x27d86a1: mov    rbx,rax
    0x27d86a4: mov    rdi,r14
    0x27d86a7: call   1e90070 <GameCore::Governor::Reflection::Variants1::~Variants1()@plt>
    0x27d86ac: mov    rdi,rbx
    0x27d86af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d8660";
}
// XP2 pending 0x27d8850
GameCore::Cache::Governor::Instance::Instance(GameCore::Cache::Governor::Instance &&) {
    /* XP2 assembly
    0x27d8850: push   r15
    0x27d8852: push   r14
    0x27d8854: push   rbx
    0x27d8855: mov    r15,rsi
    0x27d8858: mov    rbx,rdi
    0x27d885b: mov    eax,DWORD PTR [r15+0x8]
    0x27d885f: mov    DWORD PTR [rbx+0x8],eax
    0x27d8862: mov    rax,QWORD PTR [r15]
    0x27d8865: mov    QWORD PTR [rbx],rax
    0x27d8868: lea    r14,[rbx+0x10]
    0x27d886c: lea    rsi,[r15+0x10]
    0x27d8870: mov    rdi,r14
    0x27d8873: call   1eee300 <GameCore::Governor::Reflection::Variants1::Variants1(GameCore::Governor::Reflection::Variants1&&)@plt>
    0x27d8878: add    rbx,0x40
    0x27d887c: add    r15,0x40
    0x27d8880: mov    rdi,rbx
    0x27d8883: mov    rsi,r15
    0x27d8886: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27d888b: pop    rbx
    0x27d888c: pop    r14
    0x27d888e: pop    r15
    0x27d8890: ret
    0x27d8891: mov    rbx,rax
    0x27d8894: mov    rdi,r14
    0x27d8897: call   1e90070 <GameCore::Governor::Reflection::Variants1::~Variants1()@plt>
    0x27d889c: mov    rdi,rbx
    0x27d889f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d8850";
}
// XP2 pending 0x27d8a00
GameCore::Cache::Governor::Instance & GameCore::Cache::Governor::Instance::operator=(GameCore::Cache::Governor::Instance &&) {
    /* XP2 assembly
    0x27d8a00: push   r14
    0x27d8a02: push   rbx
    0x27d8a03: push   rax
    0x27d8a04: mov    rbx,rsi
    0x27d8a07: mov    r14,rdi
    0x27d8a0a: mov    eax,DWORD PTR [rbx+0x8]
    0x27d8a0d: mov    DWORD PTR [r14+0x8],eax
    0x27d8a11: mov    rax,QWORD PTR [rbx]
    0x27d8a14: mov    QWORD PTR [r14],rax
    0x27d8a17: lea    rdi,[r14+0x10]
    0x27d8a1b: lea    rsi,[rbx+0x10]
    0x27d8a1f: call   1e031b0 <GameCore::Governor::Reflection::Variants1::operator=(GameCore::Governor::Reflection::Variants1&&)@plt>
    0x27d8a24: lea    rdi,[r14+0x40]
    0x27d8a28: add    rbx,0x40
    0x27d8a2c: mov    rsi,rbx
    0x27d8a2f: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27d8a34: mov    rax,r14
    0x27d8a37: add    rsp,0x8
    0x27d8a3b: pop    rbx
    0x27d8a3c: pop    r14
    0x27d8a3e: ret
    */
    throw "TODO: reconstruct 0x27d8a00";
}
// XP2 pending 0x276cc60
GameCore::Cache::Governor::Instance::Instance() {
    /* XP2 assembly
    0x276cc60: push   r14
    0x276cc62: push   rbx
    0x276cc63: push   rax
    0x276cc64: mov    rbx,rdi
    0x276cc67: lea    r14,[rbx+0x10]
    0x276cc6b: mov    rdi,r14
    0x276cc6e: call   1f29820 <GameCore::Governor::Reflection::Variants1::Variants1()@plt>
    0x276cc73: add    rbx,0x40
    0x276cc77: mov    rdi,rbx
    0x276cc7a: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x276cc7f: add    rsp,0x8
    0x276cc83: pop    rbx
    0x276cc84: pop    r14
    0x276cc86: ret
    0x276cc87: mov    rbx,rax
    0x276cc8a: mov    rdi,r14
    0x276cc8d: call   1e90070 <GameCore::Governor::Reflection::Variants1::~Variants1()@plt>
    0x276cc92: mov    rdi,rbx
    0x276cc95: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276cc60";
}
// XP2 pending 0x276cca0
void GameCore::Cache::Governor::Instance::Initialize(const GameCore::Governor::Instance * pkGovernor, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x276cca0: push   r14
    0x276cca2: push   rbx
    0x276cca3: push   rax
    0x276cca4: mov    r14,rsi
    0x276cca7: mov    rbx,rdi
    0x276ccaa: mov    rdi,r14
    0x276ccad: mov    rsi,rbx
    0x276ccb0: call   1f62290 <GameCore::Cache::Governor::Instance::Fill(GameCore::Governor::Instance const*, GameCore::Governor::Reflection::Constants1*)@plt>
    0x276ccb5: lea    rsi,[rbx+0x10]
    0x276ccb9: xor    edx,edx
    0x276ccbb: mov    rdi,r14
    0x276ccbe: call   1efb4a0 <GameCore::Cache::Governor::Instance::Fill(GameCore::Governor::Instance const*, GameCore::Governor::Reflection::Variants1*, bool)@plt>
    0x276ccc3: mov    rdi,rbx
    0x276ccc6: mov    rsi,r14
    0x276ccc9: add    rsp,0x8
    0x276cccd: pop    rbx
    0x276ccce: pop    r14
    0x276ccd0: jmp    1e3e4b0 <GameCore::Cache::Governor::Instance::FillPromotions(GameCore::Governor::Instance const*)@plt>
    */
    throw "TODO: reconstruct 0x276cca0";
}
// XP2 pending 0x276cee0
void GameCore::Cache::Governor::Instance::Update(const GameCore::Governor::Instance * pkGovernor, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x276cee0: push   r15
    0x276cee2: push   r14
    0x276cee4: push   rbx
    0x276cee5: sub    rsp,0x40
    0x276cee9: mov    rbx,rsi
    0x276ceec: mov    r14,rdi
    0x276ceef: test   ecx,ecx
    0x276cef1: je     276cf3d
    0x276cef3: mov    DWORD PTR [rsp+0x8],0x0
    0x276cefb: mov    QWORD PTR [rsp],0x0
    0x276cf03: lea    r15,[rsp+0x10]
    0x276cf08: mov    rdi,r15
    0x276cf0b: call   1f29820 <GameCore::Governor::Reflection::Variants1::Variants1()@plt>
    0x276cf10: mov    rsi,rsp
    0x276cf13: mov    rdi,rbx
    0x276cf16: call   1f62290 <GameCore::Cache::Governor::Instance::Fill(GameCore::Governor::Instance const*, GameCore::Governor::Reflection::Constants1*)@plt>
    0x276cf1b: xor    edx,edx
    0x276cf1d: mov    rdi,rbx
    0x276cf20: mov    rsi,r15
    0x276cf23: call   1efb4a0 <GameCore::Cache::Governor::Instance::Fill(GameCore::Governor::Instance const*, GameCore::Governor::Reflection::Variants1*, bool)@plt>
    0x276cf28: mov    rdi,r14
    0x276cf2b: mov    rsi,rbx
    0x276cf2e: call   1e3e4b0 <GameCore::Cache::Governor::Instance::FillPromotions(GameCore::Governor::Instance const*)@plt>
    0x276cf33: lea    rdi,[rsp+0x10]
    0x276cf38: call   1e90070 <GameCore::Governor::Reflection::Variants1::~Variants1()@plt>
    0x276cf3d: mov    rdi,rbx
    0x276cf40: mov    rsi,r14
    0x276cf43: call   1f62290 <GameCore::Cache::Governor::Instance::Fill(GameCore::Governor::Instance const*, GameCore::Governor::Reflection::Constants1*)@plt>
    0x276cf48: lea    rsi,[r14+0x10]
    0x276cf4c: xor    edx,edx
    0x276cf4e: mov    rdi,rbx
    0x276cf51: call   1efb4a0 <GameCore::Cache::Governor::Instance::Fill(GameCore::Governor::Instance const*, GameCore::Governor::Reflection::Variants1*, bool)@plt>
    0x276cf56: mov    rdi,r14
    0x276cf59: mov    rsi,rbx
    0x276cf5c: call   1e3e4b0 <GameCore::Cache::Governor::Instance::FillPromotions(GameCore::Governor::Instance const*)@plt>
    0x276cf61: add    rsp,0x40
    0x276cf65: pop    rbx
    0x276cf66: pop    r14
    0x276cf68: pop    r15
    0x276cf6a: ret
    0x276cf6b: mov    rbx,rax
    0x276cf6e: lea    rdi,[rsp+0x10]
    0x276cf73: call   1e90070 <GameCore::Governor::Reflection::Variants1::~Variants1()@plt>
    0x276cf78: mov    rdi,rbx
    0x276cf7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276cee0";
}
// XP2 pending 0x27974f0
int GameCore::Cache::Governor::Instance::GetID() const {
    /* XP2 assembly
    0x27974f0: mov    eax,DWORD PTR [rdi+0x10]
    0x27974f3: ret
    */
    throw "TODO: reconstruct 0x27974f0";
}
// XP2 pending 0x2797460
GameCore::Player::GovernorID GameCore::Cache::Governor::Instance::GetComponentID() const {
    /* XP2 assembly
    0x2797460: push   rbx
    0x2797461: mov    rbx,rdi
    0x2797464: mov    edx,DWORD PTR [rsi+0x10]
    0x2797467: mov    esi,DWORD PTR [rsi+0x28]
    0x279746a: call   1e2d5d0 <GameCore::Player::GovernorID::GovernorID(GameCore::PlayerTypes, unsigned int)@plt>
    0x279746f: mov    rax,rbx
    0x2797472: pop    rbx
    0x2797473: ret
    */
    throw "TODO: reconstruct 0x2797460";
}
// XP2 pending 0x2797610
GameCore::GovernorTypes GameCore::Cache::Governor::Instance::GetType() const {
    /* XP2 assembly
    0x2797610: mov    eax,DWORD PTR [rdi+0x14]
    0x2797613: ret
    */
    throw "TODO: reconstruct 0x2797610";
}
// XP2 pending 0x27975b0
const char * GameCore::Cache::Governor::Instance::GetName() const {
    /* XP2 assembly
    0x27975b0: add    rdi,0x18
    0x27975b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x27975b0";
}
// XP2 pending 0x276cf80
GameCore::Cache::City::Instance * GameCore::Cache::Governor::Instance::GetAssignedCity() const {
    /* XP2 assembly
    0x276cf80: push   r14
    0x276cf82: push   rbx
    0x276cf83: push   rax
    0x276cf84: mov    rbx,rdi
    0x276cf87: add    rbx,0x20
    0x276cf8b: mov    rdi,rbx
    0x276cf8e: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x276cf93: cmp    eax,0xffffffff
    0x276cf96: je     276cfd6
    0x276cf98: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x276cf9d: mov    r14,rax
    0x276cfa0: mov    rdi,rbx
    0x276cfa3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x276cfa8: mov    rdi,r14
    0x276cfab: mov    esi,eax
    0x276cfad: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x276cfb2: mov    rdi,rax
    0x276cfb5: call   1e060e0 <GameCore::Cache::Player::Instance::GetCities() const@plt>
    0x276cfba: mov    r14,rax
    0x276cfbd: mov    rdi,rbx
    0x276cfc0: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x276cfc5: mov    rdi,r14
    0x276cfc8: mov    esi,eax
    0x276cfca: add    rsp,0x8
    0x276cfce: pop    rbx
    0x276cfcf: pop    r14
    0x276cfd1: jmp    1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x276cfd6: xor    eax,eax
    0x276cfd8: add    rsp,0x8
    0x276cfdc: pop    rbx
    0x276cfdd: pop    r14
    0x276cfdf: ret
    */
    throw "TODO: reconstruct 0x276cf80";
}
// XP2 pending 0x27d8110
const GameCore::Player::CityID GameCore::Cache::Governor::Instance::GetAssignedCityID() const {
    /* XP2 assembly
    0x27d8110: push   rbx
    0x27d8111: mov    rbx,rdi
    0x27d8114: add    rsi,0x20
    0x27d8118: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27d811d: mov    rax,rbx
    0x27d8120: pop    rbx
    0x27d8121: ret
    */
    throw "TODO: reconstruct 0x27d8110";
}
// XP2 pending 0x2797550
GameCore::PlayerTypes GameCore::Cache::Governor::Instance::GetOwner() const {
    /* XP2 assembly
    0x2797550: mov    eax,DWORD PTR [rdi+0x28]
    0x2797553: ret
    */
    throw "TODO: reconstruct 0x2797550";
}
// XP2 pending 0x2797630
int GameCore::Cache::Governor::Instance::GetTurnsOnSite() const {
    /* XP2 assembly
    0x2797630: mov    eax,DWORD PTR [rdi+0x2c]
    0x2797633: ret
    */
    throw "TODO: reconstruct 0x2797630";
}
// XP2 pending 0x2797640
int GameCore::Cache::Governor::Instance::GetIdentityPressure() const {
    /* XP2 assembly
    0x2797640: mov    eax,DWORD PTR [rdi+0x30]
    0x2797643: ret
    */
    throw "TODO: reconstruct 0x2797640";
}
// XP2 pending 0x27976a0
bool GameCore::Cache::Governor::Instance::IsEstablished() const {
    /* XP2 assembly
    0x27976a0: mov    al,BYTE PTR [rdi+0x34]
    0x27976a3: ret
    */
    throw "TODO: reconstruct 0x27976a0";
}
// XP2 pending 0x27976c0
int GameCore::Cache::Governor::Instance::GetTurnsToEstablish() const {
    /* XP2 assembly
    0x27976c0: mov    eax,DWORD PTR [rdi+0x38]
    0x27976c3: ret
    */
    throw "TODO: reconstruct 0x27976c0";
}
// XP2 pending 0x27976b0
bool GameCore::Cache::Governor::Instance::IsGovernCityState() const {
    /* XP2 assembly
    0x27976b0: mov    al,BYTE PTR [rdi+0x35]
    0x27976b3: ret
    */
    throw "TODO: reconstruct 0x27976b0";
}
// XP2 pending 0x2813050
bool GameCore::Cache::Governor::Instance::CanAssignToMajorCiv() const {
    /* XP2 assembly
    0x2813050: mov    al,BYTE PTR [rdi+0x36]
    0x2813053: ret
    */
    throw "TODO: reconstruct 0x2813050";
}
// XP2 pending 0x276cfe0
bool GameCore::Cache::Governor::Instance::HasPromotion(GameCore::HashID ePromotionHash) const {
    /* XP2 assembly
    0x276cfe0: push   rbp
    0x276cfe1: push   rbx
    0x276cfe2: push   rax
    0x276cfe3: mov    rbx,rdi
    0x276cfe6: mov    edi,esi
    0x276cfe8: call   1e1bff0 <GameCore::GovernorPromotionTypes GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(GameCore::HashID)@plt>
    0x276cfed: mov    ebp,eax
    0x276cfef: add    rbx,0x40
    0x276cff3: mov    rdi,rbx
    0x276cff6: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276cffb: cmp    ebp,eax
    0x276cffd: jae    276d012
    0x276cfff: movsxd rsi,ebp
    0x276d002: mov    rdi,rbx
    0x276d005: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d00a: cmp    BYTE PTR [rax],0x0
    0x276d00d: setne  al
    0x276d010: jmp    276d014
    0x276d012: xor    eax,eax
    0x276d014: add    rsp,0x8
    0x276d018: pop    rbx
    0x276d019: pop    rbp
    0x276d01a: ret
    */
    throw "TODO: reconstruct 0x276cfe0";
}
// XP2 pending 0x27976d0
int GameCore::Cache::Governor::Instance::GetNeutralizedTurns() const {
    /* XP2 assembly
    0x27976d0: mov    eax,DWORD PTR [rdi+0x3c]
    0x27976d3: ret
    */
    throw "TODO: reconstruct 0x27976d0";
}
// XP2 pending 0x276cce0
void GameCore::Cache::Governor::Instance::Fill(const GameCore::Governor::Instance * pkGovernor, GameCore::Governor::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x276cce0: push   r14
    0x276cce2: push   rbx
    0x276cce3: push   rax
    0x276cce4: mov    r14,rsi
    0x276cce7: mov    rbx,rdi
    0x276ccea: call   1ee8530 <GameCore::Governor::Instance::GetID() const@plt>
    0x276ccef: mov    DWORD PTR [r14],eax
    0x276ccf2: mov    rdi,rbx
    0x276ccf5: call   1e70920 <GameCore::Governor::Instance::GetType() const@plt>
    0x276ccfa: mov    DWORD PTR [r14+0x4],eax
    0x276ccfe: mov    rdi,rbx
    0x276cd01: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x276cd06: mov    DWORD PTR [r14+0x8],eax
    0x276cd0a: add    rsp,0x8
    0x276cd0e: pop    rbx
    0x276cd0f: pop    r14
    0x276cd11: ret
    */
    throw "TODO: reconstruct 0x276cce0";
}
// XP2 pending 0x276cd20
void GameCore::Cache::Governor::Instance::Fill(const GameCore::Governor::Instance * pkGovernor, GameCore::Governor::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x276cd20: push   r15
    0x276cd22: push   r14
    0x276cd24: push   rbx
    0x276cd25: sub    rsp,0x20
    0x276cd29: mov    r14,rsi
    0x276cd2c: mov    rbx,rdi
    0x276cd2f: call   1ee8530 <GameCore::Governor::Instance::GetID() const@plt>
    0x276cd34: mov    DWORD PTR [r14],eax
    0x276cd37: mov    rdi,rbx
    0x276cd3a: call   1e70920 <GameCore::Governor::Instance::GetType() const@plt>
    0x276cd3f: mov    DWORD PTR [r14+0x4],eax
    0x276cd43: lea    r15,[rsp+0x10]
    0x276cd48: mov    rdi,r15
    0x276cd4b: mov    rsi,rbx
    0x276cd4e: call   1f3e150 <GameCore::Governor::Instance::GetName() const@plt>
    0x276cd53: lea    rdi,[r14+0x8]
    0x276cd57: mov    rsi,r15
    0x276cd5a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x276cd5f: lea    rdi,[rsp+0x10]
    0x276cd64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276cd69: lea    r15,[rsp+0x10]
    0x276cd6e: mov    rdi,r15
    0x276cd71: mov    rsi,rbx
    0x276cd74: call   1e86410 <GameCore::Governor::Instance::GetAssignedCityID() const@plt>
    0x276cd79: lea    rdi,[r14+0x10]
    0x276cd7d: mov    rsi,r15
    0x276cd80: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x276cd85: mov    rdi,rbx
    0x276cd88: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x276cd8d: mov    DWORD PTR [r14+0x18],eax
    0x276cd91: lea    r15,[rsp+0x18]
    0x276cd96: mov    rdi,r15
    0x276cd99: mov    rsi,rbx
    0x276cd9c: call   1e86410 <GameCore::Governor::Instance::GetAssignedCityID() const@plt>
    0x276cda1: mov    rdi,rbx
    0x276cda4: mov    rsi,r15
    0x276cda7: call   1ed1600 <GameCore::Governor::Instance::GetTurnsOnSite(GameCore::Player::CityID) const@plt>
    0x276cdac: mov    DWORD PTR [r14+0x1c],eax
    0x276cdb0: mov    rdi,rbx
    0x276cdb3: call   1f39630 <GameCore::Governor::Instance::GetIdentityPressure() const@plt>
    0x276cdb8: mov    DWORD PTR [r14+0x20],eax
    0x276cdbc: mov    rdi,rbx
    0x276cdbf: call   1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x276cdc4: mov    BYTE PTR [r14+0x24],al
    0x276cdc8: mov    rdi,rbx
    0x276cdcb: call   1f691a0 <GameCore::Governor::Instance::IsGovernCityState() const@plt>
    0x276cdd0: mov    BYTE PTR [r14+0x25],al
    0x276cdd4: mov    rdi,rbx
    0x276cdd7: call   1f19350 <GameCore::Governor::Instance::CanAssignToMajorCiv() const@plt>
    0x276cddc: mov    BYTE PTR [r14+0x26],al
    0x276cde0: mov    rdi,rbx
    0x276cde3: call   1f48530 <GameCore::Governor::Instance::GetNeutralizedTurns() const@plt>
    0x276cde8: mov    DWORD PTR [r14+0x2c],eax
    0x276cdec: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x276cdf1: mov    r15,rax
    0x276cdf4: mov    rdi,rbx
    0x276cdf7: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x276cdfc: mov    rdi,r15
    0x276cdff: mov    esi,eax
    0x276ce01: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x276ce06: mov    rdi,rax
    0x276ce09: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x276ce0e: mov    r15,rax
    0x276ce11: mov    rdi,rbx
    0x276ce14: call   1ec3ac0 <GameCore::Governor::Instance::GetDefinition() const@plt>
    0x276ce19: mov    rdi,rax
    0x276ce1c: call   1ea1290 <GameCore::Definition::Governor::GetTypeHash() const@plt>
    0x276ce21: lea    rdi,[rsp+0x8]
    0x276ce26: mov    esi,eax
    0x276ce28: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x276ce2d: mov    esi,DWORD PTR [rsp+0x8]
    0x276ce31: mov    rdi,r15
    0x276ce34: call   1e711d0 <GameCore::Player::Governors::GetTurnsToEstablish(GameCore::HashID) const@plt>
    0x276ce39: mov    DWORD PTR [r14+0x28],eax
    0x276ce3d: add    rsp,0x20
    0x276ce41: pop    rbx
    0x276ce42: pop    r14
    0x276ce44: pop    r15
    0x276ce46: ret
    0x276ce47: mov    rbx,rax
    0x276ce4a: lea    rdi,[rsp+0x10]
    0x276ce4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276ce54: mov    rdi,rbx
    0x276ce57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276cd20";
}
// XP2 pending 0x276ce60
void GameCore::Cache::Governor::Instance::FillPromotions(const GameCore::Governor::Instance * pkGovernor) {
    /* XP2 assembly
    0x276ce60: push   rbp
    0x276ce61: push   r15
    0x276ce63: push   r14
    0x276ce65: push   rbx
    0x276ce66: push   rax
    0x276ce67: mov    r14,rsi
    0x276ce6a: mov    r15,rdi
    0x276ce6d: add    r15,0x40
    0x276ce71: mov    esi,DWORD PTR [r14+0x80]
    0x276ce78: mov    rdi,r15
    0x276ce7b: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x276ce80: mov    rdi,r15
    0x276ce83: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276ce88: test   eax,eax
    0x276ce8a: je     276cecf
    0x276ce8c: add    r14,0x68
    0x276ce90: xor    ebx,ebx
    0x276ce92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x276cea0: mov    rdi,r14
    0x276cea3: mov    rsi,rbx
    0x276cea6: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276ceab: movzx  ebp,BYTE PTR [rax]
    0x276ceae: mov    rdi,r15
    0x276ceb1: mov    rsi,rbx
    0x276ceb4: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x276ceb9: mov    BYTE PTR [rax],bpl
    0x276cebc: add    rbx,0x1
    0x276cec0: mov    rdi,r15
    0x276cec3: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276cec8: mov    eax,eax
    0x276ceca: cmp    rbx,rax
    0x276cecd: jb     276cea0
    0x276cecf: add    rsp,0x8
    0x276ced3: pop    rbx
    0x276ced4: pop    r14
    0x276ced6: pop    r15
    0x276ced8: pop    rbp
    0x276ced9: ret
    */
    throw "TODO: reconstruct 0x276ce60";
}
#endif // XP2 scaffold
