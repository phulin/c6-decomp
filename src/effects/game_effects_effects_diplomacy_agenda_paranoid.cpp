
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaParanoid
// XP2 pending 0x2433f20
GameEffects::Effects::DiplomacyAgendaParanoid::~DiplomacyAgendaParanoid() {
    /* XP2 assembly
    0x2433f20: push   rbx
    0x2433f21: mov    rbx,rdi
    0x2433f24: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433f29: mov    rdi,rbx
    0x2433f2c: pop    rbx
    0x2433f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433f20";
}
// XP2 pending 0x24d9c40
GameEffects::Effects::DiplomacyAgendaParanoid::DiplomacyAgendaParanoid() {
    /* XP2 assembly
    0x24d9c40: push   rbx
    0x24d9c41: mov    rbx,rdi
    0x24d9c44: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d9c49: mov    rax,QWORD PTR [rip+0x16344b8]        # 3b0e108 <vtable for GameEffects::Effects::DiplomacyAgendaParanoid+0xc7670>
    0x24d9c50: add    rax,0x10
    0x24d9c54: mov    QWORD PTR [rbx],rax
    0x24d9c57: pop    rbx
    0x24d9c58: ret
    */
    throw "TODO: reconstruct 0x24d9c40";
}
// XP2 pending 0x23641a0
const char * GameEffects::Effects::DiplomacyAgendaParanoid::GetTypeName() {
    /* XP2 assembly
    0x23641a0: lea    rax,[rip+0xb3630c]        # 2e9a4b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d83>
    0x23641a7: ret
    */
    throw "TODO: reconstruct 0x23641a0";
}
// XP2 pending 0x23641b0
void GameEffects::Effects::DiplomacyAgendaParanoid::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23641b0: ret
    */
    throw "TODO: reconstruct 0x23641b0";
}
// XP2 pending 0x2364340
bool GameEffects::Effects::DiplomacyAgendaParanoid::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2364340: push   rbp
    0x2364341: push   r15
    0x2364343: push   r14
    0x2364345: push   r13
    0x2364347: push   r12
    0x2364349: push   rbx
    0x236434a: sub    rsp,0x38
    0x236434e: mov    ebp,edx
    0x2364350: mov    rbx,rsi
    0x2364353: mov    r15,rdi
    0x2364356: mov    rdi,QWORD PTR [rbx]
    0x2364359: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x236435e: xor    r12d,r12d
    0x2364361: test   al,al
    0x2364363: je     2364580
    0x2364369: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x236436e: mov    r14,rax
    0x2364371: mov    rdi,r15
    0x2364374: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2364379: mov    rdi,rax
    0x236437c: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2364381: mov    esi,0xffffffff
    0x2364386: mov    edx,0x1
    0x236438b: mov    rdi,rax
    0x236438e: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2364393: mov    rcx,rbx
    0x2364396: mov    ebx,eax
    0x2364398: mov    QWORD PTR [rsp+0x8],rcx
    0x236439d: mov    rdi,QWORD PTR [rcx]
    0x23643a0: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23643a5: mov    esi,0xffffffff
    0x23643aa: mov    edx,0x1
    0x23643af: mov    rdi,rax
    0x23643b2: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x23643b7: cvtsi2ss xmm0,eax
    0x23643bb: movss  xmm1,DWORD PTR [r15+0x78]
    0x23643c1: addss  xmm1,DWORD PTR [rip+0xa968a3]        # 2dfac6c <_fini+0xc98>
    0x23643c9: cvtsi2ss xmm2,ebx
    0x23643cd: movaps xmm3,xmm1
    0x23643d0: mulss  xmm3,xmm2
    0x23643d4: ucomiss xmm0,xmm3
    0x23643d7: jbe    23643ea
    0x23643d9: mov    r12d,DWORD PTR [r15+0x80]
    0x23643e0: mov    rbx,QWORD PTR [rsp+0x8]
    0x23643e5: jmp    2364580
    0x23643ea: mulss  xmm1,xmm0
    0x23643ee: ucomiss xmm1,xmm2
    0x23643f1: jbe    2364404
    0x23643f3: mov    r12d,DWORD PTR [r15+0x84]
    0x23643fa: mov    rbx,QWORD PTR [rsp+0x8]
    0x23643ff: jmp    2364580
    0x2364404: mov    QWORD PTR [rsp+0x30],r14
    0x2364409: mov    DWORD PTR [rsp+0x2c],ebp
    0x236440d: mov    rdi,r15
    0x2364410: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2364415: mov    rdi,rax
    0x2364418: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x236441d: mov    rdi,rax
    0x2364420: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2364425: mov    QWORD PTR [rsp+0x20],rax
    0x236442a: mov    rdi,r15
    0x236442d: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2364432: mov    rdi,rax
    0x2364435: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x236443a: mov    rdi,rax
    0x236443d: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2364442: mov    QWORD PTR [rsp+0x10],rax
    0x2364447: lea    rdi,[rsp+0x20]
    0x236444c: lea    rsi,[rsp+0x10]
    0x2364451: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2364456: xor    r12d,r12d
    0x2364459: test   al,al
    0x236445b: mov    rbx,QWORD PTR [rsp+0x8]
    0x2364460: je     236457c
    0x2364466: lea    rbp,[rsp+0x20]
    0x236446b: lea    r13,[rsp+0x10]
    0x2364470: mov    rdi,rbp
    0x2364473: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2364478: mov    r14,rax
    0x236447b: mov    rdi,QWORD PTR [rbx]
    0x236447e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2364483: mov    rdi,rax
    0x2364486: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x236448b: mov    QWORD PTR [rsp+0x10],rax
    0x2364490: mov    rdi,QWORD PTR [rbx]
    0x2364493: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2364498: mov    rdi,rax
    0x236449b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x23644a0: mov    QWORD PTR [rsp+0x18],rax
    0x23644a5: mov    rdi,r13
    0x23644a8: lea    rsi,[rsp+0x18]
    0x23644ad: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23644b2: mov    r12d,0x0
    0x23644b8: test   al,al
    0x23644ba: jne    23644f8
    0x23644bc: jmp    2364538
    0x23644be: xchg   ax,ax
    0x23644c0: xor    r12d,r12d
    0x23644c3: xor    esi,esi
    0x23644c5: mov    rdi,r13
    0x23644c8: call   1f604b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x23644cd: mov    rbx,QWORD PTR [rsp+0x8]
    0x23644d2: mov    rdi,QWORD PTR [rbx]
    0x23644d5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23644da: mov    rdi,rax
    0x23644dd: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x23644e2: mov    QWORD PTR [rsp+0x18],rax
    0x23644e7: mov    rdi,r13
    0x23644ea: lea    rsi,[rsp+0x18]
    0x23644ef: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23644f4: test   al,al
    0x23644f6: je     2364538
    0x23644f8: mov    rdi,r13
    0x23644fb: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2364500: mov    rbp,rax
    0x2364503: mov    rdi,r14
    0x2364506: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x236450b: mov    rbx,rax
    0x236450e: mov    rdi,rbp
    0x2364511: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2364516: mov    rdi,QWORD PTR [rsp+0x30]
    0x236451b: mov    rsi,rbx
    0x236451e: mov    rdx,rax
    0x2364521: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2364526: cmp    eax,DWORD PTR [r15+0x7c]
    0x236452a: jg     23644c0
    0x236452c: mov    r12d,DWORD PTR [r15+0x80]
    0x2364533: mov    rbx,QWORD PTR [rsp+0x8]
    0x2364538: xor    esi,esi
    0x236453a: lea    rbp,[rsp+0x20]
    0x236453f: mov    rdi,rbp
    0x2364542: call   1f604b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x2364547: mov    rdi,r15
    0x236454a: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x236454f: mov    rdi,rax
    0x2364552: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2364557: mov    rdi,rax
    0x236455a: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x236455f: mov    QWORD PTR [rsp+0x10],rax
    0x2364564: mov    rdi,rbp
    0x2364567: mov    rsi,r13
    0x236456a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x236456f: test   r12d,r12d
    0x2364572: jne    236457c
    0x2364574: test   al,al
    0x2364576: jne    2364470
    0x236457c: mov    ebp,DWORD PTR [rsp+0x2c]
    0x2364580: mov    rdi,r15
    0x2364583: mov    esi,r12d
    0x2364586: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x236458b: mov    rdi,r15
    0x236458e: mov    rsi,rbx
    0x2364591: mov    edx,ebp
    0x2364593: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2364598: mov    al,0x1
    0x236459a: add    rsp,0x38
    0x236459e: pop    rbx
    0x236459f: pop    r12
    0x23645a1: pop    r13
    0x23645a3: pop    r14
    0x23645a5: pop    r15
    0x23645a7: pop    rbp
    0x23645a8: ret
    */
    throw "TODO: reconstruct 0x2364340";
}
// XP2 pending 0x23645b0
bool GameEffects::Effects::DiplomacyAgendaParanoid::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23645b0: mov    al,0x1
    0x23645b2: ret
    */
    throw "TODO: reconstruct 0x23645b0";
}
// XP2 pending 0x23645c0
bool GameEffects::Effects::DiplomacyAgendaParanoid::SupportsRemove() const {
    /* XP2 assembly
    0x23645c0: xor    eax,eax
    0x23645c2: ret
    */
    throw "TODO: reconstruct 0x23645c0";
}
// XP2 pending 0x23645d0
void GameEffects::Effects::DiplomacyAgendaParanoid::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23645d0: push   r14
    0x23645d2: push   rbx
    0x23645d3: sub    rsp,0x18
    0x23645d7: mov    rbx,rsi
    0x23645da: mov    r14,rdi
    0x23645dd: mov    rax,QWORD PTR [rcx]
    0x23645e0: mov    QWORD PTR [rsp+0x8],rax
    0x23645e5: mov    rax,QWORD PTR [rcx+0x8]
    0x23645e9: mov    QWORD PTR [rsp+0x10],rax
    0x23645ee: test   rax,rax
    0x23645f1: je     23645fc
    0x23645f3: lock add QWORD PTR [rax+0x8],0x1
    0x23645fc: lea    rcx,[rsp+0x8]
    0x2364601: mov    rdi,r14
    0x2364604: mov    rsi,rbx
    0x2364607: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236460c: lea    rdi,[rsp+0x8]
    0x2364611: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364616: movss  xmm0,DWORD PTR [r14+0x78]
    0x236461c: mov    rdi,rbx
    0x236461f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2364624: mov    esi,DWORD PTR [r14+0x7c]
    0x2364628: mov    rdi,rax
    0x236462b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364630: mov    esi,DWORD PTR [r14+0x80]
    0x2364637: mov    rdi,rax
    0x236463a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236463f: mov    esi,DWORD PTR [r14+0x84]
    0x2364646: mov    rdi,rax
    0x2364649: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236464e: mov    rdi,rbx
    0x2364651: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364656: lea    esi,[rax-0x3]
    0x2364659: lea    rdx,[rip+0xb35e74]        # 2e9a4d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4da4>
    0x2364660: mov    rdi,rbx
    0x2364663: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364668: mov    rdi,rbx
    0x236466b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364670: lea    esi,[rax-0x2]
    0x2364673: lea    rdx,[rip+0xb35e75]        # 2e9a4ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4dbf>
    0x236467a: mov    rdi,rbx
    0x236467d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364682: mov    rdi,rbx
    0x2364685: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236468a: lea    esi,[rax-0x1]
    0x236468d: lea    rdx,[rip+0xb35e6b]        # 2e9a4ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4dcf>
    0x2364694: mov    rdi,rbx
    0x2364697: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236469c: mov    rdi,rbx
    0x236469f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23646a4: lea    rdx,[rip+0xb35e65]        # 2e9a510 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4de0>
    0x23646ab: mov    rdi,rbx
    0x23646ae: mov    esi,eax
    0x23646b0: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23646b5: add    rsp,0x18
    0x23646b9: pop    rbx
    0x23646ba: pop    r14
    0x23646bc: ret
    0x23646bd: mov    rbx,rax
    0x23646c0: lea    rdi,[rsp+0x8]
    0x23646c5: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23646ca: mov    rdi,rbx
    0x23646cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23645d0";
}
// XP2 pending 0x2433f40
const char * GameEffects::Effects::DiplomacyAgendaParanoid::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433f40: lea    rax,[rip+0xa71a35]        # 2ea597c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1024c>
    0x2433f47: ret
    */
    throw "TODO: reconstruct 0x2433f40";
}
// XP2 pending 0x23641c0
bool GameEffects::Effects::DiplomacyAgendaParanoid::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23641c0: push   rbx
    0x23641c1: sub    rsp,0x70
    0x23641c5: mov    rbx,rdi
    0x23641c8: lea    rdi,[rsp+0x10]
    0x23641cd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23641d2: lea    rsi,[rip+0xb362fb]        # 2e9a4d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4da4>
    0x23641d9: lea    rdi,[rsp+0x60]
    0x23641de: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23641e3: mov    rdi,rsp
    0x23641e6: mov    esi,0x32
    0x23641eb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23641f0: mov    rdx,QWORD PTR [rsp+0x60]
    0x23641f5: mov    rcx,QWORD PTR [rsp+0x68]
    0x23641fa: lea    rdi,[rsp+0x8]
    0x23641ff: lea    rsi,[rsp+0x10]
    0x2364204: mov    r8,rsp
    0x2364207: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236420c: lea    rdi,[rsp+0x8]
    0x2364211: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364216: cvtsi2ss xmm0,eax
    0x236421a: mulss  xmm0,DWORD PTR [rip+0xa99962]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2364222: movss  DWORD PTR [rbx+0x78],xmm0
    0x2364227: lea    rsi,[rip+0xb362c1]        # 2e9a4ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4dbf>
    0x236422e: lea    rdi,[rsp+0x50]
    0x2364233: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364238: mov    rdi,rsp
    0x236423b: mov    esi,0x6
    0x2364240: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364245: mov    rdx,QWORD PTR [rsp+0x50]
    0x236424a: mov    rcx,QWORD PTR [rsp+0x58]
    0x236424f: lea    rdi,[rsp+0x8]
    0x2364254: lea    rsi,[rsp+0x10]
    0x2364259: mov    r8,rsp
    0x236425c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364261: lea    rdi,[rsp+0x8]
    0x2364266: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236426b: mov    DWORD PTR [rbx+0x7c],eax
    0x236426e: lea    rsi,[rip+0xb3628a]        # 2e9a4ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4dcf>
    0x2364275: lea    rdi,[rsp+0x40]
    0x236427a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236427f: mov    rdi,rsp
    0x2364282: mov    esi,0xfffffffa
    0x2364287: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236428c: mov    rdx,QWORD PTR [rsp+0x40]
    0x2364291: mov    rcx,QWORD PTR [rsp+0x48]
    0x2364296: lea    rdi,[rsp+0x8]
    0x236429b: lea    rsi,[rsp+0x10]
    0x23642a0: mov    r8,rsp
    0x23642a3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23642a8: lea    rdi,[rsp+0x8]
    0x23642ad: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23642b2: mov    DWORD PTR [rbx+0x80],eax
    0x23642b8: lea    rsi,[rip+0xb36251]        # 2e9a510 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4de0>
    0x23642bf: lea    rdi,[rsp+0x30]
    0x23642c4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23642c9: mov    rdi,rsp
    0x23642cc: mov    esi,0x8
    0x23642d1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23642d6: mov    rdx,QWORD PTR [rsp+0x30]
    0x23642db: mov    rcx,QWORD PTR [rsp+0x38]
    0x23642e0: lea    rdi,[rsp+0x8]
    0x23642e5: lea    rsi,[rsp+0x10]
    0x23642ea: mov    r8,rsp
    0x23642ed: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23642f2: lea    rdi,[rsp+0x8]
    0x23642f7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23642fc: mov    DWORD PTR [rbx+0x84],eax
    0x2364302: lea    rdi,[rsp+0x10]
    0x2364307: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236430c: mov    al,0x1
    0x236430e: add    rsp,0x70
    0x2364312: pop    rbx
    0x2364313: ret
    0x2364314: jmp    2364322
    0x2364316: jmp    2364322
    0x2364318: jmp    2364322
    0x236431a: jmp    2364322
    0x236431c: jmp    2364322
    0x236431e: jmp    2364322
    0x2364320: jmp    2364322
    0x2364322: mov    rbx,rax
    0x2364325: lea    rdi,[rsp+0x10]
    0x236432a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236432f: mov    rdi,rbx
    0x2364332: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23641c0";
}
#endif // XP2 scaffold
