
#if 0 // XP2 scaffold
// GameCore::AI::BoostManager
// XP2 pending 0x2043a50
GameCore::AI::BoostManager::~BoostManager() {
    /* XP2 assembly
    0x2043a50: push   rbx
    0x2043a51: mov    rbx,rdi
    0x2043a54: lea    rdi,[rbx+0x20]
    0x2043a58: call   1ea49b0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2043a5d: add    rbx,0x8
    0x2043a61: mov    rdi,rbx
    0x2043a64: pop    rbx
    0x2043a65: jmp    1fa0630 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2043a50";
}
// XP2 pending 0x2043ab0
GameCore::AI::BoostManager & GameCore::AI::BoostManager::operator=(GameCore::AI::BoostManager &&) {
    /* XP2 assembly
    0x2043ab0: push   r14
    0x2043ab2: push   rbx
    0x2043ab3: push   rax
    0x2043ab4: mov    r14,rsi
    0x2043ab7: mov    rbx,rdi
    0x2043aba: mov    rax,QWORD PTR [r14]
    0x2043abd: mov    QWORD PTR [rbx],rax
    0x2043ac0: lea    rdi,[rbx+0x8]
    0x2043ac4: lea    rsi,[r14+0x8]
    0x2043ac8: call   1f38190 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2043acd: lea    rdi,[rbx+0x20]
    0x2043ad1: lea    rsi,[r14+0x20]
    0x2043ad5: call   1f97ce0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2043ada: mov    eax,DWORD PTR [r14+0x38]
    0x2043ade: mov    DWORD PTR [rbx+0x38],eax
    0x2043ae1: mov    rax,rbx
    0x2043ae4: add    rsp,0x8
    0x2043ae8: pop    rbx
    0x2043ae9: pop    r14
    0x2043aeb: ret
    */
    throw "TODO: reconstruct 0x2043ab0";
}
// XP2 pending 0x1fc98a0
GameCore::AI::BoostManager::BoostManager() {
    /* XP2 assembly
    0x1fc98a0: push   r14
    0x1fc98a2: push   rbx
    0x1fc98a3: push   rax
    0x1fc98a4: mov    rbx,rdi
    0x1fc98a7: lea    r14,[rbx+0x8]
    0x1fc98ab: mov    rdi,r14
    0x1fc98ae: call   1e91fc0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fc98b3: lea    rdi,[rbx+0x20]
    0x1fc98b7: call   1e59280 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fc98bc: mov    DWORD PTR [rbx+0x38],0x0
    0x1fc98c3: add    rsp,0x8
    0x1fc98c7: pop    rbx
    0x1fc98c8: pop    r14
    0x1fc98ca: ret
    0x1fc98cb: mov    rbx,rax
    0x1fc98ce: mov    rdi,r14
    0x1fc98d1: call   1fa0630 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fc98d6: mov    rdi,rbx
    0x1fc98d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fc98a0";
}
// XP2 pending 0x1fc9700
void GameCore::AI::BoostManager::Initialize(GameCore::Player::Instance * player, uint allowedActiveBoosts) {
    /* XP2 assembly
    0x1fc9700: push   rbp
    0x1fc9701: push   r15
    0x1fc9703: push   r14
    0x1fc9705: push   r12
    0x1fc9707: push   rbx
    0x1fc9708: mov    rbx,rdi
    0x1fc970b: mov    QWORD PTR [rbx],rsi
    0x1fc970e: mov    DWORD PTR [rbx+0x38],edx
    0x1fc9711: lea    rdi,[rbx+0x8]
    0x1fc9715: mov    esi,edx
    0x1fc9717: call   1fb4ca0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x1fc971c: mov    rdi,QWORD PTR [rbx]
    0x1fc971f: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x1fc9724: test   al,al
    0x1fc9726: je     1fc97c2
    0x1fc972c: mov    rdi,QWORD PTR [rbx]
    0x1fc972f: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x1fc9734: mov    ebp,eax
    0x1fc9736: cmp    ebp,0xffffffff
    0x1fc9739: je     1fc9796
    0x1fc973b: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x1fc9740: mov    rdi,rax
    0x1fc9743: mov    esi,ebp
    0x1fc9745: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x1fc974a: mov    rdi,rax
    0x1fc974d: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x1fc9752: mov    r14,rax
    0x1fc9755: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc975a: mov    rdi,rax
    0x1fc975d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9762: mov    rdi,rax
    0x1fc9765: call   1e20b40 <GameCore::AI::GlobalAi::GetTechBoostHandler()@plt>
    0x1fc976a: mov    r12,rax
    0x1fc976d: lea    r15,[rbx+0x20]
    0x1fc9771: mov    rdi,QWORD PTR [rbx]
    0x1fc9774: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x1fc9779: mov    ebp,eax
    0x1fc977b: mov    rdi,QWORD PTR [rbx]
    0x1fc977e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fc9783: mov    rdi,r12
    0x1fc9786: mov    rsi,r15
    0x1fc9789: mov    rdx,r14
    0x1fc978c: mov    ecx,ebp
    0x1fc978e: mov    r8d,eax
    0x1fc9791: call   1eb7d70 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteLeaderQuery(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x1fc9796: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc979b: mov    rdi,rax
    0x1fc979e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc97a3: mov    rdi,rax
    0x1fc97a6: call   1f89b50 <GameCore::AI::GlobalAi::GetBoostSupport()@plt>
    0x1fc97ab: add    rbx,0x20
    0x1fc97af: mov    rdi,rax
    0x1fc97b2: mov    rsi,rbx
    0x1fc97b5: pop    rbx
    0x1fc97b6: pop    r12
    0x1fc97b8: pop    r14
    0x1fc97ba: pop    r15
    0x1fc97bc: pop    rbp
    0x1fc97bd: jmp    1e70450 <GameCore::AI::BoostSupportFunctions::SetUpFunctions(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x1fc97c2: pop    rbx
    0x1fc97c3: pop    r12
    0x1fc97c5: pop    r14
    0x1fc97c7: pop    r15
    0x1fc97c9: pop    rbp
    0x1fc97ca: ret
    */
    throw "TODO: reconstruct 0x1fc9700";
}
// XP2 pending 0x1fc9940
void GameCore::AI::BoostManager::Uninitialize() {
    /* XP2 assembly
    0x1fc9940: push   rbx
    0x1fc9941: mov    rbx,rdi
    0x1fc9944: lea    rdi,[rbx+0x8]
    0x1fc9948: call   1f0cce0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fc994d: lea    rdi,[rbx+0x20]
    0x1fc9951: call   1e77580 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x1fc9956: mov    DWORD PTR [rbx+0x38],0x0
    0x1fc995d: mov    QWORD PTR [rbx],0x0
    0x1fc9964: pop    rbx
    0x1fc9965: ret
    */
    throw "TODO: reconstruct 0x1fc9940";
}
// XP2 pending 0x1fc9970
void GameCore::AI::BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x1fc9970: push   rbp
    0x1fc9971: push   r14
    0x1fc9973: push   rbx
    0x1fc9974: mov    r14d,esi
    0x1fc9977: mov    rbx,rdi
    0x1fc997a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc997f: mov    rdi,rax
    0x1fc9982: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9987: mov    rdi,rax
    0x1fc998a: call   1e20b40 <GameCore::AI::GlobalAi::GetTechBoostHandler()@plt>
    0x1fc998f: mov    rbp,rax
    0x1fc9992: mov    rdi,QWORD PTR [rbx]
    0x1fc9995: lea    rbx,[rbx+0x20]
    0x1fc9999: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x1fc999e: mov    rdi,rbp
    0x1fc99a1: mov    rsi,rbx
    0x1fc99a4: mov    edx,r14d
    0x1fc99a7: mov    ecx,eax
    0x1fc99a9: pop    rbx
    0x1fc99aa: pop    r14
    0x1fc99ac: pop    rbp
    0x1fc99ad: jmp    1ea6c60 <GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    throw "TODO: reconstruct 0x1fc9970";
}
// XP2 pending 0x1fca2b0
void GameCore::AI::BoostManager::ManageBoosts(const Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> > & desiredTechs, const char * systemName) {
    /* XP2 assembly
    0x1fca2b0: push   rbp
    0x1fca2b1: push   r15
    0x1fca2b3: push   r14
    0x1fca2b5: push   r13
    0x1fca2b7: push   r12
    0x1fca2b9: push   rbx
    0x1fca2ba: sub    rsp,0xb8
    0x1fca2c1: mov    r14,rdx
    0x1fca2c4: mov    rbp,rsi
    0x1fca2c7: mov    r15,rdi
    0x1fca2ca: lea    rbx,[rsp+0x28]
    0x1fca2cf: mov    rdi,rbx
    0x1fca2d2: call   1e706a0 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fca2d7: mov    rdi,rbp
    0x1fca2da: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fca2df: lea    esi,[rax+rax*1]
    0x1fca2e2: mov    rdi,rbx
    0x1fca2e5: call   1f94a80 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x1fca2ea: mov    rdi,rbp
    0x1fca2ed: call   1f64a30 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fca2f2: mov    rbx,rax
    0x1fca2f5: mov    rdi,rbp
    0x1fca2f8: call   1eb3d60 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fca2fd: mov    r12,rax
    0x1fca300: cmp    rbx,r12
    0x1fca303: je     1fca335
    0x1fca305: lea    r13,[rsp+0x28]
    0x1fca30a: lea    rbp,[rsp+0x20]
    0x1fca30f: nop
    0x1fca310: mov    esi,DWORD PTR [rbx]
    0x1fca312: call   1f8f260 <GameCore::AI::BoostManager::GetBoostPtr(GameCore::TechTypes)@plt>
    0x1fca317: mov    QWORD PTR [rsp+0x20],rax
    0x1fca31c: test   rax,rax
    0x1fca31f: je     1fca32c
    0x1fca321: mov    rdi,r13
    0x1fca324: mov    rsi,rbp
    0x1fca327: call   1e71830 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Definition::Boost const* const&)@plt>
    0x1fca32c: add    rbx,0x4
    0x1fca330: cmp    r12,rbx
    0x1fca333: jne    1fca310
    0x1fca335: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x1fca33a: mov    rbx,rax
    0x1fca33d: mov    rdi,QWORD PTR [r15]
    0x1fca340: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fca345: mov    rdi,rbx
    0x1fca348: mov    esi,eax
    0x1fca34a: call   1e0af10 <GameCore::Game::Eras::GetPlayerEraScorePerTechBoost(GameCore::PlayerTypes) const@plt>
    0x1fca34f: lea    rdi,[rsp+0x18]
    0x1fca354: mov    esi,eax
    0x1fca356: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fca35b: mov    rax,QWORD PTR [rip+0x1b56356]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x1fca362: mov    edx,DWORD PTR [rax]
    0x1fca364: mov    rcx,QWORD PTR [r15]
    0x1fca367: lea    rdi,[rsp+0x20]
    0x1fca36c: lea    rsi,[rsp+0x18]
    0x1fca371: mov    r8d,0xffffffff
    0x1fca377: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x1fca37c: lea    rdi,[rsp+0x8]
    0x1fca381: lea    rsi,[rsp+0x20]
    0x1fca386: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fca38b: mov    rdi,QWORD PTR [r15]
    0x1fca38e: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fca393: mov    rdi,rsp
    0x1fca396: mov    rsi,rax
    0x1fca399: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x1fca39e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fca3a3: mov    rdi,rax
    0x1fca3a6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fca3ab: mov    esi,0x1
    0x1fca3b0: mov    rdi,rax
    0x1fca3b3: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x1fca3b8: lea    rdi,[rsp+0x10]
    0x1fca3bd: lea    rsi,[rsp+0x8]
    0x1fca3c2: mov    rdx,rsp
    0x1fca3c5: xor    ecx,ecx
    0x1fca3c7: mov    r8d,eax
    0x1fca3ca: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x1fca3cf: mov    QWORD PTR [rsp+0x40],r15
    0x1fca3d4: lea    rdi,[rsp+0x48]
    0x1fca3d9: lea    rsi,[rsp+0x10]
    0x1fca3de: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fca3e3: lea    rdi,[rsp+0x50]
    0x1fca3e8: lea    rsi,[rsp+0x40]
    0x1fca3ed: call   1fca4d0 <std::__1::function<FixedPointT<8u> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_2, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_2)>
    0x1fca3f2: lea    rbx,[rsp+0x80]
    0x1fca3fa: mov    rdi,rbx
    0x1fca3fd: mov    rsi,r14
    0x1fca400: call   1fca530 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_3, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_3)>
    0x1fca405: lea    rsi,[rsp+0x28]
    0x1fca40a: lea    rdx,[rsp+0x50]
    0x1fca40f: mov    rdi,r15
    0x1fca412: mov    rcx,rbx
    0x1fca415: call   1f70210 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)@plt>
    0x1fca41a: lea    rdi,[rsp+0x80]
    0x1fca422: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fca427: lea    rdi,[rsp+0x50]
    0x1fca42c: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fca431: lea    rdi,[rsp+0x28]
    0x1fca436: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fca43b: add    rsp,0xb8
    0x1fca442: pop    rbx
    0x1fca443: pop    r12
    0x1fca445: pop    r13
    0x1fca447: pop    r14
    0x1fca449: pop    r15
    0x1fca44b: pop    rbp
    0x1fca44c: ret
    0x1fca44d: mov    rbx,rax
    0x1fca450: lea    rdi,[rsp+0x80]
    0x1fca458: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fca45d: lea    rdi,[rsp+0x50]
    0x1fca462: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fca467: jmp    1fca476
    0x1fca469: jmp    1fca473
    0x1fca46b: jmp    1fca473
    0x1fca46d: jmp    1fca473
    0x1fca46f: jmp    1fca473
    0x1fca471: jmp    1fca473
    0x1fca473: mov    rbx,rax
    0x1fca476: lea    rdi,[rsp+0x28]
    0x1fca47b: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fca480: mov    rdi,rbx
    0x1fca483: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fca2b0";
}
// XP2 pending 0x1fc99c0
void GameCore::AI::BoostManager::ManageBoosts(const Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1, 0> > & desiredCivics, const char * systemName) {
    /* XP2 assembly
    0x1fc99c0: push   rbp
    0x1fc99c1: push   r15
    0x1fc99c3: push   r14
    0x1fc99c5: push   r13
    0x1fc99c7: push   r12
    0x1fc99c9: push   rbx
    0x1fc99ca: sub    rsp,0xb8
    0x1fc99d1: mov    r14,rdx
    0x1fc99d4: mov    rbp,rsi
    0x1fc99d7: mov    r15,rdi
    0x1fc99da: lea    rbx,[rsp+0x28]
    0x1fc99df: mov    rdi,rbx
    0x1fc99e2: call   1e706a0 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1fc99e7: mov    rdi,rbp
    0x1fc99ea: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc99ef: lea    esi,[rax+rax*1]
    0x1fc99f2: mov    rdi,rbx
    0x1fc99f5: call   1f94a80 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x1fc99fa: mov    rdi,rbp
    0x1fc99fd: call   1f22be0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fc9a02: mov    rbx,rax
    0x1fc9a05: mov    rdi,rbp
    0x1fc9a08: call   1e3e060 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fc9a0d: mov    r12,rax
    0x1fc9a10: cmp    rbx,r12
    0x1fc9a13: je     1fc9a45
    0x1fc9a15: lea    r13,[rsp+0x28]
    0x1fc9a1a: lea    rbp,[rsp+0x20]
    0x1fc9a1f: nop
    0x1fc9a20: mov    esi,DWORD PTR [rbx]
    0x1fc9a22: call   1f34580 <GameCore::AI::BoostManager::GetBoostPtr(GameCore::CivicTypes)@plt>
    0x1fc9a27: mov    QWORD PTR [rsp+0x20],rax
    0x1fc9a2c: test   rax,rax
    0x1fc9a2f: je     1fc9a3c
    0x1fc9a31: mov    rdi,r13
    0x1fc9a34: mov    rsi,rbp
    0x1fc9a37: call   1e71830 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Definition::Boost const* const&)@plt>
    0x1fc9a3c: add    rbx,0x4
    0x1fc9a40: cmp    r12,rbx
    0x1fc9a43: jne    1fc9a20
    0x1fc9a45: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x1fc9a4a: mov    rbx,rax
    0x1fc9a4d: mov    rdi,QWORD PTR [r15]
    0x1fc9a50: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fc9a55: mov    rdi,rbx
    0x1fc9a58: mov    esi,eax
    0x1fc9a5a: call   1f55590 <GameCore::Game::Eras::GetPlayerEraScorePerCivicBoost(GameCore::PlayerTypes) const@plt>
    0x1fc9a5f: lea    rdi,[rsp+0x18]
    0x1fc9a64: mov    esi,eax
    0x1fc9a66: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fc9a6b: mov    rax,QWORD PTR [rip+0x1b56c46]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x1fc9a72: mov    edx,DWORD PTR [rax]
    0x1fc9a74: mov    rcx,QWORD PTR [r15]
    0x1fc9a77: lea    rdi,[rsp+0x20]
    0x1fc9a7c: lea    rsi,[rsp+0x18]
    0x1fc9a81: mov    r8d,0xffffffff
    0x1fc9a87: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x1fc9a8c: lea    rdi,[rsp+0x8]
    0x1fc9a91: lea    rsi,[rsp+0x20]
    0x1fc9a96: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fc9a9b: mov    rdi,QWORD PTR [r15]
    0x1fc9a9e: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x1fc9aa3: mov    rdi,rsp
    0x1fc9aa6: mov    rsi,rax
    0x1fc9aa9: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x1fc9aae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x1fc9ab3: mov    rdi,rax
    0x1fc9ab6: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x1fc9abb: mov    esi,0x1
    0x1fc9ac0: mov    rdi,rax
    0x1fc9ac3: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x1fc9ac8: lea    rdi,[rsp+0x10]
    0x1fc9acd: lea    rsi,[rsp+0x8]
    0x1fc9ad2: mov    rdx,rsp
    0x1fc9ad5: xor    ecx,ecx
    0x1fc9ad7: mov    r8d,eax
    0x1fc9ada: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x1fc9adf: mov    QWORD PTR [rsp+0x40],r15
    0x1fc9ae4: lea    rdi,[rsp+0x48]
    0x1fc9ae9: lea    rsi,[rsp+0x10]
    0x1fc9aee: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x1fc9af3: lea    rdi,[rsp+0x50]
    0x1fc9af8: lea    rsi,[rsp+0x40]
    0x1fc9afd: call   1fca230 <std::__1::function<FixedPointT<8u> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_0, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_0)>
    0x1fc9b02: lea    rbx,[rsp+0x80]
    0x1fc9b0a: mov    rdi,rbx
    0x1fc9b0d: mov    rsi,r14
    0x1fc9b10: call   1fca290 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::function<GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_1, void>(GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)::$_1)>
    0x1fc9b15: lea    rsi,[rsp+0x28]
    0x1fc9b1a: lea    rdx,[rsp+0x50]
    0x1fc9b1f: mov    rdi,r15
    0x1fc9b22: mov    rcx,rbx
    0x1fc9b25: call   1f70210 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)@plt>
    0x1fc9b2a: lea    rdi,[rsp+0x80]
    0x1fc9b32: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fc9b37: lea    rdi,[rsp+0x50]
    0x1fc9b3c: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fc9b41: lea    rdi,[rsp+0x28]
    0x1fc9b46: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fc9b4b: add    rsp,0xb8
    0x1fc9b52: pop    rbx
    0x1fc9b53: pop    r12
    0x1fc9b55: pop    r13
    0x1fc9b57: pop    r14
    0x1fc9b59: pop    r15
    0x1fc9b5b: pop    rbp
    0x1fc9b5c: ret
    0x1fc9b5d: mov    rbx,rax
    0x1fc9b60: lea    rdi,[rsp+0x80]
    0x1fc9b68: call   1e4d000 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::~function()@plt>
    0x1fc9b6d: lea    rdi,[rsp+0x50]
    0x1fc9b72: call   1ea3e90 <std::__1::function<FixedPointT<8u> (int)>::~function()@plt>
    0x1fc9b77: jmp    1fc9b86
    0x1fc9b79: jmp    1fc9b83
    0x1fc9b7b: jmp    1fc9b83
    0x1fc9b7d: jmp    1fc9b83
    0x1fc9b7f: jmp    1fc9b83
    0x1fc9b81: jmp    1fc9b83
    0x1fc9b83: mov    rbx,rax
    0x1fc9b86: lea    rdi,[rsp+0x28]
    0x1fc9b8b: call   1f82190 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x1fc9b90: mov    rdi,rbx
    0x1fc9b93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fc99c0";
}
// XP2 pending 0x1fc9820
AutoVariableString GameCore::AI::BoostManager::toString() const {
    /* XP2 assembly
    0x1fc9820: push   r14
    0x1fc9822: push   rbx
    0x1fc9823: push   rax
    0x1fc9824: mov    rbx,rsi
    0x1fc9827: mov    r14,rdi
    0x1fc982a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1fc982f: lea    rdi,[rbx+0x8]
    0x1fc9833: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc9838: mov    DWORD PTR [rsp+0x4],eax
    0x1fc983c: lea    rsi,[rsp+0x4]
    0x1fc9841: mov    rdi,r14
    0x1fc9844: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x1fc9849: lea    rsi,[rip+0xe31420]        # 2dfac70 <_fini+0xc9c>
    0x1fc9850: mov    rdi,r14
    0x1fc9853: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x1fc9858: add    rbx,0x38
    0x1fc985c: mov    rdi,r14
    0x1fc985f: mov    rsi,rbx
    0x1fc9862: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x1fc9867: lea    rsi,[rip+0xe31407]        # 2dfac75 <_fini+0xca1>
    0x1fc986e: mov    rdi,r14
    0x1fc9871: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x1fc9876: mov    rax,r14
    0x1fc9879: add    rsp,0x8
    0x1fc987d: pop    rbx
    0x1fc987e: pop    r14
    0x1fc9880: ret
    0x1fc9881: jmp    1fc9883
    0x1fc9883: mov    rbx,rax
    0x1fc9886: mov    rdi,r14
    0x1fc9889: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1fc988e: mov    rdi,rbx
    0x1fc9891: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fc9820";
}
// XP2 pending 0x1fca490
const GameCore::Definition::Boost * GameCore::AI::BoostManager::GetBoostPtr(GameCore::TechTypes tech) {
    /* XP2 assembly
    0x1fca490: push   rbx
    0x1fca491: mov    ebx,esi
    0x1fca493: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x1fca498: mov    rdi,rax
    0x1fca49b: mov    esi,ebx
    0x1fca49d: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x1fca4a2: mov    rdi,rax
    0x1fca4a5: call   1fb7340 <GameCore::Definition::Technology::GetBoostCollectionReference() const@plt>
    0x1fca4aa: mov    rbx,rax
    0x1fca4ad: mov    rdi,rbx
    0x1fca4b0: call   1ef0830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::GetCount() const@plt>
    0x1fca4b5: test   eax,eax
    0x1fca4b7: je     1fca4c4
    0x1fca4b9: xor    esi,esi
    0x1fca4bb: mov    rdi,rbx
    0x1fca4be: pop    rbx
    0x1fca4bf: jmp    1f44880 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::At(unsigned int) const@plt>
    0x1fca4c4: xor    eax,eax
    0x1fca4c6: pop    rbx
    0x1fca4c7: ret
    */
    throw "TODO: reconstruct 0x1fca490";
}
// XP2 pending 0x1fc9ba0
const GameCore::Definition::Boost * GameCore::AI::BoostManager::GetBoostPtr(GameCore::CivicTypes civic) {
    /* XP2 assembly
    0x1fc9ba0: push   rbx
    0x1fc9ba1: mov    ebx,esi
    0x1fc9ba3: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x1fc9ba8: mov    rdi,rax
    0x1fc9bab: mov    esi,ebx
    0x1fc9bad: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x1fc9bb2: mov    rdi,rax
    0x1fc9bb5: call   1efcb70 <GameCore::Definition::Civic::GetBoostCollectionRef() const@plt>
    0x1fc9bba: mov    rbx,rax
    0x1fc9bbd: mov    rdi,rbx
    0x1fc9bc0: call   1ef0830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::GetCount() const@plt>
    0x1fc9bc5: test   eax,eax
    0x1fc9bc7: je     1fc9bd4
    0x1fc9bc9: xor    esi,esi
    0x1fc9bcb: mov    rdi,rbx
    0x1fc9bce: pop    rbx
    0x1fc9bcf: jmp    1f44880 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::At(unsigned int) const@plt>
    0x1fc9bd4: xor    eax,eax
    0x1fc9bd6: pop    rbx
    0x1fc9bd7: ret
    */
    throw "TODO: reconstruct 0x1fc9ba0";
}
// XP2 pending 0x1fc9be0
void GameCore::AI::BoostManager::ManageBoosts(const Types::Vector<const GameCore::Definition::Boost *, Types::LinearAlloc::Default<1, 0> > & desiredBoosts, GameCore::AI::BoostManager::BoostPresentValue valueFcn, GameCore::AI::BoostManager::TreeSystemName nameFcn) {
    /* XP2 assembly
    0x1fc9be0: push   rbp
    0x1fc9be1: push   r15
    0x1fc9be3: push   r14
    0x1fc9be5: push   r13
    0x1fc9be7: push   r12
    0x1fc9be9: push   rbx
    0x1fc9bea: sub    rsp,0x138
    0x1fc9bf1: mov    QWORD PTR [rsp+0x40],rcx
    0x1fc9bf6: mov    QWORD PTR [rsp+0x28],rdx
    0x1fc9bfb: mov    r14,rsi
    0x1fc9bfe: mov    r12,rdi
    0x1fc9c01: mov    rdi,QWORD PTR [r12]
    0x1fc9c05: test   rdi,rdi
    0x1fc9c08: je     1fca1b4
    0x1fc9c0e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x1fc9c13: test   al,al
    0x1fc9c15: jne    1fca1b4
    0x1fc9c1b: lea    rbx,[r12+0x8]
    0x1fc9c20: mov    rdi,rbx
    0x1fc9c23: call   1ee7400 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc9c28: mov    rbp,rax
    0x1fc9c2b: mov    QWORD PTR [rsp+0x10],rbx
    0x1fc9c30: mov    rdi,rbx
    0x1fc9c33: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9c38: mov    rbx,rax
    0x1fc9c3b: cmp    rbp,rbx
    0x1fc9c3e: je     1fc9c69
    0x1fc9c40: mov    rdi,QWORD PTR [r12]
    0x1fc9c44: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x1fc9c49: mov    esi,DWORD PTR [rbp+0x0]
    0x1fc9c4c: mov    rdi,rax
    0x1fc9c4f: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x1fc9c54: test   rax,rax
    0x1fc9c57: jne    1fc9c60
    0x1fc9c59: mov    DWORD PTR [rbp+0x0],0xffffffff
    0x1fc9c60: add    rbp,0x8
    0x1fc9c64: cmp    rbx,rbp
    0x1fc9c67: jne    1fc9c40
    0x1fc9c69: mov    rbp,QWORD PTR [rsp+0x10]
    0x1fc9c6e: mov    rdi,rbp
    0x1fc9c71: call   1ee7400 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc9c76: mov    rbx,rax
    0x1fc9c79: mov    rdi,rbp
    0x1fc9c7c: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9c81: mov    rdi,rbx
    0x1fc9c84: mov    rsi,rax
    0x1fc9c87: call   1fca550 <GameCore::AI::BoostManager::BoostManagement* std::__1::remove_if<GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)::$_4>(GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> > const&, std::__1::function<FixedPointT<8u> (int)>, std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>)::$_4)>
    0x1fc9c8c: mov    rbx,rax
    0x1fc9c8f: mov    rdi,rbp
    0x1fc9c92: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9c97: mov    rdi,rbp
    0x1fc9c9a: mov    rsi,rbx
    0x1fc9c9d: mov    rdx,rax
    0x1fc9ca0: call   1f8f9a0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::BoostManagement*)@plt>
    0x1fc9ca5: mov    rdi,rbp
    0x1fc9ca8: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fc9cad: cmp    eax,DWORD PTR [r12+0x38]
    0x1fc9cb2: jae    1fca1b4
    0x1fc9cb8: mov    rdi,r14
    0x1fc9cbb: call   1ef3800 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fc9cc0: mov    r13,rax
    0x1fc9cc3: mov    rdi,r14
    0x1fc9cc6: call   1f0bf70 <Types::Vector<GameCore::Definition::Boost const*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fc9ccb: mov    r14,rax
    0x1fc9cce: cmp    r13,r14
    0x1fc9cd1: je     1fca1b4
    0x1fc9cd7: lea    rax,[r12+0x20]
    0x1fc9cdc: mov    QWORD PTR [rsp+0x38],rax
    0x1fc9ce1: mov    QWORD PTR [rsp+0x18],r14
    0x1fc9ce6: jmp    1fc9d00
    0x1fc9ce8: mov    r14d,0xffffffff
    0x1fc9cee: jmp    1fc9fa4
    0x1fc9cf3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fc9d00: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9d04: call   1e96500 <GameCore::Definition::Boost::GetBoostReference() const@plt>
    0x1fc9d09: mov    rdi,rax
    0x1fc9d0c: call   1ed2af0 <GameCore::Definition::BoostName::GetBoostValue() const@plt>
    0x1fc9d11: movsxd rsi,eax
    0x1fc9d14: mov    rdi,QWORD PTR [rsp+0x38]
    0x1fc9d19: call   1ed4d10 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fc9d1e: mov    r15,rax
    0x1fc9d21: mov    rdi,r15
    0x1fc9d24: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x1fc9d29: test   al,al
    0x1fc9d2b: je     1fc9d38
    0x1fc9d2d: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x1fc9d32: je     1fca1a7
    0x1fc9d38: cmp    QWORD PTR [r15+0x40],0x0
    0x1fc9d3d: je     1fc9d5b
    0x1fc9d3f: mov    rdi,r15
    0x1fc9d42: add    rdi,0x20
    0x1fc9d46: mov    rsi,QWORD PTR [r13+0x0]
    0x1fc9d4a: mov    rdx,QWORD PTR [r12]
    0x1fc9d4e: call   1f450d0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator()(GameCore::Definition::Boost const&, GameCore::Player::Instance const&) const@plt>
    0x1fc9d53: test   al,al
    0x1fc9d55: jne    1fca1a7
    0x1fc9d5b: cmp    DWORD PTR [r15+0xc],0xffffffff
    0x1fc9d60: je     1fc9db2
    0x1fc9d62: mov    rbx,QWORD PTR [rsp+0x10]
    0x1fc9d67: mov    rdi,rbx
    0x1fc9d6a: call   1ee7400 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc9d6f: mov    rbp,rax
    0x1fc9d72: mov    rdi,rbx
    0x1fc9d75: call   1f3a4f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc9d7a: cmp    rbp,rax
    0x1fc9d7d: je     1fc9db2
    0x1fc9d7f: mov    ecx,DWORD PTR [r15+0xc]
    0x1fc9d83: add    rbp,0x8
    0x1fc9d87: xor    edx,edx
    0x1fc9d89: nop    DWORD PTR [rax+0x0]
    0x1fc9d90: lea    rsi,[rbp+0x8]
    0x1fc9d94: cmp    DWORD PTR [rbp-0x4],ecx
    0x1fc9d97: mov    bl,0x1
    0x1fc9d99: je     1fc9d9d
    0x1fc9d9b: mov    ebx,edx
    0x1fc9d9d: je     1fc9da9
    0x1fc9d9f: cmp    rax,rbp
    0x1fc9da2: mov    rbp,rsi
    0x1fc9da5: mov    edx,ebx
    0x1fc9da7: jne    1fc9d90
    0x1fc9da9: test   bl,0x1
    0x1fc9dac: jne    1fca1a7
    0x1fc9db2: lea    rdi,[rsp+0x58]
    0x1fc9db7: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x1fc9dbc: mov    DWORD PTR [rsp+0x110],0x32
    0x1fc9dc7: mov    rdi,QWORD PTR [r12]
    0x1fc9dcb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fc9dd0: mov    rbx,rax
    0x1fc9dd3: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9dd7: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fc9ddc: test   rax,rax
    0x1fc9ddf: je     1fc9df6
    0x1fc9de1: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9de5: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fc9dea: mov    rdi,rax
    0x1fc9ded: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fc9df2: mov    esi,eax
    0x1fc9df4: jmp    1fc9dfb
    0x1fc9df6: mov    esi,0xffffffff
    0x1fc9dfb: mov    rdi,rbx
    0x1fc9dfe: call   1f3ba00 <GameCore::Player::Cities::GetBuildBuilding(GameCore::BuildingTypes) const@plt>
    0x1fc9e03: mov    DWORD PTR [rsp+0x5c],eax
    0x1fc9e07: mov    rdi,QWORD PTR [r12]
    0x1fc9e0b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fc9e10: mov    rbx,rax
    0x1fc9e13: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e17: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fc9e1c: test   rax,rax
    0x1fc9e1f: je     1fc9e36
    0x1fc9e21: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e25: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fc9e2a: mov    rdi,rax
    0x1fc9e2d: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fc9e32: mov    esi,eax
    0x1fc9e34: jmp    1fc9e3b
    0x1fc9e36: mov    esi,0xffffffff
    0x1fc9e3b: mov    rdi,rbx
    0x1fc9e3e: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x1fc9e43: mov    DWORD PTR [rsp+0xb4],eax
    0x1fc9e4a: mov    rdi,QWORD PTR [r12]
    0x1fc9e4e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fc9e53: mov    rbx,rax
    0x1fc9e56: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e5a: call   1e69470 <GameCore::Definition::Boost::GetUnit2Reference() const@plt>
    0x1fc9e5f: test   rax,rax
    0x1fc9e62: je     1fc9e79
    0x1fc9e64: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e68: call   1e69470 <GameCore::Definition::Boost::GetUnit2Reference() const@plt>
    0x1fc9e6d: mov    rdi,rax
    0x1fc9e70: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fc9e75: mov    esi,eax
    0x1fc9e77: jmp    1fc9e7e
    0x1fc9e79: mov    esi,0xffffffff
    0x1fc9e7e: mov    rdi,rbx
    0x1fc9e81: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x1fc9e86: mov    DWORD PTR [rsp+0xb8],eax
    0x1fc9e8d: mov    rdi,QWORD PTR [r12]
    0x1fc9e91: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x1fc9e96: mov    rbx,rax
    0x1fc9e99: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9e9d: call   1f39ff0 <GameCore::Definition::Boost::GetDistrictReference() const@plt>
    0x1fc9ea2: test   rax,rax
    0x1fc9ea5: je     1fc9ebc
    0x1fc9ea7: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9eab: call   1f39ff0 <GameCore::Definition::Boost::GetDistrictReference() const@plt>
    0x1fc9eb0: mov    rdi,rax
    0x1fc9eb3: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x1fc9eb8: mov    esi,eax
    0x1fc9eba: jmp    1fc9ec1
    0x1fc9ebc: mov    esi,0xffffffff
    0x1fc9ec1: mov    rdi,rbx
    0x1fc9ec4: call   1f30da0 <GameCore::Player::Districts::GetBuildDistrict(GameCore::DistrictTypes) const@plt>
    0x1fc9ec9: mov    DWORD PTR [rsp+0x74],eax
    0x1fc9ecd: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9ed1: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fc9ed6: mov    rcx,rax
    0x1fc9ed9: mov    ebp,0xffffffff
    0x1fc9ede: mov    eax,0xffffffff
    0x1fc9ee3: test   rcx,rcx
    0x1fc9ee6: je     1fc9ef9
    0x1fc9ee8: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9eec: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fc9ef1: mov    rdi,rax
    0x1fc9ef4: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fc9ef9: mov    DWORD PTR [rsp+0x90],eax
    0x1fc9f00: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f04: call   1e3cf20 <GameCore::Definition::Boost::GetBoostingTechReference() const@plt>
    0x1fc9f09: test   rax,rax
    0x1fc9f0c: lea    rbx,[rsp+0x20]
    0x1fc9f11: je     1fc9f26
    0x1fc9f13: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f17: call   1e3cf20 <GameCore::Definition::Boost::GetBoostingTechReference() const@plt>
    0x1fc9f1c: mov    rdi,rax
    0x1fc9f1f: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fc9f24: mov    ebp,eax
    0x1fc9f26: mov    DWORD PTR [rsp+0xa8],ebp
    0x1fc9f2d: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f31: call   1f4e2b0 <GameCore::Definition::Boost::GetTechnologyReference() const@plt>
    0x1fc9f36: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f3a: test   rax,rax
    0x1fc9f3d: je     1fc9f61
    0x1fc9f3f: call   1f4e2b0 <GameCore::Definition::Boost::GetTechnologyReference() const@plt>
    0x1fc9f44: mov    rdi,rax
    0x1fc9f47: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x1fc9f4c: mov    r14d,eax
    0x1fc9f4f: mov    rdi,rbx
    0x1fc9f52: mov    rsi,QWORD PTR [rsp+0x28]
    0x1fc9f57: mov    edx,r14d
    0x1fc9f5a: call   1f3ad40 <std::__1::function<FixedPointT<8u> (int)>::operator()(int) const@plt>
    0x1fc9f5f: jmp    1fc9f93
    0x1fc9f61: call   1e90230 <GameCore::Definition::Boost::GetCivicReference() const@plt>
    0x1fc9f66: test   rax,rax
    0x1fc9f69: je     1fc9ce8
    0x1fc9f6f: mov    rdi,QWORD PTR [r13+0x0]
    0x1fc9f73: call   1e90230 <GameCore::Definition::Boost::GetCivicReference() const@plt>
    0x1fc9f78: mov    rdi,rax
    0x1fc9f7b: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x1fc9f80: mov    r14d,eax
    0x1fc9f83: mov    rdi,rbx
    0x1fc9f86: mov    rsi,QWORD PTR [rsp+0x28]
    0x1fc9f8b: mov    edx,r14d
    0x1fc9f8e: call   1f3ad40 <std::__1::function<FixedPointT<8u> (int)>::operator()(int) const@plt>
    0x1fc9f93: mov    rdi,rbx
    0x1fc9f96: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x1fc9f9b: sar    eax,1
    0x1fc9f9d: mov    DWORD PTR [rsp+0x118],eax
    0x1fc9fa4: mov    rdi,r15
    0x1fc9fa7: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x1fc9fac: test   al,al
    0x1fc9fae: je     1fca06d
    0x1fc9fb4: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x1fc9fb9: mov    r14,QWORD PTR [rsp+0x18]
    0x1fc9fbe: je     1fca188
    0x1fc9fc4: mov    rdi,QWORD PTR [r12]
    0x1fc9fc8: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x1fc9fcd: mov    rbx,rax
    0x1fc9fd0: mov    ebp,DWORD PTR [r15+0x8]
    0x1fc9fd4: lea    rdi,[rsp+0x48]
    0x1fc9fd9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fc9fde: mov    ecx,0x1
    0x1fc9fe3: mov    rdi,rbx
    0x1fc9fe6: mov    esi,ebp
    0x1fc9fe8: lea    rdx,[rsp+0x48]
    0x1fc9fed: call   1f5b0d0 <GameCore::AI::Military::StartMilitaryOperation(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x1fc9ff2: mov    rbp,rax
    0x1fc9ff5: test   rbp,rbp
    0x1fc9ff8: je     1fca188
    0x1fc9ffe: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fca003: call   1eaee50 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1fca008: mov    rdi,rbp
    0x1fca00b: call   1ef1700 <GameCore::AI::Operation::Operation::GetTreeControlId() const@plt>
    0x1fca010: mov    ebx,eax
    0x1fca012: mov    r14,QWORD PTR [rsp+0x10]
    0x1fca017: mov    rdi,r14
    0x1fca01a: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca01f: mov    DWORD PTR [rax],ebx
    0x1fca021: mov    ebx,DWORD PTR [r15+0xc]
    0x1fca025: mov    rdi,r14
    0x1fca028: mov    r14,QWORD PTR [rsp+0x18]
    0x1fca02d: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca032: mov    DWORD PTR [rax+0x4],ebx
    0x1fca035: mov    rdi,rbp
    0x1fca038: call   1e654a0 <GameCore::AI::Operation::Operation::GetTreeManagerId() const@plt>
    0x1fca03d: mov    ebx,eax
    0x1fca03f: mov    rdi,QWORD PTR [r12]
    0x1fca043: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fca048: mov    rdi,rax
    0x1fca04b: mov    esi,ebx
    0x1fca04d: call   1e00090 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int)@plt>
    0x1fca052: test   rax,rax
    0x1fca055: je     1fca188
    0x1fca05b: mov    rdi,rax
    0x1fca05e: lea    rsi,[rsp+0x58]
    0x1fca063: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x1fca068: jmp    1fca188
    0x1fca06d: mov    rdi,QWORD PTR [r12]
    0x1fca071: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x1fca076: mov    rbp,rax
    0x1fca079: mov    rdi,r15
    0x1fca07c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fca081: mov    rdi,rbx
    0x1fca084: mov    rsi,rax
    0x1fca087: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fca08c: test   r14d,r14d
    0x1fca08f: js     1fca0bb
    0x1fca091: lea    rbx,[rsp+0x30]
    0x1fca096: mov    rdi,rbx
    0x1fca099: mov    rsi,QWORD PTR [rsp+0x40]
    0x1fca09e: mov    edx,r14d
    0x1fca0a1: call   1e380c0 <std::__1::function<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> (int)>::operator()(int) const@plt>
    0x1fca0a6: mov    rdi,rbx
    0x1fca0a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x1fca0ae: mov    r14,QWORD PTR [rsp+0x18]
    0x1fca0b3: mov    cl,0x1
    0x1fca0b5: mov    DWORD PTR [rsp+0xc],ecx
    0x1fca0b9: jmp    1fca0cf
    0x1fca0bb: mov    DWORD PTR [rsp+0xc],0x0
    0x1fca0c3: lea    rax,[rip+0xf44ab7]        # 2f0eb81 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x291>
    0x1fca0ca: mov    r14,QWORD PTR [rsp+0x18]
    0x1fca0cf: lea    rbx,[rsp+0x50]
    0x1fca0d4: mov    rdi,rbx
    0x1fca0d7: mov    rsi,rax
    0x1fca0da: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x1fca0df: mov    rdi,rbp
    0x1fca0e2: lea    rsi,[rsp+0x20]
    0x1fca0e7: mov    rdx,rbx
    0x1fca0ea: call   1e0c530 <GameCore::AI::BehaviorTree::Manager::CreateOneUseBehaviorTree(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fca0ef: mov    rbp,rax
    0x1fca0f2: mov    rdi,rbx
    0x1fca0f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca0fa: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fca0ff: je     1fca10b
    0x1fca101: lea    rdi,[rsp+0x30]
    0x1fca106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca10b: lea    rdi,[rsp+0x20]
    0x1fca110: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca115: test   rbp,rbp
    0x1fca118: je     1fca188
    0x1fca11a: mov    rsi,QWORD PTR [r12]
    0x1fca11e: mov    edx,0x2
    0x1fca123: mov    rdi,rbp
    0x1fca126: call   1ecda90 <GameCore::AI::BehaviorTree::BehaviorTree::AddToAiControl(GameCore::Player::Instance&, GameCore::AI::Control::ControlPriority)@plt>
    0x1fca12b: mov    rdi,QWORD PTR [r13+0x0]
    0x1fca12f: call   1e96500 <GameCore::Definition::Boost::GetBoostReference() const@plt>
    0x1fca134: mov    rdi,rax
    0x1fca137: call   1ed2af0 <GameCore::Definition::BoostName::GetBoostValue() const@plt>
    0x1fca13c: cmp    eax,0xc
    0x1fca13f: jne    1fca149
    0x1fca141: mov    BYTE PTR [rsp+0x108],0x1
    0x1fca149: mov    rdi,rbp
    0x1fca14c: lea    rsi,[rsp+0x58]
    0x1fca151: call   1e487e0 <GameCore::AI::BehaviorTree::BehaviorTree::AssignTrigger(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x1fca156: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fca15b: call   1eaee50 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x1fca160: mov    rdi,rbp
    0x1fca163: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x1fca168: mov    ebx,eax
    0x1fca16a: mov    rbp,QWORD PTR [rsp+0x10]
    0x1fca16f: mov    rdi,rbp
    0x1fca172: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca177: mov    DWORD PTR [rax],ebx
    0x1fca179: mov    ebx,DWORD PTR [r15+0xc]
    0x1fca17d: mov    rdi,rbp
    0x1fca180: call   1f588e0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x1fca185: mov    DWORD PTR [rax+0x4],ebx
    0x1fca188: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fca18d: call   1f860f0 <Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fca192: mov    ebx,eax
    0x1fca194: mov    ebp,DWORD PTR [r12+0x38]
    0x1fca199: lea    rdi,[rsp+0x58]
    0x1fca19e: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x1fca1a3: cmp    ebx,ebp
    0x1fca1a5: jae    1fca1b4
    0x1fca1a7: add    r13,0x8
    0x1fca1ab: cmp    r13,r14
    0x1fca1ae: jne    1fc9d00
    0x1fca1b4: add    rsp,0x138
    0x1fca1bb: pop    rbx
    0x1fca1bc: pop    r12
    0x1fca1be: pop    r13
    0x1fca1c0: pop    r14
    0x1fca1c2: pop    r15
    0x1fca1c4: pop    rbp
    0x1fca1c5: ret
    0x1fca1c6: jmp    1fca214
    0x1fca1c8: jmp    1fca214
    0x1fca1ca: mov    rbp,rax
    0x1fca1cd: jmp    1fca1f4
    0x1fca1cf: mov    rbp,rax
    0x1fca1d2: jmp    1fca1fe
    0x1fca1d4: mov    rbp,rax
    0x1fca1d7: lea    rdi,[rsp+0x50]
    0x1fca1dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca1e1: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fca1e6: jne    1fca1f4
    0x1fca1e8: jmp    1fca1fe
    0x1fca1ea: mov    rbp,rax
    0x1fca1ed: cmp    BYTE PTR [rsp+0xc],0x0
    0x1fca1f2: je     1fca1fe
    0x1fca1f4: lea    rdi,[rsp+0x30]
    0x1fca1f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca1fe: lea    rdi,[rsp+0x20]
    0x1fca203: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fca208: jmp    1fca217
    0x1fca20a: jmp    1fca214
    0x1fca20c: jmp    1fca214
    0x1fca20e: jmp    1fca214
    0x1fca210: jmp    1fca214
    0x1fca212: jmp    1fca214
    0x1fca214: mov    rbp,rax
    0x1fca217: lea    rdi,[rsp+0x58]
    0x1fca21c: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x1fca221: mov    rdi,rbp
    0x1fca224: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fc9be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostSupport
// XP2 pending 0x1fce3d0
GameCore::AI::BoostSupport::BoostSupport(const GameCore::AI::BoostSupport &) {
    /* XP2 assembly
    0x1fce3d0: push   r14
    0x1fce3d2: push   rbx
    0x1fce3d3: push   rax
    0x1fce3d4: mov    rbx,rsi
    0x1fce3d7: mov    r14,rdi
    0x1fce3da: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x1fce3df: mov    eax,DWORD PTR [rbx+0x10]
    0x1fce3e2: mov    DWORD PTR [r14+0x10],eax
    0x1fce3e6: mov    rax,QWORD PTR [rbx+0x8]
    0x1fce3ea: mov    QWORD PTR [r14+0x8],rax
    0x1fce3ee: lea    rdi,[r14+0x20]
    0x1fce3f2: add    rbx,0x20
    0x1fce3f6: mov    rsi,rbx
    0x1fce3f9: call   1e409c0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::function(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> const&)@plt>
    0x1fce3fe: add    rsp,0x8
    0x1fce402: pop    rbx
    0x1fce403: pop    r14
    0x1fce405: ret
    0x1fce406: mov    rbx,rax
    0x1fce409: mov    rdi,r14
    0x1fce40c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x1fce411: mov    rdi,rbx
    0x1fce414: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x1fce3d0";
}
// XP2 pending 0x1fce4a0
GameCore::AI::BoostSupport::BoostSupport(GameCore::AI::BoostSupport &&) {
    /* XP2 assembly
    0x1fce4a0: push   r14
    0x1fce4a2: push   rbx
    0x1fce4a3: push   rax
    0x1fce4a4: mov    r14,rsi
    0x1fce4a7: mov    rbx,rdi
    0x1fce4aa: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x1fce4af: mov    eax,DWORD PTR [r14+0x10]
    0x1fce4b3: mov    DWORD PTR [rbx+0x10],eax
    0x1fce4b6: mov    rax,QWORD PTR [r14+0x8]
    0x1fce4ba: mov    QWORD PTR [rbx+0x8],rax
    0x1fce4be: add    rbx,0x20
    0x1fce4c2: add    r14,0x20
    0x1fce4c6: mov    rdi,rbx
    0x1fce4c9: mov    rsi,r14
    0x1fce4cc: add    rsp,0x8
    0x1fce4d0: pop    rbx
    0x1fce4d1: pop    r14
    0x1fce4d3: jmp    1e1e0a0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::function(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>&&)@plt>
    */
    throw "TODO: reconstruct 0x1fce4a0";
}
// XP2 pending 0x1fce580
GameCore::AI::BoostSupport::~BoostSupport() {
    /* XP2 assembly
    0x1fce580: push   rbx
    0x1fce581: mov    rbx,rdi
    0x1fce584: lea    rdi,[rbx+0x20]
    0x1fce588: call   1e452f0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::~function()@plt>
    0x1fce58d: mov    rdi,rbx
    0x1fce590: pop    rbx
    0x1fce591: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x1fce580";
}
// XP2 pending 0x21135b0
GameCore::AI::BoostSupport & GameCore::AI::BoostSupport::operator=(const GameCore::AI::BoostSupport &) {
    /* XP2 assembly
    0x21135b0: push   r14
    0x21135b2: push   rbx
    0x21135b3: push   rax
    0x21135b4: mov    rbx,rsi
    0x21135b7: mov    r14,rdi
    0x21135ba: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21135bf: mov    rax,QWORD PTR [rbx+0x8]
    0x21135c3: mov    QWORD PTR [r14+0x8],rax
    0x21135c7: mov    eax,DWORD PTR [rbx+0x10]
    0x21135ca: mov    DWORD PTR [r14+0x10],eax
    0x21135ce: lea    rdi,[r14+0x20]
    0x21135d2: add    rbx,0x20
    0x21135d6: mov    rsi,rbx
    0x21135d9: call   1f2a180 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> const&)@plt>
    0x21135de: mov    rax,r14
    0x21135e1: add    rsp,0x8
    0x21135e5: pop    rbx
    0x21135e6: pop    r14
    0x21135e8: ret
    */
    throw "TODO: reconstruct 0x21135b0";
}
// XP2 pending 0x21037b0
GameCore::AI::BoostSupport::BoostSupport() {
    /* XP2 assembly
    0x21037b0: push   rbx
    0x21037b1: mov    rbx,rdi
    0x21037b4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21037b9: mov    eax,0xffffffff
    0x21037be: mov    QWORD PTR [rbx+0x8],rax
    0x21037c2: mov    DWORD PTR [rbx+0x10],0x0
    0x21037c9: mov    QWORD PTR [rbx+0x40],0x0
    0x21037d1: pop    rbx
    0x21037d2: ret
    */
    throw "TODO: reconstruct 0x21037b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostSupportFunctions
// XP2 pending 0x21018f0
GameCore::AI::BoostSupportFunctions::~BoostSupportFunctions() {
    /* XP2 assembly
    0x21018f0: jmp    1e39940 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    throw "TODO: reconstruct 0x21018f0";
}
// XP2 pending 0x1fca5c0
GameCore::AI::BoostSupportFunctions::BoostSupportFunctions() {
    /* XP2 assembly
    0x1fca5c0: push   r14
    0x1fca5c2: push   rbx
    0x1fca5c3: push   rax
    0x1fca5c4: mov    rbx,rdi
    0x1fca5c7: lea    rsi,[rip+0xe306b6]        # 2dfac84 <_fini+0xcb0>
    0x1fca5ce: mov    r14,rsp
    0x1fca5d1: mov    rdi,r14
    0x1fca5d4: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x1fca5d9: mov    rdi,rbx
    0x1fca5dc: mov    rsi,r14
    0x1fca5df: call   1e71720 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x1fca5e4: add    rsp,0x8
    0x1fca5e8: pop    rbx
    0x1fca5e9: pop    r14
    0x1fca5eb: ret
    */
    throw "TODO: reconstruct 0x1fca5c0";
}
// XP2 pending 0x1fca5f0
void GameCore::AI::BoostSupportFunctions::Initialize() {
    /* XP2 assembly
    0x1fca5f0: push   rbx
    0x1fca5f1: sub    rsp,0x10
    0x1fca5f5: mov    rbx,rdi
    0x1fca5f8: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca5fd: lea    rdi,[rip+0xe3068f]        # 2dfac93 <_fini+0xcbf>
    0x1fca604: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca609: mov    DWORD PTR [rsp+0x4],eax
    0x1fca60d: lea    rsi,[rsp+0x4]
    0x1fca612: mov    rdi,rbx
    0x1fca615: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca61a: lea    rsi,[rsp+0x8]
    0x1fca61f: mov    rdi,rax
    0x1fca622: call   1fca7b0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_5, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_5&&)>
    0x1fca627: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca62c: lea    rdi,[rip+0xe3066b]        # 2dfac9e <_fini+0xcca>
    0x1fca633: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca638: mov    DWORD PTR [rsp+0x4],eax
    0x1fca63c: lea    rsi,[rsp+0x4]
    0x1fca641: mov    rdi,rbx
    0x1fca644: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca649: lea    rsi,[rsp+0x8]
    0x1fca64e: mov    rdi,rax
    0x1fca651: call   1fca7f0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_6, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_6&&)>
    0x1fca656: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca65b: lea    rdi,[rip+0xe30644]        # 2dfaca6 <_fini+0xcd2>
    0x1fca662: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca667: mov    DWORD PTR [rsp+0x4],eax
    0x1fca66b: lea    rsi,[rsp+0x4]
    0x1fca670: mov    rdi,rbx
    0x1fca673: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca678: lea    rsi,[rsp+0x8]
    0x1fca67d: mov    rdi,rax
    0x1fca680: call   1fca830 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_7, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_7&&)>
    0x1fca685: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca68a: lea    rdi,[rip+0xe3061e]        # 2dfacaf <_fini+0xcdb>
    0x1fca691: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca696: mov    DWORD PTR [rsp+0x4],eax
    0x1fca69a: lea    rsi,[rsp+0x4]
    0x1fca69f: mov    rdi,rbx
    0x1fca6a2: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca6a7: lea    rsi,[rsp+0x8]
    0x1fca6ac: mov    rdi,rax
    0x1fca6af: call   1fca870 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_8, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_8&&)>
    0x1fca6b4: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca6b9: lea    rdi,[rip+0xe305fd]        # 2dfacbd <_fini+0xce9>
    0x1fca6c0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca6c5: mov    DWORD PTR [rsp+0x4],eax
    0x1fca6c9: lea    rsi,[rsp+0x4]
    0x1fca6ce: mov    rdi,rbx
    0x1fca6d1: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca6d6: lea    rsi,[rsp+0x8]
    0x1fca6db: mov    rdi,rax
    0x1fca6de: call   1fca8b0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_9, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_9&&)>
    0x1fca6e3: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca6e8: lea    rdi,[rip+0xe305df]        # 2dfacce <_fini+0xcfa>
    0x1fca6ef: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca6f4: mov    DWORD PTR [rsp+0x4],eax
    0x1fca6f8: lea    rsi,[rsp+0x4]
    0x1fca6fd: mov    rdi,rbx
    0x1fca700: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca705: lea    rsi,[rsp+0x8]
    0x1fca70a: mov    rdi,rax
    0x1fca70d: call   1fca8f0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_10, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_10&&)>
    0x1fca712: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca717: lea    rdi,[rip+0xe305c0]        # 2dfacde <_fini+0xd0a>
    0x1fca71e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca723: mov    DWORD PTR [rsp+0x4],eax
    0x1fca727: lea    rsi,[rsp+0x4]
    0x1fca72c: mov    rdi,rbx
    0x1fca72f: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca734: lea    rsi,[rsp+0x8]
    0x1fca739: mov    rdi,rax
    0x1fca73c: call   1fca930 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_11, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_11&&)>
    0x1fca741: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca746: lea    rdi,[rip+0xe305a5]        # 2dfacf2 <_fini+0xd1e>
    0x1fca74d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca752: mov    DWORD PTR [rsp+0x4],eax
    0x1fca756: lea    rsi,[rsp+0x4]
    0x1fca75b: mov    rdi,rbx
    0x1fca75e: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca763: lea    rsi,[rsp+0x8]
    0x1fca768: mov    rdi,rax
    0x1fca76b: call   1fca970 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_12, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_12&&)>
    0x1fca770: mov    QWORD PTR [rsp+0x8],rbx
    0x1fca775: lea    rdi,[rip+0xe30589]        # 2dfad05 <_fini+0xd31>
    0x1fca77c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x1fca781: mov    DWORD PTR [rsp+0x4],eax
    0x1fca785: lea    rsi,[rsp+0x4]
    0x1fca78a: mov    rdi,rbx
    0x1fca78d: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fca792: lea    rsi,[rsp+0x8]
    0x1fca797: mov    rdi,rax
    0x1fca79a: call   1fca9b0 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>& std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::BoostSupportFunctions::Initialize()::$_13, void>(GameCore::AI::BoostSupportFunctions::Initialize()::$_13&&)>
    0x1fca79f: add    rsp,0x10
    0x1fca7a3: pop    rbx
    0x1fca7a4: ret
    */
    throw "TODO: reconstruct 0x1fca5f0";
}
// XP2 pending 0x1fca9f0
void GameCore::AI::BoostSupportFunctions::Uninitialize() {
    /* XP2 assembly
    0x1fca9f0: jmp    1fae9d0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    throw "TODO: reconstruct 0x1fca9f0";
}
// XP2 pending 0x1fc98e0
void GameCore::AI::BoostSupportFunctions::SetUpFunctions(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > & boosts) {
    /* XP2 assembly
    0x1fc98e0: push   r15
    0x1fc98e2: push   r14
    0x1fc98e4: push   rbx
    0x1fc98e5: mov    r15,rsi
    0x1fc98e8: mov    r14,rdi
    0x1fc98eb: mov    rdi,r15
    0x1fc98ee: call   1e39ba0 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x1fc98f3: mov    rbx,rax
    0x1fc98f6: mov    rdi,r15
    0x1fc98f9: call   1ee1340 <Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x1fc98fe: mov    r15,rax
    0x1fc9901: cmp    rbx,r15
    0x1fc9904: je     1fc9936
    0x1fc9906: sub    r15,rbx
    0x1fc9909: add    rbx,0x10
    0x1fc990d: nop    DWORD PTR [rax]
    0x1fc9910: cmp    DWORD PTR [rbx],0x0
    0x1fc9913: je     1fc992c
    0x1fc9915: mov    rdi,r14
    0x1fc9918: mov    rsi,rbx
    0x1fc991b: call   1e4f230 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x1fc9920: lea    rdi,[rbx+0x10]
    0x1fc9924: mov    rsi,rax
    0x1fc9927: call   1f2a180 <std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)>::operator=(std::__1::function<bool (GameCore::Definition::Boost const&, GameCore::Player::Instance const&)> const&)@plt>
    0x1fc992c: add    rbx,0x50
    0x1fc9930: add    r15,0xffffffffffffffb0
    0x1fc9934: jne    1fc9910
    0x1fc9936: pop    rbx
    0x1fc9937: pop    r14
    0x1fc9939: pop    r15
    0x1fc993b: ret
    */
    throw "TODO: reconstruct 0x1fc98e0";
}
// XP2 pending 0x1fcaa00
bool GameCore::AI::BoostSupportFunctions::HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcaa00: push   rbp
    0x1fcaa01: push   r15
    0x1fcaa03: push   r14
    0x1fcaa05: push   r12
    0x1fcaa07: push   rbx
    0x1fcaa08: sub    rsp,0x10
    0x1fcaa0c: mov    rbx,rdx
    0x1fcaa0f: mov    rdi,rbx
    0x1fcaa12: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaa17: mov    rdi,rax
    0x1fcaa1a: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fcaa1f: mov    r14b,0x1
    0x1fcaa22: test   eax,eax
    0x1fcaa24: je     1fcab08
    0x1fcaa2a: mov    edi,0x6f961899
    0x1fcaa2f: call   1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    0x1fcaa34: mov    ebp,eax
    0x1fcaa36: cmp    ebp,0xffffffff
    0x1fcaa39: je     1fcab05
    0x1fcaa3f: mov    rdi,rbx
    0x1fcaa42: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fcaa47: mov    rdi,rax
    0x1fcaa4a: mov    esi,ebp
    0x1fcaa4c: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x1fcaa51: test   eax,eax
    0x1fcaa53: jg     1fcab08
    0x1fcaa59: mov    rdi,rbx
    0x1fcaa5c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaa61: mov    rdi,rax
    0x1fcaa64: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcaa69: mov    QWORD PTR [rsp+0x8],rax
    0x1fcaa6e: mov    rdi,rbx
    0x1fcaa71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaa76: mov    rdi,rax
    0x1fcaa79: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaa7e: mov    QWORD PTR [rsp],rax
    0x1fcaa82: lea    rdi,[rsp+0x8]
    0x1fcaa87: mov    rsi,rsp
    0x1fcaa8a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcaa8f: test   al,al
    0x1fcaa91: je     1fcab05
    0x1fcaa93: lea    r15,[rsp+0x8]
    0x1fcaa98: mov    r12,rsp
    0x1fcaa9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcaaa0: mov    rdi,r15
    0x1fcaaa3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcaaa8: mov    rdi,rax
    0x1fcaaab: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcaab0: mov    rdi,rax
    0x1fcaab3: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fcaab8: cmp    eax,ebp
    0x1fcaaba: je     1fcab08
    0x1fcaabc: mov    rdi,r15
    0x1fcaabf: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcaac4: mov    rdi,rax
    0x1fcaac7: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcaacc: mov    rdi,rax
    0x1fcaacf: mov    esi,ebp
    0x1fcaad1: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fcaad6: test   al,al
    0x1fcaad8: jne    1fcab08
    0x1fcaada: mov    rdi,r15
    0x1fcaadd: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcaae2: mov    rdi,rbx
    0x1fcaae5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaaea: mov    rdi,rax
    0x1fcaaed: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaaf2: mov    QWORD PTR [rsp],rax
    0x1fcaaf6: mov    rdi,r15
    0x1fcaaf9: mov    rsi,r12
    0x1fcaafc: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcab01: test   al,al
    0x1fcab03: jne    1fcaaa0
    0x1fcab05: xor    r14d,r14d
    0x1fcab08: mov    eax,r14d
    0x1fcab0b: add    rsp,0x10
    0x1fcab0f: pop    rbx
    0x1fcab10: pop    r12
    0x1fcab12: pop    r14
    0x1fcab14: pop    r15
    0x1fcab16: pop    rbp
    0x1fcab17: ret
    */
    throw "TODO: reconstruct 0x1fcaa00";
}
// XP2 pending 0x1fcab20
bool GameCore::AI::BoostSupportFunctions::HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcab20: push   rbp
    0x1fcab21: push   rbx
    0x1fcab22: push   rax
    0x1fcab23: mov    rbx,rdx
    0x1fcab26: mov    rdi,rbx
    0x1fcab29: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x1fcab2e: mov    rdi,rax
    0x1fcab31: call   1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x1fcab36: mov    ebp,eax
    0x1fcab38: mov    rdi,rbx
    0x1fcab3b: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x1fcab40: mov    rdi,rax
    0x1fcab43: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x1fcab48: cmp    ebp,eax
    0x1fcab4a: setl   al
    0x1fcab4d: add    rsp,0x8
    0x1fcab51: pop    rbx
    0x1fcab52: pop    rbp
    0x1fcab53: ret
    */
    throw "TODO: reconstruct 0x1fcab20";
}
// XP2 pending 0x1fcab60
bool GameCore::AI::BoostSupportFunctions::HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcab60: push   rbp
    0x1fcab61: push   r15
    0x1fcab63: push   r14
    0x1fcab65: push   r13
    0x1fcab67: push   r12
    0x1fcab69: push   rbx
    0x1fcab6a: sub    rsp,0x18
    0x1fcab6e: mov    r14,rdx
    0x1fcab71: mov    rbx,rsi
    0x1fcab74: mov    rdi,r14
    0x1fcab77: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcab7c: mov    rdi,rax
    0x1fcab7f: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fcab84: test   eax,eax
    0x1fcab86: je     1fcacce
    0x1fcab8c: mov    rdi,rbx
    0x1fcab8f: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fcab94: mov    rdi,rax
    0x1fcab97: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fcab9c: mov    ebx,eax
    0x1fcab9e: mov    rdi,r14
    0x1fcaba1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fcaba6: mov    rdi,rax
    0x1fcaba9: mov    esi,ebx
    0x1fcabab: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x1fcabb0: mov    r15d,eax
    0x1fcabb3: mov    rdi,r14
    0x1fcabb6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcabbb: mov    rdi,rax
    0x1fcabbe: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcabc3: mov    QWORD PTR [rsp+0x10],rax
    0x1fcabc8: mov    rdi,r14
    0x1fcabcb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcabd0: mov    rdi,rax
    0x1fcabd3: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcabd8: mov    QWORD PTR [rsp+0x8],rax
    0x1fcabdd: lea    rdi,[rsp+0x10]
    0x1fcabe2: lea    rsi,[rsp+0x8]
    0x1fcabe7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcabec: xor    r13d,r13d
    0x1fcabef: test   al,al
    0x1fcabf1: je     1fcacbd
    0x1fcabf7: lea    rbp,[rsp+0x10]
    0x1fcabfc: lea    r12,[rsp+0x8]
    0x1fcac01: jmp    1fcac50
    0x1fcac03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fcac10: test   r13b,0x1
    0x1fcac14: jne    1fcac91
    0x1fcac16: mov    rdi,rbp
    0x1fcac19: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcac1e: mov    rdi,rax
    0x1fcac21: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcac26: mov    DWORD PTR [rsp],0x0
    0x1fcac2d: xor    edx,edx
    0x1fcac2f: xor    ecx,ecx
    0x1fcac31: xor    r8d,r8d
    0x1fcac34: xor    r9d,r9d
    0x1fcac37: mov    rdi,rax
    0x1fcac3a: mov    esi,ebx
    0x1fcac3c: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fcac41: mov    cl,0x1
    0x1fcac43: test   al,al
    0x1fcac45: jne    1fcac4a
    0x1fcac47: mov    ecx,r13d
    0x1fcac4a: mov    r13d,ecx
    0x1fcac4d: jmp    1fcac91
    0x1fcac4f: nop
    0x1fcac50: mov    rdi,rbp
    0x1fcac53: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcac58: mov    rdi,rax
    0x1fcac5b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcac60: mov    rdi,rax
    0x1fcac63: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fcac68: cmp    eax,ebx
    0x1fcac6a: je     1fcac8a
    0x1fcac6c: mov    rdi,rbp
    0x1fcac6f: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcac74: mov    rdi,rax
    0x1fcac77: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcac7c: mov    rdi,rax
    0x1fcac7f: mov    esi,ebx
    0x1fcac81: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fcac86: test   al,al
    0x1fcac88: je     1fcac10
    0x1fcac8a: add    r15d,0x1
    0x1fcac8e: mov    r13b,0x1
    0x1fcac91: mov    rdi,rbp
    0x1fcac94: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcac99: mov    rdi,r14
    0x1fcac9c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaca1: mov    rdi,rax
    0x1fcaca4: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaca9: mov    QWORD PTR [rsp+0x8],rax
    0x1fcacae: mov    rdi,rbp
    0x1fcacb1: mov    rsi,r12
    0x1fcacb4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcacb9: test   al,al
    0x1fcacbb: jne    1fcac50
    0x1fcacbd: test   r13b,0x1
    0x1fcacc1: sete   cl
    0x1fcacc4: test   r15d,r15d
    0x1fcacc7: setg   al
    0x1fcacca: or     al,cl
    0x1fcaccc: jmp    1fcacd0
    0x1fcacce: mov    al,0x1
    0x1fcacd0: add    rsp,0x18
    0x1fcacd4: pop    rbx
    0x1fcacd5: pop    r12
    0x1fcacd7: pop    r13
    0x1fcacd9: pop    r14
    0x1fcacdb: pop    r15
    0x1fcacdd: pop    rbp
    0x1fcacde: ret
    */
    throw "TODO: reconstruct 0x1fcab60";
}
// XP2 pending 0x1fcace0
bool GameCore::AI::BoostSupportFunctions::HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcace0: push   rbp
    0x1fcace1: push   r15
    0x1fcace3: push   r14
    0x1fcace5: push   r13
    0x1fcace7: push   r12
    0x1fcace9: push   rbx
    0x1fcacea: sub    rsp,0x28
    0x1fcacee: mov    r15,rdx
    0x1fcacf1: mov    rbx,rsi
    0x1fcacf4: mov    rdi,r15
    0x1fcacf7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcacfc: mov    rdi,rax
    0x1fcacff: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x1fcad04: test   eax,eax
    0x1fcad06: je     1fcad33
    0x1fcad08: mov    rdi,rbx
    0x1fcad0b: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fcad10: mov    rdi,rax
    0x1fcad13: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fcad18: mov    r12d,eax
    0x1fcad1b: mov    rdi,rbx
    0x1fcad1e: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x1fcad23: test   eax,eax
    0x1fcad25: jle    1fcad3a
    0x1fcad27: mov    rdi,rbx
    0x1fcad2a: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x1fcad2f: mov    ebp,eax
    0x1fcad31: jmp    1fcad3f
    0x1fcad33: mov    al,0x1
    0x1fcad35: jmp    1fcae73
    0x1fcad3a: mov    ebp,0x1
    0x1fcad3f: mov    rdi,r15
    0x1fcad42: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x1fcad47: mov    rdi,rax
    0x1fcad4a: mov    esi,r12d
    0x1fcad4d: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x1fcad52: mov    ebx,eax
    0x1fcad54: mov    rdi,r15
    0x1fcad57: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcad5c: mov    rdi,rax
    0x1fcad5f: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcad64: mov    QWORD PTR [rsp+0x20],rax
    0x1fcad69: mov    rdi,r15
    0x1fcad6c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcad71: mov    rdi,rax
    0x1fcad74: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcad79: mov    QWORD PTR [rsp+0x10],rax
    0x1fcad7e: lea    rdi,[rsp+0x20]
    0x1fcad83: lea    rsi,[rsp+0x10]
    0x1fcad88: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcad8d: test   al,al
    0x1fcad8f: mov    DWORD PTR [rsp+0x1c],ebp
    0x1fcad93: je     1fcae60
    0x1fcad99: xor    r14d,r14d
    0x1fcad9c: lea    rbp,[rsp+0x20]
    0x1fcada1: lea    r13,[rsp+0x10]
    0x1fcada6: jmp    1fcadf0
    0x1fcada8: nop    DWORD PTR [rax+rax*1+0x0]
    0x1fcadb0: test   r14b,0x1
    0x1fcadb4: jne    1fcae32
    0x1fcadb6: mov    rdi,rbp
    0x1fcadb9: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcadbe: mov    rdi,rax
    0x1fcadc1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcadc6: mov    DWORD PTR [rsp],0x0
    0x1fcadcd: xor    edx,edx
    0x1fcadcf: xor    ecx,ecx
    0x1fcadd1: xor    r8d,r8d
    0x1fcadd4: xor    r9d,r9d
    0x1fcadd7: mov    rdi,rax
    0x1fcadda: mov    esi,r12d
    0x1fcaddd: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x1fcade2: mov    cl,0x1
    0x1fcade4: test   al,al
    0x1fcade6: jne    1fcadeb
    0x1fcade8: mov    ecx,r14d
    0x1fcadeb: mov    r14d,ecx
    0x1fcadee: jmp    1fcae32
    0x1fcadf0: mov    rdi,rbp
    0x1fcadf3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcadf8: mov    rdi,rax
    0x1fcadfb: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcae00: mov    rdi,rax
    0x1fcae03: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x1fcae08: cmp    eax,r12d
    0x1fcae0b: je     1fcae2c
    0x1fcae0d: mov    rdi,rbp
    0x1fcae10: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcae15: mov    rdi,rax
    0x1fcae18: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x1fcae1d: mov    rdi,rax
    0x1fcae20: mov    esi,r12d
    0x1fcae23: call   1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x1fcae28: test   al,al
    0x1fcae2a: je     1fcadb0
    0x1fcae2c: add    ebx,0x1
    0x1fcae2f: mov    r14b,0x1
    0x1fcae32: mov    rdi,rbp
    0x1fcae35: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcae3a: mov    rdi,r15
    0x1fcae3d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcae42: mov    rdi,rax
    0x1fcae45: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcae4a: mov    QWORD PTR [rsp+0x10],rax
    0x1fcae4f: mov    rdi,rbp
    0x1fcae52: mov    rsi,r13
    0x1fcae55: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcae5a: test   al,al
    0x1fcae5c: jne    1fcadf0
    0x1fcae5e: jmp    1fcae63
    0x1fcae60: xor    r14d,r14d
    0x1fcae63: test   r14b,0x1
    0x1fcae67: sete   cl
    0x1fcae6a: cmp    ebx,DWORD PTR [rsp+0x1c]
    0x1fcae6e: setge  al
    0x1fcae71: or     al,cl
    0x1fcae73: add    rsp,0x28
    0x1fcae77: pop    rbx
    0x1fcae78: pop    r12
    0x1fcae7a: pop    r13
    0x1fcae7c: pop    r14
    0x1fcae7e: pop    r15
    0x1fcae80: pop    rbp
    0x1fcae81: ret
    */
    throw "TODO: reconstruct 0x1fcace0";
}
// XP2 pending 0x1fcae90
bool GameCore::AI::BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcae90: push   r14
    0x1fcae92: push   rbx
    0x1fcae93: push   rax
    0x1fcae94: mov    r14,rdx
    0x1fcae97: mov    rbx,rsi
    0x1fcae9a: mov    rdi,rbx
    0x1fcae9d: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fcaea2: test   rax,rax
    0x1fcaea5: je     1fcaecf
    0x1fcaea7: mov    rdi,rbx
    0x1fcaeaa: call   1ea42c0 <GameCore::Definition::Boost::GetBuildingReference() const@plt>
    0x1fcaeaf: mov    rdi,rax
    0x1fcaeb2: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x1fcaeb7: mov    ebx,eax
    0x1fcaeb9: mov    rdi,r14
    0x1fcaebc: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x1fcaec1: mov    rdi,rax
    0x1fcaec4: mov    esi,ebx
    0x1fcaec6: call   1eff7a0 <GameCore::Player::Techs::HasTechFor(GameCore::BuildingTypes) const@plt>
    0x1fcaecb: xor    al,0x1
    0x1fcaecd: jmp    1fcaed1
    0x1fcaecf: mov    al,0x1
    0x1fcaed1: add    rsp,0x8
    0x1fcaed5: pop    rbx
    0x1fcaed6: pop    r14
    0x1fcaed8: ret
    */
    throw "TODO: reconstruct 0x1fcae90";
}
// XP2 pending 0x1fcaee0
bool GameCore::AI::BoostSupportFunctions::CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcaee0: push   rbp
    0x1fcaee1: push   r15
    0x1fcaee3: push   r14
    0x1fcaee5: push   rbx
    0x1fcaee6: sub    rsp,0x18
    0x1fcaeea: mov    rbx,rdx
    0x1fcaeed: mov    rdi,rsi
    0x1fcaef0: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x1fcaef5: mov    rdi,rax
    0x1fcaef8: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x1fcaefd: mov    ebp,eax
    0x1fcaeff: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x1fcaf04: mov    rdi,rax
    0x1fcaf07: mov    esi,ebp
    0x1fcaf09: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x1fcaf0e: mov    rdi,rax
    0x1fcaf11: call   1f32ae0 <GameCore::Definition::Unit::GetDomain() const@plt>
    0x1fcaf16: lea    rsi,[rip+0xe2fdf2]        # 2dfad0f <_fini+0xd3b>
    0x1fcaf1d: mov    rdi,rax
    0x1fcaf20: call   1fb52f0 <strcmp@plt>
    0x1fcaf25: mov    r14b,0x1
    0x1fcaf28: test   eax,eax
    0x1fcaf2a: jne    1fcafd0
    0x1fcaf30: mov    rdi,rbx
    0x1fcaf33: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaf38: mov    rdi,rax
    0x1fcaf3b: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcaf40: mov    QWORD PTR [rsp+0x10],rax
    0x1fcaf45: mov    rdi,rbx
    0x1fcaf48: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcaf4d: mov    rdi,rax
    0x1fcaf50: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcaf55: mov    QWORD PTR [rsp+0x8],rax
    0x1fcaf5a: lea    rdi,[rsp+0x10]
    0x1fcaf5f: lea    rsi,[rsp+0x8]
    0x1fcaf64: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcaf69: test   al,al
    0x1fcaf6b: je     1fcafcd
    0x1fcaf6d: lea    rbp,[rsp+0x10]
    0x1fcaf72: lea    r15,[rsp+0x8]
    0x1fcaf77: nop    WORD PTR [rax+rax*1+0x0]
    0x1fcaf80: mov    rdi,rbp
    0x1fcaf83: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcaf88: mov    rdi,rax
    0x1fcaf8b: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x1fcaf90: mov    esi,0xffffffff
    0x1fcaf95: mov    rdi,rax
    0x1fcaf98: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x1fcaf9d: test   al,al
    0x1fcaf9f: jne    1fcafd0
    0x1fcafa1: mov    rdi,rbp
    0x1fcafa4: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcafa9: mov    rdi,rbx
    0x1fcafac: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcafb1: mov    rdi,rax
    0x1fcafb4: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcafb9: mov    QWORD PTR [rsp+0x8],rax
    0x1fcafbe: mov    rdi,rbp
    0x1fcafc1: mov    rsi,r15
    0x1fcafc4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcafc9: test   al,al
    0x1fcafcb: jne    1fcaf80
    0x1fcafcd: xor    r14d,r14d
    0x1fcafd0: mov    eax,r14d
    0x1fcafd3: add    rsp,0x18
    0x1fcafd7: pop    rbx
    0x1fcafd8: pop    r14
    0x1fcafda: pop    r15
    0x1fcafdc: pop    rbp
    0x1fcafdd: ret
    */
    throw "TODO: reconstruct 0x1fcaee0";
}
// XP2 pending 0x1fcafe0
bool GameCore::AI::BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcafe0: push   rax
    0x1fcafe1: mov    rdi,rdx
    0x1fcafe4: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x1fcafe9: mov    rdi,rax
    0x1fcafec: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x1fcaff1: mov    rdi,rax
    0x1fcaff4: call   1e731e0 <GameCore::AI::CivKnowledge::NumKnownCamps() const@plt>
    0x1fcaff9: test   eax,eax
    0x1fcaffb: sete   al
    0x1fcaffe: pop    rcx
    0x1fcafff: ret
    */
    throw "TODO: reconstruct 0x1fcafe0";
}
// XP2 pending 0x1fcb000
bool GameCore::AI::BoostSupportFunctions::NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcb000: push   rbp
    0x1fcb001: push   r15
    0x1fcb003: push   r14
    0x1fcb005: push   r13
    0x1fcb007: push   r12
    0x1fcb009: push   rbx
    0x1fcb00a: sub    rsp,0x18
    0x1fcb00e: mov    rbx,rdx
    0x1fcb011: mov    r14,rsi
    0x1fcb014: mov    rdi,r14
    0x1fcb017: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fcb01c: mov    rdi,rax
    0x1fcb01f: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fcb024: mov    r15d,eax
    0x1fcb027: mov    QWORD PTR [rsp+0x10],rbx
    0x1fcb02c: mov    rdi,rbx
    0x1fcb02f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcb034: mov    r12,rax
    0x1fcb037: mov    rdi,r12
    0x1fcb03a: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcb03f: mov    QWORD PTR [rsp+0x8],rax
    0x1fcb044: mov    rdi,r12
    0x1fcb047: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb04c: mov    QWORD PTR [rsp],rax
    0x1fcb050: lea    rdi,[rsp+0x8]
    0x1fcb055: mov    rsi,rsp
    0x1fcb058: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb05d: test   al,al
    0x1fcb05f: je     1fcb0fc
    0x1fcb065: lea    rbp,[rsp+0x8]
    0x1fcb06a: nop    WORD PTR [rax+rax*1+0x0]
    0x1fcb070: mov    rdi,rbp
    0x1fcb073: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcb078: mov    rdi,rax
    0x1fcb07b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fcb080: mov    rbx,rax
    0x1fcb083: mov    rdi,r14
    0x1fcb086: call   1f98310 <GameCore::Definition::Boost::IsRequiresResource() const@plt>
    0x1fcb08b: movzx  ecx,al
    0x1fcb08e: mov    edx,0xffffffff
    0x1fcb093: mov    rdi,rbx
    0x1fcb096: mov    esi,r15d
    0x1fcb099: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x1fcb09e: mov    r13,rax
    0x1fcb0a1: test   r13,r13
    0x1fcb0a4: je     1fcb0d5
    0x1fcb0a6: mov    rdi,r14
    0x1fcb0a9: call   1f98310 <GameCore::Definition::Boost::IsRequiresResource() const@plt>
    0x1fcb0ae: test   al,al
    0x1fcb0b0: je     1fcb100
    0x1fcb0b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x1fcb0b7: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x1fcb0bc: mov    rbx,rax
    0x1fcb0bf: mov    rdi,r13
    0x1fcb0c2: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x1fcb0c7: mov    rdi,rbx
    0x1fcb0ca: mov    esi,eax
    0x1fcb0cc: call   1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    0x1fcb0d1: test   al,al
    0x1fcb0d3: jne    1fcb100
    0x1fcb0d5: mov    rdi,rbp
    0x1fcb0d8: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcb0dd: mov    rdi,r12
    0x1fcb0e0: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb0e5: mov    QWORD PTR [rsp],rax
    0x1fcb0e9: mov    rdi,rbp
    0x1fcb0ec: mov    rsi,rsp
    0x1fcb0ef: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb0f4: test   al,al
    0x1fcb0f6: jne    1fcb070
    0x1fcb0fc: mov    al,0x1
    0x1fcb0fe: jmp    1fcb102
    0x1fcb100: xor    eax,eax
    0x1fcb102: add    rsp,0x18
    0x1fcb106: pop    rbx
    0x1fcb107: pop    r12
    0x1fcb109: pop    r13
    0x1fcb10b: pop    r14
    0x1fcb10d: pop    r15
    0x1fcb10f: pop    rbp
    0x1fcb110: ret
    */
    throw "TODO: reconstruct 0x1fcb000";
}
// XP2 pending 0x1fcb120
bool GameCore::AI::BoostSupportFunctions::NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x1fcb120: push   rbp
    0x1fcb121: push   r15
    0x1fcb123: push   r14
    0x1fcb125: push   r12
    0x1fcb127: push   rbx
    0x1fcb128: sub    rsp,0x10
    0x1fcb12c: mov    rbx,rdx
    0x1fcb12f: mov    rbp,rsi
    0x1fcb132: mov    rdi,rbp
    0x1fcb135: call   1e73310 <GameCore::Definition::Boost::GetResourceReference() const@plt>
    0x1fcb13a: mov    rdi,rax
    0x1fcb13d: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x1fcb142: mov    r14d,eax
    0x1fcb145: mov    rdi,rbp
    0x1fcb148: call   1e3f2c0 <GameCore::Definition::Boost::GetImprovementReference() const@plt>
    0x1fcb14d: mov    rdi,rax
    0x1fcb150: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x1fcb155: mov    r15d,eax
    0x1fcb158: mov    rdi,rbx
    0x1fcb15b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fcb160: mov    rbx,rax
    0x1fcb163: mov    rdi,rbx
    0x1fcb166: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x1fcb16b: mov    QWORD PTR [rsp+0x8],rax
    0x1fcb170: mov    rdi,rbx
    0x1fcb173: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb178: mov    QWORD PTR [rsp],rax
    0x1fcb17c: lea    rdi,[rsp+0x8]
    0x1fcb181: mov    rsi,rsp
    0x1fcb184: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb189: test   al,al
    0x1fcb18b: je     1fcb1e8
    0x1fcb18d: lea    rbp,[rsp+0x8]
    0x1fcb192: mov    r12,rsp
    0x1fcb195: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x1fcb1a0: mov    rdi,rbp
    0x1fcb1a3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x1fcb1a8: mov    rdi,rax
    0x1fcb1ab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fcb1b0: xor    ecx,ecx
    0x1fcb1b2: mov    rdi,rax
    0x1fcb1b5: mov    esi,r15d
    0x1fcb1b8: mov    edx,r14d
    0x1fcb1bb: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x1fcb1c0: test   rax,rax
    0x1fcb1c3: jne    1fcb1ec
    0x1fcb1c5: mov    rdi,rbp
    0x1fcb1c8: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x1fcb1cd: mov    rdi,rbx
    0x1fcb1d0: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x1fcb1d5: mov    QWORD PTR [rsp],rax
    0x1fcb1d9: mov    rdi,rbp
    0x1fcb1dc: mov    rsi,r12
    0x1fcb1df: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fcb1e4: test   al,al
    0x1fcb1e6: jne    1fcb1a0
    0x1fcb1e8: mov    al,0x1
    0x1fcb1ea: jmp    1fcb1ee
    0x1fcb1ec: xor    eax,eax
    0x1fcb1ee: add    rsp,0x10
    0x1fcb1f2: pop    rbx
    0x1fcb1f3: pop    r12
    0x1fcb1f5: pop    r14
    0x1fcb1f7: pop    r15
    0x1fcb1f9: pop    rbp
    0x1fcb1fa: ret
    */
    throw "TODO: reconstruct 0x1fcb120";
}
#endif // XP2 scaffold
