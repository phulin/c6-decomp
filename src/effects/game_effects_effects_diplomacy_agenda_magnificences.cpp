
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaMagnificences
// XP2 pending 0x2433e70
GameEffects::Effects::DiplomacyAgendaMagnificences::~DiplomacyAgendaMagnificences() {
    /* XP2 assembly
    0x2433e70: push   rbx
    0x2433e71: mov    rbx,rdi
    0x2433e74: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433e79: mov    rdi,rbx
    0x2433e7c: pop    rbx
    0x2433e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433e70";
}
// XP2 pending 0x24d8ad0
GameEffects::Effects::DiplomacyAgendaMagnificences::DiplomacyAgendaMagnificences() {
    /* XP2 assembly
    0x24d8ad0: push   rbx
    0x24d8ad1: mov    rbx,rdi
    0x24d8ad4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d8ad9: mov    rax,QWORD PTR [rip+0x1631fe0]        # 3b0aac0 <vtable for GameEffects::Effects::DiplomacyAgendaMagnificences+0xc4268>
    0x24d8ae0: add    rax,0x10
    0x24d8ae4: mov    QWORD PTR [rbx],rax
    0x24d8ae7: pop    rbx
    0x24d8ae8: ret
    */
    throw "TODO: reconstruct 0x24d8ad0";
}
// XP2 pending 0x2363660
const char * GameEffects::Effects::DiplomacyAgendaMagnificences::GetTypeName() {
    /* XP2 assembly
    0x2363660: lea    rax,[rip+0xb36c16]        # 2e9a27d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b4d>
    0x2363667: ret
    */
    throw "TODO: reconstruct 0x2363660";
}
// XP2 pending 0x2363670
void GameEffects::Effects::DiplomacyAgendaMagnificences::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2363670: ret
    */
    throw "TODO: reconstruct 0x2363670";
}
// XP2 pending 0x2363780
bool GameEffects::Effects::DiplomacyAgendaMagnificences::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363780: push   rbp
    0x2363781: push   r15
    0x2363783: push   r14
    0x2363785: push   r13
    0x2363787: push   r12
    0x2363789: push   rbx
    0x236378a: sub    rsp,0x28
    0x236378e: mov    DWORD PTR [rsp+0xc],edx
    0x2363792: mov    QWORD PTR [rsp+0x10],rsi
    0x2363797: mov    QWORD PTR [rsp+0x18],rdi
    0x236379c: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23637a1: mov    r12,rax
    0x23637a4: mov    rdi,r12
    0x23637a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23637ac: mov    edi,eax
    0x23637ae: call   1f62d20 <GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(GameCore::PlayerTypes)@plt>
    0x23637b3: mov    r14,rax
    0x23637b6: mov    rdi,r14
    0x23637b9: call   1e584a0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::begin() const@plt>
    0x23637be: mov    rbx,rax
    0x23637c1: mov    rdi,r14
    0x23637c4: call   1e39ad0 <eastl::vector<GameCore::Diplomacy::Deal::Instance*, eastl::allocator>::end() const@plt>
    0x23637c9: mov    QWORD PTR [rsp+0x20],rax
    0x23637ce: cmp    rbx,rax
    0x23637d1: je     23638ca
    0x23637d7: mov    DWORD PTR [rsp+0x8],0x0
    0x23637df: xor    r13d,r13d
    0x23637e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23637f0: mov    rbp,QWORD PTR [rbx]
    0x23637f3: mov    rdi,r12
    0x23637f6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23637fb: mov    rdi,rbp
    0x23637fe: mov    esi,eax
    0x2363800: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2363805: mov    ebp,eax
    0x2363807: mov    rax,QWORD PTR [rsp+0x10]
    0x236380c: mov    rdi,QWORD PTR [rax]
    0x236380f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2363814: cmp    ebp,eax
    0x2363816: jne    23638b9
    0x236381c: mov    rdi,QWORD PTR [rbx]
    0x236381f: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2363824: mov    rbp,rax
    0x2363827: mov    rdi,rbp
    0x236382a: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x236382f: mov    r14,rax
    0x2363832: mov    rdi,rbp
    0x2363835: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x236383a: mov    r15,rax
    0x236383d: cmp    r14,r15
    0x2363840: je     23638b9
    0x2363842: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2363850: mov    rdi,QWORD PTR [r14]
    0x2363853: mov    rax,QWORD PTR [rdi]
    0x2363856: call   QWORD PTR [rax+0x10]
    0x2363859: cmp    eax,0xc03f9783
    0x236385e: jne    23638b0
    0x2363860: mov    rdi,QWORD PTR [r14]
    0x2363863: mov    rax,QWORD PTR [rdi]
    0x2363866: call   QWORD PTR [rax+0x58]
    0x2363869: mov    rdi,rax
    0x236386c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2363871: mov    edi,eax
    0x2363873: call   1e0df30 <GameCore::Definition::Utility::IsResourceLuxury(GameCore::ResourceTypes)@plt>
    0x2363878: test   al,al
    0x236387a: je     23638b0
    0x236387c: mov    rdi,QWORD PTR [r14]
    0x236387f: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2363884: mov    ebp,eax
    0x2363886: mov    rdi,r12
    0x2363889: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x236388e: cmp    ebp,eax
    0x2363890: jne    2363898
    0x2363892: add    r13d,0xffffffff
    0x2363896: jmp    23638b0
    0x2363898: add    r13d,0x1
    0x236389c: mov    al,0x1
    0x236389e: mov    DWORD PTR [rsp+0x8],eax
    0x23638a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23638b0: add    r14,0x8
    0x23638b4: cmp    r15,r14
    0x23638b7: jne    2363850
    0x23638b9: add    rbx,0x8
    0x23638bd: cmp    rbx,QWORD PTR [rsp+0x20]
    0x23638c2: jne    23637f0
    0x23638c8: jmp    23638d5
    0x23638ca: xor    r13d,r13d
    0x23638cd: mov    DWORD PTR [rsp+0x8],0x0
    0x23638d5: mov    rbx,QWORD PTR [rsp+0x18]
    0x23638da: mov    esi,DWORD PTR [rbx+0x78]
    0x23638dd: mov    eax,esi
    0x23638df: neg    eax
    0x23638e1: cmp    r13d,esi
    0x23638e4: cmovle esi,r13d
    0x23638e8: cmp    esi,eax
    0x23638ea: cmovl  esi,eax
    0x23638ed: test   BYTE PTR [rsp+0x8],0x1
    0x23638f2: cmove  esi,eax
    0x23638f5: imul   esi,DWORD PTR [rbx+0x7c]
    0x23638f9: mov    rdi,rbx
    0x23638fc: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2363901: mov    rdi,rbx
    0x2363904: mov    rsi,QWORD PTR [rsp+0x10]
    0x2363909: mov    edx,DWORD PTR [rsp+0xc]
    0x236390d: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2363912: mov    al,0x1
    0x2363914: add    rsp,0x28
    0x2363918: pop    rbx
    0x2363919: pop    r12
    0x236391b: pop    r13
    0x236391d: pop    r14
    0x236391f: pop    r15
    0x2363921: pop    rbp
    0x2363922: ret
    */
    throw "TODO: reconstruct 0x2363780";
}
// XP2 pending 0x2363930
bool GameEffects::Effects::DiplomacyAgendaMagnificences::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363930: mov    al,0x1
    0x2363932: ret
    */
    throw "TODO: reconstruct 0x2363930";
}
// XP2 pending 0x2363940
bool GameEffects::Effects::DiplomacyAgendaMagnificences::SupportsRemove() const {
    /* XP2 assembly
    0x2363940: xor    eax,eax
    0x2363942: ret
    */
    throw "TODO: reconstruct 0x2363940";
}
// XP2 pending 0x2363950
void GameEffects::Effects::DiplomacyAgendaMagnificences::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2363950: push   rbx
    0x2363951: sub    rsp,0x10
    0x2363955: mov    rax,QWORD PTR [rcx]
    0x2363958: mov    QWORD PTR [rsp],rax
    0x236395c: mov    rax,QWORD PTR [rcx+0x8]
    0x2363960: mov    QWORD PTR [rsp+0x8],rax
    0x2363965: test   rax,rax
    0x2363968: je     2363973
    0x236396a: lock add QWORD PTR [rax+0x8],0x1
    0x2363973: mov    rcx,rsp
    0x2363976: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236397b: mov    rdi,rsp
    0x236397e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2363983: add    rsp,0x10
    0x2363987: pop    rbx
    0x2363988: ret
    0x2363989: mov    rbx,rax
    0x236398c: mov    rdi,rsp
    0x236398f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2363994: mov    rdi,rbx
    0x2363997: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2363950";
}
// XP2 pending 0x2363680
const char * GameEffects::Effects::DiplomacyAgendaMagnificences::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2363680: push   rax
    0x2363681: cmp    esi,0xffffffff
    0x2363684: je     23636a1
    0x2363686: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x236368b: test   eax,eax
    0x236368d: lea    rcx,[rip+0xb36c0f]        # 2e9a2a3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b73>
    0x2363694: lea    rax,[rip+0xb36c38]        # 2e9a2d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ba3>
    0x236369b: cmovg  rax,rcx
    0x236369f: pop    rcx
    0x23636a0: ret
    0x23636a1: lea    rax,[rip+0xb36c2b]        # 2e9a2d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ba3>
    0x23636a8: pop    rcx
    0x23636a9: ret
    */
    throw "TODO: reconstruct 0x2363680";
}
// XP2 pending 0x23636b0
bool GameEffects::Effects::DiplomacyAgendaMagnificences::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23636b0: push   rbx
    0x23636b1: sub    rsp,0x50
    0x23636b5: mov    rbx,rdi
    0x23636b8: lea    rdi,[rsp+0x30]
    0x23636bd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23636c2: lea    rsi,[rip+0xb36c3a]        # 2e9a303 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4bd3>
    0x23636c9: lea    rdi,[rsp+0x20]
    0x23636ce: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23636d3: mov    rdi,rsp
    0x23636d6: mov    esi,0x3
    0x23636db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23636e0: mov    rdx,QWORD PTR [rsp+0x20]
    0x23636e5: mov    rcx,QWORD PTR [rsp+0x28]
    0x23636ea: lea    rdi,[rsp+0x8]
    0x23636ef: lea    rsi,[rsp+0x30]
    0x23636f4: mov    r8,rsp
    0x23636f7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23636fc: lea    rdi,[rsp+0x8]
    0x2363701: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363706: mov    DWORD PTR [rbx+0x78],eax
    0x2363709: lea    rsi,[rip+0xb36bff]        # 2e9a30f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4bdf>
    0x2363710: lea    rdi,[rsp+0x10]
    0x2363715: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236371a: mov    rdi,rsp
    0x236371d: mov    esi,0x3
    0x2363722: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363727: mov    rdx,QWORD PTR [rsp+0x10]
    0x236372c: mov    rcx,QWORD PTR [rsp+0x18]
    0x2363731: lea    rdi,[rsp+0x8]
    0x2363736: lea    rsi,[rsp+0x30]
    0x236373b: mov    r8,rsp
    0x236373e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363743: lea    rdi,[rsp+0x8]
    0x2363748: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236374d: mov    DWORD PTR [rbx+0x7c],eax
    0x2363750: lea    rdi,[rsp+0x30]
    0x2363755: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236375a: mov    al,0x1
    0x236375c: add    rsp,0x50
    0x2363760: pop    rbx
    0x2363761: ret
    0x2363762: jmp    2363768
    0x2363764: jmp    2363768
    0x2363766: jmp    2363768
    0x2363768: mov    rbx,rax
    0x236376b: lea    rdi,[rsp+0x30]
    0x2363770: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2363775: mov    rdi,rbx
    0x2363778: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23636b0";
}
#endif // XP2 scaffold
