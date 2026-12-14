
#if 0 // XP2 scaffold
// GameEffects::Collections::AllPlotYields
// XP2 pending 0x2459b80
GameEffects::Collections::AllPlotYields::AllPlotYields() {
    /* XP2 assembly
    0x2459b80: push   r14
    0x2459b82: push   rbx
    0x2459b83: push   rax
    0x2459b84: mov    rbx,rdi
    0x2459b87: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2459b8c: mov    rax,QWORD PTR [rip+0x16bbf8d]        # 3b15b20 <vtable for GameEffects::Collections::AllPlotYields+0xeccb8>
    0x2459b93: add    rax,0x10
    0x2459b97: mov    QWORD PTR [rbx],rax
    0x2459b9a: lea    rdi,[rbx+0x60]
    0x2459b9e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2459ba3: add    rsp,0x8
    0x2459ba7: pop    rbx
    0x2459ba8: pop    r14
    0x2459baa: ret
    0x2459bab: mov    r14,rax
    0x2459bae: mov    rdi,rbx
    0x2459bb1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2459bb6: mov    rdi,r14
    0x2459bb9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2459b80";
}
// XP2 pending 0x233eba0
GameEffects::Collections::AllPlotYields::~AllPlotYields() {
    /* XP2 assembly
    0x233eba0: push   r15
    0x233eba2: push   r14
    0x233eba4: push   rbx
    0x233eba5: mov    rbx,rdi
    0x233eba8: mov    rax,QWORD PTR [rip+0x17d6f71]        # 3b15b20 <vtable for GameEffects::Collections::AllPlotYields+0xeccb8>
    0x233ebaf: add    rax,0x10
    0x233ebb3: mov    QWORD PTR [rbx],rax
    0x233ebb6: lea    r14,[rbx+0x60]
    0x233ebba: mov    rdi,r14
    0x233ebbd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233ebc2: mov    rdi,r14
    0x233ebc5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233ebca: mov    rdi,rbx
    0x233ebcd: pop    rbx
    0x233ebce: pop    r14
    0x233ebd0: pop    r15
    0x233ebd2: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233ebd7: mov    r15,rax
    0x233ebda: mov    rdi,r14
    0x233ebdd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233ebe2: mov    rdi,rbx
    0x233ebe5: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233ebea: mov    rdi,r15
    0x233ebed: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233eba0";
}
// XP2 pending 0x233ec00
GameEffects::Collections::AllPlotYields::~AllPlotYields() {
    /* XP2 assembly
    0x233ec00: push   rbx
    0x233ec01: mov    rbx,rdi
    0x233ec04: call   1e0a6b0 <GameEffects::Collections::AllPlotYields::~AllPlotYields()@plt>
    0x233ec09: mov    rdi,rbx
    0x233ec0c: pop    rbx
    0x233ec0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233ec00";
}
// XP2 pending 0x233ec20
const char * GameEffects::Collections::AllPlotYields::GetTypeName() {
    /* XP2 assembly
    0x233ec20: lea    rax,[rip+0xb57fca]        # 2e96bf1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14c1>
    0x233ec27: ret
    */
    throw "TODO: reconstruct 0x233ec20";
}
// XP2 pending 0x233ec30
void GameEffects::Collections::AllPlotYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233ec30: push   rbx
    0x233ec31: mov    rbx,rdi
    0x233ec34: lea    rsi,[rip+0xb57fd1]        # 2e96c0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14dc>
    0x233ec3b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x233ec40: lea    rsi,[rip+0xb57fd3]        # 2e96c1a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14ea>
    0x233ec47: mov    rdi,rbx
    0x233ec4a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x233ec4f: mov    rdi,rbx
    0x233ec52: call   1f4c530 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IGameInterface>()@plt>
    0x233ec57: mov    rdi,rbx
    0x233ec5a: pop    rbx
    0x233ec5b: jmp    1f64410 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotYieldsInterface>()@plt>
    */
    throw "TODO: reconstruct 0x233ec30";
}
// XP2 pending 0x233ec60
bool GameEffects::Collections::AllPlotYields::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233ec60: push   rbx
    0x233ec61: mov    rbx,rsi
    0x233ec64: mov    rdi,QWORD PTR [rdi+0x58]
    0x233ec68: test   rdi,rdi
    0x233ec6b: je     233ec86
    0x233ec6d: call   1ee8be0 <GameEffects::PlotYields::GetCollection() const@plt>
    0x233ec72: cmp    rax,rbx
    0x233ec75: je     233ec86
    0x233ec77: mov    rsi,QWORD PTR [rax]
    0x233ec7a: mov    rdx,QWORD PTR [rax+0x8]
    0x233ec7e: mov    rdi,rbx
    0x233ec81: call   1f10c90 <std::__1::enable_if<__is_forward_iterator<std::__1::shared_ptr<GameEffects::IModifierObject>*>::value&&is_constructible<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::iterator_traits<std::__1::shared_ptr<GameEffects::IModifierObject>*>::reference>::value, void>::type std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::assign<std::__1::shared_ptr<GameEffects::IModifierObject>*>(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>*)@plt>
    0x233ec86: mov    al,0x1
    0x233ec88: pop    rbx
    0x233ec89: ret
    */
    throw "TODO: reconstruct 0x233ec60";
}
// XP2 pending 0x233eca0
bool GameEffects::Collections::AllPlotYields::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233eca0: push   r15
    0x233eca2: push   r14
    0x233eca4: push   rbx
    0x233eca5: sub    rsp,0x40
    0x233eca9: mov    rbx,rdi
    0x233ecac: mov    rdi,QWORD PTR [rsi]
    0x233ecaf: call   1dffa90 <GameEffects::Instance::GetPlotYields()@plt>
    0x233ecb4: mov    QWORD PTR [rbx+0x58],rax
    0x233ecb8: mov    rdi,rax
    0x233ecbb: call   1eff770 <GameEffects::PlotYields::GetCollectionItemAddedEvent()@plt>
    0x233ecc0: mov    r14,rax
    0x233ecc3: lea    r15,[rsp+0x10]
    0x233ecc8: mov    rdi,r15
    0x233eccb: mov    rsi,rbx
    0x233ecce: call   233ed40 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::function<GameEffects::Collections::AllPlotYields::OnInitialize(GameEffects::CollectionParameters const&)::$_33, void>(GameEffects::Collections::AllPlotYields::OnInitialize(GameEffects::CollectionParameters const&)::$_33)>
    0x233ecd3: mov    rdi,rsp
    0x233ecd6: mov    rsi,r14
    0x233ecd9: mov    rdx,r15
    0x233ecdc: call   1f52d20 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>)@plt>
    0x233ece1: add    rbx,0x60
    0x233ece5: mov    rsi,rsp
    0x233ece8: mov    rdi,rbx
    0x233eceb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233ecf0: mov    rdi,rsp
    0x233ecf3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233ecf8: lea    rdi,[rsp+0x10]
    0x233ecfd: call   1fa45e0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::~function()@plt>
    0x233ed02: mov    al,0x1
    0x233ed04: add    rsp,0x40
    0x233ed08: pop    rbx
    0x233ed09: pop    r14
    0x233ed0b: pop    r15
    0x233ed0d: ret
    0x233ed0e: mov    rbx,rax
    0x233ed11: mov    rdi,rsp
    0x233ed14: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233ed19: jmp    233ed1e
    0x233ed1b: mov    rbx,rax
    0x233ed1e: lea    rdi,[rsp+0x10]
    0x233ed23: call   1fa45e0 <std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject>&)>::~function()@plt>
    0x233ed28: mov    rdi,rbx
    0x233ed2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233eca0";
}
#endif // XP2 scaffold
