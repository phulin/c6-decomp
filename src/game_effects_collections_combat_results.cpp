
#if 0 // XP2 scaffold
// GameEffects::Collections::CombatResults
// XP2 pending 0x245cd00
GameEffects::Collections::CombatResults::CombatResults() {
    /* XP2 assembly
    0x245cd00: push   r14
    0x245cd02: push   rbx
    0x245cd03: push   rax
    0x245cd04: mov    rbx,rdi
    0x245cd07: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245cd0c: mov    rax,QWORD PTR [rip+0x16b8fbd]        # 3b15cd0 <vtable for GameEffects::Collections::CombatResults+0xecb98>
    0x245cd13: add    rax,0x10
    0x245cd17: mov    QWORD PTR [rbx],rax
    0x245cd1a: lea    rdi,[rbx+0x58]
    0x245cd1e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245cd23: add    rsp,0x8
    0x245cd27: pop    rbx
    0x245cd28: pop    r14
    0x245cd2a: ret
    0x245cd2b: mov    r14,rax
    0x245cd2e: mov    rdi,rbx
    0x245cd31: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245cd36: mov    rdi,r14
    0x245cd39: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245cd00";
}
// XP2 pending 0x233fa50
GameEffects::Collections::CombatResults::~CombatResults() {
    /* XP2 assembly
    0x233fa50: push   r15
    0x233fa52: push   r14
    0x233fa54: push   rbx
    0x233fa55: mov    rbx,rdi
    0x233fa58: mov    rax,QWORD PTR [rip+0x17d6271]        # 3b15cd0 <vtable for GameEffects::Collections::CombatResults+0xecb98>
    0x233fa5f: add    rax,0x10
    0x233fa63: mov    QWORD PTR [rbx],rax
    0x233fa66: lea    r14,[rbx+0x58]
    0x233fa6a: mov    rdi,r14
    0x233fa6d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233fa72: mov    rdi,r14
    0x233fa75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fa7a: mov    rdi,rbx
    0x233fa7d: pop    rbx
    0x233fa7e: pop    r14
    0x233fa80: pop    r15
    0x233fa82: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233fa87: mov    r15,rax
    0x233fa8a: mov    rdi,r14
    0x233fa8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fa92: mov    rdi,rbx
    0x233fa95: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233fa9a: mov    rdi,r15
    0x233fa9d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233fa50";
}
// XP2 pending 0x233fab0
GameEffects::Collections::CombatResults::~CombatResults() {
    /* XP2 assembly
    0x233fab0: push   rbx
    0x233fab1: mov    rbx,rdi
    0x233fab4: call   1e3eab0 <GameEffects::Collections::CombatResults::~CombatResults()@plt>
    0x233fab9: mov    rdi,rbx
    0x233fabc: pop    rbx
    0x233fabd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233fab0";
}
// XP2 pending 0x233fad0
const char * GameEffects::Collections::CombatResults::GetTypeName() {
    /* XP2 assembly
    0x233fad0: lea    rax,[rip+0xb5719b]        # 2e96c72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1542>
    0x233fad7: ret
    */
    throw "TODO: reconstruct 0x233fad0";
}
// XP2 pending 0x233fae0
void GameEffects::Collections::CombatResults::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233fae0: push   rbx
    0x233fae1: mov    rbx,rdi
    0x233fae4: lea    rsi,[rip+0xc3bc83]        # 2f7b76e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x10e>
    0x233faeb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x233faf0: lea    rsi,[rip+0xb57195]        # 2e96c8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x155c>
    0x233faf7: mov    rdi,rbx
    0x233fafa: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x233faff: mov    rdi,rbx
    0x233fb02: call   1f4c530 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IGameInterface>()@plt>
    0x233fb07: mov    rdi,rbx
    0x233fb0a: pop    rbx
    0x233fb0b: jmp    1f63770 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICombatResultsInterface>()@plt>
    */
    throw "TODO: reconstruct 0x233fae0";
}
// XP2 pending 0x233fb10
bool GameEffects::Collections::CombatResults::IsStreamingCollection() const {
    /* XP2 assembly
    0x233fb10: mov    al,0x1
    0x233fb12: ret
    */
    throw "TODO: reconstruct 0x233fb10";
}
// XP2 pending 0x233fb20
bool GameEffects::Collections::CombatResults::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233fb20: push   r15
    0x233fb22: push   r14
    0x233fb24: push   rbx
    0x233fb25: sub    rsp,0x40
    0x233fb29: mov    rbx,rdi
    0x233fb2c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x233fb31: lea    r14,[rax+0x4c8]
    0x233fb38: lea    r15,[rsp+0x10]
    0x233fb3d: mov    rdi,r15
    0x233fb40: mov    rsi,rbx
    0x233fb43: call   233fbb0 <std::__1::function<void (GameCore::Combat::Results const&)>::function<GameEffects::Collections::CombatResults::OnInitialize(GameEffects::CollectionParameters const&)::$_39, void>(GameEffects::Collections::CombatResults::OnInitialize(GameEffects::CollectionParameters const&)::$_39)>
    0x233fb48: mov    rdi,rsp
    0x233fb4b: mov    rsi,r14
    0x233fb4e: mov    rdx,r15
    0x233fb51: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x233fb56: add    rbx,0x58
    0x233fb5a: mov    rsi,rsp
    0x233fb5d: mov    rdi,rbx
    0x233fb60: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233fb65: mov    rdi,rsp
    0x233fb68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fb6d: lea    rdi,[rsp+0x10]
    0x233fb72: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x233fb77: mov    al,0x1
    0x233fb79: add    rsp,0x40
    0x233fb7d: pop    rbx
    0x233fb7e: pop    r14
    0x233fb80: pop    r15
    0x233fb82: ret
    0x233fb83: mov    rbx,rax
    0x233fb86: mov    rdi,rsp
    0x233fb89: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233fb8e: jmp    233fb93
    0x233fb90: mov    rbx,rax
    0x233fb93: lea    rdi,[rsp+0x10]
    0x233fb98: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x233fb9d: mov    rdi,rbx
    0x233fba0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233fb20";
}
// XP2 pending 0x233fbd0
bool GameEffects::Collections::CombatResults::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233fbd0: xor    eax,eax
    0x233fbd2: ret
    */
    throw "TODO: reconstruct 0x233fbd0";
}
// XP2 pending 0x233fbe0
void GameEffects::Collections::CombatResults::OnCombatOccurred(const GameCore::Combat::Results & results) {
    /* XP2 assembly
    0x233fbe0: push   r14
    0x233fbe2: push   rbx
    0x233fbe3: sub    rsp,0x18
    0x233fbe7: mov    rbx,rdi
    0x233fbea: lea    r14,[rsp+0x8]
    0x233fbef: mov    rdi,r14
    0x233fbf2: call   1e8a880 <GameEffects::MakeObject(GameCore::Combat::Results const*)@plt>
    0x233fbf7: mov    rdi,rbx
    0x233fbfa: mov    rsi,r14
    0x233fbfd: call   1ed2270 <GameEffects::Collections::SimpleCollection::AddItem(std::__1::shared_ptr<GameEffects::IModifierObject>)@plt>
    0x233fc02: lea    rdi,[rsp+0x8]
    0x233fc07: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233fc0c: add    rsp,0x18
    0x233fc10: pop    rbx
    0x233fc11: pop    r14
    0x233fc13: ret
    0x233fc14: mov    rbx,rax
    0x233fc17: lea    rdi,[rsp+0x8]
    0x233fc1c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233fc21: mov    rdi,rbx
    0x233fc24: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233fbe0";
}
#endif // XP2 scaffold
