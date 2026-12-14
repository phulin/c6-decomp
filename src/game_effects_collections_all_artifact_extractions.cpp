
#if 0 // XP2 scaffold
// GameEffects::Collections::AllArtifactExtractions
// XP2 pending 0x2457270
GameEffects::Collections::AllArtifactExtractions::AllArtifactExtractions() {
    /* XP2 assembly
    0x2457270: push   r14
    0x2457272: push   rbx
    0x2457273: push   rax
    0x2457274: mov    rbx,rdi
    0x2457277: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245727c: mov    rax,QWORD PTR [rip+0x16cac35]        # 3b21eb8 <vtable for GameEffects::Collections::AllArtifactExtractions+0xf9290>
    0x2457283: add    rax,0x10
    0x2457287: mov    QWORD PTR [rbx],rax
    0x245728a: lea    rdi,[rbx+0x58]
    0x245728e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2457293: add    rsp,0x8
    0x2457297: pop    rbx
    0x2457298: pop    r14
    0x245729a: ret
    0x245729b: mov    r14,rax
    0x245729e: mov    rdi,rbx
    0x24572a1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24572a6: mov    rdi,r14
    0x24572a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2457270";
}
// XP2 pending 0x233dfc0
GameEffects::Collections::AllArtifactExtractions::~AllArtifactExtractions() {
    /* XP2 assembly
    0x233dfc0: push   r15
    0x233dfc2: push   r14
    0x233dfc4: push   rbx
    0x233dfc5: mov    rbx,rdi
    0x233dfc8: mov    rax,QWORD PTR [rip+0x17e3ee9]        # 3b21eb8 <vtable for GameEffects::Collections::AllArtifactExtractions+0xf9290>
    0x233dfcf: add    rax,0x10
    0x233dfd3: mov    QWORD PTR [rbx],rax
    0x233dfd6: lea    r14,[rbx+0x58]
    0x233dfda: mov    rdi,r14
    0x233dfdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233dfe2: mov    rdi,r14
    0x233dfe5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233dfea: mov    rdi,rbx
    0x233dfed: pop    rbx
    0x233dfee: pop    r14
    0x233dff0: pop    r15
    0x233dff2: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233dff7: mov    r15,rax
    0x233dffa: mov    rdi,r14
    0x233dffd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e002: mov    rdi,rbx
    0x233e005: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233e00a: mov    rdi,r15
    0x233e00d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x233dfc0";
}
// XP2 pending 0x233e020
GameEffects::Collections::AllArtifactExtractions::~AllArtifactExtractions() {
    /* XP2 assembly
    0x233e020: push   rbx
    0x233e021: mov    rbx,rdi
    0x233e024: call   1e2fc10 <GameEffects::Collections::AllArtifactExtractions::~AllArtifactExtractions()@plt>
    0x233e029: mov    rdi,rbx
    0x233e02c: pop    rbx
    0x233e02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x233e020";
}
// XP2 pending 0x233e040
const char * GameEffects::Collections::AllArtifactExtractions::GetTypeName() {
    /* XP2 assembly
    0x233e040: lea    rax,[rip+0xb58b67]        # 2e96bae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x147e>
    0x233e047: ret
    */
    throw "TODO: reconstruct 0x233e040";
}
// XP2 pending 0x233e050
void GameEffects::Collections::AllArtifactExtractions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233e050: ret
    */
    throw "TODO: reconstruct 0x233e050";
}
// XP2 pending 0x233e060
bool GameEffects::Collections::AllArtifactExtractions::GetItems(GameEffects::ModifierObjectReferenceList & items) {
    /* XP2 assembly
    0x233e060: mov    al,0x1
    0x233e062: ret
    */
    throw "TODO: reconstruct 0x233e060";
}
// XP2 pending 0x233e070
bool GameEffects::Collections::AllArtifactExtractions::OnInitialize(const GameEffects::CollectionParameters & parameters) {
    /* XP2 assembly
    0x233e070: push   r15
    0x233e072: push   r14
    0x233e074: push   rbx
    0x233e075: sub    rsp,0x40
    0x233e079: mov    rbx,rdi
    0x233e07c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x233e081: lea    r14,[rax+0x18]
    0x233e085: lea    r15,[rsp+0x10]
    0x233e08a: mov    rdi,r15
    0x233e08d: mov    rsi,rbx
    0x233e090: call   233e100 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::function<GameEffects::Collections::AllArtifactExtractions::OnInitialize(GameEffects::CollectionParameters const&)::$_28, void>(GameEffects::Collections::AllArtifactExtractions::OnInitialize(GameEffects::CollectionParameters const&)::$_28)>
    0x233e095: mov    rdi,rsp
    0x233e098: mov    rsi,r14
    0x233e09b: mov    rdx,r15
    0x233e09e: call   1ec18e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>)@plt>
    0x233e0a3: add    rbx,0x58
    0x233e0a7: mov    rsi,rsp
    0x233e0aa: mov    rdi,rbx
    0x233e0ad: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x233e0b2: mov    rdi,rsp
    0x233e0b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e0ba: lea    rdi,[rsp+0x10]
    0x233e0bf: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x233e0c4: mov    al,0x1
    0x233e0c6: add    rsp,0x40
    0x233e0ca: pop    rbx
    0x233e0cb: pop    r14
    0x233e0cd: pop    r15
    0x233e0cf: ret
    0x233e0d0: mov    rbx,rax
    0x233e0d3: mov    rdi,rsp
    0x233e0d6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233e0db: jmp    233e0e0
    0x233e0dd: mov    rbx,rax
    0x233e0e0: lea    rdi,[rsp+0x10]
    0x233e0e5: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x233e0ea: mov    rdi,rbx
    0x233e0ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233e070";
}
#endif // XP2 scaffold
