
#if 0 // XP2 scaffold
// GameEffects::Requirements::RandomValueLessThan
// XP2 pending 0x2435590
GameEffects::Requirements::RandomValueLessThan::~RandomValueLessThan() {
    /* XP2 assembly
    0x2435590: push   rbx
    0x2435591: mov    rbx,rdi
    0x2435594: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435599: mov    rdi,rbx
    0x243559c: pop    rbx
    0x243559d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435590";
}
// XP2 pending 0x254e690
GameEffects::Requirements::RandomValueLessThan::RandomValueLessThan() {
    /* XP2 assembly
    0x254e690: push   rbx
    0x254e691: mov    rbx,rdi
    0x254e694: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x254e699: mov    rax,QWORD PTR [rip+0x15c9f58]        # 3b185f8 <vtable for GameEffects::Requirements::RandomValueLessThan+0xc9dc0>
    0x254e6a0: add    rax,0x10
    0x254e6a4: mov    QWORD PTR [rbx],rax
    0x254e6a7: pop    rbx
    0x254e6a8: ret
    */
    throw "TODO: reconstruct 0x254e690";
}
// XP2 pending 0x2390e80
const char * GameEffects::Requirements::RandomValueLessThan::GetTypeName() {
    /* XP2 assembly
    0x2390e80: lea    rax,[rip+0xb0c4b2]        # 2e9d339 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7c09>
    0x2390e87: ret
    */
    throw "TODO: reconstruct 0x2390e80";
}
// XP2 pending 0x2390e90
void GameEffects::Requirements::RandomValueLessThan::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2390e90: ret
    */
    throw "TODO: reconstruct 0x2390e90";
}
// XP2 pending 0x2390ea0
bool GameEffects::Requirements::RandomValueLessThan::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2390ea0: push   rbp
    0x2390ea1: push   r15
    0x2390ea3: push   r14
    0x2390ea5: push   r12
    0x2390ea7: push   rbx
    0x2390ea8: sub    rsp,0xa0
    0x2390eaf: mov    r14,rdi
    0x2390eb2: lea    rdi,[rsp+0x40]
    0x2390eb7: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2390ebc: lea    rsi,[rip+0xba5d0c]        # 2f36bcf <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x38f>
    0x2390ec3: lea    rdi,[rsp+0x90]
    0x2390ecb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2390ed0: lea    rdi,[rsp+0x10]
    0x2390ed5: xor    esi,esi
    0x2390ed7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2390edc: mov    rdx,QWORD PTR [rsp+0x90]
    0x2390ee4: mov    rcx,QWORD PTR [rsp+0x98]
    0x2390eec: lea    rdi,[rsp+0x8]
    0x2390ef1: lea    rsi,[rsp+0x40]
    0x2390ef6: lea    r8,[rsp+0x10]
    0x2390efb: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2390f00: lea    rsi,[rip+0xbb92b9]        # 2f4a1c0 <typeinfo name for GameCore::Game::GreatPeople+0xb60>
    0x2390f07: lea    rdi,[rsp+0x80]
    0x2390f0f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2390f14: mov    rdi,rsp
    0x2390f17: xor    esi,esi
    0x2390f19: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2390f1e: mov    rdx,QWORD PTR [rsp+0x80]
    0x2390f26: mov    rcx,QWORD PTR [rsp+0x88]
    0x2390f2e: lea    rdi,[rsp+0x10]
    0x2390f33: lea    rsi,[rsp+0x40]
    0x2390f38: mov    r8,rsp
    0x2390f3b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2390f40: lea    rdi,[rsp+0x10]
    0x2390f45: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2390f4a: mov    r15d,eax
    0x2390f4d: lea    rsi,[rip+0xb0c41e]        # 2e9d372 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7c42>
    0x2390f54: lea    rdi,[rsp+0x70]
    0x2390f59: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2390f5e: mov    rdx,QWORD PTR [rsp+0x70]
    0x2390f63: mov    rcx,QWORD PTR [rsp+0x78]
    0x2390f68: lea    r8,[rip+0xa6bde3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2390f6f: lea    rdi,[rsp+0x10]
    0x2390f74: lea    rsi,[rsp+0x40]
    0x2390f79: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2390f7e: lea    rsi,[rip+0xb0c3e3]        # 2e9d368 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7c38>
    0x2390f85: lea    rdi,[rsp+0x60]
    0x2390f8a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2390f8f: mov    rsi,QWORD PTR [rsp+0x60]
    0x2390f94: mov    rdx,QWORD PTR [rsp+0x68]
    0x2390f99: lea    rdi,[rsp+0x40]
    0x2390f9e: xor    ecx,ecx
    0x2390fa0: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x2390fa5: mov    ebx,eax
    0x2390fa7: mov    rdi,r14
    0x2390faa: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2390faf: mov    rbp,rax
    0x2390fb2: mov    rdi,QWORD PTR [rbp+0x0]
    0x2390fb6: call   1e4ff00 <GameEffects::IRandomInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IRandomInterface>()@plt>
    0x2390fbb: mov    r12,rax
    0x2390fbe: test   bl,bl
    0x2390fc0: je     2391047
    0x2390fc6: mov    rdi,QWORD PTR [rbp+0x0]
    0x2390fca: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x2390fcf: mov    rbp,rax
    0x2390fd2: test   rbp,rbp
    0x2390fd5: je     2391047
    0x2390fd7: mov    rax,QWORD PTR [rbp+0x0]
    0x2390fdb: mov    rdi,rbp
    0x2390fde: call   QWORD PTR [rax]
    0x2390fe0: test   rax,rax
    0x2390fe3: je     2391047
    0x2390fe5: mov    rax,QWORD PTR [rbp+0x0]
    0x2390fe9: mov    rdi,rsp
    0x2390fec: mov    rsi,rbp
    0x2390fef: call   QWORD PTR [rax+0x10]
    0x2390ff2: mov    rdi,rsp
    0x2390ff5: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2390ffa: test   al,al
    0x2390ffc: je     2391047
    0x2390ffe: mov    rax,QWORD PTR [rbp+0x0]
    0x2391002: mov    rdi,rbp
    0x2391005: call   QWORD PTR [rax]
    0x2391007: mov    rcx,QWORD PTR [rax]
    0x239100a: mov    rdi,rax
    0x239100d: call   QWORD PTR [rcx+0x38]
    0x2391010: mov    rdi,rsp
    0x2391013: mov    rsi,rax
    0x2391016: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x239101b: mov    rdi,rsp
    0x239101e: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2391023: test   rax,rax
    0x2391026: je     2391047
    0x2391028: mov    rdi,rax
    0x239102b: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2391030: mov    rdi,rsp
    0x2391033: mov    esi,eax
    0x2391035: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x239103a: lea    rdi,[rsp+0x8]
    0x239103f: mov    rsi,rsp
    0x2391042: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2391047: test   r12,r12
    0x239104a: je     239107b
    0x239104c: mov    rax,QWORD PTR [r12]
    0x2391050: mov    rdi,r12
    0x2391053: mov    esi,r15d
    0x2391056: call   QWORD PTR [rax]
    0x2391058: mov    ebp,eax
    0x239105a: lea    rdi,[rip+0xa6bcf1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2391061: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2391066: mov    cl,BYTE PTR [rsp+0x10]
    0x239106a: test   cl,0x1
    0x239106d: je     2391085
    0x239106f: mov    rcx,QWORD PTR [rsp+0x18]
    0x2391074: cmp    rax,rcx
    0x2391077: je     239108f
    0x2391079: jmp    23910b4
    0x239107b: mov    esi,0x3
    0x2391080: jmp    239114a
    0x2391085: shr    cl,1
    0x2391087: movzx  ecx,cl
    0x239108a: cmp    rax,rcx
    0x239108d: jne    23910b4
    0x239108f: lea    rcx,[rip+0xa6bcbc]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2391096: lea    rdi,[rsp+0x10]
    0x239109b: xor    esi,esi
    0x239109d: mov    rdx,0xffffffffffffffff
    0x23910a4: mov    r8,rax
    0x23910a7: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x23910ac: test   eax,eax
    0x23910ae: je     2391135
    0x23910b4: test   BYTE PTR [rsp+0x10],0x1
    0x23910b9: je     23910c2
    0x23910bb: mov    rdi,QWORD PTR [rsp+0x20]
    0x23910c0: jmp    23910c7
    0x23910c2: lea    rdi,[rsp+0x11]
    0x23910c7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x23910cc: mov    ebx,eax
    0x23910ce: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x23910d3: mov    esi,0x64
    0x23910d8: mov    rdi,rax
    0x23910db: mov    edx,ebx
    0x23910dd: call   1ee6750 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int, GameCore::GameSpeed_ScalingTypes)@plt>
    0x23910e2: mov    ebx,eax
    0x23910e4: lea    rdi,[rsp+0x38]
    0x23910e9: movss  xmm0,DWORD PTR [rip+0xaa148b]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x23910f1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x23910f6: lea    rdi,[rsp+0x30]
    0x23910fb: lea    rsi,[rsp+0x8]
    0x2391100: lea    rdx,[rsp+0x38]
    0x2391105: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x239110a: lea    rdi,[rsp+0x28]
    0x239110f: mov    esi,ebx
    0x2391111: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2391116: mov    rdi,rsp
    0x2391119: lea    rsi,[rsp+0x30]
    0x239111e: lea    rdx,[rsp+0x28]
    0x2391123: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2391128: lea    rdi,[rsp+0x8]
    0x239112d: mov    rsi,rsp
    0x2391130: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2391135: lea    rdi,[rsp+0x8]
    0x239113a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x239113f: xor    esi,esi
    0x2391141: cmp    ebp,eax
    0x2391143: setg   sil
    0x2391147: or     esi,0x2
    0x239114a: mov    rdi,r14
    0x239114d: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2391152: lea    rdi,[rsp+0x10]
    0x2391157: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x239115c: lea    rdi,[rsp+0x40]
    0x2391161: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2391166: mov    al,0x1
    0x2391168: add    rsp,0xa0
    0x239116f: pop    rbx
    0x2391170: pop    r12
    0x2391172: pop    r14
    0x2391174: pop    r15
    0x2391176: pop    rbp
    0x2391177: ret
    0x2391178: jmp    23911a2
    0x239117a: jmp    23911a2
    0x239117c: jmp    23911a2
    0x239117e: jmp    23911a2
    0x2391180: mov    rdi,rax
    0x2391183: call   1fcd1f0 <__clang_call_terminate>
    0x2391188: jmp    23911a2
    0x239118a: jmp    23911a2
    0x239118c: jmp    23911a2
    0x239118e: jmp    23911a2
    0x2391190: jmp    23911a2
    0x2391192: mov    rbx,rax
    0x2391195: jmp    23911af
    0x2391197: mov    rbx,rax
    0x239119a: jmp    23911af
    0x239119c: jmp    23911a2
    0x239119e: jmp    23911a2
    0x23911a0: jmp    23911a2
    0x23911a2: mov    rbx,rax
    0x23911a5: lea    rdi,[rsp+0x10]
    0x23911aa: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23911af: lea    rdi,[rsp+0x40]
    0x23911b4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23911b9: mov    rdi,rbx
    0x23911bc: call   1f76d40 <_Unwind_Resume@plt>
    0x23911c1: mov    rbx,rax
    0x23911c4: jmp    23911af
    0x23911c6: mov    rbx,rax
    0x23911c9: jmp    23911af
    0x23911cb: mov    rbx,rax
    0x23911ce: jmp    23911af
    */
    throw "TODO: reconstruct 0x2390ea0";
}
#endif // XP2 scaffold
