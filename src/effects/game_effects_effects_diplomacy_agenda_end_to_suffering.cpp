
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaEndToSuffering
// XP2 pending 0x2433d40
GameEffects::Effects::DiplomacyAgendaEndToSuffering::~DiplomacyAgendaEndToSuffering() {
    /* XP2 assembly
    0x2433d40: push   rbx
    0x2433d41: mov    rbx,rdi
    0x2433d44: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433d49: mov    rdi,rbx
    0x2433d4c: pop    rbx
    0x2433d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433d40";
}
// XP2 pending 0x24d6230
GameEffects::Effects::DiplomacyAgendaEndToSuffering::DiplomacyAgendaEndToSuffering() {
    /* XP2 assembly
    0x24d6230: push   rbx
    0x24d6231: mov    rbx,rdi
    0x24d6234: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d6239: mov    rax,QWORD PTR [rip+0x163de90]        # 3b140d0 <vtable for GameEffects::Effects::DiplomacyAgendaEndToSuffering+0xcddb8>
    0x24d6240: add    rax,0x10
    0x24d6244: mov    QWORD PTR [rbx],rax
    0x24d6247: pop    rbx
    0x24d6248: ret
    */
    throw "TODO: reconstruct 0x24d6230";
}
// XP2 pending 0x23615e0
const char * GameEffects::Effects::DiplomacyAgendaEndToSuffering::GetTypeName() {
    /* XP2 assembly
    0x23615e0: lea    rax,[rip+0xb387fe]        # 2e99de5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x46b5>
    0x23615e7: ret
    */
    throw "TODO: reconstruct 0x23615e0";
}
// XP2 pending 0x23615f0
void GameEffects::Effects::DiplomacyAgendaEndToSuffering::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23615f0: ret
    */
    throw "TODO: reconstruct 0x23615f0";
}
// XP2 pending 0x2361840
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2361840: push   rbp
    0x2361841: push   r15
    0x2361843: push   r14
    0x2361845: push   r13
    0x2361847: push   r12
    0x2361849: push   rbx
    0x236184a: sub    rsp,0x28
    0x236184e: mov    r14d,edx
    0x2361851: mov    r13,rsi
    0x2361854: mov    r15,rdi
    0x2361857: mov    rdi,QWORD PTR [r13+0x0]
    0x236185b: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2361860: mov    rdi,rax
    0x2361863: call   1e34c60 <GameCore::Player::Stats::GetNumCities() const@plt>
    0x2361868: mov    ebp,eax
    0x236186a: mov    rdi,QWORD PTR [r13+0x0]
    0x236186e: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2361873: xor    r12d,r12d
    0x2361876: test   ebp,ebp
    0x2361878: jle    2361a60
    0x236187e: test   al,al
    0x2361880: je     2361a60
    0x2361886: lea    rdi,[rip+0xb385f5]        # 2e99e82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4752>
    0x236188d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2361892: mov    ebx,eax
    0x2361894: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2361899: mov    rdi,rax
    0x236189c: mov    esi,ebx
    0x236189e: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x23618a3: test   rax,rax
    0x23618a6: je     2361a60
    0x23618ac: mov    DWORD PTR [rsp+0x4],r14d
    0x23618b1: mov    DWORD PTR [rsp+0x14],ebp
    0x23618b5: mov    rdi,rax
    0x23618b8: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x23618bd: mov    ebp,eax
    0x23618bf: mov    rdi,QWORD PTR [r13+0x0]
    0x23618c3: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23618c8: xor    ebx,ebx
    0x23618ca: xor    edx,edx
    0x23618cc: mov    ecx,0x1
    0x23618d1: mov    r8d,0x1
    0x23618d7: mov    rdi,rax
    0x23618da: mov    esi,ebp
    0x23618dc: call   1e77de0 <GameCore::Player::Stats::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool, bool) const@plt>
    0x23618e1: mov    r14d,eax
    0x23618e4: call   1e52cd0 <GameCore::City::Manager::GetGameAverageCitySize()@plt>
    0x23618e9: mov    ebp,eax
    0x23618eb: mov    rdi,QWORD PTR [r13+0x0]
    0x23618ef: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x23618f4: mov    r12,rax
    0x23618f7: mov    rdi,r12
    0x23618fa: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x23618ff: mov    QWORD PTR [rsp+0x18],rax
    0x2361904: mov    rdi,r12
    0x2361907: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x236190c: mov    QWORD PTR [rsp+0x8],rax
    0x2361911: lea    rdi,[rsp+0x18]
    0x2361916: lea    rsi,[rsp+0x8]
    0x236191b: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2361920: xorps  xmm0,xmm0
    0x2361923: test   al,al
    0x2361925: je     236198e
    0x2361927: mov    DWORD PTR [rsp+0x10],r14d
    0x236192c: mov    QWORD PTR [rsp+0x20],r15
    0x2361931: lea    r14,[rsp+0x18]
    0x2361936: lea    r15,[rsp+0x8]
    0x236193b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2361940: mov    rdi,r14
    0x2361943: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2361948: mov    rdi,rax
    0x236194b: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2361950: xor    ecx,ecx
    0x2361952: cmp    eax,ebp
    0x2361954: setg   cl
    0x2361957: add    ebx,ecx
    0x2361959: mov    rdi,r14
    0x236195c: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2361961: mov    rdi,r12
    0x2361964: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2361969: mov    QWORD PTR [rsp+0x8],rax
    0x236196e: mov    rdi,r14
    0x2361971: mov    rsi,r15
    0x2361974: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2361979: test   al,al
    0x236197b: jne    2361940
    0x236197d: xorps  xmm0,xmm0
    0x2361980: cvtsi2ss xmm0,ebx
    0x2361984: mov    r15,QWORD PTR [rsp+0x20]
    0x2361989: mov    r14d,DWORD PTR [rsp+0x10]
    0x236198e: cvtsi2ss xmm1,r14d
    0x2361993: mov    eax,DWORD PTR [rsp+0x14]
    0x2361997: cvtsi2ss xmm3,eax
    0x236199b: divss  xmm1,xmm3
    0x236199f: movss  xmm2,DWORD PTR [r15+0x7c]
    0x23619a5: divss  xmm0,xmm3
    0x23619a9: movss  xmm3,DWORD PTR [r15+0x84]
    0x23619b2: ucomiss xmm3,xmm0
    0x23619b5: setbe  cl
    0x23619b8: ucomiss xmm2,xmm1
    0x23619bb: movss  xmm4,DWORD PTR [r15+0x78]
    0x23619c1: setbe  bl
    0x23619c4: movss  xmm5,DWORD PTR [r15+0x80]
    0x23619cd: jbe    23619dc
    0x23619cf: test   cl,cl
    0x23619d1: jne    23619dc
    0x23619d3: mov    r12d,DWORD PTR [r15+0x8c]
    0x23619da: jmp    2361a5b
    0x23619dc: ucomiss xmm0,xmm5
    0x23619df: setbe  dil
    0x23619e3: ucomiss xmm1,xmm4
    0x23619e6: setbe  sil
    0x23619ea: jbe    23619fa
    0x23619ec: test   dil,dil
    0x23619ef: jne    23619fa
    0x23619f1: mov    r12d,DWORD PTR [r15+0x88]
    0x23619f8: jmp    2361a5b
    0x23619fa: ucomiss xmm0,xmm5
    0x23619fd: seta   dl
    0x2361a00: ucomiss xmm1,xmm4
    0x2361a03: seta   al
    0x2361a06: or     dl,bl
    0x2361a08: cmp    dl,0x1
    0x2361a0b: jne    2361a47
    0x2361a0d: or     al,cl
    0x2361a0f: je     2361a47
    0x2361a11: ucomiss xmm3,xmm0
    0x2361a14: seta   cl
    0x2361a17: ucomiss xmm2,xmm1
    0x2361a1a: seta   al
    0x2361a1d: or     al,dil
    0x2361a20: cmp    al,0x1
    0x2361a22: mov    r14d,DWORD PTR [rsp+0x4]
    0x2361a27: jne    2361a31
    0x2361a29: xor    r12d,r12d
    0x2361a2c: or     cl,sil
    0x2361a2f: jne    2361a60
    0x2361a31: mov    eax,DWORD PTR [r15+0x88]
    0x2361a38: mov    r12d,eax
    0x2361a3b: shr    r12d,0x1f
    0x2361a3f: add    r12d,eax
    0x2361a42: sar    r12d,1
    0x2361a45: jmp    2361a60
    0x2361a47: mov    eax,DWORD PTR [r15+0x8c]
    0x2361a4e: mov    r12d,eax
    0x2361a51: shr    r12d,0x1f
    0x2361a55: add    r12d,eax
    0x2361a58: sar    r12d,1
    0x2361a5b: mov    r14d,DWORD PTR [rsp+0x4]
    0x2361a60: mov    rdi,r15
    0x2361a63: mov    esi,r12d
    0x2361a66: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2361a6b: mov    rdi,r15
    0x2361a6e: mov    rsi,r13
    0x2361a71: mov    edx,r14d
    0x2361a74: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2361a79: mov    al,0x1
    0x2361a7b: add    rsp,0x28
    0x2361a7f: pop    rbx
    0x2361a80: pop    r12
    0x2361a82: pop    r13
    0x2361a84: pop    r14
    0x2361a86: pop    r15
    0x2361a88: pop    rbp
    0x2361a89: ret
    */
    throw "TODO: reconstruct 0x2361840";
}
// XP2 pending 0x2361a90
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2361a90: mov    al,0x1
    0x2361a92: ret
    */
    throw "TODO: reconstruct 0x2361a90";
}
// XP2 pending 0x2361aa0
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::SupportsRemove() const {
    /* XP2 assembly
    0x2361aa0: xor    eax,eax
    0x2361aa2: ret
    */
    throw "TODO: reconstruct 0x2361aa0";
}
// XP2 pending 0x2361ab0
void GameEffects::Effects::DiplomacyAgendaEndToSuffering::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2361ab0: push   rbx
    0x2361ab1: sub    rsp,0x10
    0x2361ab5: mov    rax,QWORD PTR [rcx]
    0x2361ab8: mov    QWORD PTR [rsp],rax
    0x2361abc: mov    rax,QWORD PTR [rcx+0x8]
    0x2361ac0: mov    QWORD PTR [rsp+0x8],rax
    0x2361ac5: test   rax,rax
    0x2361ac8: je     2361ad3
    0x2361aca: lock add QWORD PTR [rax+0x8],0x1
    0x2361ad3: mov    rcx,rsp
    0x2361ad6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2361adb: mov    rdi,rsp
    0x2361ade: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361ae3: add    rsp,0x10
    0x2361ae7: pop    rbx
    0x2361ae8: ret
    0x2361ae9: mov    rbx,rax
    0x2361aec: mov    rdi,rsp
    0x2361aef: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361af4: mov    rdi,rbx
    0x2361af7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2361ab0";
}
// XP2 pending 0x2433d60
const char * GameEffects::Effects::DiplomacyAgendaEndToSuffering::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433d60: lea    rax,[rip+0xa71b0d]        # 2ea5874 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10144>
    0x2433d67: ret
    */
    throw "TODO: reconstruct 0x2433d60";
}
// XP2 pending 0x2361600
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2361600: push   rbx
    0x2361601: sub    rsp,0x90
    0x2361608: mov    rbx,rdi
    0x236160b: lea    rdi,[rsp+0x10]
    0x2361610: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2361615: lea    rsi,[rip+0xb387f2]        # 2e99e0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x46de>
    0x236161c: lea    rdi,[rsp+0x80]
    0x2361624: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361629: mov    rdi,rsp
    0x236162c: mov    esi,0x32
    0x2361631: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361636: mov    rdx,QWORD PTR [rsp+0x80]
    0x236163e: mov    rcx,QWORD PTR [rsp+0x88]
    0x2361646: lea    rdi,[rsp+0x8]
    0x236164b: lea    rsi,[rsp+0x10]
    0x2361650: mov    r8,rsp
    0x2361653: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361658: lea    rdi,[rsp+0x8]
    0x236165d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2361662: mulss  xmm0,DWORD PTR [rip+0xa9c51a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x236166a: movss  DWORD PTR [rbx+0x78],xmm0
    0x236166f: lea    rsi,[rip+0xb387b1]        # 2e99e27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x46f7>
    0x2361676: lea    rdi,[rsp+0x70]
    0x236167b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361680: mov    rdi,rsp
    0x2361683: mov    esi,0x19
    0x2361688: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236168d: mov    rdx,QWORD PTR [rsp+0x70]
    0x2361692: mov    rcx,QWORD PTR [rsp+0x78]
    0x2361697: lea    rdi,[rsp+0x8]
    0x236169c: lea    rsi,[rsp+0x10]
    0x23616a1: mov    r8,rsp
    0x23616a4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23616a9: lea    rdi,[rsp+0x8]
    0x23616ae: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x23616b3: mulss  xmm0,DWORD PTR [rip+0xa9c4c9]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23616bb: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23616c0: lea    rsi,[rip+0xb38780]        # 2e99e47 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4717>
    0x23616c7: lea    rdi,[rsp+0x60]
    0x23616cc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23616d1: mov    rdi,rsp
    0x23616d4: mov    esi,0x41
    0x23616d9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23616de: mov    rdx,QWORD PTR [rsp+0x60]
    0x23616e3: mov    rcx,QWORD PTR [rsp+0x68]
    0x23616e8: lea    rdi,[rsp+0x8]
    0x23616ed: lea    rsi,[rsp+0x10]
    0x23616f2: mov    r8,rsp
    0x23616f5: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23616fa: lea    rdi,[rsp+0x8]
    0x23616ff: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2361704: mulss  xmm0,DWORD PTR [rip+0xa9c478]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x236170c: movss  DWORD PTR [rbx+0x80],xmm0
    0x2361714: lea    rsi,[rip+0xb38746]        # 2e99e61 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4731>
    0x236171b: lea    rdi,[rsp+0x50]
    0x2361720: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361725: mov    rdi,rsp
    0x2361728: mov    esi,0x23
    0x236172d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361732: mov    rdx,QWORD PTR [rsp+0x50]
    0x2361737: mov    rcx,QWORD PTR [rsp+0x58]
    0x236173c: lea    rdi,[rsp+0x8]
    0x2361741: lea    rsi,[rsp+0x10]
    0x2361746: mov    r8,rsp
    0x2361749: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236174e: lea    rdi,[rsp+0x8]
    0x2361753: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2361758: mulss  xmm0,DWORD PTR [rip+0xa9c424]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2361760: movss  DWORD PTR [rbx+0x84],xmm0
    0x2361768: lea    rsi,[rip+0xb384c3]        # 2e99c32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4502>
    0x236176f: lea    rdi,[rsp+0x40]
    0x2361774: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361779: mov    rdi,rsp
    0x236177c: mov    esi,0x8
    0x2361781: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361786: mov    rdx,QWORD PTR [rsp+0x40]
    0x236178b: mov    rcx,QWORD PTR [rsp+0x48]
    0x2361790: lea    rdi,[rsp+0x8]
    0x2361795: lea    rsi,[rsp+0x10]
    0x236179a: mov    r8,rsp
    0x236179d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23617a2: lea    rdi,[rsp+0x8]
    0x23617a7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23617ac: mov    DWORD PTR [rbx+0x88],eax
    0x23617b2: lea    rsi,[rip+0xb3848d]        # 2e99c46 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4516>
    0x23617b9: lea    rdi,[rsp+0x30]
    0x23617be: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23617c3: mov    rdi,rsp
    0x23617c6: mov    esi,0xfffffff8
    0x23617cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23617d0: mov    rdx,QWORD PTR [rsp+0x30]
    0x23617d5: mov    rcx,QWORD PTR [rsp+0x38]
    0x23617da: lea    rdi,[rsp+0x8]
    0x23617df: lea    rsi,[rsp+0x10]
    0x23617e4: mov    r8,rsp
    0x23617e7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23617ec: lea    rdi,[rsp+0x8]
    0x23617f1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23617f6: mov    DWORD PTR [rbx+0x8c],eax
    0x23617fc: lea    rdi,[rsp+0x10]
    0x2361801: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2361806: mov    al,0x1
    0x2361808: add    rsp,0x90
    0x236180f: pop    rbx
    0x2361810: ret
    0x2361811: jmp    2361827
    0x2361813: jmp    2361827
    0x2361815: jmp    2361827
    0x2361817: jmp    2361827
    0x2361819: jmp    2361827
    0x236181b: jmp    2361827
    0x236181d: jmp    2361827
    0x236181f: jmp    2361827
    0x2361821: jmp    2361827
    0x2361823: jmp    2361827
    0x2361825: jmp    2361827
    0x2361827: mov    rbx,rax
    0x236182a: lea    rdi,[rsp+0x10]
    0x236182f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2361834: mov    rdi,rbx
    0x2361837: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2361600";
}
#endif // XP2 scaffold
