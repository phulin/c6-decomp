
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroRestoreUnitMoves
// XP2 pending 0x2d89d80
GameCore::Unit::Commands::HeroRestoreUnitMoves::~HeroRestoreUnitMoves() {
    /* XP2 assembly
    0x2d89d80: push   rbx
    0x2d89d81: mov    rbx,rdi
    0x2d89d84: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d89d89: mov    rdi,rbx
    0x2d89d8c: pop    rbx
    0x2d89d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d89d80";
}
// XP2 pending 0x2d893e0
void GameCore::Unit::Commands::HeroRestoreUnitMoves::Register() {
    /* XP2 assembly
    0x2d893e0: push   r14
    0x2d893e2: push   rbx
    0x2d893e3: sub    rsp,0x68
    0x2d893e7: xorps  xmm0,xmm0
    0x2d893ea: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d893ef: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d893f4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d893f9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d893fe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d89403: movaps XMMWORD PTR [rsp],xmm0
    0x2d89407: mov    QWORD PTR [rsp+0x60],0x0
    0x2d89410: mov    rdi,rsp
    0x2d89413: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d89418: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8941d: mov    rbx,rax
    0x2d89420: mov    rax,QWORD PTR [rbx]
    0x2d89423: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8942a: call   1e9a2a0 <GameCore::Unit::Commands::HeroRestoreUnitMoves::Create()@plt>
    0x2d8942f: mov    rdi,rbx
    0x2d89432: mov    rsi,rax
    0x2d89435: call   r14
    0x2d89438: mov    rdi,rsp
    0x2d8943b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d89440: add    rsp,0x68
    0x2d89444: pop    rbx
    0x2d89445: pop    r14
    0x2d89447: ret
    0x2d89448: mov    rbx,rax
    0x2d8944b: mov    rdi,rsp
    0x2d8944e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d89453: mov    rdi,rbx
    0x2d89456: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d893e0";
}
// XP2 pending 0x2d89460
GameCore::Unit::Commands::HeroRestoreUnitMoves * GameCore::Unit::Commands::HeroRestoreUnitMoves::Create() {
    /* XP2 assembly
    0x2d89460: push   rbp
    0x2d89461: push   r14
    0x2d89463: push   rbx
    0x2d89464: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d89469: mov    ebp,eax
    0x2d8946b: lea    rdx,[rip+0x209abd]        # 2f92f2f <typeinfo name for GameCore::Unit::Commands::HeroResourceInspire+0x2f>
    0x2d89472: mov    edi,0x28
    0x2d89477: mov    ecx,0x23
    0x2d8947c: mov    r8d,0x33
    0x2d89482: xor    r9d,r9d
    0x2d89485: mov    esi,ebp
    0x2d89487: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8948c: mov    rbx,rax
    0x2d8948f: mov    rdi,rbx
    0x2d89492: call   1edd950 <GameCore::Unit::Commands::HeroRestoreUnitMoves::HeroRestoreUnitMoves()@plt>
    0x2d89497: mov    rax,rbx
    0x2d8949a: pop    rbx
    0x2d8949b: pop    r14
    0x2d8949d: pop    rbp
    0x2d8949e: ret
    0x2d8949f: mov    r14,rax
    0x2d894a2: lea    rdx,[rip+0x209a86]        # 2f92f2f <typeinfo name for GameCore::Unit::Commands::HeroResourceInspire+0x2f>
    0x2d894a9: mov    ecx,0x23
    0x2d894ae: mov    r8d,0x33
    0x2d894b4: xor    r9d,r9d
    0x2d894b7: mov    rdi,rbx
    0x2d894ba: mov    esi,ebp
    0x2d894bc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d894c1: mov    rdi,r14
    0x2d894c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89460";
}
// XP2 pending 0x2d894d0
GameCore::Unit::Commands::HeroRestoreUnitMoves::HeroRestoreUnitMoves() {
    /* XP2 assembly
    0x2d894d0: push   r14
    0x2d894d2: push   rbx
    0x2d894d3: push   rax
    0x2d894d4: mov    rbx,rdi
    0x2d894d7: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d894dc: mov    rax,QWORD PTR [rip+0xd8ebfd]        # 3b180e0 <vtable for GameCore::Unit::Commands::HeroRestoreUnitMoves+0x1b6b0>
    0x2d894e3: add    rax,0x10
    0x2d894e7: mov    QWORD PTR [rbx],rax
    0x2d894ea: mov    DWORD PTR [rbx+0x24],0x1
    0x2d894f1: mov    DWORD PTR [rbx+0xc],0x5fb835b2
    0x2d894f8: mov    DWORD PTR [rbx+0x14],0x0
    0x2d894ff: mov    WORD PTR [rbx+0x12],0x100
    0x2d89505: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d8950a: mov    esi,DWORD PTR [rbx+0xc]
    0x2d8950d: mov    rdi,rax
    0x2d89510: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d89515: test   rax,rax
    0x2d89518: je     2d89532
    0x2d8951a: mov    esi,0x9b2c6706
    0x2d8951f: mov    rdi,rax
    0x2d89522: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d89527: mov    rdi,rax
    0x2d8952a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d8952f: mov    DWORD PTR [rbx+0x24],eax
    0x2d89532: mov    rdi,rbx
    0x2d89535: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d8953a: add    rsp,0x8
    0x2d8953e: pop    rbx
    0x2d8953f: pop    r14
    0x2d89541: ret
    0x2d89542: mov    r14,rax
    0x2d89545: mov    rdi,rbx
    0x2d89548: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8954d: mov    rdi,r14
    0x2d89550: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d894d0";
}
// XP2 pending 0x2d89560
bool GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d89560: push   rbp
    0x2d89561: push   r15
    0x2d89563: push   r14
    0x2d89565: push   r13
    0x2d89567: push   r12
    0x2d89569: push   rbx
    0x2d8956a: sub    rsp,0xd8
    0x2d89571: mov    r15,r8
    0x2d89574: mov    r14d,ecx
    0x2d89577: mov    rbp,rdx
    0x2d8957a: mov    r12,rsi
    0x2d8957d: mov    r13,rdi
    0x2d89580: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d89585: test   al,al
    0x2d89587: je     2d896bd
    0x2d8958d: mov    rdi,r12
    0x2d89590: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d89595: lea    rbx,[rsp+0x18]
    0x2d8959a: mov    rdi,rbx
    0x2d8959d: mov    rsi,rax
    0x2d895a0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d895a5: mov    rdi,rbx
    0x2d895a8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d895ad: test   al,al
    0x2d895af: je     2d896bd
    0x2d895b5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d895ba: mov    rbx,rax
    0x2d895bd: test   rbx,rbx
    0x2d895c0: je     2d896bd
    0x2d895c6: mov    rax,QWORD PTR [rbx]
    0x2d895c9: mov    rdi,rbx
    0x2d895cc: call   QWORD PTR [rax+0xc0]
    0x2d895d2: mov    rdi,rsp
    0x2d895d5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d895da: cmp    QWORD PTR [rbp+0x8],0x0
    0x2d895df: je     2d8962c
    0x2d895e1: mov    rax,QWORD PTR [rbp+0x8]
    0x2d895e5: mov    QWORD PTR [rsp+0x8],rax
    0x2d895ea: mov    rax,QWORD PTR [rbp+0x10]
    0x2d895ee: mov    QWORD PTR [rsp+0x10],rax
    0x2d895f3: test   rax,rax
    0x2d895f6: je     2d89601
    0x2d895f8: lock add QWORD PTR [rax+0x8],0x1
    0x2d89601: lea    rdi,[rsp+0x8]
    0x2d89606: call   1f51a80 <GameCore::Unit::Commands::HeroRestoreUnitMoves::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d8960b: lea    rsi,[rax+0xc]
    0x2d8960f: lea    rdi,[rsp+0x20]
    0x2d89614: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d89619: mov    rax,QWORD PTR [rsp+0x20]
    0x2d8961e: mov    QWORD PTR [rsp],rax
    0x2d89622: lea    rdi,[rsp+0x8]
    0x2d89627: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8962c: mov    rdi,rsp
    0x2d8962f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d89634: test   al,al
    0x2d89636: je     2d896d3
    0x2d8963c: mov    rax,QWORD PTR [rbx]
    0x2d8963f: mov    rsi,rsp
    0x2d89642: mov    rdi,rbx
    0x2d89645: call   QWORD PTR [rax+0x78]
    0x2d89648: test   rax,rax
    0x2d8964b: je     2d8965f
    0x2d8964d: mov    rdi,r12
    0x2d89650: mov    rsi,rax
    0x2d89653: call   1f3b450 <GameCore::Unit::Commands::HeroRestoreUnitMoves::PlotHasValidTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d89658: mov    bpl,0x1
    0x2d8965b: test   al,al
    0x2d8965d: jne    2d89661
    0x2d8965f: xor    ebp,ebp
    0x2d89661: mov    rdi,r12
    0x2d89664: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d89669: mov    rdx,rsp
    0x2d8966c: mov    rdi,rbx
    0x2d8966f: mov    rsi,rax
    0x2d89672: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2d89677: cmp    eax,DWORD PTR [r13+0x24]
    0x2d8967b: setle  bl
    0x2d8967e: and    bl,bpl
    0x2d89681: test   r15,r15
    0x2d89684: je     2d896b8
    0x2d89686: test   bl,bl
    0x2d89688: jne    2d896b8
    0x2d8968a: lea    rsi,[rip+0x208a93]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d89691: lea    rbp,[rsp+0x20]
    0x2d89696: mov    rdi,rbp
    0x2d89699: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d8969e: mov    esi,0x87150719
    0x2d896a3: mov    rdi,r15
    0x2d896a6: mov    rdx,rbp
    0x2d896a9: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d896ae: lea    rdi,[rsp+0x20]
    0x2d896b3: call   1e2f960 <Localization::String::~String()@plt>
    0x2d896b8: or     bl,r14b
    0x2d896bb: jmp    2d896bf
    0x2d896bd: xor    ebx,ebx
    0x2d896bf: mov    eax,ebx
    0x2d896c1: add    rsp,0xd8
    0x2d896c8: pop    rbx
    0x2d896c9: pop    r12
    0x2d896cb: pop    r13
    0x2d896cd: pop    r14
    0x2d896cf: pop    r15
    0x2d896d1: pop    rbp
    0x2d896d2: ret
    0x2d896d3: lea    rbp,[rsp+0x20]
    0x2d896d8: mov    rdi,rbp
    0x2d896db: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x2d896e0: mov    esi,0x20
    0x2d896e5: mov    rdi,rbp
    0x2d896e8: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d896ed: mov    ebp,DWORD PTR [r13+0x24]
    0x2d896f1: lea    r13,[rsp+0xa0]
    0x2d896f9: lea    rdx,[rsp+0x20]
    0x2d896fe: mov    rdi,r13
    0x2d89701: mov    rsi,r12
    0x2d89704: call   2d897f0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0, void>(GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0)>
    0x2d89709: lea    rsi,[rsp+0x18]
    0x2d8970e: mov    rdi,rbx
    0x2d89711: mov    edx,ebp
    0x2d89713: mov    rcx,r13
    0x2d89716: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2d8971b: lea    rdi,[rsp+0xa0]
    0x2d89723: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d89728: lea    rdi,[rsp+0x20]
    0x2d8972d: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d89732: test   eax,eax
    0x2d89734: je     2d8977e
    0x2d89736: test   r15,r15
    0x2d89739: je     2d8976d
    0x2d8973b: mov    rax,QWORD PTR [r15]
    0x2d8973e: mov    r14,QWORD PTR [rax+0xf0]
    0x2d89745: lea    rbx,[rsp+0x20]
    0x2d8974a: mov    rdi,rbx
    0x2d8974d: call   1e8c920 <eastl::vector<unsigned int, eastl::allocator>::front()@plt>
    0x2d89752: mov    rbp,rax
    0x2d89755: mov    rdi,rbx
    0x2d89758: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d8975d: mov    esi,0x7341ab55
    0x2d89762: mov    rdi,r15
    0x2d89765: mov    rdx,rbp
    0x2d89768: mov    ecx,eax
    0x2d8976a: call   r14
    0x2d8976d: lea    rdi,[rsp+0x20]
    0x2d89772: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d89777: mov    bl,0x1
    0x2d89779: jmp    2d896bf
    0x2d8977e: lea    rdi,[rsp+0x20]
    0x2d89783: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d89788: xor    ebx,ebx
    0x2d8978a: test   r15,r15
    0x2d8978d: jne    2d89686
    0x2d89793: jmp    2d896b8
    0x2d89798: jmp    2d897c1
    0x2d8979a: mov    rbx,rax
    0x2d8979d: lea    rdi,[rsp+0x20]
    0x2d897a2: call   1e2f960 <Localization::String::~String()@plt>
    0x2d897a7: mov    rdi,rbx
    0x2d897aa: call   1f76d40 <_Unwind_Resume@plt>
    0x2d897af: mov    rbx,rax
    0x2d897b2: lea    rdi,[rsp+0xa0]
    0x2d897ba: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d897bf: jmp    2d897c4
    0x2d897c1: mov    rbx,rax
    0x2d897c4: lea    rdi,[rsp+0x20]
    0x2d897c9: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d897ce: mov    rdi,rbx
    0x2d897d1: call   1f76d40 <_Unwind_Resume@plt>
    0x2d897d6: mov    rbx,rax
    0x2d897d9: lea    rdi,[rsp+0x8]
    0x2d897de: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d897e3: mov    rdi,rbx
    0x2d897e6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89560";
}
// XP2 pending 0x2d89910
void GameCore::Unit::Commands::HeroRestoreUnitMoves::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d89910: push   rbp
    0x2d89911: push   r15
    0x2d89913: push   r14
    0x2d89915: push   r13
    0x2d89917: push   r12
    0x2d89919: push   rbx
    0x2d8991a: sub    rsp,0x48
    0x2d8991e: mov    rbx,rdx
    0x2d89921: mov    rbp,rsi
    0x2d89924: mov    r14,rdi
    0x2d89927: test   rbp,rbp
    0x2d8992a: je     2d89af9
    0x2d89930: mov    rdi,rbp
    0x2d89933: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d89938: mov    r13d,eax
    0x2d8993b: mov    rax,QWORD PTR [rbx+0x8]
    0x2d8993f: mov    QWORD PTR [rsp+0x8],rax
    0x2d89944: mov    rax,QWORD PTR [rbx+0x10]
    0x2d89948: mov    QWORD PTR [rsp+0x10],rax
    0x2d8994d: test   rax,rax
    0x2d89950: je     2d8995b
    0x2d89952: lock add QWORD PTR [rax+0x8],0x1
    0x2d8995b: lea    rdi,[rsp+0x8]
    0x2d89960: call   1f51a80 <GameCore::Unit::Commands::HeroRestoreUnitMoves::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d89965: lea    rsi,[rax+0xc]
    0x2d89969: mov    rdi,rsp
    0x2d8996c: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d89971: lea    rdi,[rsp+0x8]
    0x2d89976: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8997b: mov    rdi,rsp
    0x2d8997e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d89983: test   al,al
    0x2d89985: je     2d89af9
    0x2d8998b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d89990: test   rax,rax
    0x2d89993: je     2d89af9
    0x2d89999: mov    QWORD PTR [rsp+0x18],r14
    0x2d8999e: mov    QWORD PTR [rsp+0x20],rbp
    0x2d899a3: mov    QWORD PTR [rsp+0x28],rbx
    0x2d899a8: mov    rcx,QWORD PTR [rax]
    0x2d899ab: mov    rdi,rax
    0x2d899ae: call   QWORD PTR [rcx+0xc0]
    0x2d899b4: mov    rsi,rsp
    0x2d899b7: mov    rdi,rax
    0x2d899ba: call   1ed2780 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&) const@plt>
    0x2d899bf: mov    rbp,rax
    0x2d899c2: mov    rdi,rbp
    0x2d899c5: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d899ca: mov    rbx,rax
    0x2d899cd: mov    rdi,rbp
    0x2d899d0: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d899d5: mov    r12,rax
    0x2d899d8: cmp    rbx,r12
    0x2d899db: je     2d89a91
    0x2d899e1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d899f0: mov    rdi,rbx
    0x2d899f3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d899f8: cmp    eax,r13d
    0x2d899fb: jne    2d89a84
    0x2d89a01: mov    rdi,rbx
    0x2d89a04: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d89a09: mov    r15,rax
    0x2d89a0c: test   r15,r15
    0x2d89a0f: je     2d89a84
    0x2d89a11: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d89a16: mov    rcx,QWORD PTR [rax]
    0x2d89a19: mov    rdi,rax
    0x2d89a1c: mov    rsi,r15
    0x2d89a1f: call   QWORD PTR [rcx+0xa8]
    0x2d89a25: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d89a2a: mov    r14,rax
    0x2d89a2d: mov    rax,QWORD PTR [r14]
    0x2d89a30: mov    rbp,QWORD PTR [rax+0xa0]
    0x2d89a37: mov    rdi,r15
    0x2d89a3a: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x2d89a3f: mov    rdi,r14
    0x2d89a42: mov    rsi,rax
    0x2d89a45: call   rbp
    0x2d89a47: mov    esi,0x1a542b65
    0x2d89a4c: lea    rdi,[rsp+0x38]
    0x2d89a51: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d89a56: mov    rdi,r15
    0x2d89a59: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d89a5e: mov    r14,rax
    0x2d89a61: mov    rdi,r15
    0x2d89a64: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d89a69: mov    ebp,eax
    0x2d89a6b: mov    rdi,r15
    0x2d89a6e: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d89a73: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d89a78: mov    rsi,r14
    0x2d89a7b: mov    edx,ebp
    0x2d89a7d: mov    ecx,eax
    0x2d89a7f: call   1fa9170 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int, int)@plt>
    0x2d89a84: add    rbx,0x8
    0x2d89a88: cmp    r12,rbx
    0x2d89a8b: jne    2d899f0
    0x2d89a91: lea    rdi,[rsp+0x30]
    0x2d89a96: mov    esi,0x81748a58
    0x2d89a9b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d89aa0: lea    r15,[rsp+0x40]
    0x2d89aa5: mov    rdi,r15
    0x2d89aa8: mov    rbp,QWORD PTR [rsp+0x20]
    0x2d89aad: mov    rsi,rbp
    0x2d89ab0: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d89ab5: mov    rdi,rbp
    0x2d89ab8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d89abd: mov    r14,rax
    0x2d89ac0: mov    rdi,rbp
    0x2d89ac3: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d89ac8: mov    ebx,eax
    0x2d89aca: mov    rdi,rbp
    0x2d89acd: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d89ad2: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d89ad7: mov    rsi,r15
    0x2d89ada: mov    rdx,r14
    0x2d89add: mov    ecx,ebx
    0x2d89adf: mov    r8d,eax
    0x2d89ae2: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d89ae7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d89aec: mov    rsi,rbp
    0x2d89aef: mov    rdx,QWORD PTR [rsp+0x28]
    0x2d89af4: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d89af9: add    rsp,0x48
    0x2d89afd: pop    rbx
    0x2d89afe: pop    r12
    0x2d89b00: pop    r13
    0x2d89b02: pop    r14
    0x2d89b04: pop    r15
    0x2d89b06: pop    rbp
    0x2d89b07: ret
    0x2d89b08: mov    rbx,rax
    0x2d89b0b: lea    rdi,[rsp+0x8]
    0x2d89b10: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d89b15: mov    rdi,rbx
    0x2d89b18: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89910";
}
// XP2 pending 0x2d89b20
GameCore::SharedParameters::InstanceRef GameCore::Unit::Commands::HeroRestoreUnitMoves::MakeParameters() const {
    /* XP2 assembly
    0x2d89b20: push   rbp
    0x2d89b21: push   r14
    0x2d89b23: push   rbx
    0x2d89b24: mov    rbx,rdi
    0x2d89b27: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d89b2c: mov    r14d,eax
    0x2d89b2f: lea    rdx,[rip+0x2093f9]        # 2f92f2f <typeinfo name for GameCore::Unit::Commands::HeroResourceInspire+0x2f>
    0x2d89b36: mov    edi,0x18
    0x2d89b3b: mov    ecx,0xa6
    0x2d89b40: mov    r8d,0x33
    0x2d89b46: xor    r9d,r9d
    0x2d89b49: mov    esi,r14d
    0x2d89b4c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d89b51: mov    rbp,rax
    0x2d89b54: xorps  xmm0,xmm0
    0x2d89b57: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d89b5b: mov    QWORD PTR [rbp+0x10],0x0
    0x2d89b63: mov    rdi,rbp
    0x2d89b66: call   1f8f9e0 <GameCore::SharedParameters::SingleLocation::SingleLocation()@plt>
    0x2d89b6b: xor    edx,edx
    0x2d89b6d: mov    rdi,rbx
    0x2d89b70: mov    rsi,rbp
    0x2d89b73: call   1e7ad70 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::SharedParameters::SingleLocation>(GameCore::SharedParameters::SingleLocation*, std::__1::enable_if<is_convertible<GameCore::SharedParameters::SingleLocation*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d89b78: mov    rax,rbx
    0x2d89b7b: pop    rbx
    0x2d89b7c: pop    r14
    0x2d89b7e: pop    rbp
    0x2d89b7f: ret
    0x2d89b80: mov    rbx,rax
    0x2d89b83: lea    rdx,[rip+0x2093a5]        # 2f92f2f <typeinfo name for GameCore::Unit::Commands::HeroResourceInspire+0x2f>
    0x2d89b8a: mov    ecx,0xa6
    0x2d89b8f: mov    r8d,0x33
    0x2d89b95: xor    r9d,r9d
    0x2d89b98: mov    rdi,rbp
    0x2d89b9b: mov    esi,r14d
    0x2d89b9e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d89ba3: mov    rdi,rbx
    0x2d89ba6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89b20";
}
// XP2 pending 0x2d89bb0
bool GameCore::Unit::Commands::HeroRestoreUnitMoves::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d89bb0: push   r14
    0x2d89bb2: push   rbx
    0x2d89bb3: sub    rsp,0x18
    0x2d89bb7: mov    rbx,rsi
    0x2d89bba: mov    r14,rdi
    0x2d89bbd: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d89bc2: mov    rcx,QWORD PTR [rax]
    0x2d89bc5: mov    esi,0x5fb835b2
    0x2d89bca: mov    rdi,rax
    0x2d89bcd: call   QWORD PTR [rcx+0x90]
    0x2d89bd3: mov    DWORD PTR [rbx],eax
    0x2d89bd5: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d89bda: mov    rcx,QWORD PTR [rax]
    0x2d89bdd: mov    rdi,rax
    0x2d89be0: mov    rsi,rbx
    0x2d89be3: call   QWORD PTR [rcx+0xa0]
    0x2d89be9: mov    rax,QWORD PTR [rbx+0x8]
    0x2d89bed: mov    QWORD PTR [rsp+0x8],rax
    0x2d89bf2: mov    rax,QWORD PTR [rbx+0x10]
    0x2d89bf6: mov    QWORD PTR [rsp+0x10],rax
    0x2d89bfb: test   rax,rax
    0x2d89bfe: je     2d89c09
    0x2d89c00: lock add QWORD PTR [rax+0x8],0x1
    0x2d89c09: lea    rbx,[rsp+0x8]
    0x2d89c0e: mov    rdi,rbx
    0x2d89c11: call   1fb64b0 <GameCore::Unit::Commands::HeroRestoreUnitMoves::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d89c16: lea    rdi,[rax+0xc]
    0x2d89c1a: mov    rsi,r14
    0x2d89c1d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d89c22: mov    rdi,rbx
    0x2d89c25: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d89c2a: mov    al,0x1
    0x2d89c2c: add    rsp,0x18
    0x2d89c30: pop    rbx
    0x2d89c31: pop    r14
    0x2d89c33: ret
    */
    throw "TODO: reconstruct 0x2d89bb0";
}
// XP2 pending 0x2d89d70
GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * GameCore::Unit::Commands::HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d89d70: mov    rax,QWORD PTR [rdi]
    0x2d89d73: ret
    */
    throw "TODO: reconstruct 0x2d89d70";
}
// XP2 pending 0x2d89d60
const GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * GameCore::Unit::Commands::HeroRestoreUnitMoves::GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d89d60: mov    rax,QWORD PTR [rdi]
    0x2d89d63: ret
    */
    throw "TODO: reconstruct 0x2d89d60";
}
// XP2 pending 0x2d89810
bool GameCore::Unit::Commands::HeroRestoreUnitMoves::PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d89810: push   rbp
    0x2d89811: push   r15
    0x2d89813: push   r14
    0x2d89815: push   r12
    0x2d89817: push   rbx
    0x2d89818: sub    rsp,0x10
    0x2d8981c: mov    rbx,rsi
    0x2d8981f: mov    r14,rdi
    0x2d89822: mov    rdi,rbx
    0x2d89825: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x2d8982a: test   eax,eax
    0x2d8982c: je     2d898f9
    0x2d89832: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d89837: test   rax,rax
    0x2d8983a: je     2d898f9
    0x2d89840: mov    rcx,QWORD PTR [rax]
    0x2d89843: mov    rdi,rax
    0x2d89846: call   QWORD PTR [rcx+0xc0]
    0x2d8984c: mov    r15,rax
    0x2d8984f: mov    rdi,r14
    0x2d89852: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d89857: mov    ebp,eax
    0x2d89859: lea    r12,[rsp+0x8]
    0x2d8985e: mov    rdi,r12
    0x2d89861: mov    rsi,rbx
    0x2d89864: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d89869: mov    rdi,r15
    0x2d8986c: mov    rsi,r12
    0x2d8986f: mov    edx,ebp
    0x2d89871: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d89876: mov    rbp,rax
    0x2d89879: mov    rdi,rbp
    0x2d8987c: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d89881: mov    rbx,rax
    0x2d89884: mov    rdi,rbp
    0x2d89887: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d8988c: mov    r15,rax
    0x2d8988f: cmp    rbx,r15
    0x2d89892: je     2d898f9
    0x2d89894: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d898a0: mov    rdi,rbx
    0x2d898a3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d898a8: mov    ebp,eax
    0x2d898aa: mov    rdi,r14
    0x2d898ad: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d898b2: cmp    ebp,eax
    0x2d898b4: jne    2d898f0
    0x2d898b6: mov    rdi,rbx
    0x2d898b9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d898be: mov    ebp,eax
    0x2d898c0: mov    rdi,r14
    0x2d898c3: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2d898c8: cmp    ebp,eax
    0x2d898ca: je     2d898f0
    0x2d898cc: mov    rdi,rbx
    0x2d898cf: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d898d4: test   rax,rax
    0x2d898d7: je     2d898f0
    0x2d898d9: mov    rdi,rax
    0x2d898dc: call   1faff50 <GameCore::Unit::Instance::HasMoved() const@plt>
    0x2d898e1: test   al,al
    0x2d898e3: jne    2d89908
    0x2d898e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d898f0: add    rbx,0x8
    0x2d898f4: cmp    r15,rbx
    0x2d898f7: jne    2d898a0
    0x2d898f9: xor    eax,eax
    0x2d898fb: add    rsp,0x10
    0x2d898ff: pop    rbx
    0x2d89900: pop    r12
    0x2d89902: pop    r14
    0x2d89904: pop    r15
    0x2d89906: pop    rbp
    0x2d89907: ret
    0x2d89908: mov    al,0x1
    0x2d8990a: jmp    2d898fb
    */
    throw "TODO: reconstruct 0x2d89810";
}
#endif // XP2 scaffold
