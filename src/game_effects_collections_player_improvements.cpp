
#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerImprovements
// XP2 pending 0x2463180
GameEffects::Collections::PlayerImprovements::PlayerImprovements() {
    /* XP2 assembly
    0x2463180: push   rbp
    0x2463181: push   r15
    0x2463183: push   r14
    0x2463185: push   r13
    0x2463187: push   r12
    0x2463189: push   rbx
    0x246318a: push   rax
    0x246318b: mov    rbx,rdi
    0x246318e: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2463193: mov    rax,QWORD PTR [rip+0x16a5b66]        # 3b08d00 <vtable for GameEffects::Collections::PlayerImprovements+0xdf7d8>
    0x246319a: add    rax,0x10
    0x246319e: mov    QWORD PTR [rbx],rax
    0x24631a1: lea    r14,[rbx+0x58]
    0x24631a5: mov    rdi,r14
    0x24631a8: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24631ad: lea    r15,[rbx+0x68]
    0x24631b1: mov    rdi,r15
    0x24631b4: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24631b9: lea    r13,[rbx+0x78]
    0x24631bd: mov    rdi,r13
    0x24631c0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24631c5: lea    rbp,[rbx+0x88]
    0x24631cc: mov    rdi,rbp
    0x24631cf: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24631d4: lea    rdi,[rbx+0x98]
    0x24631db: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24631e0: add    rsp,0x8
    0x24631e4: pop    rbx
    0x24631e5: pop    r12
    0x24631e7: pop    r13
    0x24631e9: pop    r14
    0x24631eb: pop    r15
    0x24631ed: pop    rbp
    0x24631ee: ret
    0x24631ef: mov    r12,rax
    0x24631f2: mov    rdi,rbp
    0x24631f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x24631fa: jmp    24631ff
    0x24631fc: mov    r12,rax
    0x24631ff: mov    rdi,r13
    0x2463202: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2463207: jmp    246320c
    0x2463209: mov    r12,rax
    0x246320c: mov    rdi,r15
    0x246320f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2463214: jmp    2463219
    0x2463216: mov    r12,rax
    0x2463219: mov    rdi,r14
    0x246321c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2463221: jmp    2463226
    0x2463223: mov    r12,rax
    0x2463226: mov    rdi,rbx
    0x2463229: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x246322e: mov    rdi,r12
    0x2463231: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2463180";
}
// XP2 pending 0x2341790
GameEffects::Collections::PlayerImprovements::~PlayerImprovements() {
    /* XP2 assembly
    0x2341790: push   rbp
    0x2341791: push   r15
    0x2341793: push   r14
    0x2341795: push   r13
    0x2341797: push   r12
    0x2341799: push   rbx
    0x234179a: push   rax
    0x234179b: mov    rbx,rdi
    0x234179e: mov    rax,QWORD PTR [rip+0x17c755b]        # 3b08d00 <vtable for GameEffects::Collections::PlayerImprovements+0xdf7d8>
    0x23417a5: add    rax,0x10
    0x23417a9: mov    QWORD PTR [rbx],rax
    0x23417ac: lea    r14,[rbx+0x58]
    0x23417b0: mov    rdi,r14
    0x23417b3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23417b8: lea    r15,[rbx+0x68]
    0x23417bc: mov    rdi,r15
    0x23417bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23417c4: lea    r12,[rbx+0x78]
    0x23417c8: mov    rdi,r12
    0x23417cb: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23417d0: lea    r13,[rbx+0x88]
    0x23417d7: mov    rdi,r13
    0x23417da: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23417df: lea    rbp,[rbx+0x98]
    0x23417e6: mov    rdi,rbp
    0x23417e9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23417ee: mov    rdi,rbp
    0x23417f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23417f6: mov    rdi,r13
    0x23417f9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23417fe: mov    rdi,r12
    0x2341801: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341806: mov    rdi,r15
    0x2341809: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234180e: mov    rdi,r14
    0x2341811: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341816: mov    rdi,rbx
    0x2341819: add    rsp,0x8
    0x234181d: pop    rbx
    0x234181e: pop    r12
    0x2341820: pop    r13
    0x2341822: pop    r14
    0x2341824: pop    r15
    0x2341826: pop    rbp
    0x2341827: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234182c: mov    rbp,rax
    0x234182f: lea    rdi,[rbx+0x98]
    0x2341836: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234183b: lea    rdi,[rbx+0x88]
    0x2341842: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341847: lea    rdi,[rbx+0x78]
    0x234184b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341850: lea    rdi,[rbx+0x68]
    0x2341854: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341859: mov    rdi,r14
    0x234185c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341861: mov    rdi,rbx
    0x2341864: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2341869: mov    rdi,rbp
    0x234186c: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2341790";
}
// XP2 pending 0x2341880
GameEffects::Collections::PlayerImprovements::~PlayerImprovements() {
    /* XP2 assembly
    0x2341880: push   rbx
    0x2341881: mov    rbx,rdi
    0x2341884: call   1f703e0 <GameEffects::Collections::PlayerImprovements::~PlayerImprovements()@plt>
    0x2341889: mov    rdi,rbx
    0x234188c: pop    rbx
    0x234188d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2341880";
}
// XP2 pending 0x23418a0
const char * GameEffects::Collections::PlayerImprovements::GetTypeName() {
    /* XP2 assembly
    0x23418a0: lea    rax,[rip+0xb556c6]        # 2e96f6d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x183d>
    0x23418a7: ret
    */
    throw "TODO: reconstruct 0x23418a0";
}
// XP2 pending 0x23418b0
void GameEffects::Collections::PlayerImprovements::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23418b0: ret
    */
    throw "TODO: reconstruct 0x23418b0";
}
// XP2 pending 0x23418c0
bool GameEffects::Collections::PlayerImprovements::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x23418c0: push   rbp
    0x23418c1: push   r15
    0x23418c3: push   r14
    0x23418c5: push   r13
    0x23418c7: push   r12
    0x23418c9: push   rbx
    0x23418ca: sub    rsp,0x38
    0x23418ce: mov    r14,rsi
    0x23418d1: mov    rbp,rdi
    0x23418d4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x23418d9: mov    rbx,rax
    0x23418dc: mov    rdi,rbp
    0x23418df: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x23418e4: mov    rdi,QWORD PTR [rax]
    0x23418e7: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23418ec: test   rax,rax
    0x23418ef: je     23419f2
    0x23418f5: mov    rcx,QWORD PTR [rax]
    0x23418f8: mov    rdi,rax
    0x23418fb: call   QWORD PTR [rcx+0x8]
    0x23418fe: mov    r13b,0x1
    0x2341901: test   rax,rax
    0x2341904: je     23419f5
    0x234190a: mov    rdi,rax
    0x234190d: call   1e3c3a0 <GameCore::Player::Instance::GetImprovements() const@plt>
    0x2341912: mov    rdi,rax
    0x2341915: call   1f11410 <GameCore::Player::Improvements::GetImprovementPlots() const@plt>
    0x234191a: mov    r15,rax
    0x234191d: mov    rdi,r15
    0x2341920: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2341925: mov    rbp,rax
    0x2341928: mov    rdi,r15
    0x234192b: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2341930: mov    r12,rax
    0x2341933: cmp    rbp,r12
    0x2341936: je     23419f5
    0x234193c: lea    rax,[r14+0x10]
    0x2341940: mov    QWORD PTR [rsp+0x8],rax
    0x2341945: lea    r13,[rsp+0x20]
    0x234194a: nop    WORD PTR [rax+rax*1+0x0]
    0x2341950: mov    esi,DWORD PTR [rbp+0x0]
    0x2341953: mov    rax,QWORD PTR [rbx]
    0x2341956: mov    rdi,rbx
    0x2341959: call   QWORD PTR [rax+0x48]
    0x234195c: mov    r15,rax
    0x234195f: test   r15,r15
    0x2341962: je     23419e0
    0x2341964: mov    rdi,r15
    0x2341967: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x234196c: cmp    eax,0xffffffff
    0x234196f: je     23419e0
    0x2341971: mov    rdi,r15
    0x2341974: call   1ef8c90 <GameCore::Map::Plot::Instance::GetImprovement() const@plt>
    0x2341979: mov    QWORD PTR [rsp+0x20],rax
    0x234197e: mov    rdi,r13
    0x2341981: call   1eebbf0 <GameCore::Map::Improvement::Instance::IsPillaged() const@plt>
    0x2341986: test   al,al
    0x2341988: jne    23419e0
    0x234198a: mov    rdi,r15
    0x234198d: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2341992: mov    rdi,r13
    0x2341995: mov    rsi,r15
    0x2341998: mov    edx,eax
    0x234199a: call   1e92eb0 <GameEffects::ImprovementReference::ImprovementReference(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes)@plt>
    0x234199f: lea    r15,[rsp+0x10]
    0x23419a4: mov    rdi,r15
    0x23419a7: mov    rsi,r13
    0x23419aa: call   1e9c490 <GameEffects::MakeObject(GameEffects::ImprovementReference const&)@plt>
    0x23419af: mov    rsi,QWORD PTR [r14+0x8]
    0x23419b3: cmp    rsi,QWORD PTR [r14+0x10]
    0x23419b7: jae    23419cd
    0x23419b9: mov    rdi,QWORD PTR [rsp+0x8]
    0x23419be: mov    rdx,r15
    0x23419c1: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23419c6: add    QWORD PTR [r14+0x8],0x10
    0x23419cb: jmp    23419d8
    0x23419cd: mov    rdi,r14
    0x23419d0: mov    rsi,r15
    0x23419d3: call   1edeb50 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23419d8: mov    rdi,r15
    0x23419db: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23419e0: add    rbp,0x4
    0x23419e4: cmp    r12,rbp
    0x23419e7: jne    2341950
    0x23419ed: mov    r13b,0x1
    0x23419f0: jmp    23419f5
    0x23419f2: xor    r13d,r13d
    0x23419f5: mov    eax,r13d
    0x23419f8: add    rsp,0x38
    0x23419fc: pop    rbx
    0x23419fd: pop    r12
    0x23419ff: pop    r13
    0x2341a01: pop    r14
    0x2341a03: pop    r15
    0x2341a05: pop    rbp
    0x2341a06: ret
    0x2341a07: mov    rbx,rax
    0x2341a0a: lea    rdi,[rsp+0x10]
    0x2341a0f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2341a14: mov    rdi,rbx
    0x2341a17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23418c0";
}
// XP2 pending 0x2341a30
bool GameEffects::Collections::PlayerImprovements::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x2341a30: push   rbp
    0x2341a31: push   r15
    0x2341a33: push   r14
    0x2341a35: push   r12
    0x2341a37: push   rbx
    0x2341a38: sub    rsp,0x100
    0x2341a3f: mov    rbx,rdi
    0x2341a42: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x2341a47: mov    rdi,QWORD PTR [rax]
    0x2341a4a: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2341a4f: test   rax,rax
    0x2341a52: je     2341be3
    0x2341a58: mov    rcx,QWORD PTR [rax]
    0x2341a5b: mov    rdi,rax
    0x2341a5e: call   QWORD PTR [rcx+0x10]
    0x2341a61: mov    r15d,eax
    0x2341a64: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2341a69: mov    r14,rax
    0x2341a6c: lea    rbp,[r14+0x7f8]
    0x2341a73: lea    r12,[rsp+0xd0]
    0x2341a7b: mov    rdi,r12
    0x2341a7e: mov    rsi,rbx
    0x2341a81: mov    edx,r15d
    0x2341a84: call   2341cb0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::function<GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_49, void>(GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_49)>
    0x2341a89: mov    rdi,rsp
    0x2341a8c: mov    rsi,rbp
    0x2341a8f: mov    rdx,r12
    0x2341a92: call   1f1bbc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>)@plt>
    0x2341a97: lea    rdi,[rbx+0x58]
    0x2341a9b: mov    rsi,rsp
    0x2341a9e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2341aa3: mov    rdi,rsp
    0x2341aa6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341aab: lea    rdi,[rsp+0xd0]
    0x2341ab3: call   1f31e60 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::~function()@plt>
    0x2341ab8: lea    rbp,[r14+0x810]
    0x2341abf: lea    r12,[rsp+0xa0]
    0x2341ac7: mov    rdi,r12
    0x2341aca: mov    rsi,rbx
    0x2341acd: mov    edx,r15d
    0x2341ad0: call   2341cd0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_50, void>(GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_50)>
    0x2341ad5: mov    rdi,rsp
    0x2341ad8: mov    rsi,rbp
    0x2341adb: mov    rdx,r12
    0x2341ade: call   1f40640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>)@plt>
    0x2341ae3: lea    rdi,[rbx+0x68]
    0x2341ae7: mov    rsi,rsp
    0x2341aea: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2341aef: mov    rdi,rsp
    0x2341af2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341af7: lea    rdi,[rsp+0xa0]
    0x2341aff: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2341b04: lea    rbp,[r14+0x828]
    0x2341b0b: lea    r12,[rsp+0x70]
    0x2341b10: mov    rdi,r12
    0x2341b13: mov    rsi,rbx
    0x2341b16: mov    edx,r15d
    0x2341b19: call   2341cf0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::function<GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_51, void>(GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_51)>
    0x2341b1e: mov    rdi,rsp
    0x2341b21: mov    rsi,rbp
    0x2341b24: mov    rdx,r12
    0x2341b27: call   1f40640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>)@plt>
    0x2341b2c: lea    rdi,[rbx+0x78]
    0x2341b30: mov    rsi,rsp
    0x2341b33: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2341b38: mov    rdi,rsp
    0x2341b3b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341b40: lea    rdi,[rsp+0x70]
    0x2341b45: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2341b4a: lea    rbp,[r14+0x840]
    0x2341b51: lea    r12,[rsp+0x40]
    0x2341b56: mov    rdi,r12
    0x2341b59: mov    rsi,rbx
    0x2341b5c: mov    edx,r15d
    0x2341b5f: call   2341d10 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::function<GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_52, void>(GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_52)>
    0x2341b64: mov    rdi,rsp
    0x2341b67: mov    rsi,rbp
    0x2341b6a: mov    rdx,r12
    0x2341b6d: call   1fa09a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>)@plt>
    0x2341b72: lea    rdi,[rbx+0x88]
    0x2341b79: mov    rsi,rsp
    0x2341b7c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2341b81: mov    rdi,rsp
    0x2341b84: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341b89: lea    rdi,[rsp+0x40]
    0x2341b8e: call   1f8f3c0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::~function()@plt>
    0x2341b93: add    r14,0x10f8
    0x2341b9a: lea    rbp,[rsp+0x10]
    0x2341b9f: mov    rdi,rbp
    0x2341ba2: mov    rsi,rbx
    0x2341ba5: mov    edx,r15d
    0x2341ba8: call   2341d30 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::function<GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_53, void>(GameEffects::Collections::PlayerImprovements::OnInitialize(GameEffects::CollectionParameters const&)::$_53)>
    0x2341bad: mov    rdi,rsp
    0x2341bb0: mov    rsi,r14
    0x2341bb3: mov    rdx,rbp
    0x2341bb6: call   1e1cf50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>)@plt>
    0x2341bbb: add    rbx,0x98
    0x2341bc2: mov    rsi,rsp
    0x2341bc5: mov    rdi,rbx
    0x2341bc8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2341bcd: mov    rdi,rsp
    0x2341bd0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341bd5: lea    rdi,[rsp+0x10]
    0x2341bda: call   1f77650 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::~function()@plt>
    0x2341bdf: mov    al,0x1
    0x2341be1: jmp    2341be5
    0x2341be3: xor    eax,eax
    0x2341be5: add    rsp,0x100
    0x2341bec: pop    rbx
    0x2341bed: pop    r12
    0x2341bef: pop    r14
    0x2341bf1: pop    r15
    0x2341bf3: pop    rbp
    0x2341bf4: ret
    0x2341bf5: mov    rbx,rax
    0x2341bf8: mov    rdi,rsp
    0x2341bfb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341c00: jmp    2341c05
    0x2341c02: mov    rbx,rax
    0x2341c05: lea    rdi,[rsp+0x10]
    0x2341c0a: call   1f77650 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID)>::~function()@plt>
    0x2341c0f: mov    rdi,rbx
    0x2341c12: call   1f76d40 <_Unwind_Resume@plt>
    0x2341c17: mov    rbx,rax
    0x2341c1a: mov    rdi,rsp
    0x2341c1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341c22: jmp    2341c27
    0x2341c24: mov    rbx,rax
    0x2341c27: lea    rdi,[rsp+0x40]
    0x2341c2c: call   1f8f3c0 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>::~function()@plt>
    0x2341c31: mov    rdi,rbx
    0x2341c34: call   1f76d40 <_Unwind_Resume@plt>
    0x2341c39: mov    rbx,rax
    0x2341c3c: mov    rdi,rsp
    0x2341c3f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341c44: jmp    2341c49
    0x2341c46: mov    rbx,rax
    0x2341c49: lea    rdi,[rsp+0x70]
    0x2341c4e: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2341c53: mov    rdi,rbx
    0x2341c56: call   1f76d40 <_Unwind_Resume@plt>
    0x2341c5b: mov    rbx,rax
    0x2341c5e: mov    rdi,rsp
    0x2341c61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341c66: jmp    2341c6b
    0x2341c68: mov    rbx,rax
    0x2341c6b: lea    rdi,[rsp+0xa0]
    0x2341c73: call   1e54620 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)>::~function()@plt>
    0x2341c78: mov    rdi,rbx
    0x2341c7b: call   1f76d40 <_Unwind_Resume@plt>
    0x2341c80: mov    rbx,rax
    0x2341c83: mov    rdi,rsp
    0x2341c86: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341c8b: jmp    2341c90
    0x2341c8d: mov    rbx,rax
    0x2341c90: lea    rdi,[rsp+0xd0]
    0x2341c98: call   1f31e60 <std::__1::function<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&)>::~function()@plt>
    0x2341c9d: mov    rdi,rbx
    0x2341ca0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2341a30";
}
#endif // XP2 scaffold
