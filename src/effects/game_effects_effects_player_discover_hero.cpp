
#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDiscoverHero
// XP2 pending 0x2434c80
GameEffects::Effects::PlayerDiscoverHero::~PlayerDiscoverHero() {
    /* XP2 assembly
    0x2434c80: push   rbx
    0x2434c81: mov    rbx,rdi
    0x2434c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434c89: mov    rdi,rbx
    0x2434c8c: pop    rbx
    0x2434c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434c80";
}
// XP2 pending 0x24f8150
GameEffects::Effects::PlayerDiscoverHero::PlayerDiscoverHero() {
    /* XP2 assembly
    0x24f8150: push   rbx
    0x24f8151: mov    rbx,rdi
    0x24f8154: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f8159: mov    rax,QWORD PTR [rip+0x161d240]        # 3b153a0 <vtable for GameEffects::Effects::PlayerDiscoverHero+0xcafe8>
    0x24f8160: add    rax,0x10
    0x24f8164: mov    QWORD PTR [rbx],rax
    0x24f8167: pop    rbx
    0x24f8168: ret
    */
    throw "TODO: reconstruct 0x24f8150";
}
// XP2 pending 0x2370580
const char * GameEffects::Effects::PlayerDiscoverHero::GetTypeName() {
    /* XP2 assembly
    0x2370580: lea    rax,[rip+0xb2b172]        # 2e9b6f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5fc9>
    0x2370587: ret
    */
    throw "TODO: reconstruct 0x2370580";
}
// XP2 pending 0x2370590
void GameEffects::Effects::PlayerDiscoverHero::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370590: push   rax
    0x2370591: lea    rsi,[rip+0xba336b]        # 2f13903 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x353>
    0x2370598: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237059d: lea    rsi,[rip+0xb2926b]        # 2e9980f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40df>
    0x23705a4: mov    rdi,rax
    0x23705a7: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23705ac: lea    rsi,[rip+0xb2812a]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23705b3: mov    rdi,rax
    0x23705b6: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23705bb: lea    rsi,[rip+0xb29266]        # 2e99828 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40f8>
    0x23705c2: mov    rdi,rax
    0x23705c5: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23705ca: mov    rdi,rax
    0x23705cd: pop    rax
    0x23705ce: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2370590";
}
// XP2 pending 0x23705e0
bool GameEffects::Effects::PlayerDiscoverHero::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23705e0: push   rbx
    0x23705e1: sub    rsp,0x40
    0x23705e5: mov    rbx,rdi
    0x23705e8: lea    rdi,[rsp+0x20]
    0x23705ed: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23705f2: lea    rsi,[rip+0xba330a]        # 2f13903 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x353>
    0x23705f9: lea    rdi,[rsp+0x10]
    0x23705fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2370603: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x2370608: mov    rsi,QWORD PTR [rsp+0x10]
    0x237060d: mov    rdx,QWORD PTR [rsp+0x18]
    0x2370612: lea    rdi,[rsp+0x20]
    0x2370617: mov    r8d,0xffffffff
    0x237061d: mov    rcx,rax
    0x2370620: call   1e77e30 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&, unsigned int) const@plt>
    0x2370625: mov    DWORD PTR [rbx+0x8],eax
    0x2370628: lea    rsi,[rip+0xb2b0e6]        # 2e9b715 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5fe5>
    0x237062f: mov    rdi,rsp
    0x2370632: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2370637: mov    rsi,QWORD PTR [rsp]
    0x237063b: mov    rdx,QWORD PTR [rsp+0x8]
    0x2370640: lea    rdi,[rsp+0x20]
    0x2370645: mov    ecx,0x1
    0x237064a: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x237064f: mov    BYTE PTR [rbx+0xc],al
    0x2370652: lea    rdi,[rsp+0x20]
    0x2370657: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237065c: mov    al,0x1
    0x237065e: add    rsp,0x40
    0x2370662: pop    rbx
    0x2370663: ret
    0x2370664: mov    rbx,rax
    0x2370667: lea    rdi,[rsp+0x20]
    0x237066c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2370671: mov    rdi,rbx
    0x2370674: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23705e0";
}
// XP2 pending 0x2370680
bool GameEffects::Effects::PlayerDiscoverHero::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x2370680: push   rbp
    0x2370681: push   r15
    0x2370683: push   r14
    0x2370685: push   rbx
    0x2370686: sub    rsp,0x28
    0x237068a: mov    r14,rsi
    0x237068d: mov    rbx,rdi
    0x2370690: mov    r15d,DWORD PTR [rbx+0x8]
    0x2370694: lea    rdi,[rsp+0x8]
    0x2370699: call   1eba520 <GameCore::Player::HeroDiscoverySourceData::HeroDiscoverySourceData()@plt>
    0x237069e: mov    DWORD PTR [rsp+0x8],0x1
    0x23706a6: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x23706aa: je     23706b2
    0x23706ac: cmp    BYTE PTR [rbx+0xc],0x0
    0x23706b0: je     2370701
    0x23706b2: mov    rdi,r14
    0x23706b5: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x23706ba: mov    rdi,rax
    0x23706bd: call   1eaa0b0 <GameCore::Player::Heroes::GetNextHeroClassDiscovery() const@plt>
    0x23706c2: mov    r15d,eax
    0x23706c5: cmp    r15d,0xffffffff
    0x23706c9: je     23706f9
    0x23706cb: mov    rdi,r14
    0x23706ce: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x23706d3: mov    rcx,QWORD PTR [rsp+0x8]
    0x23706d8: mov    QWORD PTR [rsp+0x18],rcx
    0x23706dd: lea    rcx,[rsp+0x18]
    0x23706e2: mov    edx,0x1
    0x23706e7: mov    rdi,rax
    0x23706ea: mov    esi,r15d
    0x23706ed: call   1f4e050 <GameCore::Player::Heroes::SetHeroDiscovered(GameCore::HeroClassTypes, bool, GameCore::Player::HeroDiscoverySourceData)@plt>
    0x23706f2: lea    rdi,[rsp+0x18]
    0x23706f7: jmp    237072d
    0x23706f9: mov    r15d,0xffffffff
    0x23706ff: jmp    2370732
    0x2370701: mov    rdi,r14
    0x2370704: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x2370709: mov    esi,DWORD PTR [rbx+0x8]
    0x237070c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2370711: mov    QWORD PTR [rsp+0x20],rcx
    0x2370716: lea    rcx,[rsp+0x20]
    0x237071b: mov    edx,0x1
    0x2370720: mov    rdi,rax
    0x2370723: call   1f4e050 <GameCore::Player::Heroes::SetHeroDiscovered(GameCore::HeroClassTypes, bool, GameCore::Player::HeroDiscoverySourceData)@plt>
    0x2370728: lea    rdi,[rsp+0x20]
    0x237072d: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x2370732: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x2370737: mov    rbx,rax
    0x237073a: mov    rdi,r14
    0x237073d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2370742: mov    ebp,eax
    0x2370744: lea    rsi,[rip+0xb2afd5]        # 2e9b720 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ff0>
    0x237074b: lea    rdi,[rsp+0x10]
    0x2370750: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2370755: lea    rcx,[rsp+0x10]
    0x237075a: mov    rdi,rbx
    0x237075d: mov    esi,r15d
    0x2370760: mov    edx,ebp
    0x2370762: call   1e5afc0 <GameCore::Game::HeroesManager::LogEvent(GameCore::HeroClassTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>) const@plt>
    0x2370767: lea    rdi,[rsp+0x10]
    0x237076c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2370771: lea    rdi,[rsp+0x8]
    0x2370776: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x237077b: mov    al,0x1
    0x237077d: add    rsp,0x28
    0x2370781: pop    rbx
    0x2370782: pop    r14
    0x2370784: pop    r15
    0x2370786: pop    rbp
    0x2370787: ret
    0x2370788: mov    rbx,rax
    0x237078b: lea    rdi,[rsp+0x20]
    0x2370790: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x2370795: jmp    23707b8
    0x2370797: mov    rbx,rax
    0x237079a: lea    rdi,[rsp+0x18]
    0x237079f: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x23707a4: jmp    23707b8
    0x23707a6: mov    rbx,rax
    0x23707a9: lea    rdi,[rsp+0x10]
    0x23707ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x23707b3: jmp    23707b8
    0x23707b5: mov    rbx,rax
    0x23707b8: lea    rdi,[rsp+0x8]
    0x23707bd: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x23707c2: mov    rdi,rbx
    0x23707c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2370680";
}
// XP2 pending 0x23707d0
bool GameEffects::Effects::PlayerDiscoverHero::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23707d0: xor    eax,eax
    0x23707d2: ret
    */
    throw "TODO: reconstruct 0x23707d0";
}
// XP2 pending 0x23707e0
bool GameEffects::Effects::PlayerDiscoverHero::SupportsRemove() const {
    /* XP2 assembly
    0x23707e0: xor    eax,eax
    0x23707e2: ret
    */
    throw "TODO: reconstruct 0x23707e0";
}
#endif // XP2 scaffold
