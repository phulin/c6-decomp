
#if 0 // XP2 scaffold
// GameCore::City::Commands::WMDStrike
// XP2 pending 0x281fdb0
GameCore::City::Commands::WMDStrike::~WMDStrike() {
    /* XP2 assembly
    0x281fdb0: push   rbx
    0x281fdb1: mov    rbx,rdi
    0x281fdb4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281fdb9: mov    rdi,rbx
    0x281fdbc: pop    rbx
    0x281fdbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281fdb0";
}
// XP2 pending 0x281f180
void GameCore::City::Commands::WMDStrike::Register() {
    /* XP2 assembly
    0x281f180: push   r14
    0x281f182: push   rbx
    0x281f183: push   rax
    0x281f184: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x281f189: mov    rbx,rax
    0x281f18c: mov    rax,QWORD PTR [rbx]
    0x281f18f: mov    r14,QWORD PTR [rax+0xb0]
    0x281f196: call   1e78390 <GameCore::City::Commands::WMDStrike::Create()@plt>
    0x281f19b: mov    rdi,rbx
    0x281f19e: mov    rsi,rax
    0x281f1a1: mov    rax,r14
    0x281f1a4: add    rsp,0x8
    0x281f1a8: pop    rbx
    0x281f1a9: pop    r14
    0x281f1ab: jmp    rax
    */
    throw "TODO: reconstruct 0x281f180";
}
// XP2 pending 0x281f1b0
GameCore::City::Commands::WMDStrike * GameCore::City::Commands::WMDStrike::Create() {
    /* XP2 assembly
    0x281f1b0: push   rbx
    0x281f1b1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281f1b6: lea    rdx,[rip+0x6f9507]        # 2f186c4 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0x54>
    0x281f1bd: mov    edi,0x10
    0x281f1c2: mov    ecx,0x23
    0x281f1c7: mov    r8d,0x33
    0x281f1cd: xor    r9d,r9d
    0x281f1d0: mov    esi,eax
    0x281f1d2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281f1d7: mov    rbx,rax
    0x281f1da: mov    rdi,rbx
    0x281f1dd: call   1fafd20 <GameCore::City::Commands::WMDStrike::WMDStrike()@plt>
    0x281f1e2: mov    rax,rbx
    0x281f1e5: pop    rbx
    0x281f1e6: ret
    */
    throw "TODO: reconstruct 0x281f1b0";
}
// XP2 pending 0x281f1f0
GameCore::City::Commands::WMDStrike::WMDStrike() {
    /* XP2 assembly
    0x281f1f0: push   rbx
    0x281f1f1: mov    rbx,rdi
    0x281f1f4: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281f1f9: mov    rax,QWORD PTR [rip+0x1300d78]        # 3b1ff78 <vtable for GameCore::City::Commands::WMDStrike+0x65e18>
    0x281f200: add    rax,0x10
    0x281f204: mov    QWORD PTR [rbx],rax
    0x281f207: mov    DWORD PTR [rbx+0xc],0x28a1a8d9
    0x281f20e: pop    rbx
    0x281f20f: ret
    */
    throw "TODO: reconstruct 0x281f1f0";
}
// XP2 pending 0x281f3d0
bool GameCore::City::Commands::WMDStrike::CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x281f3d0: push   rbp
    0x281f3d1: push   r15
    0x281f3d3: push   r14
    0x281f3d5: push   r13
    0x281f3d7: push   r12
    0x281f3d9: push   rbx
    0x281f3da: sub    rsp,0x1e8
    0x281f3e1: mov    r14,r9
    0x281f3e4: mov    r12d,r8d
    0x281f3e7: mov    rbx,rsi
    0x281f3ea: mov    rax,QWORD PTR [rdi]
    0x281f3ed: mov    rsi,QWORD PTR [rcx+0x8]
    0x281f3f1: call   QWORD PTR [rax+0x48]
    0x281f3f4: mov    rbp,rax
    0x281f3f7: xor    r15d,r15d
    0x281f3fa: test   rbx,rbx
    0x281f3fd: je     281f492
    0x281f403: test   rbp,rbp
    0x281f406: je     281f492
    0x281f40c: mov    rdi,rbx
    0x281f40f: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x281f414: mov    r15d,eax
    0x281f417: cmp    r15d,0xffffffff
    0x281f41b: je     281f48f
    0x281f41d: mov    QWORD PTR [rsp+0x58],r14
    0x281f422: lea    rsi,[rbp+0xc]
    0x281f426: lea    rbx,[rsp+0x50]
    0x281f42b: mov    rdi,rbx
    0x281f42e: call   1e4bd20 <GameCore::SharedParameters::Location0::AsLocation0() const@plt>
    0x281f433: mov    rsi,rbp
    0x281f436: add    rsi,0x14
    0x281f43a: lea    rdi,[rsp+0x40]
    0x281f43f: call   1f14640 <GameCore::SharedParameters::Location1::AsLocation1() const@plt>
    0x281f444: mov    ebp,DWORD PTR [rbp+0x1c]
    0x281f447: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x281f44c: mov    r14,rax
    0x281f44f: mov    edi,r15d
    0x281f452: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x281f457: mov    QWORD PTR [rsp+0x48],rax
    0x281f45c: mov    rax,QWORD PTR [r14]
    0x281f45f: mov    rdi,r14
    0x281f462: mov    rsi,rbx
    0x281f465: call   QWORD PTR [rax+0x78]
    0x281f468: mov    r13,rax
    0x281f46b: test   r13,r13
    0x281f46e: je     281f48f
    0x281f470: mov    DWORD PTR [rsp+0x3c],ebp
    0x281f474: mov    rdi,r13
    0x281f477: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x281f47c: mov    ebp,eax
    0x281f47e: cmp    ebp,0xffffffff
    0x281f481: je     281f48f
    0x281f483: mov    rdi,r13
    0x281f486: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x281f48b: test   al,al
    0x281f48d: je     281f4a7
    0x281f48f: xor    r15d,r15d
    0x281f492: mov    eax,r15d
    0x281f495: add    rsp,0x1e8
    0x281f49c: pop    rbx
    0x281f49d: pop    r12
    0x281f49f: pop    r13
    0x281f4a1: pop    r14
    0x281f4a3: pop    r15
    0x281f4a5: pop    rbp
    0x281f4a6: ret
    0x281f4a7: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x281f4ac: mov    rdi,rax
    0x281f4af: mov    esi,ebp
    0x281f4b1: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x281f4b6: test   rax,rax
    0x281f4b9: je     281f4c7
    0x281f4bb: mov    rdi,rax
    0x281f4be: call   1fb0060 <GameCore::Definition::Improvement::GetWeaponSlots() const@plt>
    0x281f4c3: test   eax,eax
    0x281f4c5: je     281f48f
    0x281f4c7: test   r12b,r12b
    0x281f4ca: je     281f4d1
    0x281f4cc: mov    r15b,0x1
    0x281f4cf: jmp    281f492
    0x281f4d1: mov    ebp,DWORD PTR [rsp+0x3c]
    0x281f4d5: cmp    ebp,0xffffffff
    0x281f4d8: je     281f48f
    0x281f4da: mov    edi,r15d
    0x281f4dd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x281f4e2: mov    rdi,rax
    0x281f4e5: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x281f4ea: mov    rdi,rax
    0x281f4ed: mov    esi,ebp
    0x281f4ef: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x281f4f4: test   eax,eax
    0x281f4f6: jle    281f5b9
    0x281f4fc: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x281f501: mov    rdi,rax
    0x281f504: mov    esi,ebp
    0x281f506: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x281f50b: mov    rbp,rax
    0x281f50e: mov    rdi,rbp
    0x281f511: call   1ed8690 <GameCore::Definition::WMD::GetICBMStrikeRange() const@plt>
    0x281f516: mov    r15d,eax
    0x281f519: mov    rdi,rbp
    0x281f51c: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x281f521: mov    r12d,eax
    0x281f524: lea    rdi,[rsp+0x40]
    0x281f529: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x281f52e: test   al,al
    0x281f530: mov    rbx,QWORD PTR [rsp+0x58]
    0x281f535: je     281f603
    0x281f53b: lea    rsi,[rsp+0x50]
    0x281f540: lea    rdx,[rsp+0x40]
    0x281f545: mov    rdi,r14
    0x281f548: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x281f54d: cmp    eax,r15d
    0x281f550: jg     281f48f
    0x281f556: cmp    eax,r12d
    0x281f559: jle    281f48f
    0x281f55f: lea    rsi,[rsp+0x40]
    0x281f564: mov    rdi,QWORD PTR [rsp+0x48]
    0x281f569: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x281f56e: test   al,al
    0x281f570: je     281f48f
    0x281f576: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x281f57b: mov    rbx,rax
    0x281f57e: mov    rdi,QWORD PTR [rsp+0x48]
    0x281f583: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x281f588: mov    ebp,eax
    0x281f58a: mov    rax,QWORD PTR [r14]
    0x281f58d: lea    rsi,[rsp+0x40]
    0x281f592: mov    rdi,r14
    0x281f595: call   QWORD PTR [rax+0x78]
    0x281f598: mov    rdi,rbx
    0x281f59b: mov    esi,ebp
    0x281f59d: mov    edx,DWORD PTR [rsp+0x3c]
    0x281f5a1: mov    rcx,rax
    0x281f5a4: call   1f1a300 <GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)@plt>
    0x281f5a9: mov    r15b,0x1
    0x281f5ac: test   al,al
    0x281f5ae: je     281f48f
    0x281f5b4: jmp    281f492
    0x281f5b9: mov    rbp,QWORD PTR [rsp+0x58]
    0x281f5be: test   rbp,rbp
    0x281f5c1: je     281f48f
    0x281f5c7: lea    rsi,[rip+0x6f91a4]        # 2f18772 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0x102>
    0x281f5ce: lea    rbx,[rsp+0xc0]
    0x281f5d6: mov    rdi,rbx
    0x281f5d9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x281f5de: mov    esi,0x87150719
    0x281f5e3: mov    rdi,rbp
    0x281f5e6: mov    rdx,rbx
    0x281f5e9: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x281f5ee: lea    rdi,[rsp+0xc0]
    0x281f5f6: call   1e2f960 <Localization::String::~String()@plt>
    0x281f5fb: xor    r15d,r15d
    0x281f5fe: jmp    281f492
    0x281f603: test   rbx,rbx
    0x281f606: je     281f48f
    0x281f60c: add    r12d,0x1
    0x281f610: lea    rbp,[rsp+0xc0]
    0x281f618: mov    rdi,rbp
    0x281f61b: call   1faf1c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::Vector()@plt>
    0x281f620: mov    QWORD PTR [rsp+0x60],rbp
    0x281f625: mov    QWORD PTR [rsp+0x68],r14
    0x281f62a: mov    DWORD PTR [rsp+0x70],r15d
    0x281f62f: mov    DWORD PTR [rsp+0x74],r12d
    0x281f634: lea    rax,[rsp+0x50]
    0x281f639: mov    QWORD PTR [rsp+0x78],rax
    0x281f63e: mov    rax,QWORD PTR [rsp+0x48]
    0x281f643: mov    QWORD PTR [rsp+0x80],rax
    0x281f64b: mov    eax,DWORD PTR [rsp+0x3c]
    0x281f64f: mov    DWORD PTR [rsp+0x88],eax
    0x281f656: movups xmm0,XMMWORD PTR [rsp+0x60]
    0x281f65b: movups xmm1,XMMWORD PTR [rsp+0x70]
    0x281f660: movups xmm2,XMMWORD PTR [rsp+0x80]
    0x281f668: movups XMMWORD PTR [rsp+0x20],xmm2
    0x281f66d: movups XMMWORD PTR [rsp+0x10],xmm1
    0x281f672: movups XMMWORD PTR [rsp],xmm0
    0x281f676: lea    rdi,[rsp+0x90]
    0x281f67e: call   281f760 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::City::Commands::WMDStrike::CanStart(GameCore::City::Instance const*, GameCore::District::Instance const*, GameCore::City::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0, void>(GameCore::City::Commands::WMDStrike::CanStart(GameCore::City::Instance const*, GameCore::District::Instance const*, GameCore::City::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0)>
    0x281f683: lea    rsi,[rsp+0x50]
    0x281f688: lea    rcx,[rsp+0x90]
    0x281f690: mov    rdi,r14
    0x281f693: mov    edx,r15d
    0x281f696: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x281f69b: lea    rdi,[rsp+0x90]
    0x281f6a3: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x281f6a8: lea    rdi,[rsp+0xc0]
    0x281f6b0: call   1e79940 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::size() const@plt>
    0x281f6b5: test   eax,eax
    0x281f6b7: je     281f703
    0x281f6b9: mov    rax,QWORD PTR [rbx]
    0x281f6bc: mov    r15,QWORD PTR [rax+0xf0]
    0x281f6c3: lea    r14,[rsp+0xc0]
    0x281f6cb: mov    rdi,r14
    0x281f6ce: call   1f79420 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::front()@plt>
    0x281f6d3: mov    rbp,rax
    0x281f6d6: mov    rdi,r14
    0x281f6d9: call   1e79940 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::size() const@plt>
    0x281f6de: mov    esi,0x7341ab55
    0x281f6e3: mov    rdi,rbx
    0x281f6e6: mov    rdx,rbp
    0x281f6e9: mov    ecx,eax
    0x281f6eb: call   r15
    0x281f6ee: lea    rdi,[rsp+0xc0]
    0x281f6f6: call   1e79940 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::size() const@plt>
    0x281f6fb: test   eax,eax
    0x281f6fd: setne  r15b
    0x281f701: jmp    281f706
    0x281f703: xor    r15d,r15d
    0x281f706: lea    rdi,[rsp+0xc0]
    0x281f70e: call   1e87760 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::~Vector()@plt>
    0x281f713: jmp    281f492
    0x281f718: mov    rbx,rax
    0x281f71b: lea    rdi,[rsp+0x90]
    0x281f723: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x281f728: jmp    281f745
    0x281f72a: mov    rbx,rax
    0x281f72d: lea    rdi,[rsp+0xc0]
    0x281f735: call   1e2f960 <Localization::String::~String()@plt>
    0x281f73a: mov    rdi,rbx
    0x281f73d: call   1f76d40 <_Unwind_Resume@plt>
    0x281f742: mov    rbx,rax
    0x281f745: lea    rdi,[rsp+0xc0]
    0x281f74d: call   1e87760 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::~Vector()@plt>
    0x281f752: mov    rdi,rbx
    0x281f755: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281f3d0";
}
// XP2 pending 0x281f7b0
void GameCore::City::Commands::WMDStrike::Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest) {
    /* XP2 assembly
    0x281f7b0: push   rbp
    0x281f7b1: push   r15
    0x281f7b3: push   r14
    0x281f7b5: push   r13
    0x281f7b7: push   r12
    0x281f7b9: push   rbx
    0x281f7ba: sub    rsp,0x18
    0x281f7be: mov    r14,rcx
    0x281f7c1: mov    r13,rsi
    0x281f7c4: mov    rbp,rdi
    0x281f7c7: mov    rax,QWORD PTR [rbp+0x0]
    0x281f7cb: mov    rsi,QWORD PTR [r14+0x8]
    0x281f7cf: call   QWORD PTR [rax+0x48]
    0x281f7d2: mov    rbx,rax
    0x281f7d5: test   r13,r13
    0x281f7d8: je     281f8af
    0x281f7de: test   rbx,rbx
    0x281f7e1: je     281f8af
    0x281f7e7: mov    rdi,r13
    0x281f7ea: call   1f031d0 <GameCore::City::Instance::EditDistrict()@plt>
    0x281f7ef: mov    QWORD PTR [rsp+0x10],rax
    0x281f7f4: lea    rsi,[rbx+0x14]
    0x281f7f8: lea    rdi,[rsp+0x8]
    0x281f7fd: call   1f14640 <GameCore::SharedParameters::Location1::AsLocation1() const@plt>
    0x281f802: mov    r12d,DWORD PTR [rbx+0x1c]
    0x281f806: add    rbx,0xc
    0x281f80a: mov    r15,rsp
    0x281f80d: mov    rdi,r15
    0x281f810: mov    rsi,rbx
    0x281f813: call   1e4bd20 <GameCore::SharedParameters::Location0::AsLocation0() const@plt>
    0x281f818: mov    rdi,r15
    0x281f81b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x281f820: test   al,al
    0x281f822: je     281f8af
    0x281f828: mov    r15,QWORD PTR [rsp+0x10]
    0x281f82d: lea    rdi,[rsp+0x8]
    0x281f832: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x281f837: test   al,al
    0x281f839: je     281f8af
    0x281f83b: cmp    r12d,0xffffffff
    0x281f83f: je     281f8af
    0x281f841: mov    rdi,rsp
    0x281f844: mov    rsi,rbx
    0x281f847: call   1e4bd20 <GameCore::SharedParameters::Location0::AsLocation0() const@plt>
    0x281f84c: lea    rdx,[rsp+0x8]
    0x281f851: mov    rbx,r15
    0x281f854: mov    rdi,rbx
    0x281f857: mov    rsi,rsp
    0x281f85a: mov    r15,rdx
    0x281f85d: mov    ecx,r12d
    0x281f860: call   1e38000 <GameCore::Combat::Manager::WMDStrikeInto(GameCore::District::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::WMDTypes)@plt>
    0x281f865: mov    rdi,rbp
    0x281f868: mov    rsi,r13
    0x281f86b: mov    rdx,rbx
    0x281f86e: mov    rcx,r14
    0x281f871: call   1f25540 <GameCore::City::Commands::BaseHandler::Start(GameCore::City::Instance*, GameCore::District::Instance*, GameCore::City::Commands::Command const&)@plt>
    0x281f876: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x281f87b: mov    rdi,rax
    0x281f87e: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x281f883: mov    rbp,rax
    0x281f886: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x281f88b: lea    rbp,[rbp+0x15a8]
    0x281f892: mov    rcx,QWORD PTR [rax]
    0x281f895: mov    rdi,rax
    0x281f898: mov    rsi,r15
    0x281f89b: call   QWORD PTR [rcx+0x78]
    0x281f89e: mov    rdi,rbp
    0x281f8a1: mov    rsi,r13
    0x281f8a4: mov    rdx,rax
    0x281f8a7: mov    ecx,r12d
    0x281f8aa: call   1f45c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)@plt>
    0x281f8af: add    rsp,0x18
    0x281f8b3: pop    rbx
    0x281f8b4: pop    r12
    0x281f8b6: pop    r13
    0x281f8b8: pop    r14
    0x281f8ba: pop    r15
    0x281f8bc: pop    rbp
    0x281f8bd: ret
    */
    throw "TODO: reconstruct 0x281f7b0";
}
// XP2 pending 0x281f8c0
GameCore::SharedParameters::InstanceRef GameCore::City::Commands::WMDStrike::MakeParameters() const {
    /* XP2 assembly
    0x281f8c0: push   rbp
    0x281f8c1: push   r14
    0x281f8c3: push   rbx
    0x281f8c4: mov    rbx,rdi
    0x281f8c7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281f8cc: mov    r14d,eax
    0x281f8cf: lea    rdx,[rip+0x6f8dee]        # 2f186c4 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0x54>
    0x281f8d6: mov    edi,0x20
    0x281f8db: mov    ecx,0x100
    0x281f8e0: mov    r8d,0x33
    0x281f8e6: xor    r9d,r9d
    0x281f8e9: mov    esi,r14d
    0x281f8ec: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281f8f1: mov    rbp,rax
    0x281f8f4: mov    rdi,rbp
    0x281f8f7: call   1e08f40 <GameCore::City::Commands::WMDStrike::ClassParameters::ClassParameters()@plt>
    0x281f8fc: xor    edx,edx
    0x281f8fe: mov    rdi,rbx
    0x281f901: mov    rsi,rbp
    0x281f904: call   1e0d590 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::City::Commands::WMDStrike::ClassParameters>(GameCore::City::Commands::WMDStrike::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::City::Commands::WMDStrike::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x281f909: mov    rax,rbx
    0x281f90c: pop    rbx
    0x281f90d: pop    r14
    0x281f90f: pop    rbp
    0x281f910: ret
    0x281f911: mov    rbx,rax
    0x281f914: lea    rdx,[rip+0x6f8da9]        # 2f186c4 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0x54>
    0x281f91b: mov    ecx,0x100
    0x281f920: mov    r8d,0x33
    0x281f926: xor    r9d,r9d
    0x281f929: mov    rdi,rbp
    0x281f92c: mov    esi,r14d
    0x281f92f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281f934: mov    rdi,rbx
    0x281f937: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281f8c0";
}
// XP2 pending 0x281fdd0
bool GameCore::City::Commands::WMDStrike::UpdatesEndTurnBlockingState() const {
    /* XP2 assembly
    0x281fdd0: xor    eax,eax
    0x281fdd2: ret
    */
    throw "TODO: reconstruct 0x281fdd0";
}
// XP2 pending 0x281fde0
GameCore::City::Commands::WMDStrike::ClassParameters * GameCore::City::Commands::WMDStrike::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281fde0: mov    rax,rsi
    0x281fde3: ret
    */
    throw "TODO: reconstruct 0x281fde0";
}
// XP2 pending 0x281fdf0
const GameCore::City::Commands::WMDStrike::ClassParameters * GameCore::City::Commands::WMDStrike::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281fdf0: mov    rax,rsi
    0x281fdf3: ret
    */
    throw "TODO: reconstruct 0x281fdf0";
}
// XP2 pending 0x281f940
void GameCore::City::Commands::WMDStrike::SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281f940: push   rbx
    0x281f941: mov    rbx,rsi
    0x281f944: mov    rax,QWORD PTR [rdi]
    0x281f947: mov    rsi,rdx
    0x281f94a: call   QWORD PTR [rax+0x40]
    0x281f94d: lea    rdi,[rax+0xc]
    0x281f951: mov    rsi,rbx
    0x281f954: pop    rbx
    0x281f955: jmp    1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x281f940";
}
// XP2 pending 0x281f960
bool GameCore::City::Commands::WMDStrike::MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x281f960: push   r15
    0x281f962: push   r14
    0x281f964: push   r12
    0x281f966: push   rbx
    0x281f967: sub    rsp,0x28
    0x281f96b: mov    r15,rsi
    0x281f96e: mov    r14,rdi
    0x281f971: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x281f976: mov    rcx,QWORD PTR [rax]
    0x281f979: mov    esi,0x28a1a8d9
    0x281f97e: mov    rdi,rax
    0x281f981: call   QWORD PTR [rcx+0x78]
    0x281f984: mov    rbx,rax
    0x281f987: test   rbx,rbx
    0x281f98a: je     281f9fe
    0x281f98c: mov    rdi,rbx
    0x281f98f: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x281f994: mov    DWORD PTR [r15],eax
    0x281f997: mov    rax,QWORD PTR [rbx]
    0x281f99a: mov    r12,rsp
    0x281f99d: mov    rdi,r12
    0x281f9a0: mov    rsi,rbx
    0x281f9a3: call   QWORD PTR [rax+0x30]
    0x281f9a6: mov    rax,QWORD PTR [rsp]
    0x281f9aa: mov    rcx,QWORD PTR [rsp+0x8]
    0x281f9af: xorps  xmm0,xmm0
    0x281f9b2: movaps XMMWORD PTR [rsp],xmm0
    0x281f9b6: mov    rdx,QWORD PTR [r15+0x8]
    0x281f9ba: mov    QWORD PTR [rsp+0x18],rdx
    0x281f9bf: mov    QWORD PTR [r15+0x8],rax
    0x281f9c3: mov    rax,QWORD PTR [r15+0x10]
    0x281f9c7: mov    QWORD PTR [rsp+0x20],rax
    0x281f9cc: mov    QWORD PTR [r15+0x10],rcx
    0x281f9d0: lea    rdi,[rsp+0x18]
    0x281f9d5: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281f9da: mov    rdi,r12
    0x281f9dd: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281f9e2: mov    DWORD PTR [r15+0x18],0x0
    0x281f9ea: mov    rax,QWORD PTR [rbx]
    0x281f9ed: mov    rdx,QWORD PTR [r15+0x8]
    0x281f9f1: mov    rdi,rbx
    0x281f9f4: mov    rsi,r14
    0x281f9f7: call   QWORD PTR [rax+0x58]
    0x281f9fa: mov    al,0x1
    0x281f9fc: jmp    281fa00
    0x281f9fe: xor    eax,eax
    0x281fa00: add    rsp,0x28
    0x281fa04: pop    rbx
    0x281fa05: pop    r12
    0x281fa07: pop    r14
    0x281fa09: pop    r15
    0x281fa0b: ret
    */
    throw "TODO: reconstruct 0x281f960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::WMDStrike::ClassParameters
// XP2 pending 0x281fd90
GameCore::City::Commands::WMDStrike::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281fd90: push   rbx
    0x281fd91: mov    rbx,rdi
    0x281fd94: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281fd99: mov    rdi,rbx
    0x281fd9c: pop    rbx
    0x281fd9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281fd90";
}
// XP2 pending 0x281fce0
GameCore::City::Commands::WMDStrike::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x281fce0: push   rbx
    0x281fce1: mov    rbx,rdi
    0x281fce4: lea    rdi,[rbx+0xc]
    0x281fce8: call   1faf990 <GameCore::SharedParameters::Location0::Location0()@plt>
    0x281fced: lea    rdi,[rbx+0x14]
    0x281fcf1: call   1f53960 <GameCore::SharedParameters::Location1::Location1()@plt>
    0x281fcf6: mov    rdi,rbx
    0x281fcf9: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x281fcfe: mov    rax,QWORD PTR [rip+0x12e705b]        # 3b06d60 <vtable for GameCore::City::Commands::WMDStrike::ClassParameters+0x4cb90>
    0x281fd05: add    rax,0x10
    0x281fd09: mov    QWORD PTR [rbx],rax
    0x281fd0c: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x281fd13: pop    rbx
    0x281fd14: ret
    */
    throw "TODO: reconstruct 0x281fce0";
}
// XP2 pending 0x281f270
bool GameCore::City::Commands::WMDStrike::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x281f270: push   r14
    0x281f272: push   rbx
    0x281f273: push   rax
    0x281f274: mov    rbx,rsi
    0x281f277: mov    r14,rdi
    0x281f27a: lea    rsi,[rsp+0x4]
    0x281f27f: mov    rdi,rbx
    0x281f282: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x281f287: lea    rsi,[r14+0x8]
    0x281f28b: mov    rdi,rbx
    0x281f28e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x281f293: lea    rsi,[r14+0x1c]
    0x281f297: mov    rdi,rbx
    0x281f29a: call   1e50800 <void Serialization::EnumFromStream<GameCore::WMDTypes>(Serialization::IStream&, GameCore::WMDTypes&)@plt>
    0x281f29f: lea    rsi,[r14+0xc]
    0x281f2a3: mov    rdi,rbx
    0x281f2a6: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x281f2ab: lea    rsi,[r14+0x14]
    0x281f2af: mov    rdi,rbx
    0x281f2b2: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x281f2b7: mov    al,0x1
    0x281f2b9: add    rsp,0x8
    0x281f2bd: pop    rbx
    0x281f2be: pop    r14
    0x281f2c0: ret
    */
    throw "TODO: reconstruct 0x281f270";
}
// XP2 pending 0x281f210
bool GameCore::City::Commands::WMDStrike::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x281f210: push   r14
    0x281f212: push   rbx
    0x281f213: push   rax
    0x281f214: mov    rbx,rsi
    0x281f217: mov    r14,rdi
    0x281f21a: lea    rsi,[rip+0x6f957f]        # 2f187a0 <GameCore::City::Commands::CurrentVersion>
    0x281f221: mov    rdi,rbx
    0x281f224: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x281f229: lea    rsi,[r14+0x8]
    0x281f22d: mov    rdi,rbx
    0x281f230: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x281f235: lea    rsi,[r14+0x1c]
    0x281f239: mov    rdi,rbx
    0x281f23c: call   1fa1a00 <void Serialization::EnumToStream<GameCore::WMDTypes>(Serialization::OStream&, GameCore::WMDTypes const&)@plt>
    0x281f241: lea    rsi,[r14+0xc]
    0x281f245: mov    rdi,rbx
    0x281f248: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x281f24d: lea    rsi,[r14+0x14]
    0x281f251: mov    rdi,rbx
    0x281f254: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x281f259: mov    al,0x1
    0x281f25b: add    rsp,0x8
    0x281f25f: pop    rbx
    0x281f260: pop    r14
    0x281f262: ret
    */
    throw "TODO: reconstruct 0x281f210";
}
// XP2 pending 0x281f2d0
bool GameCore::City::Commands::WMDStrike::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x281f2d0: push   rbp
    0x281f2d1: push   r15
    0x281f2d3: push   r14
    0x281f2d5: push   rbx
    0x281f2d6: push   rax
    0x281f2d7: mov    rbx,rsi
    0x281f2da: mov    r14,rdi
    0x281f2dd: lea    rcx,[r14+0xc]
    0x281f2e1: mov    esi,0x53777b05
    0x281f2e6: mov    edx,0x4a6c4a44
    0x281f2eb: mov    rdi,rbx
    0x281f2ee: call   1e9e9f0 <GameCore::SharedParameters::SingleLocation::Read(Data::TypedVariantMap const&, unsigned int, unsigned int, GameCore::PlotCoord*)@plt>
    0x281f2f3: mov    r15d,eax
    0x281f2f6: lea    rcx,[r14+0x14]
    0x281f2fa: mov    esi,0x24704b93
    0x281f2ff: mov    edx,0x3d6b7ad2
    0x281f304: mov    rdi,rbx
    0x281f307: call   1e9e9f0 <GameCore::SharedParameters::SingleLocation::Read(Data::TypedVariantMap const&, unsigned int, unsigned int, GameCore::PlotCoord*)@plt>
    0x281f30c: mov    ebp,eax
    0x281f30e: and    bpl,r15b
    0x281f311: mov    rax,QWORD PTR [rbx]
    0x281f314: mov    esi,0xa7c79e07
    0x281f319: mov    rdi,rbx
    0x281f31c: call   QWORD PTR [rax+0x60]
    0x281f31f: test   rax,rax
    0x281f322: je     281f332
    0x281f324: mov    rdi,rax
    0x281f327: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281f32c: mov    eax,DWORD PTR [rax]
    0x281f32e: mov    DWORD PTR [r14+0x1c],eax
    0x281f332: mov    eax,ebp
    0x281f334: add    rsp,0x8
    0x281f338: pop    rbx
    0x281f339: pop    r14
    0x281f33b: pop    r15
    0x281f33d: pop    rbp
    0x281f33e: ret
    */
    throw "TODO: reconstruct 0x281f2d0";
}
// XP2 pending 0x281f340
AutoVariableString GameCore::City::Commands::WMDStrike::ClassParameters::toString() const {
    /* XP2 assembly
    0x281f340: push   rbp
    0x281f341: push   r15
    0x281f343: push   r14
    0x281f345: push   rbx
    0x281f346: push   rax
    0x281f347: mov    rbx,rsi
    0x281f34a: mov    r14,rdi
    0x281f34d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281f352: mov    esi,0x80
    0x281f357: mov    rdi,r14
    0x281f35a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281f35f: mov    r15d,DWORD PTR [rbx+0x8]
    0x281f363: mov    edi,DWORD PTR [rbx+0x1c]
    0x281f366: call   1f45850 <GameCore::Types::GetName(GameCore::WMDTypes)@plt>
    0x281f36b: mov    rcx,rax
    0x281f36e: mov    r8d,DWORD PTR [rbx+0x1c]
    0x281f372: mov    r9d,DWORD PTR [rbx+0xc]
    0x281f376: mov    r10d,DWORD PTR [rbx+0x10]
    0x281f37a: mov    ebp,DWORD PTR [rbx+0x14]
    0x281f37d: mov    ebx,DWORD PTR [rbx+0x18]
    0x281f380: sub    rsp,0x8
    0x281f384: lea    rsi,[rip+0x6f939a]        # 2f18725 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0xb5>
    0x281f38b: mov    eax,0x0
    0x281f390: mov    rdi,r14
    0x281f393: mov    edx,r15d
    0x281f396: push   rbx
    0x281f397: push   rbp
    0x281f398: push   r10
    0x281f39a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281f39f: add    rsp,0x20
    0x281f3a3: mov    rax,r14
    0x281f3a6: add    rsp,0x8
    0x281f3aa: pop    rbx
    0x281f3ab: pop    r14
    0x281f3ad: pop    r15
    0x281f3af: pop    rbp
    0x281f3b0: ret
    0x281f3b1: mov    rbx,rax
    0x281f3b4: mov    rdi,r14
    0x281f3b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281f3bc: mov    rdi,rbx
    0x281f3bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281f340";
}
#endif // XP2 scaffold
