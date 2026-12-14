
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity
// XP2 pending 0x25968e0
GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::AdjustUnitStrengthFromCulturalIdentity() {
    /* XP2 assembly
    0x25968e0: push   rbx
    0x25968e1: mov    rbx,rdi
    0x25968e4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25968e9: mov    rax,QWORD PTR [rip+0x1577ba8]        # 3b0e498 <vtable for GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity+0xba5d0>
    0x25968f0: add    rax,0x10
    0x25968f4: mov    QWORD PTR [rbx],rax
    0x25968f7: xorps  xmm0,xmm0
    0x25968fa: movups XMMWORD PTR [rbx+0x20],xmm0
    0x25968fe: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2596902: mov    QWORD PTR [rbx+0x30],0x0
    0x259690a: pop    rbx
    0x259690b: ret
    */
    throw "TODO: reconstruct 0x25968e0";
}
// XP2 pending 0x2436610
GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::~AdjustUnitStrengthFromCulturalIdentity() {
    /* XP2 assembly
    0x2436610: push   rbx
    0x2436611: mov    rbx,rdi
    0x2436614: mov    rax,QWORD PTR [rip+0x16d7e7d]        # 3b0e498 <vtable for GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity+0xba5d0>
    0x243661b: add    rax,0x10
    0x243661f: mov    QWORD PTR [rbx],rax
    0x2436622: lea    rdi,[rbx+0x28]
    0x2436626: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243662b: lea    rdi,[rbx+0x10]
    0x243662f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2436634: mov    rdi,rbx
    0x2436637: pop    rbx
    0x2436638: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436610";
}
// XP2 pending 0x2436640
GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::~AdjustUnitStrengthFromCulturalIdentity() {
    /* XP2 assembly
    0x2436640: push   rbx
    0x2436641: mov    rbx,rdi
    0x2436644: call   1f8cd60 <GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::~AdjustUnitStrengthFromCulturalIdentity()@plt>
    0x2436649: mov    rdi,rbx
    0x243664c: pop    rbx
    0x243664d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436640";
}
// XP2 pending 0x23a98f0
const char * GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::GetTypeName() {
    /* XP2 assembly
    0x23a98f0: lea    rax,[rip+0xaf55cc]        # 2e9eec3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9793>
    0x23a98f7: ret
    */
    throw "TODO: reconstruct 0x23a98f0";
}
// XP2 pending 0x23a9900
void GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9900: ret
    */
    throw "TODO: reconstruct 0x23a9900";
}
// XP2 pending 0x23a9910
bool GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a9910: push   r14
    0x23a9912: push   rbx
    0x23a9913: sub    rsp,0x58
    0x23a9917: mov    rbx,rsi
    0x23a991a: mov    r14,rdi
    0x23a991d: mov    rax,QWORD PTR [rbx+0x18]
    0x23a9921: mov    QWORD PTR [rsp+0x18],rax
    0x23a9926: mov    rcx,QWORD PTR [rbx+0x20]
    0x23a992a: mov    QWORD PTR [rsp+0x20],rcx
    0x23a992f: test   rcx,rcx
    0x23a9932: je     23a993d
    0x23a9934: lock add QWORD PTR [rcx+0x8],0x1
    0x23a993d: mov    rcx,QWORD PTR [r14+0x28]
    0x23a9941: mov    QWORD PTR [rsp+0x18],rcx
    0x23a9946: mov    QWORD PTR [r14+0x28],rax
    0x23a994a: mov    rax,QWORD PTR [rsp+0x20]
    0x23a994f: mov    rcx,QWORD PTR [r14+0x30]
    0x23a9953: mov    QWORD PTR [rsp+0x20],rcx
    0x23a9958: mov    QWORD PTR [r14+0x30],rax
    0x23a995c: lea    rdi,[rsp+0x18]
    0x23a9961: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23a9966: lea    rdi,[rsp+0x18]
    0x23a996b: mov    rsi,rbx
    0x23a996e: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a9973: mov    rax,QWORD PTR [rbx]
    0x23a9976: mov    QWORD PTR [r14+0x8],rax
    0x23a997a: mov    rdi,QWORD PTR [rbx+0x8]
    0x23a997e: mov    rax,QWORD PTR [rdi]
    0x23a9981: call   QWORD PTR [rax+0x10]
    0x23a9984: lea    rdi,[r14+0x10]
    0x23a9988: mov    rsi,rax
    0x23a998b: call   1f368f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::operator=(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23a9990: lea    rsi,[rip+0xaef21f]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a9997: lea    rdi,[rsp+0x48]
    0x23a999c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a99a1: lea    rdi,[rsp+0x8]
    0x23a99a6: xor    esi,esi
    0x23a99a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a99ad: mov    rdx,QWORD PTR [rsp+0x48]
    0x23a99b2: mov    rcx,QWORD PTR [rsp+0x50]
    0x23a99b7: lea    rdi,[rsp+0x10]
    0x23a99bc: lea    rsi,[rsp+0x18]
    0x23a99c1: lea    r8,[rsp+0x8]
    0x23a99c6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a99cb: lea    rdi,[rsp+0x10]
    0x23a99d0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a99d5: mov    DWORD PTR [r14+0x38],eax
    0x23a99d9: lea    rsi,[rip+0xaf551b]        # 2e9eefb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97cb>
    0x23a99e0: lea    rdi,[rsp+0x38]
    0x23a99e5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a99ea: lea    rdi,[rsp+0x8]
    0x23a99ef: mov    esi,0x64
    0x23a99f4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23a99f9: mov    rdx,QWORD PTR [rsp+0x38]
    0x23a99fe: mov    rcx,QWORD PTR [rsp+0x40]
    0x23a9a03: lea    rdi,[rsp+0x10]
    0x23a9a08: lea    rsi,[rsp+0x18]
    0x23a9a0d: lea    r8,[rsp+0x8]
    0x23a9a12: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23a9a17: lea    rdi,[rsp+0x10]
    0x23a9a1c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a9a21: mov    DWORD PTR [r14+0x3c],eax
    0x23a9a25: mov    DWORD PTR [r14+0x40],0x0
    0x23a9a2d: lea    rdi,[rsp+0x18]
    0x23a9a32: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a9a37: mov    al,0x1
    0x23a9a39: add    rsp,0x58
    0x23a9a3d: pop    rbx
    0x23a9a3e: pop    r14
    0x23a9a40: ret
    0x23a9a41: jmp    23a9a49
    0x23a9a43: jmp    23a9a49
    0x23a9a45: jmp    23a9a49
    0x23a9a47: jmp    23a9a49
    0x23a9a49: mov    rbx,rax
    0x23a9a4c: lea    rdi,[rsp+0x18]
    0x23a9a51: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a9a56: mov    rdi,rbx
    0x23a9a59: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a9910";
}
// XP2 pending 0x23a9a60
bool GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23a9a60: push   rbp
    0x23a9a61: push   r15
    0x23a9a63: push   r14
    0x23a9a65: push   r13
    0x23a9a67: push   r12
    0x23a9a69: push   rbx
    0x23a9a6a: sub    rsp,0x18
    0x23a9a6e: mov    rbp,rsi
    0x23a9a71: mov    r15,rdi
    0x23a9a74: mov    rdi,QWORD PTR [r15+0x28]
    0x23a9a78: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23a9a7d: mov    rbx,rax
    0x23a9a80: mov    rdi,QWORD PTR [rbp+0x0]
    0x23a9a84: call   1e833a0 <GameEffects::IProposedCombatInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x23a9a89: mov    r14,rax
    0x23a9a8c: mov    rdi,QWORD PTR [rbp+0x0]
    0x23a9a90: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x23a9a95: test   rbx,rbx
    0x23a9a98: je     23a9b64
    0x23a9a9e: test   r14,r14
    0x23a9aa1: je     23a9b64
    0x23a9aa7: test   rax,rax
    0x23a9aaa: je     23a9b64
    0x23a9ab0: mov    rcx,QWORD PTR [rax]
    0x23a9ab3: mov    rdi,rax
    0x23a9ab6: call   QWORD PTR [rcx]
    0x23a9ab8: mov    rbp,rax
    0x23a9abb: mov    rdi,rbp
    0x23a9abe: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x23a9ac3: xor    r12d,r12d
    0x23a9ac6: cmp    eax,0xffffffff
    0x23a9ac9: je     23a9b38
    0x23a9acb: mov    rax,QWORD PTR [rbp+0x0]
    0x23a9acf: mov    rdi,rbp
    0x23a9ad2: call   QWORD PTR [rax+0x38]
    0x23a9ad5: lea    rbp,[rsp+0x10]
    0x23a9ada: mov    rdi,rbp
    0x23a9add: mov    rsi,rax
    0x23a9ae0: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x23a9ae5: mov    rdi,rbp
    0x23a9ae8: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23a9aed: test   rax,rax
    0x23a9af0: je     23a9b38
    0x23a9af2: mov    rdi,rax
    0x23a9af5: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x23a9afa: mov    rbp,rax
    0x23a9afd: mov    rax,QWORD PTR [rbx]
    0x23a9b00: mov    rdi,rbx
    0x23a9b03: call   QWORD PTR [rax+0x10]
    0x23a9b06: lea    r13,[rsp+0x8]
    0x23a9b0b: mov    rdi,r13
    0x23a9b0e: mov    rsi,rbp
    0x23a9b11: mov    edx,eax
    0x23a9b13: call   1ea4650 <GameCore::City::CulturalIdentity::GetAccumulatedIdentityPercent(GameCore::PlayerTypes) const@plt>
    0x23a9b18: mov    rdi,r13
    0x23a9b1b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a9b20: mov    ecx,DWORD PTR [r15+0x3c]
    0x23a9b24: test   ecx,ecx
    0x23a9b26: jle    23a9b38
    0x23a9b28: cmp    eax,ecx
    0x23a9b2a: cmovg  eax,ecx
    0x23a9b2d: imul   eax,DWORD PTR [r15+0x38]
    0x23a9b32: cdq
    0x23a9b33: idiv   ecx
    0x23a9b35: mov    r12d,eax
    0x23a9b38: mov    rax,QWORD PTR [rbx]
    0x23a9b3b: mov    rdi,rbx
    0x23a9b3e: call   QWORD PTR [rax+0x8]
    0x23a9b41: mov    rbx,rax
    0x23a9b44: mov    rax,QWORD PTR [r14]
    0x23a9b47: mov    rdi,r14
    0x23a9b4a: call   QWORD PTR [rax]
    0x23a9b4c: mov    rbp,rax
    0x23a9b4f: mov    rdi,rbx
    0x23a9b52: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a9b57: mov    rdi,rbp
    0x23a9b5a: mov    esi,eax
    0x23a9b5c: mov    edx,r12d
    0x23a9b5f: call   1ee7c40 <GameEffects::ProposedCombat::AdjustPlayerStrengthModifier(GameCore::PlayerTypes, int)@plt>
    0x23a9b64: mov    al,0x1
    0x23a9b66: add    rsp,0x18
    0x23a9b6a: pop    rbx
    0x23a9b6b: pop    r12
    0x23a9b6d: pop    r13
    0x23a9b6f: pop    r14
    0x23a9b71: pop    r15
    0x23a9b73: pop    rbp
    0x23a9b74: ret
    */
    throw "TODO: reconstruct 0x23a9a60";
}
// XP2 pending 0x23a9b80
bool GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23a9b80: push   rbp
    0x23a9b81: push   r15
    0x23a9b83: push   r14
    0x23a9b85: push   r13
    0x23a9b87: push   r12
    0x23a9b89: push   rbx
    0x23a9b8a: sub    rsp,0x18
    0x23a9b8e: mov    rbp,rsi
    0x23a9b91: mov    r15,rdi
    0x23a9b94: mov    rdi,QWORD PTR [r15+0x28]
    0x23a9b98: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23a9b9d: mov    rbx,rax
    0x23a9ba0: mov    rdi,QWORD PTR [rbp+0x0]
    0x23a9ba4: call   1e833a0 <GameEffects::IProposedCombatInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IProposedCombatInterface>()@plt>
    0x23a9ba9: mov    r14,rax
    0x23a9bac: mov    rdi,QWORD PTR [rbp+0x0]
    0x23a9bb0: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x23a9bb5: test   rbx,rbx
    0x23a9bb8: je     23a9c87
    0x23a9bbe: test   r14,r14
    0x23a9bc1: je     23a9c87
    0x23a9bc7: test   rax,rax
    0x23a9bca: je     23a9c87
    0x23a9bd0: mov    rcx,QWORD PTR [rax]
    0x23a9bd3: mov    rdi,rax
    0x23a9bd6: call   QWORD PTR [rcx]
    0x23a9bd8: mov    rbp,rax
    0x23a9bdb: mov    rdi,rbp
    0x23a9bde: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x23a9be3: xor    r12d,r12d
    0x23a9be6: cmp    eax,0xffffffff
    0x23a9be9: je     23a9c5b
    0x23a9beb: mov    rax,QWORD PTR [rbp+0x0]
    0x23a9bef: mov    rdi,rbp
    0x23a9bf2: call   QWORD PTR [rax+0x38]
    0x23a9bf5: lea    rbp,[rsp+0x10]
    0x23a9bfa: mov    rdi,rbp
    0x23a9bfd: mov    rsi,rax
    0x23a9c00: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x23a9c05: mov    rdi,rbp
    0x23a9c08: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x23a9c0d: test   rax,rax
    0x23a9c10: je     23a9c5b
    0x23a9c12: mov    rdi,rax
    0x23a9c15: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x23a9c1a: mov    rbp,rax
    0x23a9c1d: mov    rax,QWORD PTR [rbx]
    0x23a9c20: mov    rdi,rbx
    0x23a9c23: call   QWORD PTR [rax+0x10]
    0x23a9c26: lea    r13,[rsp+0x8]
    0x23a9c2b: mov    rdi,r13
    0x23a9c2e: mov    rsi,rbp
    0x23a9c31: mov    edx,eax
    0x23a9c33: call   1ea4650 <GameCore::City::CulturalIdentity::GetAccumulatedIdentityPercent(GameCore::PlayerTypes) const@plt>
    0x23a9c38: mov    rdi,r13
    0x23a9c3b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23a9c40: mov    ecx,DWORD PTR [r15+0x3c]
    0x23a9c44: test   ecx,ecx
    0x23a9c46: jle    23a9c5b
    0x23a9c48: cmp    eax,ecx
    0x23a9c4a: cmovg  eax,ecx
    0x23a9c4d: imul   eax,DWORD PTR [r15+0x38]
    0x23a9c52: cdq
    0x23a9c53: idiv   ecx
    0x23a9c55: mov    r12d,eax
    0x23a9c58: neg    r12d
    0x23a9c5b: mov    rax,QWORD PTR [rbx]
    0x23a9c5e: mov    rdi,rbx
    0x23a9c61: call   QWORD PTR [rax+0x8]
    0x23a9c64: mov    rbx,rax
    0x23a9c67: mov    rax,QWORD PTR [r14]
    0x23a9c6a: mov    rdi,r14
    0x23a9c6d: call   QWORD PTR [rax]
    0x23a9c6f: mov    rbp,rax
    0x23a9c72: mov    rdi,rbx
    0x23a9c75: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23a9c7a: mov    rdi,rbp
    0x23a9c7d: mov    esi,eax
    0x23a9c7f: mov    edx,r12d
    0x23a9c82: call   1ee7c40 <GameEffects::ProposedCombat::AdjustPlayerStrengthModifier(GameCore::PlayerTypes, int)@plt>
    0x23a9c87: mov    al,0x1
    0x23a9c89: add    rsp,0x18
    0x23a9c8d: pop    rbx
    0x23a9c8e: pop    r12
    0x23a9c90: pop    r13
    0x23a9c92: pop    r14
    0x23a9c94: pop    r15
    0x23a9c96: pop    rbp
    0x23a9c97: ret
    */
    throw "TODO: reconstruct 0x23a9b80";
}
// XP2 pending 0x23a9ca0
void GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23a9ca0: push   rbx
    0x23a9ca1: mov    rbx,rsi
    0x23a9ca4: mov    esi,DWORD PTR [rdi+0x40]
    0x23a9ca7: mov    rdi,rbx
    0x23a9caa: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23a9caf: mov    rdi,rbx
    0x23a9cb2: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23a9cb7: lea    rdx,[rip+0xaf1596]        # 2e9b254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b24>
    0x23a9cbe: mov    rdi,rbx
    0x23a9cc1: mov    esi,eax
    0x23a9cc3: pop    rbx
    0x23a9cc4: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x23a9ca0";
}
#endif // XP2 scaffold
