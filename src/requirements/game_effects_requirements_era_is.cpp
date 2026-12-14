
#if 0 // XP2 scaffold
// GameEffects::Requirements::EraIs
// XP2 pending 0x2379850
GameEffects::Requirements::EraIs::~EraIs() {
    /* XP2 assembly
    0x2379850: push   r15
    0x2379852: push   r14
    0x2379854: push   rbx
    0x2379855: mov    rbx,rdi
    0x2379858: mov    rax,QWORD PTR [rip+0x178e159]        # 3b079b8 <vtable for GameEffects::Requirements::EraIs+0xdc798>
    0x237985f: add    rax,0x10
    0x2379863: mov    QWORD PTR [rbx],rax
    0x2379866: lea    r14,[rbx+0x88]
    0x237986d: mov    rdi,r14
    0x2379870: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379875: lea    rdi,[rbx+0x98]
    0x237987c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379881: mov    rdi,r14
    0x2379884: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379889: mov    rdi,rbx
    0x237988c: pop    rbx
    0x237988d: pop    r14
    0x237988f: pop    r15
    0x2379891: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379896: mov    r15,rax
    0x2379899: lea    rdi,[rbx+0x98]
    0x23798a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23798a5: mov    rdi,r14
    0x23798a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23798ad: mov    rdi,rbx
    0x23798b0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23798b5: mov    rdi,r15
    0x23798b8: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2379850";
}
// XP2 pending 0x23798c0
GameEffects::Requirements::EraIs::~EraIs() {
    /* XP2 assembly
    0x23798c0: push   rbx
    0x23798c1: mov    rbx,rdi
    0x23798c4: call   1e4e2b0 <GameEffects::Requirements::EraIs::~EraIs()@plt>
    0x23798c9: mov    rdi,rbx
    0x23798cc: pop    rbx
    0x23798cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23798c0";
}
// XP2 pending 0x2379700
void GameEffects::Requirements::EraIs::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379700: ret
    */
    throw "TODO: reconstruct 0x2379700";
}
// XP2 pending 0x2379710
bool GameEffects::Requirements::EraIs::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2379710: push   r15
    0x2379712: push   r14
    0x2379714: push   rbx
    0x2379715: sub    rsp,0x70
    0x2379719: mov    r14,rdi
    0x237971c: lea    rdi,[rsp+0x20]
    0x2379721: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2379726: lea    rsi,[rip+0xa91848]        # 2e0af75 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d5>
    0x237972d: lea    rdi,[rsp+0x10]
    0x2379732: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2379737: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x237973c: mov    rsi,QWORD PTR [rsp+0x10]
    0x2379741: mov    rdx,QWORD PTR [rsp+0x18]
    0x2379746: lea    rdi,[rsp+0x20]
    0x237974b: mov    r8d,0xffffffff
    0x2379751: mov    rcx,rax
    0x2379754: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x2379759: mov    DWORD PTR [r14+0xac],eax
    0x2379760: cmp    eax,0xffffffff
    0x2379763: je     237978d
    0x2379765: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x237976a: mov    esi,DWORD PTR [r14+0xac]
    0x2379771: mov    rdi,rax
    0x2379774: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2379779: test   rax,rax
    0x237977c: je     237978d
    0x237977e: mov    rdi,rax
    0x2379781: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2379786: mov    DWORD PTR [r14+0xac],eax
    0x237978d: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2379792: mov    rbx,rax
    0x2379795: lea    r15,[rsp+0x40]
    0x237979a: mov    rdi,r15
    0x237979d: mov    rsi,r14
    0x23797a0: call   2379830 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function<GameEffects::Requirements::EraIs::OnInitialize(GameEffects::RequirementParameters const&)::$_116, void>(GameEffects::Requirements::EraIs::OnInitialize(GameEffects::RequirementParameters const&)::$_116)>
    0x23797a5: lea    rsi,[rbx+0x6c0]
    0x23797ac: mov    rdi,rsp
    0x23797af: mov    rdx,r15
    0x23797b2: call   1e685e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x23797b7: add    r14,0x88
    0x23797be: mov    rsi,rsp
    0x23797c1: mov    rdi,r14
    0x23797c4: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23797c9: mov    rdi,rsp
    0x23797cc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23797d1: lea    rdi,[rsp+0x40]
    0x23797d6: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x23797db: lea    rdi,[rsp+0x20]
    0x23797e0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23797e5: mov    al,0x1
    0x23797e7: add    rsp,0x70
    0x23797eb: pop    rbx
    0x23797ec: pop    r14
    0x23797ee: pop    r15
    0x23797f0: ret
    0x23797f1: jmp    237980f
    0x23797f3: mov    rbx,rax
    0x23797f6: mov    rdi,rsp
    0x23797f9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23797fe: jmp    2379803
    0x2379800: mov    rbx,rax
    0x2379803: lea    rdi,[rsp+0x40]
    0x2379808: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x237980d: jmp    2379812
    0x237980f: mov    rbx,rax
    0x2379812: lea    rdi,[rsp+0x20]
    0x2379817: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237981c: mov    rdi,rbx
    0x237981f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2379710";
}
// XP2 pending 0x23798e0
GameEffects::RequirementState GameEffects::Requirements::EraIs::Test() {
    /* XP2 assembly
    0x23798e0: push   rbp
    0x23798e1: push   rbx
    0x23798e2: push   rax
    0x23798e3: mov    rbx,rdi
    0x23798e6: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x23798eb: mov    rdi,rax
    0x23798ee: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x23798f3: mov    ebp,eax
    0x23798f5: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x23798fa: mov    rdi,rax
    0x23798fd: mov    esi,ebp
    0x23798ff: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2379904: test   rax,rax
    0x2379907: je     237991d
    0x2379909: mov    rdi,rax
    0x237990c: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2379911: mov    ecx,eax
    0x2379913: xor    eax,eax
    0x2379915: cmp    DWORD PTR [rbx+0xac],ecx
    0x237991b: je     2379922
    0x237991d: mov    eax,0x1
    0x2379922: add    rsp,0x8
    0x2379926: pop    rbx
    0x2379927: pop    rbp
    0x2379928: ret
    */
    throw "TODO: reconstruct 0x23798e0";
}
// XP2 pending 0x2379930
void GameEffects::Requirements::EraIs::OnPlayerChangeEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra) {
    /* XP2 assembly
    0x2379930: push   rbp
    0x2379931: push   rbx
    0x2379932: push   rax
    0x2379933: mov    ebp,esi
    0x2379935: mov    rbx,rdi
    0x2379938: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x237993d: mov    rdi,QWORD PTR [rax]
    0x2379940: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2379945: test   rax,rax
    0x2379948: je     2379972
    0x237994a: mov    rcx,QWORD PTR [rax]
    0x237994d: mov    rdi,rax
    0x2379950: call   QWORD PTR [rcx+0x8]
    0x2379953: test   rax,rax
    0x2379956: je     2379972
    0x2379958: mov    rdi,rax
    0x237995b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2379960: cmp    eax,ebp
    0x2379962: jne    2379972
    0x2379964: mov    rdi,rbx
    0x2379967: add    rsp,0x8
    0x237996b: pop    rbx
    0x237996c: pop    rbp
    0x237996d: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x2379972: add    rsp,0x8
    0x2379976: pop    rbx
    0x2379977: pop    rbp
    0x2379978: ret
    */
    throw "TODO: reconstruct 0x2379930";
}
// XP2 pending 0x2379980
void GameEffects::Requirements::EraIs::OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra) {
    /* XP2 assembly
    0x2379980: push   rbp
    0x2379981: push   rbx
    0x2379982: push   rax
    0x2379983: mov    ebp,edx
    0x2379985: mov    rbx,rdi
    0x2379988: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x237998d: mov    rdi,rax
    0x2379990: mov    esi,ebp
    0x2379992: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2379997: test   rax,rax
    0x237999a: je     23799ba
    0x237999c: mov    rdi,rax
    0x237999f: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x23799a4: cmp    eax,DWORD PTR [rbx+0xac]
    0x23799aa: jne    23799ba
    0x23799ac: mov    rdi,rbx
    0x23799af: add    rsp,0x8
    0x23799b3: pop    rbx
    0x23799b4: pop    rbp
    0x23799b5: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23799ba: add    rsp,0x8
    0x23799be: pop    rbx
    0x23799bf: pop    rbp
    0x23799c0: ret
    */
    throw "TODO: reconstruct 0x2379980";
}
#endif // XP2 scaffold
