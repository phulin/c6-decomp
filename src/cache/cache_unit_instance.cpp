
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Instance
// XP2 pending 0x27f45b0
GameCore::Cache::Unit::Instance::~Instance() {
    /* XP2 assembly
    0x27f45b0: push   rbx
    0x27f45b1: mov    rbx,rdi
    0x27f45b4: lea    rdi,[rbx+0x198]
    0x27f45bb: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27f45c0: lea    rdi,[rbx+0xe0]
    0x27f45c7: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x27f45cc: lea    rdi,[rbx+0xb0]
    0x27f45d3: call   1eec420 <GameCore::Cache::Unit::Ability::~Ability()@plt>
    0x27f45d8: lea    rdi,[rbx+0x58]
    0x27f45dc: call   1ec1b60 <GameCore::Cache::Unit::GreatPerson::~GreatPerson()@plt>
    0x27f45e1: add    rbx,0x20
    0x27f45e5: mov    rdi,rbx
    0x27f45e8: pop    rbx
    0x27f45e9: jmp    1e3fc50 <GameCore::Cache::Unit::Experience::~Experience()@plt>
    */
    throw "TODO: reconstruct 0x27f45b0";
}
// XP2 pending 0x2804f10
GameCore::Cache::Unit::Instance::Instance() {
    /* XP2 assembly
    0x2804f10: push   r15
    0x2804f12: push   r14
    0x2804f14: push   r13
    0x2804f16: push   r12
    0x2804f18: push   rbx
    0x2804f19: mov    rbx,rdi
    0x2804f1c: mov    rsi,rbx
    0x2804f1f: call   1f5d7e0 <GameCore::Cache::Unit::Archaeology::Archaeology(GameCore::Cache::Unit::Instance*)@plt>
    0x2804f24: lea    r14,[rbx+0x20]
    0x2804f28: mov    rdi,r14
    0x2804f2b: mov    rsi,rbx
    0x2804f2e: call   1f4a9a0 <GameCore::Cache::Unit::Experience::Experience(GameCore::Cache::Unit::Instance*)@plt>
    0x2804f33: lea    r15,[rbx+0x58]
    0x2804f37: mov    rdi,r15
    0x2804f3a: mov    rsi,rbx
    0x2804f3d: call   1e38990 <GameCore::Cache::Unit::GreatPerson::GreatPerson(GameCore::Cache::Unit::Instance*)@plt>
    0x2804f42: mov    rdi,rbx
    0x2804f45: sub    rdi,0xffffffffffffff80
    0x2804f49: mov    rsi,rbx
    0x2804f4c: call   1f8f580 <GameCore::Cache::Unit::RockBand::RockBand(GameCore::Cache::Unit::Instance*)@plt>
    0x2804f51: lea    rdi,[rbx+0x98]
    0x2804f58: mov    rsi,rbx
    0x2804f5b: call   1e55860 <GameCore::Cache::Unit::Trade::Trade(GameCore::Cache::Unit::Instance*)@plt>
    0x2804f60: lea    r12,[rbx+0xb0]
    0x2804f67: mov    rdi,r12
    0x2804f6a: mov    rsi,rbx
    0x2804f6d: call   1f02800 <GameCore::Cache::Unit::Ability::Ability(GameCore::Cache::Unit::Instance*)@plt>
    0x2804f72: lea    r13,[rbx+0xe0]
    0x2804f79: mov    rdi,r13
    0x2804f7c: call   1e1ed60 <GameCore::Unit::Reflection::Variants1::Variants1()@plt>
    0x2804f81: add    rbx,0x198
    0x2804f88: mov    rdi,rbx
    0x2804f8b: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2804f90: pop    rbx
    0x2804f91: pop    r12
    0x2804f93: pop    r13
    0x2804f95: pop    r14
    0x2804f97: pop    r15
    0x2804f99: ret
    0x2804f9a: mov    rbx,rax
    0x2804f9d: mov    rdi,r13
    0x2804fa0: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x2804fa5: jmp    2804faa
    0x2804fa7: mov    rbx,rax
    0x2804faa: mov    rdi,r12
    0x2804fad: call   1eec420 <GameCore::Cache::Unit::Ability::~Ability()@plt>
    0x2804fb2: jmp    2804fbc
    0x2804fb4: mov    rbx,rax
    0x2804fb7: jmp    2804fc4
    0x2804fb9: mov    rbx,rax
    0x2804fbc: mov    rdi,r15
    0x2804fbf: call   1ec1b60 <GameCore::Cache::Unit::GreatPerson::~GreatPerson()@plt>
    0x2804fc4: mov    rdi,r14
    0x2804fc7: call   1e3fc50 <GameCore::Cache::Unit::Experience::~Experience()@plt>
    0x2804fcc: mov    rdi,rbx
    0x2804fcf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2804f10";
}
// XP2 pending 0x2804fe0
void GameCore::Cache::Unit::Instance::Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2804fe0: push   rbp
    0x2804fe1: push   r14
    0x2804fe3: push   rbx
    0x2804fe4: mov    ebp,edx
    0x2804fe6: mov    r14,rsi
    0x2804fe9: mov    rbx,rdi
    0x2804fec: lea    rsi,[rbx+0xd0]
    0x2804ff3: mov    rdi,r14
    0x2804ff6: call   1eab2d0 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Constants1*)@plt>
    0x2804ffb: lea    rsi,[rbx+0xe0]
    0x2805002: xor    edx,edx
    0x2805004: mov    rdi,r14
    0x2805007: call   1f25530 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Variants1*, bool)@plt>
    0x280500c: test   ebp,ebp
    0x280500e: je     28050d8
    0x2805014: mov    rdi,r14
    0x2805017: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x280501c: mov    edx,0x1
    0x2805021: mov    rdi,rbx
    0x2805024: mov    rsi,rax
    0x2805027: call   1eee340 <GameCore::Cache::Unit::Archaeology::Initialize(GameCore::Unit::Archaeology const*, bool)@plt>
    0x280502c: lea    rbp,[rbx+0x20]
    0x2805030: mov    rdi,r14
    0x2805033: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2805038: mov    edx,0x1
    0x280503d: mov    rdi,rbp
    0x2805040: mov    rsi,rax
    0x2805043: call   1f40650 <GameCore::Cache::Unit::Experience::Initialize(GameCore::Unit::Experience const*, bool)@plt>
    0x2805048: lea    rbp,[rbx+0x58]
    0x280504c: mov    rdi,r14
    0x280504f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2805054: mov    edx,0x1
    0x2805059: mov    rdi,rbp
    0x280505c: mov    rsi,rax
    0x280505f: call   1eefb00 <GameCore::Cache::Unit::GreatPerson::Initialize(GameCore::Unit::GreatPerson const*, bool)@plt>
    0x2805064: mov    rbp,rbx
    0x2805067: sub    rbp,0xffffffffffffff80
    0x280506b: mov    rdi,r14
    0x280506e: call   1f2e760 <GameCore::Unit::Instance::GetRockBand() const@plt>
    0x2805073: mov    edx,0x1
    0x2805078: mov    rdi,rbp
    0x280507b: mov    rsi,rax
    0x280507e: call   1ebea20 <GameCore::Cache::Unit::RockBand::Initialize(GameCore::Unit::RockBand const*, bool)@plt>
    0x2805083: lea    rbp,[rbx+0x98]
    0x280508a: mov    rdi,r14
    0x280508d: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x2805092: mov    edx,0x1
    0x2805097: mov    rdi,rbp
    0x280509a: mov    rsi,rax
    0x280509d: call   1e7ea90 <GameCore::Cache::Unit::Trade::Initialize(GameCore::Unit::Trade const*, bool)@plt>
    0x28050a2: lea    rdi,[rbx+0xb0]
    0x28050a9: mov    edx,0x1
    0x28050ae: mov    rsi,r14
    0x28050b1: call   1e386c0 <GameCore::Cache::Unit::Ability::Initialize(GameCore::Unit::Instance const*, bool)@plt>
    0x28050b6: add    rbx,0x198
    0x28050bd: mov    rdi,r14
    0x28050c0: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x28050c5: xor    edx,edx
    0x28050c7: xor    ecx,ecx
    0x28050c9: mov    rdi,rbx
    0x28050cc: mov    rsi,rax
    0x28050cf: pop    rbx
    0x28050d0: pop    r14
    0x28050d2: pop    rbp
    0x28050d3: jmp    1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x28050d8: pop    rbx
    0x28050d9: pop    r14
    0x28050db: pop    rbp
    0x28050dc: ret
    */
    throw "TODO: reconstruct 0x2804fe0";
}
// XP2 pending 0x2805530
void GameCore::Cache::Unit::Instance::Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2805530: push   rbp
    0x2805531: push   r15
    0x2805533: push   r14
    0x2805535: push   r12
    0x2805537: push   rbx
    0x2805538: sub    rsp,0xd0
    0x280553f: mov    ebp,ecx
    0x2805541: mov    r15d,edx
    0x2805544: mov    rbx,rsi
    0x2805547: mov    r14,rdi
    0x280554a: test   ebp,ebp
    0x280554c: je     2805590
    0x280554e: mov    DWORD PTR [rsp+0x10],0x0
    0x2805556: mov    QWORD PTR [rsp+0x8],0x0
    0x280555f: lea    r12,[rsp+0x18]
    0x2805564: mov    rdi,r12
    0x2805567: call   1e1ed60 <GameCore::Unit::Reflection::Variants1::Variants1()@plt>
    0x280556c: lea    rsi,[rsp+0x8]
    0x2805571: mov    rdi,rbx
    0x2805574: call   1eab2d0 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Constants1*)@plt>
    0x2805579: xor    edx,edx
    0x280557b: mov    rdi,rbx
    0x280557e: mov    rsi,r12
    0x2805581: call   1f25530 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Variants1*, bool)@plt>
    0x2805586: lea    rdi,[rsp+0x18]
    0x280558b: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x2805590: lea    rsi,[r14+0xd0]
    0x2805597: mov    rdi,rbx
    0x280559a: call   1eab2d0 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Constants1*)@plt>
    0x280559f: lea    rsi,[r14+0xe0]
    0x28055a6: xor    edx,edx
    0x28055a8: mov    rdi,rbx
    0x28055ab: call   1f25530 <GameCore::Cache::Unit::Instance::Fill(GameCore::Unit::Instance const*, GameCore::Unit::Reflection::Variants1*, bool)@plt>
    0x28055b0: test   r15b,r15b
    0x28055b3: je     280568f
    0x28055b9: mov    rdi,rbx
    0x28055bc: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x28055c1: movzx  r12d,bpl
    0x28055c5: mov    edx,0x1
    0x28055ca: mov    rdi,r14
    0x28055cd: mov    rsi,rax
    0x28055d0: mov    ecx,r12d
    0x28055d3: call   1ebc0b0 <GameCore::Cache::Unit::Archaeology::Update(GameCore::Unit::Archaeology const*, bool, bool)@plt>
    0x28055d8: lea    r15,[r14+0x20]
    0x28055dc: mov    rdi,rbx
    0x28055df: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x28055e4: mov    edx,0x1
    0x28055e9: mov    rdi,r15
    0x28055ec: mov    rsi,rax
    0x28055ef: mov    ecx,r12d
    0x28055f2: call   1eecd00 <GameCore::Cache::Unit::Experience::Update(GameCore::Unit::Experience const*, bool, bool)@plt>
    0x28055f7: lea    r15,[r14+0x58]
    0x28055fb: mov    rdi,rbx
    0x28055fe: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2805603: mov    edx,0x1
    0x2805608: mov    rdi,r15
    0x280560b: mov    rsi,rax
    0x280560e: mov    ecx,r12d
    0x2805611: call   1f0d560 <GameCore::Cache::Unit::GreatPerson::Update(GameCore::Unit::GreatPerson const*, bool, bool)@plt>
    0x2805616: mov    rbp,r14
    0x2805619: sub    rbp,0xffffffffffffff80
    0x280561d: mov    rdi,rbx
    0x2805620: call   1f2e760 <GameCore::Unit::Instance::GetRockBand() const@plt>
    0x2805625: mov    edx,0x1
    0x280562a: mov    rdi,rbp
    0x280562d: mov    rsi,rax
    0x2805630: mov    ecx,r12d
    0x2805633: call   1f2c950 <GameCore::Cache::Unit::RockBand::Update(GameCore::Unit::RockBand const*, bool, bool)@plt>
    0x2805638: lea    rbp,[r14+0x98]
    0x280563f: mov    rdi,rbx
    0x2805642: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x2805647: mov    edx,0x1
    0x280564c: mov    rdi,rbp
    0x280564f: mov    rsi,rax
    0x2805652: mov    ecx,r12d
    0x2805655: call   1f98a80 <GameCore::Cache::Unit::Trade::Update(GameCore::Unit::Trade const*, bool, bool)@plt>
    0x280565a: lea    rdi,[r14+0xb0]
    0x2805661: mov    edx,0x1
    0x2805666: mov    rsi,rbx
    0x2805669: mov    ecx,r12d
    0x280566c: call   1eb6c10 <GameCore::Cache::Unit::Ability::Update(GameCore::Unit::Instance const*, bool, bool)@plt>
    0x2805671: add    r14,0x198
    0x2805678: mov    rdi,rbx
    0x280567b: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2805680: xor    edx,edx
    0x2805682: xor    ecx,ecx
    0x2805684: mov    rdi,r14
    0x2805687: mov    rsi,rax
    0x280568a: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x280568f: add    rsp,0xd0
    0x2805696: pop    rbx
    0x2805697: pop    r12
    0x2805699: pop    r14
    0x280569b: pop    r15
    0x280569d: pop    rbp
    0x280569e: ret
    0x280569f: mov    rbx,rax
    0x28056a2: lea    rdi,[rsp+0x18]
    0x28056a7: call   1f9a620 <GameCore::Unit::Reflection::Variants1::~Variants1()@plt>
    0x28056ac: mov    rdi,rbx
    0x28056af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2805530";
}
// XP2 pending 0x28056c0
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x28056c0: push   r14
    0x28056c2: push   rbx
    0x28056c3: push   rax
    0x28056c4: mov    r14,rsi
    0x28056c7: mov    rbx,rdi
    0x28056ca: mov    eax,DWORD PTR [r14+0xc]
    0x28056ce: mov    DWORD PTR [rbx+0xd8],eax
    0x28056d4: mov    rax,QWORD PTR [r14+0x4]
    0x28056d8: mov    QWORD PTR [rbx+0xd0],rax
    0x28056df: lea    rsi,[r14+0x10]
    0x28056e3: lea    rdi,[rbx+0xe0]
    0x28056ea: call   1e4f800 <GameCore::Unit::Reflection::Variants1::operator=(GameCore::Unit::Reflection::Variants1 const&)@plt>
    0x28056ef: add    rbx,0x198
    0x28056f6: add    r14,0xc8
    0x28056fd: xor    edx,edx
    0x28056ff: xor    ecx,ecx
    0x2805701: mov    rdi,rbx
    0x2805704: mov    rsi,r14
    0x2805707: add    rsp,0x8
    0x280570b: pop    rbx
    0x280570c: pop    r14
    0x280570e: jmp    1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x28056c0";
}
// XP2 pending 0x2805720
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2805720: mov    edx,0x1
    0x2805725: jmp    1ed8440 <GameCore::Cache::Unit::Archaeology::Update(GameCore::Cache::UnitArchaeology::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2805720";
}
// XP2 pending 0x2805730
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2805730: add    rdi,0x20
    0x2805734: mov    edx,0x1
    0x2805739: jmp    1f3d030 <GameCore::Cache::Unit::Experience::Update(GameCore::Cache::UnitExperience::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2805730";
}
// XP2 pending 0x2805740
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2805740: add    rdi,0x58
    0x2805744: mov    edx,0x1
    0x2805749: jmp    1eb4e90 <GameCore::Cache::Unit::GreatPerson::Update(GameCore::Cache::UnitGreatPerson::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2805740";
}
// XP2 pending 0x2805750
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2805750: sub    rdi,0xffffffffffffff80
    0x2805754: mov    edx,0x1
    0x2805759: jmp    1f75e80 <GameCore::Cache::Unit::RockBand::Update(GameCore::Cache::UnitRockBand::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2805750";
}
// XP2 pending 0x2805760
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2805760: add    rdi,0x98
    0x2805767: mov    edx,0x1
    0x280576c: jmp    1ec12b0 <GameCore::Cache::Unit::Trade::Update(GameCore::Cache::UnitTrade::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2805760";
}
// XP2 pending 0x2805780
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2805780: add    rdi,0xb0
    0x2805787: mov    edx,0x1
    0x280578c: jmp    1edfab0 <GameCore::Cache::Unit::Ability::Update(GameCore::Cache::UnitAbility::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2805780";
}
// XP2 pending 0x28057a0
void GameCore::Cache::Unit::Instance::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x28057a0: push   r14
    0x28057a2: push   rbx
    0x28057a3: push   rax
    0x28057a4: mov    r14,rdi
    0x28057a7: mov    rbx,rsp
    0x28057aa: mov    rdi,rbx
    0x28057ad: mov    rsi,r14
    0x28057b0: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x28057b5: mov    rdi,rbx
    0x28057b8: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28057bd: mov    rbx,rax
    0x28057c0: test   rbx,rbx
    0x28057c3: je     2805811
    0x28057c5: mov    rdi,rbx
    0x28057c8: call   1f98dd0 <GameCore::Unit::Instance::IsReadyToAutomate() const@plt>
    0x28057cd: movzx  eax,al
    0x28057d0: movzx  ecx,WORD PTR [r14+0x194]
    0x28057d8: shl    eax,0x4
    0x28057db: and    ecx,0xffef
    0x28057e1: or     ecx,eax
    0x28057e3: mov    WORD PTR [r14+0x194],cx
    0x28057eb: mov    rdi,rbx
    0x28057ee: call   1f6aeb0 <GameCore::Unit::Instance::IsReadyToSelect() const@plt>
    0x28057f3: movzx  eax,al
    0x28057f6: movzx  ecx,WORD PTR [r14+0x194]
    0x28057fe: shl    eax,0x5
    0x2805801: and    ecx,0xffdf
    0x2805807: or     ecx,eax
    0x2805809: mov    WORD PTR [r14+0x194],cx
    0x2805811: add    rsp,0x8
    0x2805815: pop    rbx
    0x2805816: pop    r14
    0x2805818: ret
    */
    throw "TODO: reconstruct 0x28057a0";
}
// XP2 pending 0x27aef90
int GameCore::Cache::Unit::Instance::GetX() const {
    /* XP2 assembly
    0x27aef90: mov    eax,DWORD PTR [rdi+0xe0]
    0x27aef96: ret
    */
    throw "TODO: reconstruct 0x27aef90";
}
// XP2 pending 0x27aefa0
int GameCore::Cache::Unit::Instance::GetY() const {
    /* XP2 assembly
    0x27aefa0: mov    eax,DWORD PTR [rdi+0xe4]
    0x27aefa6: ret
    */
    throw "TODO: reconstruct 0x27aefa0";
}
// XP2 pending 0x278a480
GameCore::PlotCoord GameCore::Cache::Unit::Instance::GetLocation() const {
    /* XP2 assembly
    0x278a480: push   rbx
    0x278a481: mov    rbx,rdi
    0x278a484: add    rsi,0xe0
    0x278a48b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x278a490: mov    rax,rbx
    0x278a493: pop    rbx
    0x278a494: ret
    */
    throw "TODO: reconstruct 0x278a480";
}
// XP2 pending 0x27ae420
const GameCore::Cache::Unit::Archaeology & GameCore::Cache::Unit::Instance::GetArchaeology() const {
    /* XP2 assembly
    0x27ae420: mov    rax,rdi
    0x27ae423: ret
    */
    throw "TODO: reconstruct 0x27ae420";
}
// XP2 pending 0x27ae6a0
const GameCore::Cache::Unit::Experience & GameCore::Cache::Unit::Instance::GetExperience() const {
    /* XP2 assembly
    0x27ae6a0: lea    rax,[rdi+0x20]
    0x27ae6a4: ret
    */
    throw "TODO: reconstruct 0x27ae6a0";
}
// XP2 pending 0x27aeba0
const GameCore::Cache::Unit::GreatPerson & GameCore::Cache::Unit::Instance::GetGreatPerson() const {
    /* XP2 assembly
    0x27aeba0: lea    rax,[rdi+0x58]
    0x27aeba4: ret
    */
    throw "TODO: reconstruct 0x27aeba0";
}
// XP2 pending 0x2814960
const GameCore::Cache::Unit::RockBand & GameCore::Cache::Unit::Instance::GetRockBand() const {
    /* XP2 assembly
    0x2814960: sub    rdi,0xffffffffffffff80
    0x2814964: mov    rax,rdi
    0x2814967: ret
    */
    throw "TODO: reconstruct 0x2814960";
}
// XP2 pending 0x27aee20
const GameCore::Cache::Unit::Trade & GameCore::Cache::Unit::Instance::GetTrade() const {
    /* XP2 assembly
    0x27aee20: lea    rax,[rdi+0x98]
    0x27aee27: ret
    */
    throw "TODO: reconstruct 0x27aee20";
}
// XP2 pending 0x27ae920
const GameCore::Cache::Unit::Ability & GameCore::Cache::Unit::Instance::GetAbility() const {
    /* XP2 assembly
    0x27ae920: lea    rax,[rdi+0xb0]
    0x27ae927: ret
    */
    throw "TODO: reconstruct 0x27ae920";
}
// XP2 pending 0x278a6a0
GameCore::PlayerTypes GameCore::Cache::Unit::Instance::GetOwner() const {
    /* XP2 assembly
    0x278a6a0: mov    eax,DWORD PTR [rdi+0xec]
    0x278a6a6: ret
    */
    throw "TODO: reconstruct 0x278a6a0";
}
// XP2 pending 0x27af0c0
GameCore::PlayerTypes GameCore::Cache::Unit::Instance::GetOriginalOwner() const {
    /* XP2 assembly
    0x27af0c0: mov    eax,DWORD PTR [rdi+0xd8]
    0x27af0c6: ret
    */
    throw "TODO: reconstruct 0x27af0c0";
}
// XP2 pending 0x27af0a0
GameCore::UnitTypes GameCore::Cache::Unit::Instance::GetUnitType() const {
    /* XP2 assembly
    0x27af0a0: mov    eax,DWORD PTR [rdi+0xd4]
    0x27af0a6: ret
    */
    throw "TODO: reconstruct 0x27af0a0";
}
// XP2 pending 0x2c93d70
GameCore::UnitTypes GameCore::Cache::Unit::Instance::GetType() const {
    /* XP2 assembly
    0x2c93d70: mov    eax,DWORD PTR [rdi+0xd4]
    0x2c93d76: ret
    */
    throw "TODO: reconstruct 0x2c93d70";
}
// XP2 pending 0x2805820
bool GameCore::Cache::Unit::Instance::IsHuman() const {
    /* XP2 assembly
    0x2805820: push   rbx
    0x2805821: mov    rbx,rdi
    0x2805824: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2805829: cmp    eax,0xffffffff
    0x280582c: je     2805846
    0x280582e: mov    rdi,rbx
    0x2805831: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2805836: mov    edi,eax
    0x2805838: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280583d: mov    rdi,rax
    0x2805840: pop    rbx
    0x2805841: jmp    1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x2805846: xor    eax,eax
    0x2805848: pop    rbx
    0x2805849: ret
    */
    throw "TODO: reconstruct 0x2805820";
}
// XP2 pending 0x278a580
uint GameCore::Cache::Unit::Instance::GetID() const {
    /* XP2 assembly
    0x278a580: mov    eax,DWORD PTR [rdi+0xd0]
    0x278a586: ret
    */
    throw "TODO: reconstruct 0x278a580";
}
// XP2 pending 0x2728800
GameCore::Player::UnitID GameCore::Cache::Unit::Instance::GetComponentID() const {
    /* XP2 assembly
    0x2728800: push   rbx
    0x2728801: mov    rbx,rdi
    0x2728804: mov    edx,DWORD PTR [rsi+0xd0]
    0x272880a: mov    esi,DWORD PTR [rsi+0xec]
    0x2728810: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2728815: mov    rax,rbx
    0x2728818: pop    rbx
    0x2728819: ret
    */
    throw "TODO: reconstruct 0x2728800";
}
// XP2 pending 0x27af530
GameCore::MilitaryFormationTypes GameCore::Cache::Unit::Instance::GetMilitaryFormation() const {
    /* XP2 assembly
    0x27af530: mov    eax,DWORD PTR [rdi+0x100]
    0x27af536: ret
    */
    throw "TODO: reconstruct 0x27af530";
}
// XP2 pending 0x27287a0
GameCore::DomainTypes GameCore::Cache::Unit::Instance::GetDomain() const {
    /* XP2 assembly
    0x27287a0: mov    eax,DWORD PTR [rdi+0x104]
    0x27287a6: ret
    */
    throw "TODO: reconstruct 0x27287a0";
}
// XP2 pending 0x27af5a0
GameCore::FormationClassTypes GameCore::Cache::Unit::Instance::GetFormationClass() const {
    /* XP2 assembly
    0x27af5a0: mov    eax,DWORD PTR [rdi+0x108]
    0x27af5a6: ret
    */
    throw "TODO: reconstruct 0x27af5a0";
}
// XP2 pending 0x27af120
bool GameCore::Cache::Unit::Instance::IsAutomated() const {
    /* XP2 assembly
    0x27af120: cmp    DWORD PTR [rdi+0xf8],0xffffffff
    0x27af127: setne  al
    0x27af12a: ret
    */
    throw "TODO: reconstruct 0x27af120";
}
// XP2 pending 0x2728790
bool GameCore::Cache::Unit::Instance::IsDelayedDeath() const {
    /* XP2 assembly
    0x2728790: mov    al,BYTE PTR [rdi+0x194]
    0x2728796: and    al,0x4
    0x2728798: shr    al,0x2
    0x272879b: ret
    */
    throw "TODO: reconstruct 0x2728790";
}
// XP2 pending 0x27af130
bool GameCore::Cache::Unit::Instance::IsDead() const {
    /* XP2 assembly
    0x27af130: push   rbp
    0x27af131: push   rbx
    0x27af132: push   rax
    0x27af133: mov    rbx,rdi
    0x27af136: call   1fb8d10 <GameCore::Cache::Unit::Instance::GetDamage() const@plt>
    0x27af13b: mov    ebp,eax
    0x27af13d: mov    rdi,rbx
    0x27af140: call   1fb8e40 <GameCore::Cache::Unit::Instance::GetMaxDamage() const@plt>
    0x27af145: cmp    ebp,eax
    0x27af147: setge  al
    0x27af14a: add    rsp,0x8
    0x27af14e: pop    rbx
    0x27af14f: pop    rbp
    0x27af150: ret
    */
    throw "TODO: reconstruct 0x27af130";
}
// XP2 pending 0x27af1b0
bool GameCore::Cache::Unit::Instance::IsCannotAttack() const {
    /* XP2 assembly
    0x27af1b0: movzx  eax,WORD PTR [rdi+0x194]
    0x27af1b7: and    eax,0x1
    0x27af1ba: ret
    */
    throw "TODO: reconstruct 0x27af1b0";
}
// XP2 pending 0x27af1c0
bool GameCore::Cache::Unit::Instance::IsEmbarked() const {
    /* XP2 assembly
    0x27af1c0: mov    al,BYTE PTR [rdi+0x194]
    0x27af1c6: and    al,0x2
    0x27af1c8: shr    al,1
    0x27af1ca: ret
    */
    throw "TODO: reconstruct 0x27af1c0";
}
// XP2 pending 0x2c93d80
bool GameCore::Cache::Unit::Instance::IsCombat() const {
    /* XP2 assembly
    0x2c93d80: mov    al,0x1
    0x2c93d82: cmp    DWORD PTR [rdi+0x114],0x0
    0x2c93d89: jg     2c93d94
    0x2c93d8b: cmp    DWORD PTR [rdi+0x118],0x0
    0x2c93d92: jle    2c93d95
    0x2c93d94: ret
    0x2c93d95: cmp    DWORD PTR [rdi+0x11c],0x0
    0x2c93d9c: setg   al
    0x2c93d9f: ret
    */
    throw "TODO: reconstruct 0x2c93d80";
}
// XP2 pending 0x27af180
bool GameCore::Cache::Unit::Instance::IsReadyToAutomate() const {
    /* XP2 assembly
    0x27af180: mov    al,BYTE PTR [rdi+0x194]
    0x27af186: and    al,0x10
    0x27af188: shr    al,0x4
    0x27af18b: ret
    */
    throw "TODO: reconstruct 0x27af180";
}
// XP2 pending 0x27af190
bool GameCore::Cache::Unit::Instance::IsReadyToSelect() const {
    /* XP2 assembly
    0x27af190: mov    al,BYTE PTR [rdi+0x194]
    0x27af196: and    al,0x20
    0x27af198: shr    al,0x5
    0x27af19b: ret
    */
    throw "TODO: reconstruct 0x27af190";
}
// XP2 pending 0x27af1a0
bool GameCore::Cache::Unit::Instance::IsReadyToMove() const {
    /* XP2 assembly
    0x27af1a0: mov    al,BYTE PTR [rdi+0x194]
    0x27af1a6: and    al,0x40
    0x27af1a8: shr    al,0x6
    0x27af1ab: ret
    */
    throw "TODO: reconstruct 0x27af1a0";
}
// XP2 pending 0x27af1e0
bool GameCore::Cache::Unit::Instance::HasMovedIntoZOC() const {
    /* XP2 assembly
    0x27af1e0: mov    al,BYTE PTR [rdi+0x195]
    0x27af1e6: and    al,0x1
    0x27af1e8: ret
    */
    throw "TODO: reconstruct 0x27af1e0";
}
// XP2 pending 0x27af1d0
bool GameCore::Cache::Unit::Instance::HasPendingOperations() const {
    /* XP2 assembly
    0x27af1d0: mov    al,BYTE PTR [rdi+0x194]
    0x27af1d6: shr    al,0x7
    0x27af1d9: ret
    */
    throw "TODO: reconstruct 0x27af1d0";
}
// XP2 pending 0x27af210
int GameCore::Cache::Unit::Instance::GetCombat() const {
    /* XP2 assembly
    0x27af210: mov    eax,DWORD PTR [rdi+0x114]
    0x27af216: ret
    */
    throw "TODO: reconstruct 0x27af210";
}
// XP2 pending 0x27af220
int GameCore::Cache::Unit::Instance::GetRangedCombat() const {
    /* XP2 assembly
    0x27af220: mov    eax,DWORD PTR [rdi+0x118]
    0x27af226: ret
    */
    throw "TODO: reconstruct 0x27af220";
}
// XP2 pending 0x27af230
int GameCore::Cache::Unit::Instance::GetBombardCombat() const {
    /* XP2 assembly
    0x27af230: mov    eax,DWORD PTR [rdi+0x11c]
    0x27af236: ret
    */
    throw "TODO: reconstruct 0x27af230";
}
// XP2 pending 0x27af240
int GameCore::Cache::Unit::Instance::GetAntiAirCombat() const {
    /* XP2 assembly
    0x27af240: mov    eax,DWORD PTR [rdi+0x120]
    0x27af246: ret
    */
    throw "TODO: reconstruct 0x27af240";
}
// XP2 pending 0x27af250
int GameCore::Cache::Unit::Instance::GetRange() const {
    /* XP2 assembly
    0x27af250: mov    eax,DWORD PTR [rdi+0x124]
    0x27af256: ret
    */
    throw "TODO: reconstruct 0x27af250";
}
// XP2 pending 0x27af160
int GameCore::Cache::Unit::Instance::GetDamage() const {
    /* XP2 assembly
    0x27af160: mov    eax,DWORD PTR [rdi+0x10c]
    0x27af166: ret
    */
    throw "TODO: reconstruct 0x27af160";
}
// XP2 pending 0x27af170
int GameCore::Cache::Unit::Instance::GetMaxDamage() const {
    /* XP2 assembly
    0x27af170: mov    eax,DWORD PTR [rdi+0x110]
    0x27af176: ret
    */
    throw "TODO: reconstruct 0x27af170";
}
// XP2 pending 0x27af260
int GameCore::Cache::Unit::Instance::GetMaxMoves() const {
    /* XP2 assembly
    0x27af260: mov    eax,DWORD PTR [rdi+0x12c]
    0x27af266: ret
    */
    throw "TODO: reconstruct 0x27af260";
}
// XP2 pending 0x27af2d0
GameCore::FixedPoint GameCore::Cache::Unit::Instance::GetMovesRemaining() const {
    /* XP2 assembly
    0x27af2d0: push   rbx
    0x27af2d1: mov    rbx,rdi
    0x27af2d4: add    rsi,0x130
    0x27af2db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27af2e0: mov    rax,rbx
    0x27af2e3: pop    rbx
    0x27af2e4: ret
    */
    throw "TODO: reconstruct 0x27af2d0";
}
// XP2 pending 0x27af2f0
GameCore::FixedPoint GameCore::Cache::Unit::Instance::GetMovementMovesRemaining() const {
    /* XP2 assembly
    0x27af2f0: push   rbx
    0x27af2f1: mov    rbx,rdi
    0x27af2f4: add    rsi,0x134
    0x27af2fb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27af300: mov    rax,rbx
    0x27af303: pop    rbx
    0x27af304: ret
    */
    throw "TODO: reconstruct 0x27af2f0";
}
// XP2 pending 0x27af310
GameCore::FixedPoint GameCore::Cache::Unit::Instance::GetFormationMovesRemaining() const {
    /* XP2 assembly
    0x27af310: push   rbx
    0x27af311: mov    rbx,rdi
    0x27af314: add    rsi,0x138
    0x27af31b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27af320: mov    rax,rbx
    0x27af323: pop    rbx
    0x27af324: ret
    */
    throw "TODO: reconstruct 0x27af310";
}
// XP2 pending 0x27af330
int GameCore::Cache::Unit::Instance::GetAttacksRemaining() const {
    /* XP2 assembly
    0x27af330: mov    eax,DWORD PTR [rdi+0x140]
    0x27af336: ret
    */
    throw "TODO: reconstruct 0x27af330";
}
// XP2 pending 0x27af340
int GameCore::Cache::Unit::Instance::GetFormationMaxMoves() const {
    /* XP2 assembly
    0x27af340: mov    eax,DWORD PTR [rdi+0x13c]
    0x27af346: ret
    */
    throw "TODO: reconstruct 0x27af340";
}
// XP2 pending 0x27af350
int GameCore::Cache::Unit::Instance::GetBuildCharges() const {
    /* XP2 assembly
    0x27af350: mov    eax,DWORD PTR [rdi+0x144]
    0x27af356: ret
    */
    throw "TODO: reconstruct 0x27af350";
}
// XP2 pending 0x27af360
int GameCore::Cache::Unit::Instance::GetDisasterCharges() const {
    /* XP2 assembly
    0x27af360: mov    eax,DWORD PTR [rdi+0x148]
    0x27af366: ret
    */
    throw "TODO: reconstruct 0x27af360";
}
// XP2 pending 0x27af370
int GameCore::Cache::Unit::Instance::GetParkCharges() const {
    /* XP2 assembly
    0x27af370: mov    eax,DWORD PTR [rdi+0x14c]
    0x27af376: ret
    */
    throw "TODO: reconstruct 0x27af370";
}
// XP2 pending 0x27af380
int GameCore::Cache::Unit::Instance::GetSpreadCharges() const {
    /* XP2 assembly
    0x27af380: mov    eax,DWORD PTR [rdi+0x154]
    0x27af386: ret
    */
    throw "TODO: reconstruct 0x27af380";
}
// XP2 pending 0x27af3a0
int GameCore::Cache::Unit::Instance::GetActionCharges() const {
    /* XP2 assembly
    0x27af3a0: mov    eax,DWORD PTR [rdi+0x15c]
    0x27af3a6: ret
    */
    throw "TODO: reconstruct 0x27af3a0";
}
// XP2 pending 0x27af390
int GameCore::Cache::Unit::Instance::GetReligiousHealCharges() const {
    /* XP2 assembly
    0x27af390: mov    eax,DWORD PTR [rdi+0x158]
    0x27af396: ret
    */
    throw "TODO: reconstruct 0x27af390";
}
// XP2 pending 0x27af3b0
int GameCore::Cache::Unit::Instance::GetReligiousStrength() const {
    /* XP2 assembly
    0x27af3b0: mov    eax,DWORD PTR [rdi+0x160]
    0x27af3b6: ret
    */
    throw "TODO: reconstruct 0x27af3b0";
}
// XP2 pending 0x27af410
GameCore::ReligionTypes GameCore::Cache::Unit::Instance::GetReligionType() const {
    /* XP2 assembly
    0x27af410: mov    eax,DWORD PTR [rdi+0x164]
    0x27af416: ret
    */
    throw "TODO: reconstruct 0x27af410";
}
// XP2 pending 0x27af420
int GameCore::Cache::Unit::Instance::GetFortifyTurns() const {
    /* XP2 assembly
    0x27af420: mov    eax,DWORD PTR [rdi+0x128]
    0x27af426: ret
    */
    throw "TODO: reconstruct 0x27af420";
}
// XP2 pending 0x27af5c0
int GameCore::Cache::Unit::Instance::GetUpgradeCost() const {
    /* XP2 assembly
    0x27af5c0: mov    eax,DWORD PTR [rdi+0x16c]
    0x27af5c6: ret
    */
    throw "TODO: reconstruct 0x27af5c0";
}
// XP2 pending 0x2814980
int GameCore::Cache::Unit::Instance::GetUpgradeResourceCost() const {
    /* XP2 assembly
    0x2814980: mov    eax,DWORD PTR [rdi+0x170]
    0x2814986: ret
    */
    throw "TODO: reconstruct 0x2814980";
}
// XP2 pending 0x2814970
GameCore::ResourceTypes GameCore::Cache::Unit::Instance::GetUpgradeResource() const {
    /* XP2 assembly
    0x2814970: mov    eax,DWORD PTR [rdi+0x174]
    0x2814976: ret
    */
    throw "TODO: reconstruct 0x2814970";
}
// XP2 pending 0x27af5d0
int GameCore::Cache::Unit::Instance::GetGreatWorkIndex() const {
    /* XP2 assembly
    0x27af5d0: mov    eax,DWORD PTR [rdi+0x178]
    0x27af5d6: ret
    */
    throw "TODO: reconstruct 0x27af5d0";
}
// XP2 pending 0x27af5e0
GameCore::Player::ComponentID::IDType GameCore::Cache::Unit::Instance::GetArchaeologyHomeCity() const {
    /* XP2 assembly
    0x27af5e0: mov    eax,DWORD PTR [rdi+0x17c]
    0x27af5e6: ret
    */
    throw "TODO: reconstruct 0x27af5e0";
}
// XP2 pending 0x27af640
GameCore::UnitOperationTypes GameCore::Cache::Unit::Instance::GetSpyOperation() const {
    /* XP2 assembly
    0x27af640: mov    eax,DWORD PTR [rdi+0x180]
    0x27af646: ret
    */
    throw "TODO: reconstruct 0x27af640";
}
// XP2 pending 0x27af660
int GameCore::Cache::Unit::Instance::GetSpyOperationEndTurn() const {
    /* XP2 assembly
    0x27af660: mov    eax,DWORD PTR [rdi+0x184]
    0x27af666: ret
    */
    throw "TODO: reconstruct 0x27af660";
}
// XP2 pending 0x27b3a60
int GameCore::Cache::Unit::Instance::GetActivityType() const {
    /* XP2 assembly
    0x27b3a60: mov    eax,DWORD PTR [rdi+0xfc]
    0x27b3a66: ret
    */
    throw "TODO: reconstruct 0x27b3a60";
}
// XP2 pending 0x27af1f0
bool GameCore::Cache::Unit::Instance::HasHiddenVisibility() const {
    /* XP2 assembly
    0x27af1f0: mov    al,BYTE PTR [rdi+0x195]
    0x27af1f6: and    al,0x2
    0x27af1f8: shr    al,1
    0x27af1fa: ret
    */
    throw "TODO: reconstruct 0x27af1f0";
}
// XP2 pending 0x27af200
bool GameCore::Cache::Unit::Instance::IgnoresZOC() const {
    /* XP2 assembly
    0x27af200: mov    al,BYTE PTR [rdi+0x195]
    0x27af206: and    al,0x4
    0x27af208: shr    al,0x2
    0x27af20b: ret
    */
    throw "TODO: reconstruct 0x27af200";
}
// XP2 pending 0x27af670
int GameCore::Cache::Unit::Instance::GetAirSlots() const {
    /* XP2 assembly
    0x27af670: mov    eax,DWORD PTR [rdi+0x188]
    0x27af676: ret
    */
    throw "TODO: reconstruct 0x27af670";
}
// XP2 pending 0x27af680
GameCore::PlayerTypes GameCore::Cache::Unit::Instance::GetBarbarianTargetPlayer() const {
    /* XP2 assembly
    0x27af680: mov    eax,DWORD PTR [rdi+0x18c]
    0x27af686: ret
    */
    throw "TODO: reconstruct 0x27af680";
}
// XP2 pending 0x2805980
int GameCore::Cache::Unit::Instance::GetBarbarianTribeIndex() const {
    /* XP2 assembly
    0x2805980: push   rbp
    0x2805981: push   rbx
    0x2805982: push   rax
    0x2805983: mov    rax,rdi
    0x2805986: mov    rbx,rsp
    0x2805989: mov    rdi,rbx
    0x280598c: mov    rsi,rax
    0x280598f: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x2805994: mov    rdi,rbx
    0x2805997: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x280599c: mov    rbx,rax
    0x280599f: mov    ebp,0xffffffff
    0x28059a4: test   rbx,rbx
    0x28059a7: je     28059bf
    0x28059a9: mov    rdi,rbx
    0x28059ac: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x28059b1: test   al,al
    0x28059b3: je     28059bf
    0x28059b5: mov    rdi,rbx
    0x28059b8: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x28059bd: mov    ebp,eax
    0x28059bf: mov    eax,ebp
    0x28059c1: add    rsp,0x8
    0x28059c5: pop    rbx
    0x28059c6: pop    rbp
    0x28059c7: ret
    */
    throw "TODO: reconstruct 0x2805980";
}
// XP2 pending 0x2805850
int GameCore::Cache::Unit::Instance::GetFormationUnitCount() const {
    /* XP2 assembly
    0x2805850: push   rbx
    0x2805851: sub    rsp,0x10
    0x2805855: mov    rax,rdi
    0x2805858: lea    rbx,[rsp+0x8]
    0x280585d: mov    rdi,rbx
    0x2805860: mov    rsi,rax
    0x2805863: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x2805868: mov    rdi,rbx
    0x280586b: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2805870: test   rax,rax
    0x2805873: je     280587f
    0x2805875: mov    rdi,rax
    0x2805878: call   1e0af60 <GameCore::Unit::Instance::GetFormationUnitCount() const@plt>
    0x280587d: jmp    2805884
    0x280587f: mov    eax,0xffffffff
    0x2805884: add    rsp,0x10
    0x2805888: pop    rbx
    0x2805889: ret
    */
    throw "TODO: reconstruct 0x2805850";
}
// XP2 pending 0x2805890
int GameCore::Cache::Unit::Instance::GetFormationID() const {
    /* XP2 assembly
    0x2805890: push   rbx
    0x2805891: sub    rsp,0x10
    0x2805895: mov    rax,rdi
    0x2805898: lea    rbx,[rsp+0x8]
    0x280589d: mov    rdi,rbx
    0x28058a0: mov    rsi,rax
    0x28058a3: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x28058a8: mov    rdi,rbx
    0x28058ab: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28058b0: test   rax,rax
    0x28058b3: je     28058bf
    0x28058b5: mov    rdi,rax
    0x28058b8: call   1e077e0 <GameCore::Unit::Instance::GetFormationID() const@plt>
    0x28058bd: jmp    28058c4
    0x28058bf: mov    eax,0xffffffff
    0x28058c4: add    rsp,0x10
    0x28058c8: pop    rbx
    0x28058c9: ret
    */
    throw "TODO: reconstruct 0x2805890";
}
// XP2 pending 0x28058d0
GameCore::HeroClassTypes GameCore::Cache::Unit::Instance::GetHeroClassType() const {
    /* XP2 assembly
    0x28058d0: mov    eax,DWORD PTR [rdi+0x190]
    0x28058d6: ret
    */
    throw "TODO: reconstruct 0x28058d0";
}
// XP2 pending 0x28059d0
bool GameCore::Cache::Unit::Instance::GetAirUnits(eastl::vector<const GameCore::Cache::Unit::Instance *, eastl::allocator> * pkUnitList) const {
    /* XP2 assembly
    0x28059d0: push   rbp
    0x28059d1: push   r15
    0x28059d3: push   r14
    0x28059d5: push   r13
    0x28059d7: push   r12
    0x28059d9: push   rbx
    0x28059da: push   rax
    0x28059db: mov    r14,rsi
    0x28059de: mov    r15,rdi
    0x28059e1: call   1f51580 <GameCore::Cache::ObjectPairing::Manager::GetInstance()@plt>
    0x28059e6: mov    rbx,rax
    0x28059e9: mov    r12,rsp
    0x28059ec: mov    rdi,r12
    0x28059ef: mov    rsi,r15
    0x28059f2: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x28059f7: mov    rdi,rbx
    0x28059fa: mov    rsi,r12
    0x28059fd: call   1f509c0 <GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2805a02: mov    r12,rax
    0x2805a05: mov    rdi,r12
    0x2805a08: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x2805a0d: mov    rbx,rax
    0x2805a10: mov    rdi,r12
    0x2805a13: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2805a18: cmp    rbx,rax
    0x2805a1b: je     2805a91
    0x2805a1d: mov    r13,rsp
    0x2805a20: mov    rdi,rbx
    0x2805a23: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2805a28: cmp    eax,0x1
    0x2805a2b: jne    2805a80
    0x2805a2d: mov    rdi,r15
    0x2805a30: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2805a35: mov    edi,eax
    0x2805a37: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2805a3c: mov    rdi,rax
    0x2805a3f: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2805a44: mov    rbp,rax
    0x2805a47: mov    rdi,rbx
    0x2805a4a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2805a4f: mov    rdi,rbp
    0x2805a52: mov    esi,eax
    0x2805a54: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2805a59: mov    QWORD PTR [rsp],rax
    0x2805a5d: test   rax,rax
    0x2805a60: je     2805a80
    0x2805a62: mov    rdi,rax
    0x2805a65: call   1e561f0 <GameCore::Cache::Unit::Instance::GetDomain() const@plt>
    0x2805a6a: cmp    eax,0x1
    0x2805a6d: jne    2805a80
    0x2805a6f: mov    rdi,r14
    0x2805a72: mov    rsi,r13
    0x2805a75: call   1f82c90 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::push_back(GameCore::Cache::Unit::Instance const* const&)@plt>
    0x2805a7a: nop    WORD PTR [rax+rax*1+0x0]
    0x2805a80: add    rbx,0x8
    0x2805a84: mov    rdi,r12
    0x2805a87: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2805a8c: cmp    rbx,rax
    0x2805a8f: jne    2805a20
    0x2805a91: mov    rdi,r14
    0x2805a94: call   1e69200 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::size() const@plt>
    0x2805a99: test   eax,eax
    0x2805a9b: setne  al
    0x2805a9e: add    rsp,0x8
    0x2805aa2: pop    rbx
    0x2805aa3: pop    r12
    0x2805aa5: pop    r13
    0x2805aa7: pop    r14
    0x2805aa9: pop    r15
    0x2805aab: pop    rbp
    0x2805aac: ret
    */
    throw "TODO: reconstruct 0x28059d0";
}
// XP2 pending 0x27af4d0
const char * GameCore::Cache::Unit::Instance::GetName() const {
    /* XP2 assembly
    0x27af4d0: add    rdi,0xf0
    0x27af4d7: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x27af4d0";
}
// XP2 pending 0x2805ab0
GameCore::Definition::UnitReference GameCore::Cache::Unit::Instance::GetDefinition() const {
    /* XP2 assembly
    0x2805ab0: push   rbx
    0x2805ab1: mov    rbx,rdi
    0x2805ab4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2805ab9: mov    esi,DWORD PTR [rbx+0xd4]
    0x2805abf: mov    rdi,rax
    0x2805ac2: pop    rbx
    0x2805ac3: jmp    1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2805ab0";
}
// XP2 pending 0x28058e0
Localization::String GameCore::Cache::Unit::Instance::GetLootName() const {
    /* XP2 assembly
    0x28058e0: push   r14
    0x28058e2: push   rbx
    0x28058e3: push   rax
    0x28058e4: mov    rbx,rdi
    0x28058e7: mov    r14,rsp
    0x28058ea: mov    rdi,r14
    0x28058ed: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x28058f2: mov    rdi,r14
    0x28058f5: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28058fa: test   rax,rax
    0x28058fd: je     2805914
    0x28058ff: mov    rdi,rax
    0x2805902: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2805907: mov    rdi,rbx
    0x280590a: mov    rsi,rax
    0x280590d: call   1ed1870 <GameCore::Unit::Espionage::GetLootName() const@plt>
    0x2805912: jmp    2805923
    0x2805914: lea    rsi,[rip+0x5f7437]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x280591b: mov    rdi,rbx
    0x280591e: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2805923: mov    rax,rbx
    0x2805926: add    rsp,0x8
    0x280592a: pop    rbx
    0x280592b: pop    r14
    0x280592d: ret
    */
    throw "TODO: reconstruct 0x28058e0";
}
// XP2 pending 0x2805930
Localization::String GameCore::Cache::Unit::Instance::GetPursuingSpyName() const {
    /* XP2 assembly
    0x2805930: push   r14
    0x2805932: push   rbx
    0x2805933: push   rax
    0x2805934: mov    rbx,rdi
    0x2805937: mov    r14,rsp
    0x280593a: mov    rdi,r14
    0x280593d: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x2805942: mov    rdi,r14
    0x2805945: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x280594a: test   rax,rax
    0x280594d: je     2805964
    0x280594f: mov    rdi,rax
    0x2805952: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2805957: mov    rdi,rbx
    0x280595a: mov    rsi,rax
    0x280595d: call   1f17d80 <GameCore::Unit::Espionage::GetPursuingSpyName() const@plt>
    0x2805962: jmp    2805973
    0x2805964: lea    rsi,[rip+0x5f73e7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x280596b: mov    rdi,rbx
    0x280596e: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2805973: mov    rax,rbx
    0x2805976: add    rsp,0x8
    0x280597a: pop    rbx
    0x280597b: pop    r14
    0x280597d: ret
    */
    throw "TODO: reconstruct 0x2805930";
}
// XP2 pending 0x27aee30
const Data::TypedVariantMap & GameCore::Cache::Unit::Instance::GetProperties() const {
    /* XP2 assembly
    0x27aee30: lea    rax,[rdi+0x198]
    0x27aee37: ret
    */
    throw "TODO: reconstruct 0x27aee30";
}
// XP2 pending 0x28050e0
void GameCore::Cache::Unit::Instance::Fill(const GameCore::Unit::Instance * pkUnit, GameCore::Unit::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x28050e0: mov    eax,DWORD PTR [rdi+0xb8]
    0x28050e6: mov    DWORD PTR [rsi],eax
    0x28050e8: mov    eax,DWORD PTR [rdi+0xd0]
    0x28050ee: mov    DWORD PTR [rsi+0x4],eax
    0x28050f1: mov    eax,DWORD PTR [rdi+0x148]
    0x28050f7: mov    DWORD PTR [rsi+0x8],eax
    0x28050fa: ret
    */
    throw "TODO: reconstruct 0x28050e0";
}
// XP2 pending 0x2805100
void GameCore::Cache::Unit::Instance::Fill(const GameCore::Unit::Instance * pkUnit, GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2805100: push   rbp
    0x2805101: push   r14
    0x2805103: push   rbx
    0x2805104: sub    rsp,0x10
    0x2805108: mov    rbx,rsi
    0x280510b: mov    r14,rdi
    0x280510e: mov    rax,QWORD PTR [r14+0x100]
    0x2805115: mov    QWORD PTR [rbx],rax
    0x2805118: mov    eax,DWORD PTR [r14+0x118]
    0x280511f: mov    DWORD PTR [rbx+0x8],eax
    0x2805122: mov    eax,DWORD PTR [r14+0x130]
    0x2805129: mov    DWORD PTR [rbx+0xc],eax
    0x280512c: mov    eax,DWORD PTR [r14+0x278]
    0x2805133: mov    DWORD PTR [rbx+0x18],eax
    0x2805136: mov    eax,DWORD PTR [r14+0x290]
    0x280513d: mov    DWORD PTR [rbx+0x1c],eax
    0x2805140: mov    eax,DWORD PTR [r14+0x4b0]
    0x2805147: mov    DWORD PTR [rbx+0x20],eax
    0x280514a: mov    eax,DWORD PTR [r14+0x4c8]
    0x2805151: mov    DWORD PTR [rbx+0x2c],eax
    0x2805154: mov    eax,DWORD PTR [r14+0x4e0]
    0x280515b: mov    DWORD PTR [rbx+0x48],eax
    0x280515e: lea    rsi,[r14+0x4f8]
    0x2805165: lea    rdi,[rbx+0x50]
    0x2805169: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x280516e: lea    rbp,[rsp+0x8]
    0x2805173: mov    rdi,rbp
    0x2805176: mov    rsi,r14
    0x2805179: call   1fb8c98 <GameCore::Unit::Instance::GetMovementMovesRemaining() const@plt>
    0x280517e: lea    rdi,[rbx+0x54]
    0x2805182: mov    rsi,rbp
    0x2805185: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x280518a: mov    eax,DWORD PTR [r14+0x540]
    0x2805191: mov    DWORD PTR [rbx+0x64],eax
    0x2805194: mov    eax,DWORD PTR [r14+0x558]
    0x280519b: mov    DWORD PTR [rbx+0x6c],eax
    0x280519e: mov    eax,DWORD PTR [r14+0x5d0]
    0x28051a5: mov    DWORD PTR [rbx+0x68],eax
    0x28051a8: mov    eax,DWORD PTR [r14+0x588]
    0x28051af: mov    DWORD PTR [rbx+0x70],eax
    0x28051b2: mov    rdi,r14
    0x28051b5: call   1f6f0b0 <GameCore::Unit::Instance::GetAttacksRemaining() const@plt>
    0x28051ba: mov    DWORD PTR [rbx+0x60],eax
    0x28051bd: mov    rdi,r14
    0x28051c0: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x28051c5: mov    rdi,rax
    0x28051c8: call   1fb8cd0 <GameCore::Unit::Religion::GetSpreadCharges() const@plt>
    0x28051cd: mov    DWORD PTR [rbx+0x74],eax
    0x28051d0: mov    rdi,r14
    0x28051d3: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x28051d8: mov    rdi,rax
    0x28051db: call   1fb8b48 <GameCore::Unit::Religion::GetReligiousHealCharges() const@plt>
    0x28051e0: mov    DWORD PTR [rbx+0x78],eax
    0x28051e3: mov    rdi,r14
    0x28051e6: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x28051eb: mov    DWORD PTR [rbx+0x7c],eax
    0x28051ee: mov    rdi,r14
    0x28051f1: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x28051f6: mov    rdi,rax
    0x28051f9: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x28051fe: mov    DWORD PTR [rbx+0x80],eax
    0x2805204: mov    rdi,r14
    0x2805207: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x280520c: mov    rdi,rax
    0x280520f: call   1fb8c28 <GameCore::Unit::Religion::GetReligionType() const@plt>
    0x2805214: mov    DWORD PTR [rbx+0x84],eax
    0x280521a: mov    rdi,r14
    0x280521d: call   1e8e710 <GameCore::Unit::Instance::GetBarbarianTargetPlayer() const@plt>
    0x2805222: mov    DWORD PTR [rbx+0xac],eax
    0x2805228: mov    rdi,r14
    0x280522b: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2805230: mov    rdi,rax
    0x2805233: call   1ec0f50 <GameCore::Unit::Hero::GetClass() const@plt>
    0x2805238: mov    DWORD PTR [rbx+0xb0],eax
    0x280523e: mov    rdi,r14
    0x2805241: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2805246: mov    DWORD PTR [rbx+0x24],eax
    0x2805249: mov    rdi,r14
    0x280524c: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2805251: mov    DWORD PTR [rbx+0x28],eax
    0x2805254: mov    rdi,r14
    0x2805257: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x280525c: mov    rdi,rax
    0x280525f: call   1ed7710 <GameCore::Unit::CombatModifiers::IsCannotAttack() const@plt>
    0x2805264: movzx  ecx,al
    0x2805267: movzx  eax,WORD PTR [rbx+0xb4]
    0x280526e: and    eax,0xfffe
    0x2805273: or     eax,ecx
    0x2805275: mov    WORD PTR [rbx+0xb4],ax
    0x280527c: movzx  ecx,BYTE PTR [r14+0x2c0]
    0x2805284: add    ecx,ecx
    0x2805286: and    eax,0xfffffffd
    0x2805289: or     eax,ecx
    0x280528b: mov    WORD PTR [rbx+0xb4],ax
    0x2805292: movzx  ecx,BYTE PTR [r14+0x2f0]
    0x280529a: shl    ecx,0x2
    0x280529d: and    eax,0xfffffffb
    0x28052a0: or     eax,ecx
    0x28052a2: mov    WORD PTR [rbx+0xb4],ax
    0x28052a9: movzx  ecx,BYTE PTR [r14+0x2d8]
    0x28052b1: shl    ecx,0x3
    0x28052b4: and    eax,0xfffffff7
    0x28052b7: or     eax,ecx
    0x28052b9: mov    WORD PTR [rbx+0xb4],ax
    0x28052c0: mov    rdi,r14
    0x28052c3: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x28052c8: mov    DWORD PTR [rbx+0x4c],eax
    0x28052cb: mov    rdi,r14
    0x28052ce: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x28052d3: mov    DWORD PTR [rbx+0x30],eax
    0x28052d6: xor    ebp,ebp
    0x28052d8: xor    esi,esi
    0x28052da: mov    rdi,r14
    0x28052dd: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x28052e2: mov    DWORD PTR [rbx+0x34],eax
    0x28052e5: mov    rdi,r14
    0x28052e8: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x28052ed: mov    DWORD PTR [rbx+0x38],eax
    0x28052f0: mov    rdi,r14
    0x28052f3: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x28052f8: mov    DWORD PTR [rbx+0x3c],eax
    0x28052fb: mov    rdi,r14
    0x28052fe: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2805303: mov    DWORD PTR [rbx+0x40],eax
    0x2805306: mov    rdi,r14
    0x2805309: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x280530e: mov    DWORD PTR [rbx+0x44],eax
    0x2805311: mov    rdi,r14
    0x2805314: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2805319: mov    ecx,eax
    0x280531b: mov    eax,0x0
    0x2805320: cmp    ecx,0xffffffff
    0x2805323: je     2805335
    0x2805325: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x280532a: mov    rdi,rax
    0x280532d: mov    rsi,r14
    0x2805330: call   1ea9580 <GameCore::Unit::Upgrade::Manager::GetUpgradeCost(GameCore::Unit::Instance const*) const@plt>
    0x2805335: mov    DWORD PTR [rbx+0x8c],eax
    0x280533b: mov    rdi,r14
    0x280533e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2805343: cmp    eax,0xffffffff
    0x2805346: je     280535a
    0x2805348: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x280534d: mov    rdi,rax
    0x2805350: mov    rsi,r14
    0x2805353: call   1f48ae0 <GameCore::Unit::Upgrade::Manager::GetUpgradeResourceCost(GameCore::Unit::Instance const*) const@plt>
    0x2805358: mov    ebp,eax
    0x280535a: mov    DWORD PTR [rbx+0x90],ebp
    0x2805360: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x2805365: mov    rdi,rax
    0x2805368: mov    rsi,r14
    0x280536b: call   1f32b50 <GameCore::Unit::Upgrade::Manager::ResourceForUpgrade(GameCore::Unit::Instance const*) const@plt>
    0x2805370: mov    DWORD PTR [rbx+0x94],eax
    0x2805376: mov    rdi,r14
    0x2805379: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x280537e: mov    rdi,rax
    0x2805381: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x2805386: mov    DWORD PTR [rbx+0x9c],eax
    0x280538c: mov    rdi,r14
    0x280538f: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x2805394: mov    rdi,rax
    0x2805397: call   1eac610 <GameCore::Unit::Archaeology::GetGreatWorkIndex() const@plt>
    0x280539c: mov    DWORD PTR [rbx+0x98],eax
    0x28053a2: mov    rdi,r14
    0x28053a5: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x28053aa: mov    rdi,rax
    0x28053ad: call   1fb0a50 <GameCore::Unit::Espionage::GetOperation() const@plt>
    0x28053b2: mov    DWORD PTR [rbx+0xa0],eax
    0x28053b8: mov    rdi,r14
    0x28053bb: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x28053c0: mov    rdi,rax
    0x28053c3: call   1e694d0 <GameCore::Unit::Espionage::GetOperationEndTurn() const@plt>
    0x28053c8: mov    DWORD PTR [rbx+0xa4],eax
    0x28053ce: mov    rdi,r14
    0x28053d1: call   1f98dd0 <GameCore::Unit::Instance::IsReadyToAutomate() const@plt>
    0x28053d6: movzx  eax,al
    0x28053d9: movzx  ecx,WORD PTR [rbx+0xb4]
    0x28053e0: shl    eax,0x4
    0x28053e3: and    ecx,0xffef
    0x28053e9: or     ecx,eax
    0x28053eb: mov    WORD PTR [rbx+0xb4],cx
    0x28053f2: mov    rdi,r14
    0x28053f5: call   1f6aeb0 <GameCore::Unit::Instance::IsReadyToSelect() const@plt>
    0x28053fa: movzx  eax,al
    0x28053fd: movzx  ecx,WORD PTR [rbx+0xb4]
    0x2805404: shl    eax,0x5
    0x2805407: and    ecx,0xffdf
    0x280540d: or     ecx,eax
    0x280540f: mov    WORD PTR [rbx+0xb4],cx
    0x2805416: mov    rdi,r14
    0x2805419: call   1e356f0 <GameCore::Unit::Instance::IsReadyToMove() const@plt>
    0x280541e: movzx  eax,al
    0x2805421: movzx  ecx,WORD PTR [rbx+0xb4]
    0x2805428: shl    eax,0x6
    0x280542b: and    ecx,0xffbf
    0x2805431: or     ecx,eax
    0x2805433: mov    WORD PTR [rbx+0xb4],cx
    0x280543a: mov    rdi,r14
    0x280543d: call   1f66b90 <GameCore::Unit::Instance::HasPendingOperations() const@plt>
    0x2805442: movzx  eax,al
    0x2805445: movzx  ecx,WORD PTR [rbx+0xb4]
    0x280544c: shl    eax,0x7
    0x280544f: and    ecx,0xff7f
    0x2805455: or     ecx,eax
    0x2805457: mov    WORD PTR [rbx+0xb4],cx
    0x280545e: mov    rdi,r14
    0x2805461: call   1f4d760 <GameCore::Unit::Instance::HasMovedIntoZOC() const@plt>
    0x2805466: movzx  eax,al
    0x2805469: movzx  ecx,WORD PTR [rbx+0xb4]
    0x2805470: shl    eax,0x8
    0x2805473: and    ecx,0xfeff
    0x2805479: or     ecx,eax
    0x280547b: mov    WORD PTR [rbx+0xb4],cx
    0x2805482: mov    rdi,r14
    0x2805485: call   1e0af60 <GameCore::Unit::Instance::GetFormationUnitCount() const@plt>
    0x280548a: mov    DWORD PTR [rbx+0x88],eax
    0x2805490: mov    rbp,rsp
    0x2805493: mov    rdi,rbp
    0x2805496: mov    rsi,r14
    0x2805499: call   1f462c0 <GameCore::Unit::Instance::GetFormationMovesRemaining() const@plt>
    0x280549e: lea    rdi,[rbx+0x58]
    0x28054a2: mov    rsi,rbp
    0x28054a5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28054aa: mov    rdi,r14
    0x28054ad: call   1eec360 <GameCore::Unit::Instance::GetFormationMaxMoves() const@plt>
    0x28054b2: mov    DWORD PTR [rbx+0x5c],eax
    0x28054b5: mov    rdi,r14
    0x28054b8: call   1e764f0 <GameCore::Unit::Instance::HasHiddenVisibility() const@plt>
    0x28054bd: movzx  eax,al
    0x28054c0: movzx  ecx,WORD PTR [rbx+0xb4]
    0x28054c7: shl    eax,0x9
    0x28054ca: and    ecx,0xfdff
    0x28054d0: or     ecx,eax
    0x28054d2: mov    WORD PTR [rbx+0xb4],cx
    0x28054d9: mov    rdi,r14
    0x28054dc: call   1eeee90 <GameCore::Unit::Instance::IgnoresZOC() const@plt>
    0x28054e1: movzx  eax,al
    0x28054e4: movzx  ecx,WORD PTR [rbx+0xb4]
    0x28054eb: shl    eax,0xa
    0x28054ee: and    ecx,0xfbff
    0x28054f4: or     ecx,eax
    0x28054f6: mov    WORD PTR [rbx+0xb4],cx
    0x28054fd: mov    rdi,r14
    0x2805500: call   1e487f0 <GameCore::Unit::Instance::GetAirSlots() const@plt>
    0x2805505: mov    DWORD PTR [rbx+0xa8],eax
    0x280550b: mov    rax,QWORD PTR [r14]
    0x280550e: mov    rdi,r14
    0x2805511: call   QWORD PTR [rax+0x30]
    0x2805514: add    rbx,0x10
    0x2805518: mov    rdi,rbx
    0x280551b: mov    rsi,rax
    0x280551e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2805523: add    rsp,0x10
    0x2805527: pop    rbx
    0x2805528: pop    r14
    0x280552a: pop    rbp
    0x280552b: ret
    */
    throw "TODO: reconstruct 0x2805100";
}
#endif // XP2 scaffold
