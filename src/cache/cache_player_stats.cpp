
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Stats
// XP2 pending 0x27ea470
GameCore::Cache::Player::Stats::Stats(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27ea470: mov    QWORD PTR [rdi],rsi
    0x27ea473: add    rdi,0x8
    0x27ea477: jmp    1f41e30 <GameCore::PlayerStats::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27ea470";
}
// XP2 pending 0x27ea480
GameCore::Cache::Player::Stats::~Stats() {
    /* XP2 assembly
    0x27ea480: add    rdi,0x8
    0x27ea484: jmp    1fab990 <GameCore::PlayerStats::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27ea480";
}
// XP2 pending 0x27ea490
void GameCore::Cache::Player::Stats::Initialize(const GameCore::Player::Stats * pkStats, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27ea490: xor    edx,edx
    0x27ea492: xor    ecx,ecx
    0x27ea494: jmp    1f25690 <GameCore::Cache::Player::Stats::Update(GameCore::Player::Stats const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27ea490";
}
// XP2 pending 0x27ea510
void GameCore::Cache::Player::Stats::Uninitialize() {
    /* XP2 assembly
    0x27ea510: ret
    */
    throw "TODO: reconstruct 0x27ea510";
}
// XP2 pending 0x27ea4a0
void GameCore::Cache::Player::Stats::Update(const GameCore::Player::Stats * pkStats, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27ea4a0: push   r15
    0x27ea4a2: push   r14
    0x27ea4a4: push   rbx
    0x27ea4a5: sub    rsp,0x90
    0x27ea4ac: mov    r14,rsi
    0x27ea4af: mov    rbx,rdi
    0x27ea4b2: test   ecx,ecx
    0x27ea4b4: je     27ea4d4
    0x27ea4b6: mov    r15,rsp
    0x27ea4b9: mov    rdi,r15
    0x27ea4bc: call   1f41e30 <GameCore::PlayerStats::Reflection::Variants1::Variants1()@plt>
    0x27ea4c1: mov    rdi,r14
    0x27ea4c4: mov    rsi,r15
    0x27ea4c7: call   1e35620 <GameCore::Cache::Player::Stats::Fill(GameCore::Player::Stats const*, GameCore::PlayerStats::Reflection::Variants1*)@plt>
    0x27ea4cc: mov    rdi,rsp
    0x27ea4cf: call   1fab990 <GameCore::PlayerStats::Reflection::Variants1::~Variants1()@plt>
    0x27ea4d4: add    rbx,0x8
    0x27ea4d8: mov    rdi,r14
    0x27ea4db: mov    rsi,rbx
    0x27ea4de: call   1e35620 <GameCore::Cache::Player::Stats::Fill(GameCore::Player::Stats const*, GameCore::PlayerStats::Reflection::Variants1*)@plt>
    0x27ea4e3: add    rsp,0x90
    0x27ea4ea: pop    rbx
    0x27ea4eb: pop    r14
    0x27ea4ed: pop    r15
    0x27ea4ef: ret
    0x27ea4f0: mov    rbx,rax
    0x27ea4f3: mov    rdi,rsp
    0x27ea4f6: call   1fab990 <GameCore::PlayerStats::Reflection::Variants1::~Variants1()@plt>
    0x27ea4fb: mov    rdi,rbx
    0x27ea4fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ea4a0";
}
// XP2 pending 0x27ea620
void GameCore::Cache::Player::Stats::Update(const GameCore::Cache::PlayerStats::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27ea620: add    rsi,0x8
    0x27ea624: add    rdi,0x8
    0x27ea628: jmp    1eb0b00 <GameCore::PlayerStats::Reflection::Variants1::operator=(GameCore::PlayerStats::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27ea620";
}
// XP2 pending 0x27ea630
int GameCore::Cache::Player::Stats::GetNumTechsResearched() const {
    /* XP2 assembly
    0x27ea630: mov    eax,DWORD PTR [rdi+0x20]
    0x27ea633: ret
    */
    throw "TODO: reconstruct 0x27ea630";
}
// XP2 pending 0x27ea640
int GameCore::Cache::Player::Stats::GetNumCivicsCompleted() const {
    /* XP2 assembly
    0x27ea640: mov    eax,DWORD PTR [rdi+0x24]
    0x27ea643: ret
    */
    throw "TODO: reconstruct 0x27ea640";
}
// XP2 pending 0x27ea650
int GameCore::Cache::Player::Stats::GetMilitaryStrength() const {
    /* XP2 assembly
    0x27ea650: mov    eax,DWORD PTR [rdi+0x28]
    0x27ea653: ret
    */
    throw "TODO: reconstruct 0x27ea650";
}
// XP2 pending 0x27ea660
int GameCore::Cache::Player::Stats::GetMilitaryStrengthWithoutTreasury() const {
    /* XP2 assembly
    0x27ea660: mov    eax,DWORD PTR [rdi+0x2c]
    0x27ea663: ret
    */
    throw "TODO: reconstruct 0x27ea660";
}
// XP2 pending 0x27ea670
bool GameCore::Cache::Player::Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x27ea670: push   rbx
    0x27ea671: mov    ebx,esi
    0x27ea673: cmp    ebx,0x3f
    0x27ea676: ja     27ea69a
    0x27ea678: mov    rdi,QWORD PTR [rdi]
    0x27ea67b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ea680: mov    edi,eax
    0x27ea682: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ea687: mov    rdi,rax
    0x27ea68a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27ea68f: mov    rdi,rax
    0x27ea692: mov    esi,ebx
    0x27ea694: pop    rbx
    0x27ea695: jmp    1ef40b0 <GameCore::Player::Stats::GetHasRevivedPlayer(GameCore::PlayerTypes) const@plt>
    0x27ea69a: xor    eax,eax
    0x27ea69c: pop    rbx
    0x27ea69d: ret
    */
    throw "TODO: reconstruct 0x27ea670";
}
// XP2 pending 0x27ea6a0
int GameCore::Cache::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x27ea6a0: push   rbp
    0x27ea6a1: push   rbx
    0x27ea6a2: push   rax
    0x27ea6a3: mov    ebp,esi
    0x27ea6a5: mov    rbx,rdi
    0x27ea6a8: add    rbx,0x8
    0x27ea6ac: mov    rdi,rbx
    0x27ea6af: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ea6b4: mov    ecx,eax
    0x27ea6b6: xor    eax,eax
    0x27ea6b8: cmp    ecx,ebp
    0x27ea6ba: jbe    27ea6c9
    0x27ea6bc: movsxd rsi,ebp
    0x27ea6bf: mov    rdi,rbx
    0x27ea6c2: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ea6c7: mov    eax,DWORD PTR [rax]
    0x27ea6c9: add    rsp,0x8
    0x27ea6cd: pop    rbx
    0x27ea6ce: pop    rbp
    0x27ea6cf: ret
    */
    throw "TODO: reconstruct 0x27ea6a0";
}
// XP2 pending 0x27ea6d0
int GameCore::Cache::Player::Stats::GetNumCitiesFollowingReligion() const {
    /* XP2 assembly
    0x27ea6d0: mov    eax,DWORD PTR [rdi+0x30]
    0x27ea6d3: ret
    */
    throw "TODO: reconstruct 0x27ea6d0";
}
// XP2 pending 0x27ea6e0
GameCore::FixedPoint GameCore::Cache::Player::Stats::GetTourism() const {
    /* XP2 assembly
    0x27ea6e0: push   rbx
    0x27ea6e1: mov    rbx,rdi
    0x27ea6e4: add    rsi,0x38
    0x27ea6e8: call   1f54110 <GameAttribute::Value() const@plt>
    0x27ea6ed: mov    rax,rbx
    0x27ea6f0: pop    rbx
    0x27ea6f1: ret
    */
    throw "TODO: reconstruct 0x27ea6e0";
}
// XP2 pending 0x27ea700
std::__1::string GameCore::Cache::Player::Stats::GetTourismToolTip() const {
    /* XP2 assembly
    0x27ea700: push   rbx
    0x27ea701: mov    rbx,rdi
    0x27ea704: add    rsi,0x38
    0x27ea708: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ea70d: mov    rax,rbx
    0x27ea710: pop    rbx
    0x27ea711: ret
    */
    throw "TODO: reconstruct 0x27ea700";
}
// XP2 pending 0x27ea720
int GameCore::Cache::Player::Stats::GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x27ea720: push   rbx
    0x27ea721: mov    ebx,esi
    0x27ea723: mov    rdi,QWORD PTR [rdi]
    0x27ea726: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ea72b: mov    edi,eax
    0x27ea72d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ea732: mov    rdi,rax
    0x27ea735: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27ea73a: mov    rdi,rax
    0x27ea73d: mov    esi,ebx
    0x27ea73f: pop    rbx
    0x27ea740: jmp    1f36690 <GameCore::Player::Stats::GetNumBuildingsOfType(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ea720";
}
// XP2 pending 0x27ea750
const TrackedValue & GameCore::Cache::Player::Stats::GetDiplomaticVictoryPoints() const {
    /* XP2 assembly
    0x27ea750: push   rax
    0x27ea751: mov    rdi,QWORD PTR [rdi]
    0x27ea754: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ea759: mov    edi,eax
    0x27ea75b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ea760: mov    rdi,rax
    0x27ea763: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27ea768: mov    rdi,rax
    0x27ea76b: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x27ea770: pop    rcx
    0x27ea771: ret
    */
    throw "TODO: reconstruct 0x27ea750";
}
// XP2 pending 0x27ea780
GameCore::FixedPoint GameCore::Cache::Player::Stats::GetScienceVictoryPoints() const {
    /* XP2 assembly
    0x27ea780: push   rbx
    0x27ea781: mov    rbx,rdi
    0x27ea784: mov    rdi,QWORD PTR [rsi]
    0x27ea787: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ea78c: mov    edi,eax
    0x27ea78e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ea793: mov    rdi,rax
    0x27ea796: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27ea79b: mov    rdi,rbx
    0x27ea79e: mov    rsi,rax
    0x27ea7a1: call   1e01440 <GameCore::Player::Stats::GetScienceVictoryPoints() const@plt>
    0x27ea7a6: mov    rax,rbx
    0x27ea7a9: pop    rbx
    0x27ea7aa: ret
    */
    throw "TODO: reconstruct 0x27ea780";
}
// XP2 pending 0x27ea7b0
GameCore::FixedPoint GameCore::Cache::Player::Stats::GetScienceVictoryPointsPerTurn() const {
    /* XP2 assembly
    0x27ea7b0: push   rbx
    0x27ea7b1: mov    rbx,rdi
    0x27ea7b4: mov    rdi,QWORD PTR [rsi]
    0x27ea7b7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ea7bc: mov    edi,eax
    0x27ea7be: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ea7c3: mov    rdi,rax
    0x27ea7c6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27ea7cb: mov    rdi,rbx
    0x27ea7ce: mov    rsi,rax
    0x27ea7d1: call   1f009b0 <GameCore::Player::Stats::GetScienceVictoryPointsPerTurn() const@plt>
    0x27ea7d6: mov    rax,rbx
    0x27ea7d9: pop    rbx
    0x27ea7da: ret
    */
    throw "TODO: reconstruct 0x27ea7b0";
}
// XP2 pending 0x27ea7e0
GameCore::FixedPoint GameCore::Cache::Player::Stats::GetScienceVictoryPointsTotalNeeded() const {
    /* XP2 assembly
    0x27ea7e0: push   rbx
    0x27ea7e1: mov    rbx,rdi
    0x27ea7e4: mov    rdi,QWORD PTR [rsi]
    0x27ea7e7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ea7ec: mov    edi,eax
    0x27ea7ee: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ea7f3: mov    rdi,rax
    0x27ea7f6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27ea7fb: mov    rdi,rbx
    0x27ea7fe: mov    rsi,rax
    0x27ea801: call   1e1c6a0 <GameCore::Player::Stats::GetScienceVictoryPointsTotalNeeded() const@plt>
    0x27ea806: mov    rax,rbx
    0x27ea809: pop    rbx
    0x27ea80a: ret
    */
    throw "TODO: reconstruct 0x27ea7e0";
}
// XP2 pending 0x27ea520
void GameCore::Cache::Player::Stats::Fill(const GameCore::Player::Stats * pkStats, GameCore::PlayerStats::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27ea520: push   rbp
    0x27ea521: push   r15
    0x27ea523: push   r14
    0x27ea525: push   r12
    0x27ea527: push   rbx
    0x27ea528: sub    rsp,0x60
    0x27ea52c: mov    r15,rsi
    0x27ea52f: mov    r14,rdi
    0x27ea532: lea    rdi,[r14+0x3a0]
    0x27ea539: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x27ea53e: mov    ebx,eax
    0x27ea540: mov    DWORD PTR [rsp],0x0
    0x27ea547: mov    rdx,rsp
    0x27ea54a: mov    rdi,r15
    0x27ea54d: mov    esi,ebx
    0x27ea54f: call   1f88220 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, int const&)@plt>
    0x27ea554: test   ebx,ebx
    0x27ea556: jle    27ea582
    0x27ea558: mov    r12d,ebx
    0x27ea55b: xor    ebx,ebx
    0x27ea55d: nop    DWORD PTR [rax]
    0x27ea560: mov    rdi,r14
    0x27ea563: mov    esi,ebx
    0x27ea565: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x27ea56a: mov    ebp,eax
    0x27ea56c: mov    rdi,r15
    0x27ea56f: mov    rsi,rbx
    0x27ea572: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ea577: mov    DWORD PTR [rax],ebp
    0x27ea579: add    rbx,0x1
    0x27ea57d: cmp    r12,rbx
    0x27ea580: jne    27ea560
    0x27ea582: mov    rdi,r14
    0x27ea585: call   1f0d930 <GameCore::Player::Stats::GetNumTechsResearched() const@plt>
    0x27ea58a: mov    DWORD PTR [r15+0x18],eax
    0x27ea58e: mov    rdi,r14
    0x27ea591: call   1f82050 <GameCore::Player::Stats::GetNumCivicsCompleted() const@plt>
    0x27ea596: mov    DWORD PTR [r15+0x1c],eax
    0x27ea59a: mov    esi,0xffffffff
    0x27ea59f: mov    edx,0x1
    0x27ea5a4: mov    rdi,r14
    0x27ea5a7: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x27ea5ac: mov    DWORD PTR [r15+0x20],eax
    0x27ea5b0: mov    esi,0xffffffff
    0x27ea5b5: xor    edx,edx
    0x27ea5b7: mov    rdi,r14
    0x27ea5ba: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x27ea5bf: mov    DWORD PTR [r15+0x24],eax
    0x27ea5c3: mov    esi,0x1
    0x27ea5c8: mov    rdi,r14
    0x27ea5cb: call   1fa3f50 <GameCore::Player::Stats::GetNumCitiesFollowingReligion(bool) const@plt>
    0x27ea5d0: mov    DWORD PTR [r15+0x28],eax
    0x27ea5d4: mov    rbx,rsp
    0x27ea5d7: mov    edx,0x1
    0x27ea5dc: mov    rdi,rbx
    0x27ea5df: mov    rsi,r14
    0x27ea5e2: call   1f8a450 <GameCore::Player::Stats::CalculateTourism(bool) const@plt>
    0x27ea5e7: add    r15,0x30
    0x27ea5eb: mov    rdi,r15
    0x27ea5ee: mov    rsi,rbx
    0x27ea5f1: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27ea5f6: mov    rdi,rsp
    0x27ea5f9: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ea5fe: add    rsp,0x60
    0x27ea602: pop    rbx
    0x27ea603: pop    r12
    0x27ea605: pop    r14
    0x27ea607: pop    r15
    0x27ea609: pop    rbp
    0x27ea60a: ret
    0x27ea60b: mov    rbx,rax
    0x27ea60e: mov    rdi,rsp
    0x27ea611: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ea616: mov    rdi,rbx
    0x27ea619: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ea520";
}
#endif // XP2 scaffold
