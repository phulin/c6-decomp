
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard
// XP2 pending 0x2433f50
GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::~DiplomacyAgendaPerpetuallyOnGuard() {
    /* XP2 assembly
    0x2433f50: push   rbx
    0x2433f51: mov    rbx,rdi
    0x2433f54: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433f59: mov    rdi,rbx
    0x2433f5c: pop    rbx
    0x2433f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433f50";
}
// XP2 pending 0x24da200
GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::DiplomacyAgendaPerpetuallyOnGuard() {
    /* XP2 assembly
    0x24da200: push   rbx
    0x24da201: mov    rbx,rdi
    0x24da204: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24da209: mov    rax,QWORD PTR [rip+0x1641e68]        # 3b1c078 <vtable for GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard+0xd5520>
    0x24da210: add    rax,0x10
    0x24da214: mov    QWORD PTR [rbx],rax
    0x24da217: pop    rbx
    0x24da218: ret
    */
    throw "TODO: reconstruct 0x24da200";
}
// XP2 pending 0x23646e0
const char * GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::GetTypeName() {
    /* XP2 assembly
    0x23646e0: lea    rax,[rip+0xb35e3a]        # 2e9a521 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4df1>
    0x23646e7: ret
    */
    throw "TODO: reconstruct 0x23646e0";
}
// XP2 pending 0x23646f0
void GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23646f0: ret
    */
    throw "TODO: reconstruct 0x23646f0";
}
// XP2 pending 0x2364790
bool GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2364790: push   rbp
    0x2364791: push   r15
    0x2364793: push   r14
    0x2364795: push   r13
    0x2364797: push   r12
    0x2364799: push   rbx
    0x236479a: sub    rsp,0x28
    0x236479e: mov    ebx,edx
    0x23647a0: mov    rbp,rsi
    0x23647a3: mov    r13,rdi
    0x23647a6: mov    rdi,QWORD PTR [rbp+0x0]
    0x23647aa: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23647af: xor    esi,esi
    0x23647b1: test   al,al
    0x23647b3: je     23648d3
    0x23647b9: mov    DWORD PTR [rsp+0xc],ebx
    0x23647bd: mov    QWORD PTR [rsp+0x20],rbp
    0x23647c2: mov    rdi,QWORD PTR [rbp+0x0]
    0x23647c6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23647cb: mov    rbx,rax
    0x23647ce: mov    rdi,rbx
    0x23647d1: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x23647d6: mov    QWORD PTR [rsp+0x18],rax
    0x23647db: mov    rdi,rbx
    0x23647de: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x23647e3: mov    QWORD PTR [rsp+0x10],rax
    0x23647e8: lea    rdi,[rsp+0x18]
    0x23647ed: lea    rsi,[rsp+0x10]
    0x23647f2: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23647f7: xor    r15d,r15d
    0x23647fa: test   al,al
    0x23647fc: je     23648bb
    0x2364802: xor    r15d,r15d
    0x2364805: lea    rbx,[rsp+0x18]
    0x236480a: lea    r12,[rsp+0x10]
    0x236480f: nop
    0x2364810: mov    rdi,rbx
    0x2364813: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2364818: mov    rbp,rax
    0x236481b: mov    esi,0x1
    0x2364820: mov    rdi,rbp
    0x2364823: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x2364828: test   al,al
    0x236482a: je     23648a0
    0x236482c: mov    rdi,rbp
    0x236482f: call   1f13960 <GameCore::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x2364834: mov    ebp,eax
    0x2364836: mov    rdi,r13
    0x2364839: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x236483e: mov    rdi,rax
    0x2364841: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2364846: mov    r14,rax
    0x2364849: mov    rdi,r14
    0x236484c: mov    esi,ebp
    0x236484e: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2364853: test   al,al
    0x2364855: jne    23648a0
    0x2364857: mov    rdi,r14
    0x236485a: mov    esi,ebp
    0x236485c: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2364861: test   al,al
    0x2364863: jne    23648a0
    0x2364865: mov    edi,ebp
    0x2364867: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x236486c: mov    rdi,rax
    0x236486f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2364874: mov    rbp,rax
    0x2364877: mov    rdi,r13
    0x236487a: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x236487f: mov    rdi,rax
    0x2364882: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2364887: mov    rdi,rbp
    0x236488a: mov    esi,eax
    0x236488c: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2364891: xor    al,0x1
    0x2364893: movzx  eax,al
    0x2364896: add    r15d,eax
    0x2364899: nop    DWORD PTR [rax+0x0]
    0x23648a0: mov    rdi,rbx
    0x23648a3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23648a8: mov    rdi,rbx
    0x23648ab: mov    rsi,r12
    0x23648ae: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23648b3: test   al,al
    0x23648b5: jne    2364810
    0x23648bb: cvtsi2ss xmm0,r15d
    0x23648c0: mulss  xmm0,DWORD PTR [r13+0x78]
    0x23648c6: cvttss2si esi,xmm0
    0x23648ca: mov    ebx,DWORD PTR [rsp+0xc]
    0x23648ce: mov    rbp,QWORD PTR [rsp+0x20]
    0x23648d3: mov    rdi,r13
    0x23648d6: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23648db: mov    rdi,r13
    0x23648de: mov    rsi,rbp
    0x23648e1: mov    edx,ebx
    0x23648e3: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23648e8: mov    al,0x1
    0x23648ea: add    rsp,0x28
    0x23648ee: pop    rbx
    0x23648ef: pop    r12
    0x23648f1: pop    r13
    0x23648f3: pop    r14
    0x23648f5: pop    r15
    0x23648f7: pop    rbp
    0x23648f8: ret
    */
    throw "TODO: reconstruct 0x2364790";
}
// XP2 pending 0x2364900
bool GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2364900: mov    al,0x1
    0x2364902: ret
    */
    throw "TODO: reconstruct 0x2364900";
}
// XP2 pending 0x2364910
bool GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::SupportsRemove() const {
    /* XP2 assembly
    0x2364910: xor    eax,eax
    0x2364912: ret
    */
    throw "TODO: reconstruct 0x2364910";
}
// XP2 pending 0x2364920
void GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2364920: push   rbx
    0x2364921: sub    rsp,0x10
    0x2364925: mov    rax,QWORD PTR [rcx]
    0x2364928: mov    QWORD PTR [rsp],rax
    0x236492c: mov    rax,QWORD PTR [rcx+0x8]
    0x2364930: mov    QWORD PTR [rsp+0x8],rax
    0x2364935: test   rax,rax
    0x2364938: je     2364943
    0x236493a: lock add QWORD PTR [rax+0x8],0x1
    0x2364943: mov    rcx,rsp
    0x2364946: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236494b: mov    rdi,rsp
    0x236494e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364953: add    rsp,0x10
    0x2364957: pop    rbx
    0x2364958: ret
    0x2364959: mov    rbx,rax
    0x236495c: mov    rdi,rsp
    0x236495f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364964: mov    rdi,rbx
    0x2364967: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2364920";
}
// XP2 pending 0x2433f70
const char * GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433f70: lea    rax,[rip+0xa71a2b]        # 2ea59a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10272>
    0x2433f77: ret
    */
    throw "TODO: reconstruct 0x2433f70";
}
// XP2 pending 0x2364700
bool GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2364700: push   rbx
    0x2364701: sub    rsp,0x40
    0x2364705: mov    rbx,rdi
    0x2364708: lea    rdi,[rsp+0x20]
    0x236470d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2364712: lea    rsi,[rip+0xb35e35]        # 2e9a54e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e1e>
    0x2364719: lea    rdi,[rsp+0x10]
    0x236471e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364723: mov    rdi,rsp
    0x2364726: mov    esi,0xfffffffe
    0x236472b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364730: mov    rdx,QWORD PTR [rsp+0x10]
    0x2364735: mov    rcx,QWORD PTR [rsp+0x18]
    0x236473a: lea    rdi,[rsp+0x8]
    0x236473f: lea    rsi,[rsp+0x20]
    0x2364744: mov    r8,rsp
    0x2364747: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236474c: lea    rdi,[rsp+0x8]
    0x2364751: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2364756: movss  DWORD PTR [rbx+0x78],xmm0
    0x236475b: lea    rdi,[rsp+0x20]
    0x2364760: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2364765: mov    al,0x1
    0x2364767: add    rsp,0x40
    0x236476b: pop    rbx
    0x236476c: ret
    0x236476d: jmp    236476f
    0x236476f: mov    rbx,rax
    0x2364772: lea    rdi,[rsp+0x20]
    0x2364777: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236477c: mov    rdi,rbx
    0x236477f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2364700";
}
#endif // XP2 scaffold
