
#if 0 // XP2 scaffold
// GameEffects::Collections::TeamUnits
// XP2 pending 0x2467680
GameEffects::Collections::TeamUnits::TeamUnits() {
    /* XP2 assembly
    0x2467680: push   r15
    0x2467682: push   r14
    0x2467684: push   rbx
    0x2467685: mov    rbx,rdi
    0x2467688: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246768d: mov    rax,QWORD PTR [rip+0x16a6e0c]        # 3b0e4a0 <vtable for GameEffects::Collections::TeamUnits+0xe4b88>
    0x2467694: add    rax,0x10
    0x2467698: mov    QWORD PTR [rbx],rax
    0x246769b: lea    r14,[rbx+0x58]
    0x246769f: mov    rdi,r14
    0x24676a2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24676a7: lea    rdi,[rbx+0x68]
    0x24676ab: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24676b0: pop    rbx
    0x24676b1: pop    r14
    0x24676b3: pop    r15
    0x24676b5: ret
    0x24676b6: mov    r15,rax
    0x24676b9: mov    rdi,r14
    0x24676bc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24676c1: jmp    24676c6
    0x24676c3: mov    r15,rax
    0x24676c6: mov    rdi,rbx
    0x24676c9: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24676ce: mov    rdi,r15
    0x24676d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2467680";
}
// XP2 pending 0x2342f40
GameEffects::Collections::TeamUnits::~TeamUnits() {
    /* XP2 assembly
    0x2342f40: push   r15
    0x2342f42: push   r14
    0x2342f44: push   rbx
    0x2342f45: mov    r15,rdi
    0x2342f48: mov    rax,QWORD PTR [rip+0x17cb551]        # 3b0e4a0 <vtable for GameEffects::Collections::TeamUnits+0xe4b88>
    0x2342f4f: add    rax,0x10
    0x2342f53: mov    QWORD PTR [r15],rax
    0x2342f56: lea    r14,[r15+0x58]
    0x2342f5a: mov    rdi,r14
    0x2342f5d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2342f62: lea    rbx,[r15+0x68]
    0x2342f66: mov    rdi,rbx
    0x2342f69: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2342f6e: mov    rdi,rbx
    0x2342f71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342f76: mov    rdi,r14
    0x2342f79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342f7e: mov    rdi,r15
    0x2342f81: pop    rbx
    0x2342f82: pop    r14
    0x2342f84: pop    r15
    0x2342f86: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342f8b: mov    rbx,rax
    0x2342f8e: lea    rdi,[r15+0x68]
    0x2342f92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342f97: mov    rdi,r14
    0x2342f9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342f9f: mov    rdi,r15
    0x2342fa2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342fa7: mov    rdi,rbx
    0x2342faa: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2342f40";
}
// XP2 pending 0x2342fb0
GameEffects::Collections::TeamUnits::~TeamUnits() {
    /* XP2 assembly
    0x2342fb0: push   rbx
    0x2342fb1: mov    rbx,rdi
    0x2342fb4: call   1f0e800 <GameEffects::Collections::TeamUnits::~TeamUnits()@plt>
    0x2342fb9: mov    rdi,rbx
    0x2342fbc: pop    rbx
    0x2342fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2342fb0";
}
// XP2 pending 0x2342fd0
const char * GameEffects::Collections::TeamUnits::GetTypeName() {
    /* XP2 assembly
    0x2342fd0: lea    rax,[rip+0xb5400c]        # 2e96fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18b3>
    0x2342fd7: ret
    */
    throw "TODO: reconstruct 0x2342fd0";
}
// XP2 pending 0x2342fe0
void GameEffects::Collections::TeamUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2342fe0: ret
    */
    throw "TODO: reconstruct 0x2342fe0";
}
// XP2 pending 0x2342ff0
bool GameEffects::Collections::TeamUnits::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x2342ff0: push   rbp
    0x2342ff1: push   r15
    0x2342ff3: push   r14
    0x2342ff5: push   r13
    0x2342ff7: push   r12
    0x2342ff9: push   rbx
    0x2342ffa: sub    rsp,0x38
    0x2342ffe: mov    r13,rsi
    0x2343001: mov    rbx,rdi
    0x2343004: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2343009: mov    rdi,rax
    0x234300c: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2343011: mov    r14,rax
    0x2343014: mov    rdi,rbx
    0x2343017: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x234301c: mov    rdi,QWORD PTR [rax]
    0x234301f: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2343024: test   rax,rax
    0x2343027: je     23431c2
    0x234302d: mov    rcx,QWORD PTR [rax]
    0x2343030: mov    rdi,rax
    0x2343033: call   QWORD PTR [rcx]
    0x2343035: mov    DWORD PTR [rsp+0xc],eax
    0x2343039: mov    rdi,r14
    0x234303c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2343041: mov    rbp,rax
    0x2343044: mov    rdi,r14
    0x2343047: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x234304c: mov    r12,rax
    0x234304f: xor    r15d,r15d
    0x2343052: cmp    rbp,r12
    0x2343055: je     234309c
    0x2343057: nop    WORD PTR [rax+rax*1+0x0]
    0x2343060: mov    rbx,QWORD PTR [rbp+0x0]
    0x2343064: mov    rdi,rbx
    0x2343067: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x234306c: test   al,al
    0x234306e: je     2343093
    0x2343070: mov    rdi,rbx
    0x2343073: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2343078: cmp    eax,DWORD PTR [rsp+0xc]
    0x234307c: jne    2343093
    0x234307e: mov    rdi,rbx
    0x2343081: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2343086: mov    rdi,rax
    0x2343089: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x234308e: mov    eax,eax
    0x2343090: add    r15,rax
    0x2343093: add    rbp,0x8
    0x2343097: cmp    r12,rbp
    0x234309a: jne    2343060
    0x234309c: mov    rdi,r13
    0x234309f: mov    rsi,r15
    0x23430a2: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x23430a7: mov    rdi,r14
    0x23430aa: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23430af: mov    rbp,rax
    0x23430b2: mov    rdi,r14
    0x23430b5: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23430ba: mov    r14,rax
    0x23430bd: cmp    rbp,r14
    0x23430c0: je     23431c2
    0x23430c6: lea    rax,[r13+0x10]
    0x23430ca: mov    QWORD PTR [rsp+0x18],rax
    0x23430cf: lea    r15,[rsp+0x30]
    0x23430d4: lea    r12,[rsp+0x20]
    0x23430d9: mov    QWORD PTR [rsp+0x10],r14
    0x23430de: xchg   ax,ax
    0x23430e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23430e4: mov    rdi,rbx
    0x23430e7: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x23430ec: test   al,al
    0x23430ee: je     23431b5
    0x23430f4: mov    rdi,rbx
    0x23430f7: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x23430fc: cmp    eax,DWORD PTR [rsp+0xc]
    0x2343100: jne    23431b5
    0x2343106: mov    rdi,rbx
    0x2343109: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x234310e: mov    r14,rax
    0x2343111: mov    rdi,r14
    0x2343114: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x2343119: mov    QWORD PTR [rsp+0x30],rax
    0x234311e: jmp    2343128
    0x2343120: mov    rdi,r15
    0x2343123: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2343128: mov    rdi,r14
    0x234312b: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x2343130: mov    QWORD PTR [rsp+0x20],rax
    0x2343135: mov    rdi,r15
    0x2343138: mov    rsi,r12
    0x234313b: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2343140: test   al,al
    0x2343142: je     23431b0
    0x2343144: mov    rdi,r15
    0x2343147: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x234314c: mov    rbx,rax
    0x234314f: mov    rdi,rbx
    0x2343152: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2343157: test   al,al
    0x2343159: jne    2343120
    0x234315b: mov    rdi,r12
    0x234315e: mov    rsi,rbx
    0x2343161: call   1f90cb0 <GameEffects::MakeObject(GameCore::Unit::Instance const*)@plt>
    0x2343166: mov    rsi,QWORD PTR [r13+0x8]
    0x234316a: cmp    rsi,QWORD PTR [r13+0x10]
    0x234316e: jae    2343190
    0x2343170: mov    rdi,QWORD PTR [rsp+0x18]
    0x2343175: mov    rdx,r12
    0x2343178: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x234317d: add    QWORD PTR [r13+0x8],0x10
    0x2343182: jmp    234319b
    0x2343184: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2343190: mov    rdi,r13
    0x2343193: mov    rsi,r12
    0x2343196: call   1edeb50 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x234319b: mov    rdi,r12
    0x234319e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23431a3: jmp    2343120
    0x23431a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x23431b0: mov    r14,QWORD PTR [rsp+0x10]
    0x23431b5: add    rbp,0x8
    0x23431b9: cmp    rbp,r14
    0x23431bc: jne    23430e0
    0x23431c2: mov    al,0x1
    0x23431c4: add    rsp,0x38
    0x23431c8: pop    rbx
    0x23431c9: pop    r12
    0x23431cb: pop    r13
    0x23431cd: pop    r14
    0x23431cf: pop    r15
    0x23431d1: pop    rbp
    0x23431d2: ret
    0x23431d3: mov    rbx,rax
    0x23431d6: lea    rdi,[rsp+0x20]
    0x23431db: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23431e0: mov    rdi,rbx
    0x23431e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2342ff0";
}
// XP2 pending 0x23431f0
bool GameEffects::Collections::TeamUnits::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x23431f0: push   r15
    0x23431f2: push   r14
    0x23431f4: push   r12
    0x23431f6: push   rbx
    0x23431f7: sub    rsp,0x78
    0x23431fb: mov    rbx,rdi
    0x23431fe: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2343203: mov    r14,rax
    0x2343206: lea    r15,[r14+0x1428]
    0x234320d: lea    r12,[rsp+0x40]
    0x2343212: mov    rdi,r12
    0x2343215: mov    rsi,rbx
    0x2343218: call   23432f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameEffects::Collections::TeamUnits::OnInitialize(GameEffects::CollectionParameters const&)::$_61, void>(GameEffects::Collections::TeamUnits::OnInitialize(GameEffects::CollectionParameters const&)::$_61)>
    0x234321d: mov    rdi,rsp
    0x2343220: mov    rsi,r15
    0x2343223: mov    rdx,r12
    0x2343226: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x234322b: lea    rdi,[rbx+0x58]
    0x234322f: mov    rsi,rsp
    0x2343232: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2343237: mov    rdi,rsp
    0x234323a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234323f: lea    rdi,[rsp+0x40]
    0x2343244: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2343249: add    r14,0x1470
    0x2343250: lea    r15,[rsp+0x10]
    0x2343255: mov    rdi,r15
    0x2343258: mov    rsi,rbx
    0x234325b: call   2343310 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Collections::TeamUnits::OnInitialize(GameEffects::CollectionParameters const&)::$_62, void>(GameEffects::Collections::TeamUnits::OnInitialize(GameEffects::CollectionParameters const&)::$_62)>
    0x2343260: mov    rdi,rsp
    0x2343263: mov    rsi,r14
    0x2343266: mov    rdx,r15
    0x2343269: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x234326e: add    rbx,0x68
    0x2343272: mov    rsi,rsp
    0x2343275: mov    rdi,rbx
    0x2343278: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x234327d: mov    rdi,rsp
    0x2343280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2343285: lea    rdi,[rsp+0x10]
    0x234328a: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x234328f: mov    al,0x1
    0x2343291: add    rsp,0x78
    0x2343295: pop    rbx
    0x2343296: pop    r12
    0x2343298: pop    r14
    0x234329a: pop    r15
    0x234329c: ret
    0x234329d: mov    rbx,rax
    0x23432a0: mov    rdi,rsp
    0x23432a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23432a8: jmp    23432ad
    0x23432aa: mov    rbx,rax
    0x23432ad: lea    rdi,[rsp+0x10]
    0x23432b2: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x23432b7: mov    rdi,rbx
    0x23432ba: call   1f76d40 <_Unwind_Resume@plt>
    0x23432bf: mov    rbx,rax
    0x23432c2: mov    rdi,rsp
    0x23432c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23432ca: jmp    23432cf
    0x23432cc: mov    rbx,rax
    0x23432cf: lea    rdi,[rsp+0x40]
    0x23432d4: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x23432d9: mov    rdi,rbx
    0x23432dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23431f0";
}
// XP2 pending 0x2343330
void GameEffects::Collections::TeamUnits::OnUnitCreatedOrDestroyed() {
    /* XP2 assembly
    0x2343330: jmp    1e54a40 <GameEffects::Collections::SimpleCollection::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2343330";
}
#endif // XP2 scaffold
