
#if 0 // XP2 scaffold
// GameEffects::Collections::TeamCities
// XP2 pending 0x25704c0
GameEffects::Collections::TeamCities::TeamCities() {
    /* XP2 assembly
    0x25704c0: push   r15
    0x25704c2: push   r14
    0x25704c4: push   rbx
    0x25704c5: mov    rbx,rdi
    0x25704c8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25704cd: mov    rax,QWORD PTR [rip+0x15af69c]        # 3b1fb70 <vtable for GameEffects::Collections::TeamCities+0xee5e0>
    0x25704d4: add    rax,0x10
    0x25704d8: mov    QWORD PTR [rbx],rax
    0x25704db: lea    r14,[rbx+0x58]
    0x25704df: mov    rdi,r14
    0x25704e2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25704e7: lea    rdi,[rbx+0x68]
    0x25704eb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x25704f0: pop    rbx
    0x25704f1: pop    r14
    0x25704f3: pop    r15
    0x25704f5: ret
    0x25704f6: mov    r15,rax
    0x25704f9: mov    rdi,r14
    0x25704fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2570501: jmp    2570506
    0x2570503: mov    r15,rax
    0x2570506: mov    rdi,rbx
    0x2570509: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x257050e: mov    rdi,r15
    0x2570511: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25704c0";
}
// XP2 pending 0x239fe30
GameEffects::Collections::TeamCities::~TeamCities() {
    /* XP2 assembly
    0x239fe30: push   r15
    0x239fe32: push   r14
    0x239fe34: push   rbx
    0x239fe35: mov    r15,rdi
    0x239fe38: mov    rax,QWORD PTR [rip+0x177fd31]        # 3b1fb70 <vtable for GameEffects::Collections::TeamCities+0xee5e0>
    0x239fe3f: add    rax,0x10
    0x239fe43: mov    QWORD PTR [r15],rax
    0x239fe46: lea    r14,[r15+0x58]
    0x239fe4a: mov    rdi,r14
    0x239fe4d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239fe52: lea    rbx,[r15+0x68]
    0x239fe56: mov    rdi,rbx
    0x239fe59: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239fe5e: mov    rdi,rbx
    0x239fe61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fe66: mov    rdi,r14
    0x239fe69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fe6e: mov    rdi,r15
    0x239fe71: pop    rbx
    0x239fe72: pop    r14
    0x239fe74: pop    r15
    0x239fe76: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fe7b: mov    rbx,rax
    0x239fe7e: lea    rdi,[r15+0x68]
    0x239fe82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fe87: mov    rdi,r14
    0x239fe8a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fe8f: mov    rdi,r15
    0x239fe92: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fe97: mov    rdi,rbx
    0x239fe9a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x239fe30";
}
// XP2 pending 0x239fea0
GameEffects::Collections::TeamCities::~TeamCities() {
    /* XP2 assembly
    0x239fea0: push   rbx
    0x239fea1: mov    rbx,rdi
    0x239fea4: call   1e9a180 <GameEffects::Collections::TeamCities::~TeamCities()@plt>
    0x239fea9: mov    rdi,rbx
    0x239feac: pop    rbx
    0x239fead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239fea0";
}
// XP2 pending 0x239fec0
const char * GameEffects::Collections::TeamCities::GetTypeName() {
    /* XP2 assembly
    0x239fec0: lea    rax,[rip+0xafdba4]        # 2e9da6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x833b>
    0x239fec7: ret
    */
    throw "TODO: reconstruct 0x239fec0";
}
// XP2 pending 0x239fed0
void GameEffects::Collections::TeamCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239fed0: ret
    */
    throw "TODO: reconstruct 0x239fed0";
}
// XP2 pending 0x239fee0
bool GameEffects::Collections::TeamCities::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x239fee0: push   rbp
    0x239fee1: push   r15
    0x239fee3: push   r14
    0x239fee5: push   r13
    0x239fee7: push   r12
    0x239fee9: push   rbx
    0x239feea: sub    rsp,0x38
    0x239feee: mov    r13,rsi
    0x239fef1: mov    rbx,rdi
    0x239fef4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x239fef9: mov    rdi,rax
    0x239fefc: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x239ff01: mov    r14,rax
    0x239ff04: mov    rdi,rbx
    0x239ff07: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x239ff0c: mov    rdi,QWORD PTR [rax]
    0x239ff0f: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x239ff14: test   rax,rax
    0x239ff17: je     23a00b2
    0x239ff1d: mov    rcx,QWORD PTR [rax]
    0x239ff20: mov    rdi,rax
    0x239ff23: call   QWORD PTR [rcx]
    0x239ff25: mov    DWORD PTR [rsp+0xc],eax
    0x239ff29: mov    rdi,r14
    0x239ff2c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x239ff31: mov    rbp,rax
    0x239ff34: mov    rdi,r14
    0x239ff37: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x239ff3c: mov    r12,rax
    0x239ff3f: xor    r15d,r15d
    0x239ff42: cmp    rbp,r12
    0x239ff45: je     239ff8c
    0x239ff47: nop    WORD PTR [rax+rax*1+0x0]
    0x239ff50: mov    rbx,QWORD PTR [rbp+0x0]
    0x239ff54: mov    rdi,rbx
    0x239ff57: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x239ff5c: test   al,al
    0x239ff5e: je     239ff83
    0x239ff60: mov    rdi,rbx
    0x239ff63: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x239ff68: cmp    eax,DWORD PTR [rsp+0xc]
    0x239ff6c: jne    239ff83
    0x239ff6e: mov    rdi,rbx
    0x239ff71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x239ff76: mov    rdi,rax
    0x239ff79: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x239ff7e: mov    eax,eax
    0x239ff80: add    r15,rax
    0x239ff83: add    rbp,0x8
    0x239ff87: cmp    r12,rbp
    0x239ff8a: jne    239ff50
    0x239ff8c: mov    rdi,r13
    0x239ff8f: mov    rsi,r15
    0x239ff92: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x239ff97: mov    rdi,r14
    0x239ff9a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x239ff9f: mov    rbp,rax
    0x239ffa2: mov    rdi,r14
    0x239ffa5: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x239ffaa: mov    r14,rax
    0x239ffad: cmp    rbp,r14
    0x239ffb0: je     23a00b2
    0x239ffb6: lea    rax,[r13+0x10]
    0x239ffba: mov    QWORD PTR [rsp+0x18],rax
    0x239ffbf: lea    r15,[rsp+0x30]
    0x239ffc4: lea    r12,[rsp+0x20]
    0x239ffc9: mov    QWORD PTR [rsp+0x10],r14
    0x239ffce: xchg   ax,ax
    0x239ffd0: mov    rbx,QWORD PTR [rbp+0x0]
    0x239ffd4: mov    rdi,rbx
    0x239ffd7: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x239ffdc: test   al,al
    0x239ffde: je     23a00a5
    0x239ffe4: mov    rdi,rbx
    0x239ffe7: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x239ffec: cmp    eax,DWORD PTR [rsp+0xc]
    0x239fff0: jne    23a00a5
    0x239fff6: mov    rdi,rbx
    0x239fff9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x239fffe: mov    r14,rax
    0x23a0001: mov    rdi,r14
    0x23a0004: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x23a0009: mov    QWORD PTR [rsp+0x30],rax
    0x23a000e: jmp    23a0018
    0x23a0010: mov    rdi,r15
    0x23a0013: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23a0018: mov    rdi,r14
    0x23a001b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x23a0020: mov    QWORD PTR [rsp+0x20],rax
    0x23a0025: mov    rdi,r15
    0x23a0028: mov    rsi,r12
    0x23a002b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23a0030: test   al,al
    0x23a0032: je     23a00a0
    0x23a0034: mov    rdi,r15
    0x23a0037: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23a003c: mov    rbx,rax
    0x23a003f: mov    rdi,rbx
    0x23a0042: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x23a0047: test   al,al
    0x23a0049: jne    23a0010
    0x23a004b: mov    rdi,r12
    0x23a004e: mov    rsi,rbx
    0x23a0051: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x23a0056: mov    rsi,QWORD PTR [r13+0x8]
    0x23a005a: cmp    rsi,QWORD PTR [r13+0x10]
    0x23a005e: jae    23a0080
    0x23a0060: mov    rdi,QWORD PTR [rsp+0x18]
    0x23a0065: mov    rdx,r12
    0x23a0068: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23a006d: add    QWORD PTR [r13+0x8],0x10
    0x23a0072: jmp    23a008b
    0x23a0074: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23a0080: mov    rdi,r13
    0x23a0083: mov    rsi,r12
    0x23a0086: call   1edeb50 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23a008b: mov    rdi,r12
    0x23a008e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23a0093: jmp    23a0010
    0x23a0098: nop    DWORD PTR [rax+rax*1+0x0]
    0x23a00a0: mov    r14,QWORD PTR [rsp+0x10]
    0x23a00a5: add    rbp,0x8
    0x23a00a9: cmp    rbp,r14
    0x23a00ac: jne    239ffd0
    0x23a00b2: mov    al,0x1
    0x23a00b4: add    rsp,0x38
    0x23a00b8: pop    rbx
    0x23a00b9: pop    r12
    0x23a00bb: pop    r13
    0x23a00bd: pop    r14
    0x23a00bf: pop    r15
    0x23a00c1: pop    rbp
    0x23a00c2: ret
    0x23a00c3: mov    rbx,rax
    0x23a00c6: lea    rdi,[rsp+0x20]
    0x23a00cb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23a00d0: mov    rdi,rbx
    0x23a00d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x239fee0";
}
// XP2 pending 0x23a00e0
bool GameEffects::Collections::TeamCities::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x23a00e0: push   r15
    0x23a00e2: push   r14
    0x23a00e4: push   r12
    0x23a00e6: push   rbx
    0x23a00e7: sub    rsp,0x78
    0x23a00eb: mov    rbx,rdi
    0x23a00ee: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23a00f3: mov    r14,rax
    0x23a00f6: lea    r15,[r14+0x288]
    0x23a00fd: lea    r12,[rsp+0x40]
    0x23a0102: mov    rdi,r12
    0x23a0105: mov    rsi,rbx
    0x23a0108: call   23a01e0 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<GameEffects::Collections::TeamCities::OnInitialize(GameEffects::CollectionParameters const&)::$_380, void>(GameEffects::Collections::TeamCities::OnInitialize(GameEffects::CollectionParameters const&)::$_380)>
    0x23a010d: mov    rdi,rsp
    0x23a0110: mov    rsi,r15
    0x23a0113: mov    rdx,r12
    0x23a0116: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x23a011b: lea    rdi,[rbx+0x58]
    0x23a011f: mov    rsi,rsp
    0x23a0122: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23a0127: mov    rdi,rsp
    0x23a012a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a012f: lea    rdi,[rsp+0x40]
    0x23a0134: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x23a0139: add    r14,0x2e8
    0x23a0140: lea    r15,[rsp+0x10]
    0x23a0145: mov    rdi,r15
    0x23a0148: mov    rsi,rbx
    0x23a014b: call   23a0200 <std::__1::function<void (GameCore::City::Instance*)>::function<GameEffects::Collections::TeamCities::OnInitialize(GameEffects::CollectionParameters const&)::$_381, void>(GameEffects::Collections::TeamCities::OnInitialize(GameEffects::CollectionParameters const&)::$_381)>
    0x23a0150: mov    rdi,rsp
    0x23a0153: mov    rsi,r14
    0x23a0156: mov    rdx,r15
    0x23a0159: call   1f81230 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*)>)@plt>
    0x23a015e: add    rbx,0x68
    0x23a0162: mov    rsi,rsp
    0x23a0165: mov    rdi,rbx
    0x23a0168: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23a016d: mov    rdi,rsp
    0x23a0170: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0175: lea    rdi,[rsp+0x10]
    0x23a017a: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x23a017f: mov    al,0x1
    0x23a0181: add    rsp,0x78
    0x23a0185: pop    rbx
    0x23a0186: pop    r12
    0x23a0188: pop    r14
    0x23a018a: pop    r15
    0x23a018c: ret
    0x23a018d: mov    rbx,rax
    0x23a0190: mov    rdi,rsp
    0x23a0193: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a0198: jmp    23a019d
    0x23a019a: mov    rbx,rax
    0x23a019d: lea    rdi,[rsp+0x10]
    0x23a01a2: call   1f03590 <std::__1::function<void (GameCore::City::Instance*)>::~function()@plt>
    0x23a01a7: mov    rdi,rbx
    0x23a01aa: call   1f76d40 <_Unwind_Resume@plt>
    0x23a01af: mov    rbx,rax
    0x23a01b2: mov    rdi,rsp
    0x23a01b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23a01ba: jmp    23a01bf
    0x23a01bc: mov    rbx,rax
    0x23a01bf: lea    rdi,[rsp+0x40]
    0x23a01c4: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x23a01c9: mov    rdi,rbx
    0x23a01cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a00e0";
}
// XP2 pending 0x23a0220
void GameEffects::Collections::TeamCities::OnCityBuiltOrDestroyed() {
    /* XP2 assembly
    0x23a0220: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23a0220";
}
#endif // XP2 scaffold
