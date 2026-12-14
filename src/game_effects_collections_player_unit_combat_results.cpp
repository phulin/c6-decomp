
#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerUnitCombatResults
// XP2 pending 0x256fb30
GameEffects::Collections::PlayerUnitCombatResults::PlayerUnitCombatResults() {
    /* XP2 assembly
    0x256fb30: push   r14
    0x256fb32: push   rbx
    0x256fb33: push   rax
    0x256fb34: mov    rbx,rdi
    0x256fb37: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256fb3c: mov    rax,QWORD PTR [rip+0x159e79d]        # 3b0e2e0 <vtable for GameEffects::Collections::PlayerUnitCombatResults+0xdcde0>
    0x256fb43: add    rax,0x10
    0x256fb47: mov    QWORD PTR [rbx],rax
    0x256fb4a: lea    rdi,[rbx+0x60]
    0x256fb4e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256fb53: add    rsp,0x8
    0x256fb57: pop    rbx
    0x256fb58: pop    r14
    0x256fb5a: ret
    0x256fb5b: mov    r14,rax
    0x256fb5e: mov    rdi,rbx
    0x256fb61: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256fb66: mov    rdi,r14
    0x256fb69: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256fb30";
}
// XP2 pending 0x239fbd0
GameEffects::Collections::PlayerUnitCombatResults::~PlayerUnitCombatResults() {
    /* XP2 assembly
    0x239fbd0: push   r15
    0x239fbd2: push   r14
    0x239fbd4: push   rbx
    0x239fbd5: mov    rbx,rdi
    0x239fbd8: mov    rax,QWORD PTR [rip+0x176e701]        # 3b0e2e0 <vtable for GameEffects::Collections::PlayerUnitCombatResults+0xdcde0>
    0x239fbdf: add    rax,0x10
    0x239fbe3: mov    QWORD PTR [rbx],rax
    0x239fbe6: lea    r14,[rbx+0x60]
    0x239fbea: mov    rdi,r14
    0x239fbed: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239fbf2: mov    rdi,r14
    0x239fbf5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fbfa: mov    rdi,rbx
    0x239fbfd: pop    rbx
    0x239fbfe: pop    r14
    0x239fc00: pop    r15
    0x239fc02: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fc07: mov    r15,rax
    0x239fc0a: mov    rdi,r14
    0x239fc0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fc12: mov    rdi,rbx
    0x239fc15: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239fc1a: mov    rdi,r15
    0x239fc1d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x239fbd0";
}
// XP2 pending 0x239fc30
GameEffects::Collections::PlayerUnitCombatResults::~PlayerUnitCombatResults() {
    /* XP2 assembly
    0x239fc30: push   rbx
    0x239fc31: mov    rbx,rdi
    0x239fc34: call   1e95010 <GameEffects::Collections::PlayerUnitCombatResults::~PlayerUnitCombatResults()@plt>
    0x239fc39: mov    rdi,rbx
    0x239fc3c: pop    rbx
    0x239fc3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239fc30";
}
// XP2 pending 0x239fc50
const char * GameEffects::Collections::PlayerUnitCombatResults::GetTypeName() {
    /* XP2 assembly
    0x239fc50: lea    rax,[rip+0xafddf3]        # 2e9da4a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x831a>
    0x239fc57: ret
    */
    throw "TODO: reconstruct 0x239fc50";
}
// XP2 pending 0x239fc60
void GameEffects::Collections::PlayerUnitCombatResults::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239fc60: push   rbx
    0x239fc61: mov    rbx,rdi
    0x239fc64: lea    rsi,[rip+0xbdbb03]        # 2f7b76e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x10e>
    0x239fc6b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x239fc70: lea    rsi,[rip+0xaf7015]        # 2e96c8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x155c>
    0x239fc77: mov    rdi,rbx
    0x239fc7a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x239fc7f: mov    rdi,rbx
    0x239fc82: call   1f4c530 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IGameInterface>()@plt>
    0x239fc87: mov    rdi,rbx
    0x239fc8a: pop    rbx
    0x239fc8b: jmp    1f63770 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICombatResultsInterface>()@plt>
    */
    throw "TODO: reconstruct 0x239fc60";
}
// XP2 pending 0x239fc90
bool GameEffects::Collections::PlayerUnitCombatResults::IsStreamingCollection() const {
    /* XP2 assembly
    0x239fc90: mov    al,0x1
    0x239fc92: ret
    */
    throw "TODO: reconstruct 0x239fc90";
}
// XP2 pending 0x239fca0
bool GameEffects::Collections::PlayerUnitCombatResults::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x239fca0: push   r15
    0x239fca2: push   r14
    0x239fca4: push   rbx
    0x239fca5: sub    rsp,0x70
    0x239fca9: mov    rbx,rdi
    0x239fcac: call   1e47820 <GameEffects::Collections::SimpleCollection::GetOwner() const@plt>
    0x239fcb1: mov    rdi,QWORD PTR [rax]
    0x239fcb4: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x239fcb9: test   rax,rax
    0x239fcbc: je     239fcca
    0x239fcbe: mov    rcx,QWORD PTR [rax]
    0x239fcc1: mov    rdi,rax
    0x239fcc4: call   QWORD PTR [rcx+0x10]
    0x239fcc7: mov    DWORD PTR [rbx+0x58],eax
    0x239fcca: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x239fccf: mov    rcx,QWORD PTR [rip+0x17813ea]        # 3b210c0 <GameEffects::Collections::PlayerUnitCombatResults::OnCombatOccurred(GameCore::Combat::Results const&)+0x1781340>
    0x239fcd6: mov    QWORD PTR [rsp+0x28],rcx
    0x239fcdb: lea    r14,[rax+0x4c8]
    0x239fce2: mov    QWORD PTR [rsp+0x30],0x0
    0x239fceb: mov    QWORD PTR [rsp+0x38],rbx
    0x239fcf0: mov    rax,QWORD PTR [rsp+0x38]
    0x239fcf5: mov    QWORD PTR [rsp+0x10],rax
    0x239fcfa: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x239fcff: movups XMMWORD PTR [rsp],xmm0
    0x239fd03: lea    r15,[rsp+0x40]
    0x239fd08: mov    rdi,r15
    0x239fd0b: call   1e9d250 <std::__1::function<void (GameCore::Combat::Results const&)>::function<std::__1::__bind<void (GameEffects::Collections::PlayerUnitCombatResults::*)(GameCore::Combat::Results const&), GameEffects::Collections::PlayerUnitCombatResults*, std::__1::placeholders::__ph<1> const&>, void>(std::__1::__bind<void (GameEffects::Collections::PlayerUnitCombatResults::*)(GameCore::Combat::Results const&), GameEffects::Collections::PlayerUnitCombatResults*, std::__1::placeholders::__ph<1> const&>)@plt>
    0x239fd10: lea    rdi,[rsp+0x18]
    0x239fd15: mov    rsi,r14
    0x239fd18: mov    rdx,r15
    0x239fd1b: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x239fd20: add    rbx,0x60
    0x239fd24: lea    rsi,[rsp+0x18]
    0x239fd29: mov    rdi,rbx
    0x239fd2c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x239fd31: lea    rdi,[rsp+0x18]
    0x239fd36: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fd3b: lea    rdi,[rsp+0x40]
    0x239fd40: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x239fd45: mov    al,0x1
    0x239fd47: add    rsp,0x70
    0x239fd4b: pop    rbx
    0x239fd4c: pop    r14
    0x239fd4e: pop    r15
    0x239fd50: ret
    0x239fd51: mov    rbx,rax
    0x239fd54: lea    rdi,[rsp+0x18]
    0x239fd59: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239fd5e: jmp    239fd63
    0x239fd60: mov    rbx,rax
    0x239fd63: lea    rdi,[rsp+0x40]
    0x239fd68: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x239fd6d: mov    rdi,rbx
    0x239fd70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x239fca0";
}
// XP2 pending 0x239fe20
bool GameEffects::Collections::PlayerUnitCombatResults::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x239fe20: xor    eax,eax
    0x239fe22: ret
    */
    throw "TODO: reconstruct 0x239fe20";
}
// XP2 pending 0x239fd80
void GameEffects::Collections::PlayerUnitCombatResults::OnCombatOccurred(const GameCore::Combat::Results & results) {
    /* XP2 assembly
    0x239fd80: push   r15
    0x239fd82: push   r14
    0x239fd84: push   r12
    0x239fd86: push   rbx
    0x239fd87: sub    rsp,0x18
    0x239fd8b: mov    r12,rsi
    0x239fd8e: mov    r14,rdi
    0x239fd91: xor    esi,esi
    0x239fd93: mov    rdi,r12
    0x239fd96: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x239fd9b: mov    rbx,rax
    0x239fd9e: mov    esi,0x1
    0x239fda3: mov    rdi,r12
    0x239fda6: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x239fdab: mov    r15,rax
    0x239fdae: test   rbx,rbx
    0x239fdb1: je     239fdc1
    0x239fdb3: mov    rdi,rbx
    0x239fdb6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x239fdbb: cmp    eax,DWORD PTR [r14+0x58]
    0x239fdbf: je     239fdd4
    0x239fdc1: test   r15,r15
    0x239fdc4: je     239fdf9
    0x239fdc6: mov    rdi,r15
    0x239fdc9: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x239fdce: cmp    eax,DWORD PTR [r14+0x58]
    0x239fdd2: jne    239fdf9
    0x239fdd4: lea    rbx,[rsp+0x8]
    0x239fdd9: mov    rdi,rbx
    0x239fddc: mov    rsi,r12
    0x239fddf: call   1e8a880 <GameEffects::MakeObject(GameCore::Combat::Results const*)@plt>
    0x239fde4: mov    rdi,r14
    0x239fde7: mov    rsi,rbx
    0x239fdea: call   1ed2270 <GameEffects::Collections::SimpleCollection::AddItem(std::__1::shared_ptr<GameEffects::IModifierObject>)@plt>
    0x239fdef: lea    rdi,[rsp+0x8]
    0x239fdf4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x239fdf9: add    rsp,0x18
    0x239fdfd: pop    rbx
    0x239fdfe: pop    r12
    0x239fe00: pop    r14
    0x239fe02: pop    r15
    0x239fe04: ret
    0x239fe05: mov    rbx,rax
    0x239fe08: lea    rdi,[rsp+0x8]
    0x239fe0d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x239fe12: mov    rdi,rbx
    0x239fe15: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x239fd80";
}
#endif // XP2 scaffold
