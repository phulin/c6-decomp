
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaAyyubidDynasty
// XP2 pending 0x2433cb0
GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::~DiplomacyAgendaAyyubidDynasty() {
    /* XP2 assembly
    0x2433cb0: push   rbx
    0x2433cb1: mov    rbx,rdi
    0x2433cb4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433cb9: mov    rdi,rbx
    0x2433cbc: pop    rbx
    0x2433cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433cb0";
}
// XP2 pending 0x24d50c0
GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::DiplomacyAgendaAyyubidDynasty() {
    /* XP2 assembly
    0x24d50c0: push   rbx
    0x24d50c1: mov    rbx,rdi
    0x24d50c4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d50c9: mov    rax,QWORD PTR [rip+0x1630e78]        # 3b05f48 <vtable for GameEffects::Effects::DiplomacyAgendaAyyubidDynasty+0xbfe70>
    0x24d50d0: add    rax,0x10
    0x24d50d4: mov    QWORD PTR [rbx],rax
    0x24d50d7: pop    rbx
    0x24d50d8: ret
    */
    throw "TODO: reconstruct 0x24d50c0";
}
// XP2 pending 0x2360750
const char * GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::GetTypeName() {
    /* XP2 assembly
    0x2360750: lea    rax,[rip+0xb39503]        # 2e99c5a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x452a>
    0x2360757: ret
    */
    throw "TODO: reconstruct 0x2360750";
}
// XP2 pending 0x2360760
void GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2360760: ret
    */
    throw "TODO: reconstruct 0x2360760";
}
// XP2 pending 0x2360890
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2360890: push   rbp
    0x2360891: push   r15
    0x2360893: push   r14
    0x2360895: push   r12
    0x2360897: push   rbx
    0x2360898: mov    r14d,edx
    0x236089b: mov    rbx,rsi
    0x236089e: mov    rbp,rdi
    0x23608a1: mov    rdi,QWORD PTR [rbx]
    0x23608a4: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23608a9: xor    r15d,r15d
    0x23608ac: test   al,al
    0x23608ae: je     2360947
    0x23608b4: mov    rdi,rbp
    0x23608b7: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23608bc: mov    rdi,rax
    0x23608bf: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x23608c4: mov    rdi,rax
    0x23608c7: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x23608cc: mov    r12d,eax
    0x23608cf: cmp    r12d,0xffffffff
    0x23608d3: je     2360947
    0x23608d5: mov    rdi,QWORD PTR [rbx]
    0x23608d8: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x23608dd: mov    rdi,rax
    0x23608e0: call   1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    0x23608e5: test   al,al
    0x23608e7: je     236090c
    0x23608e9: mov    r15d,DWORD PTR [rbp+0x7c]
    0x23608ed: mov    rdi,QWORD PTR [rbx]
    0x23608f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23608f5: mov    esi,eax
    0x23608f7: mov    edx,r12d
    0x23608fa: call   1eafed0 <GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::AtWarWithOurReligion(GameCore::PlayerTypes, GameCore::ReligionTypes)@plt>
    0x23608ff: test   al,al
    0x2360901: je     2360947
    0x2360903: add    r15d,DWORD PTR [rbp+0x80]
    0x236090a: jmp    2360947
    0x236090c: mov    rdi,rbp
    0x236090f: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2360914: mov    rdi,rax
    0x2360917: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x236091c: mov    rdi,rax
    0x236091f: call   1ef22a0 <GameCore::Player::Religion::GetWorshipBuilding() const@plt>
    0x2360924: mov    r12d,eax
    0x2360927: cmp    r12d,0xffffffff
    0x236092b: je     2360947
    0x236092d: mov    rdi,QWORD PTR [rbx]
    0x2360930: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360935: mov    esi,eax
    0x2360937: mov    edx,r12d
    0x236093a: call   1e66800 <GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::HasOurReligiousBuilding(GameCore::PlayerTypes, GameCore::BuildingTypes)@plt>
    0x236093f: test   al,al
    0x2360941: je     2360947
    0x2360943: mov    r15d,DWORD PTR [rbp+0x78]
    0x2360947: mov    rdi,rbp
    0x236094a: mov    esi,r15d
    0x236094d: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2360952: mov    rdi,rbp
    0x2360955: mov    rsi,rbx
    0x2360958: mov    edx,r14d
    0x236095b: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2360960: mov    al,0x1
    0x2360962: pop    rbx
    0x2360963: pop    r12
    0x2360965: pop    r14
    0x2360967: pop    r15
    0x2360969: pop    rbp
    0x236096a: ret
    */
    throw "TODO: reconstruct 0x2360890";
}
// XP2 pending 0x2360ab0
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2360ab0: mov    al,0x1
    0x2360ab2: ret
    */
    throw "TODO: reconstruct 0x2360ab0";
}
// XP2 pending 0x2360ac0
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::SupportsRemove() const {
    /* XP2 assembly
    0x2360ac0: xor    eax,eax
    0x2360ac2: ret
    */
    throw "TODO: reconstruct 0x2360ac0";
}
// XP2 pending 0x2360ad0
void GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360ad0: push   r14
    0x2360ad2: push   rbx
    0x2360ad3: sub    rsp,0x18
    0x2360ad7: mov    rbx,rsi
    0x2360ada: mov    r14,rdi
    0x2360add: mov    rax,QWORD PTR [rcx]
    0x2360ae0: mov    QWORD PTR [rsp+0x8],rax
    0x2360ae5: mov    rax,QWORD PTR [rcx+0x8]
    0x2360ae9: mov    QWORD PTR [rsp+0x10],rax
    0x2360aee: test   rax,rax
    0x2360af1: je     2360afc
    0x2360af3: lock add QWORD PTR [rax+0x8],0x1
    0x2360afc: lea    rcx,[rsp+0x8]
    0x2360b01: mov    rdi,r14
    0x2360b04: mov    rsi,rbx
    0x2360b07: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2360b0c: lea    rdi,[rsp+0x8]
    0x2360b11: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360b16: mov    esi,DWORD PTR [r14+0x78]
    0x2360b1a: mov    rdi,rbx
    0x2360b1d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2360b22: mov    esi,DWORD PTR [r14+0x7c]
    0x2360b26: mov    rdi,rax
    0x2360b29: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2360b2e: mov    esi,DWORD PTR [r14+0x80]
    0x2360b35: mov    rdi,rax
    0x2360b38: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2360b3d: mov    rdi,rbx
    0x2360b40: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2360b45: lea    esi,[rax-0x2]
    0x2360b48: lea    rdx,[rip+0xb39133]        # 2e99c82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4552>
    0x2360b4f: mov    rdi,rbx
    0x2360b52: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2360b57: mov    rdi,rbx
    0x2360b5a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2360b5f: lea    esi,[rax-0x1]
    0x2360b62: lea    rdx,[rip+0xb3912a]        # 2e99c93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4563>
    0x2360b69: mov    rdi,rbx
    0x2360b6c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2360b71: mov    rdi,rbx
    0x2360b74: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2360b79: lea    rdx,[rip+0xb3912f]        # 2e99caf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x457f>
    0x2360b80: mov    rdi,rbx
    0x2360b83: mov    esi,eax
    0x2360b85: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2360b8a: add    rsp,0x18
    0x2360b8e: pop    rbx
    0x2360b8f: pop    r14
    0x2360b91: ret
    0x2360b92: mov    rbx,rax
    0x2360b95: lea    rdi,[rsp+0x8]
    0x2360b9a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360b9f: mov    rdi,rbx
    0x2360ba2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360ad0";
}
// XP2 pending 0x2433cd0
const char * GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433cd0: lea    rax,[rip+0xa71b22]        # 2ea57f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x100c9>
    0x2433cd7: ret
    */
    throw "TODO: reconstruct 0x2433cd0";
}
// XP2 pending 0x2360770
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2360770: push   rbx
    0x2360771: sub    rsp,0x60
    0x2360775: mov    rbx,rdi
    0x2360778: lea    rdi,[rsp+0x40]
    0x236077d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2360782: lea    rsi,[rip+0xb394f9]        # 2e99c82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4552>
    0x2360789: lea    rdi,[rsp+0x30]
    0x236078e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360793: mov    rdi,rsp
    0x2360796: mov    esi,0x8
    0x236079b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23607a0: mov    rdx,QWORD PTR [rsp+0x30]
    0x23607a5: mov    rcx,QWORD PTR [rsp+0x38]
    0x23607aa: lea    rdi,[rsp+0x8]
    0x23607af: lea    rsi,[rsp+0x40]
    0x23607b4: mov    r8,rsp
    0x23607b7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23607bc: lea    rdi,[rsp+0x8]
    0x23607c1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23607c6: mov    DWORD PTR [rbx+0x78],eax
    0x23607c9: lea    rsi,[rip+0xb394c3]        # 2e99c93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4563>
    0x23607d0: lea    rdi,[rsp+0x20]
    0x23607d5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23607da: mov    rdi,rsp
    0x23607dd: mov    esi,0xfffffffc
    0x23607e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23607e7: mov    rdx,QWORD PTR [rsp+0x20]
    0x23607ec: mov    rcx,QWORD PTR [rsp+0x28]
    0x23607f1: lea    rdi,[rsp+0x8]
    0x23607f6: lea    rsi,[rsp+0x40]
    0x23607fb: mov    r8,rsp
    0x23607fe: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360803: lea    rdi,[rsp+0x8]
    0x2360808: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236080d: mov    DWORD PTR [rbx+0x7c],eax
    0x2360810: lea    rsi,[rip+0xb39498]        # 2e99caf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x457f>
    0x2360817: lea    rdi,[rsp+0x10]
    0x236081c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360821: mov    rdi,rsp
    0x2360824: mov    esi,0xfffffff8
    0x2360829: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236082e: mov    rdx,QWORD PTR [rsp+0x10]
    0x2360833: mov    rcx,QWORD PTR [rsp+0x18]
    0x2360838: lea    rdi,[rsp+0x8]
    0x236083d: lea    rsi,[rsp+0x40]
    0x2360842: mov    r8,rsp
    0x2360845: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236084a: lea    rdi,[rsp+0x8]
    0x236084f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2360854: mov    DWORD PTR [rbx+0x80],eax
    0x236085a: lea    rdi,[rsp+0x40]
    0x236085f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2360864: mov    al,0x1
    0x2360866: add    rsp,0x60
    0x236086a: pop    rbx
    0x236086b: ret
    0x236086c: jmp    2360876
    0x236086e: jmp    2360876
    0x2360870: jmp    2360876
    0x2360872: jmp    2360876
    0x2360874: jmp    2360876
    0x2360876: mov    rbx,rax
    0x2360879: lea    rdi,[rsp+0x40]
    0x236087e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2360883: mov    rdi,rbx
    0x2360886: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360770";
}
// XP2 pending 0x2360a00
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::HasOurReligiousBuilding(GameCore::PlayerTypes ePlayer, GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x2360a00: push   rbp
    0x2360a01: push   r14
    0x2360a03: push   rbx
    0x2360a04: sub    rsp,0x10
    0x2360a08: mov    ebp,edx
    0x2360a0a: mov    edi,esi
    0x2360a0c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2360a11: mov    rdi,rax
    0x2360a14: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2360a19: mov    rdi,rax
    0x2360a1c: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2360a21: mov    rbx,rax
    0x2360a24: mov    rdi,rbx
    0x2360a27: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x2360a2c: mov    QWORD PTR [rsp+0x8],rax
    0x2360a31: mov    rdi,rbx
    0x2360a34: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x2360a39: mov    QWORD PTR [rsp],rax
    0x2360a3d: lea    rdi,[rsp+0x8]
    0x2360a42: mov    rsi,rsp
    0x2360a45: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2360a4a: test   al,al
    0x2360a4c: je     2360a95
    0x2360a4e: lea    rbx,[rsp+0x8]
    0x2360a53: mov    r14,rsp
    0x2360a56: cs nop WORD PTR [rax+rax*1+0x0]
    0x2360a60: mov    rdi,rbx
    0x2360a63: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2360a68: mov    rdi,rax
    0x2360a6b: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2360a70: mov    rdi,rax
    0x2360a73: mov    esi,ebp
    0x2360a75: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x2360a7a: test   al,al
    0x2360a7c: jne    2360a99
    0x2360a7e: mov    rdi,rbx
    0x2360a81: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2360a86: mov    rdi,rbx
    0x2360a89: mov    rsi,r14
    0x2360a8c: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2360a91: test   al,al
    0x2360a93: jne    2360a60
    0x2360a95: xor    eax,eax
    0x2360a97: jmp    2360a9b
    0x2360a99: mov    al,0x1
    0x2360a9b: add    rsp,0x10
    0x2360a9f: pop    rbx
    0x2360aa0: pop    r14
    0x2360aa2: pop    rbp
    0x2360aa3: ret
    */
    throw "TODO: reconstruct 0x2360a00";
}
// XP2 pending 0x2360970
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::AtWarWithOurReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion) {
    /* XP2 assembly
    0x2360970: push   rbp
    0x2360971: push   r15
    0x2360973: push   r14
    0x2360975: push   r12
    0x2360977: push   rbx
    0x2360978: mov    r14d,edx
    0x236097b: mov    edi,esi
    0x236097d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2360982: mov    r15,rax
    0x2360985: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x236098a: mov    rdi,rax
    0x236098d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2360992: mov    rbx,rax
    0x2360995: mov    rdi,rbx
    0x2360998: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x236099d: mov    rbp,rax
    0x23609a0: mov    rdi,rbx
    0x23609a3: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23609a8: mov    r12,rax
    0x23609ab: cmp    rbp,r12
    0x23609ae: je     23609f1
    0x23609b0: mov    rdi,r15
    0x23609b3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23609b8: mov    rbx,rax
    0x23609bb: mov    rdi,QWORD PTR [rbp+0x0]
    0x23609bf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23609c4: mov    rdi,rbx
    0x23609c7: mov    esi,eax
    0x23609c9: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x23609ce: test   al,al
    0x23609d0: je     23609e8
    0x23609d2: mov    rdi,QWORD PTR [rbp+0x0]
    0x23609d6: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x23609db: mov    rdi,rax
    0x23609de: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x23609e3: cmp    eax,r14d
    0x23609e6: je     23609f5
    0x23609e8: add    rbp,0x8
    0x23609ec: cmp    r12,rbp
    0x23609ef: jne    23609b0
    0x23609f1: xor    eax,eax
    0x23609f3: jmp    23609f7
    0x23609f5: mov    al,0x1
    0x23609f7: pop    rbx
    0x23609f8: pop    r12
    0x23609fa: pop    r14
    0x23609fc: pop    r15
    0x23609fe: pop    rbp
    0x23609ff: ret
    */
    throw "TODO: reconstruct 0x2360970";
}
#endif // XP2 scaffold
