
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroKillWeakerUnit
// XP2 pending 0x2d87ee0
GameCore::Unit::Commands::HeroKillWeakerUnit::~HeroKillWeakerUnit() {
    /* XP2 assembly
    0x2d87ee0: push   rbx
    0x2d87ee1: mov    rbx,rdi
    0x2d87ee4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d87ee9: mov    rdi,rbx
    0x2d87eec: pop    rbx
    0x2d87eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d87ee0";
}
// XP2 pending 0x2d87420
void GameCore::Unit::Commands::HeroKillWeakerUnit::Register() {
    /* XP2 assembly
    0x2d87420: push   r14
    0x2d87422: push   rbx
    0x2d87423: sub    rsp,0x68
    0x2d87427: xorps  xmm0,xmm0
    0x2d8742a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8742f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d87434: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d87439: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8743e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d87443: movaps XMMWORD PTR [rsp],xmm0
    0x2d87447: mov    QWORD PTR [rsp+0x60],0x0
    0x2d87450: mov    rdi,rsp
    0x2d87453: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d87458: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8745d: mov    rbx,rax
    0x2d87460: mov    rax,QWORD PTR [rbx]
    0x2d87463: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8746a: call   1e76980 <GameCore::Unit::Commands::HeroKillWeakerUnit::Create()@plt>
    0x2d8746f: mov    rdi,rbx
    0x2d87472: mov    rsi,rax
    0x2d87475: call   r14
    0x2d87478: mov    rdi,rsp
    0x2d8747b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d87480: add    rsp,0x68
    0x2d87484: pop    rbx
    0x2d87485: pop    r14
    0x2d87487: ret
    0x2d87488: mov    rbx,rax
    0x2d8748b: mov    rdi,rsp
    0x2d8748e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d87493: mov    rdi,rbx
    0x2d87496: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d87420";
}
// XP2 pending 0x2d874a0
GameCore::Unit::Commands::HeroKillWeakerUnit * GameCore::Unit::Commands::HeroKillWeakerUnit::Create() {
    /* XP2 assembly
    0x2d874a0: push   rbp
    0x2d874a1: push   r14
    0x2d874a3: push   rbx
    0x2d874a4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d874a9: mov    ebp,eax
    0x2d874ab: lea    rdx,[rip+0x20b542]        # 2f929f4 <typeinfo name for GameCore::Unit::Commands::HeroGrantRandomTechBoost+0x34>
    0x2d874b2: mov    edi,0x28
    0x2d874b7: mov    ecx,0x25
    0x2d874bc: mov    r8d,0x33
    0x2d874c2: xor    r9d,r9d
    0x2d874c5: mov    esi,ebp
    0x2d874c7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d874cc: mov    rbx,rax
    0x2d874cf: mov    rdi,rbx
    0x2d874d2: call   1e497e0 <GameCore::Unit::Commands::HeroKillWeakerUnit::HeroKillWeakerUnit()@plt>
    0x2d874d7: mov    rax,rbx
    0x2d874da: pop    rbx
    0x2d874db: pop    r14
    0x2d874dd: pop    rbp
    0x2d874de: ret
    0x2d874df: mov    r14,rax
    0x2d874e2: lea    rdx,[rip+0x20b50b]        # 2f929f4 <typeinfo name for GameCore::Unit::Commands::HeroGrantRandomTechBoost+0x34>
    0x2d874e9: mov    ecx,0x25
    0x2d874ee: mov    r8d,0x33
    0x2d874f4: xor    r9d,r9d
    0x2d874f7: mov    rdi,rbx
    0x2d874fa: mov    esi,ebp
    0x2d874fc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d87501: mov    rdi,r14
    0x2d87504: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d874a0";
}
// XP2 pending 0x2d87510
GameCore::Unit::Commands::HeroKillWeakerUnit::HeroKillWeakerUnit() {
    /* XP2 assembly
    0x2d87510: push   r14
    0x2d87512: push   rbx
    0x2d87513: push   rax
    0x2d87514: mov    rbx,rdi
    0x2d87517: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d8751c: mov    rax,QWORD PTR [rip+0xd97f0d]        # 3b1f430 <vtable for GameCore::Unit::Commands::HeroKillWeakerUnit+0x22cb0>
    0x2d87523: add    rax,0x10
    0x2d87527: mov    QWORD PTR [rbx],rax
    0x2d8752a: mov    DWORD PTR [rbx+0x24],0x1
    0x2d87531: mov    DWORD PTR [rbx+0xc],0x19d6e65c
    0x2d87538: mov    WORD PTR [rbx+0x12],0x100
    0x2d8753e: mov    DWORD PTR [rbx+0x18],0x1
    0x2d87545: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d8754a: mov    esi,DWORD PTR [rbx+0xc]
    0x2d8754d: mov    rdi,rax
    0x2d87550: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d87555: test   rax,rax
    0x2d87558: je     2d87572
    0x2d8755a: mov    esi,0x9b2c6706
    0x2d8755f: mov    rdi,rax
    0x2d87562: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d87567: mov    rdi,rax
    0x2d8756a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d8756f: mov    DWORD PTR [rbx+0x24],eax
    0x2d87572: mov    rdi,rbx
    0x2d87575: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d8757a: add    rsp,0x8
    0x2d8757e: pop    rbx
    0x2d8757f: pop    r14
    0x2d87581: ret
    0x2d87582: mov    r14,rax
    0x2d87585: mov    rdi,rbx
    0x2d87588: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8758d: mov    rdi,r14
    0x2d87590: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d87510";
}
// XP2 pending 0x2d875a0
bool GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d875a0: push   rbp
    0x2d875a1: push   r15
    0x2d875a3: push   r14
    0x2d875a5: push   r13
    0x2d875a7: push   r12
    0x2d875a9: push   rbx
    0x2d875aa: sub    rsp,0xd8
    0x2d875b1: mov    r15,r8
    0x2d875b4: mov    r14d,ecx
    0x2d875b7: mov    rbp,rdx
    0x2d875ba: mov    r12,rsi
    0x2d875bd: mov    r13,rdi
    0x2d875c0: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d875c5: test   al,al
    0x2d875c7: je     2d876fd
    0x2d875cd: mov    rdi,r12
    0x2d875d0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d875d5: lea    rbx,[rsp+0x18]
    0x2d875da: mov    rdi,rbx
    0x2d875dd: mov    rsi,rax
    0x2d875e0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d875e5: mov    rdi,rbx
    0x2d875e8: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d875ed: test   al,al
    0x2d875ef: je     2d876fd
    0x2d875f5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d875fa: mov    rbx,rax
    0x2d875fd: test   rbx,rbx
    0x2d87600: je     2d876fd
    0x2d87606: mov    rax,QWORD PTR [rbx]
    0x2d87609: mov    rdi,rbx
    0x2d8760c: call   QWORD PTR [rax+0xc0]
    0x2d87612: mov    rdi,rsp
    0x2d87615: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d8761a: cmp    QWORD PTR [rbp+0x8],0x0
    0x2d8761f: je     2d8766c
    0x2d87621: mov    rax,QWORD PTR [rbp+0x8]
    0x2d87625: mov    QWORD PTR [rsp+0x8],rax
    0x2d8762a: mov    rax,QWORD PTR [rbp+0x10]
    0x2d8762e: mov    QWORD PTR [rsp+0x10],rax
    0x2d87633: test   rax,rax
    0x2d87636: je     2d87641
    0x2d87638: lock add QWORD PTR [rax+0x8],0x1
    0x2d87641: lea    rdi,[rsp+0x8]
    0x2d87646: call   1ef27a0 <GameCore::Unit::Commands::HeroKillWeakerUnit::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d8764b: lea    rsi,[rax+0xc]
    0x2d8764f: lea    rdi,[rsp+0x20]
    0x2d87654: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d87659: mov    rax,QWORD PTR [rsp+0x20]
    0x2d8765e: mov    QWORD PTR [rsp],rax
    0x2d87662: lea    rdi,[rsp+0x8]
    0x2d87667: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8766c: mov    rdi,rsp
    0x2d8766f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d87674: test   al,al
    0x2d87676: je     2d87713
    0x2d8767c: mov    rax,QWORD PTR [rbx]
    0x2d8767f: mov    rsi,rsp
    0x2d87682: mov    rdi,rbx
    0x2d87685: call   QWORD PTR [rax+0x78]
    0x2d87688: test   rax,rax
    0x2d8768b: je     2d8769f
    0x2d8768d: mov    rdi,r12
    0x2d87690: mov    rsi,rax
    0x2d87693: call   1eb2ac0 <GameCore::Unit::Commands::HeroKillWeakerUnit::PlotHasValidTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d87698: mov    bpl,0x1
    0x2d8769b: test   al,al
    0x2d8769d: jne    2d876a1
    0x2d8769f: xor    ebp,ebp
    0x2d876a1: mov    rdi,r12
    0x2d876a4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d876a9: mov    rdx,rsp
    0x2d876ac: mov    rdi,rbx
    0x2d876af: mov    rsi,rax
    0x2d876b2: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2d876b7: cmp    eax,DWORD PTR [r13+0x24]
    0x2d876bb: setle  bl
    0x2d876be: and    bl,bpl
    0x2d876c1: test   r15,r15
    0x2d876c4: je     2d876f8
    0x2d876c6: test   bl,bl
    0x2d876c8: jne    2d876f8
    0x2d876ca: lea    rsi,[rip+0x20aa53]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d876d1: lea    rbp,[rsp+0x20]
    0x2d876d6: mov    rdi,rbp
    0x2d876d9: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d876de: mov    esi,0x87150719
    0x2d876e3: mov    rdi,r15
    0x2d876e6: mov    rdx,rbp
    0x2d876e9: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d876ee: lea    rdi,[rsp+0x20]
    0x2d876f3: call   1e2f960 <Localization::String::~String()@plt>
    0x2d876f8: or     bl,r14b
    0x2d876fb: jmp    2d876ff
    0x2d876fd: xor    ebx,ebx
    0x2d876ff: mov    eax,ebx
    0x2d87701: add    rsp,0xd8
    0x2d87708: pop    rbx
    0x2d87709: pop    r12
    0x2d8770b: pop    r13
    0x2d8770d: pop    r14
    0x2d8770f: pop    r15
    0x2d87711: pop    rbp
    0x2d87712: ret
    0x2d87713: lea    rbp,[rsp+0x20]
    0x2d87718: mov    rdi,rbp
    0x2d8771b: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x2d87720: mov    esi,0x20
    0x2d87725: mov    rdi,rbp
    0x2d87728: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d8772d: mov    ebp,DWORD PTR [r13+0x24]
    0x2d87731: lea    r13,[rsp+0xa0]
    0x2d87739: lea    rdx,[rsp+0x20]
    0x2d8773e: mov    rdi,r13
    0x2d87741: mov    rsi,r12
    0x2d87744: call   2d87830 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0, void>(GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0)>
    0x2d87749: lea    rsi,[rsp+0x18]
    0x2d8774e: mov    rdi,rbx
    0x2d87751: mov    edx,ebp
    0x2d87753: mov    rcx,r13
    0x2d87756: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2d8775b: lea    rdi,[rsp+0xa0]
    0x2d87763: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d87768: lea    rdi,[rsp+0x20]
    0x2d8776d: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d87772: test   eax,eax
    0x2d87774: je     2d877be
    0x2d87776: test   r15,r15
    0x2d87779: je     2d877ad
    0x2d8777b: mov    rax,QWORD PTR [r15]
    0x2d8777e: mov    r14,QWORD PTR [rax+0xf0]
    0x2d87785: lea    rbx,[rsp+0x20]
    0x2d8778a: mov    rdi,rbx
    0x2d8778d: call   1e8c920 <eastl::vector<unsigned int, eastl::allocator>::front()@plt>
    0x2d87792: mov    rbp,rax
    0x2d87795: mov    rdi,rbx
    0x2d87798: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d8779d: mov    esi,0x7341ab55
    0x2d877a2: mov    rdi,r15
    0x2d877a5: mov    rdx,rbp
    0x2d877a8: mov    ecx,eax
    0x2d877aa: call   r14
    0x2d877ad: lea    rdi,[rsp+0x20]
    0x2d877b2: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d877b7: mov    bl,0x1
    0x2d877b9: jmp    2d876ff
    0x2d877be: lea    rdi,[rsp+0x20]
    0x2d877c3: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d877c8: xor    ebx,ebx
    0x2d877ca: test   r15,r15
    0x2d877cd: jne    2d876c6
    0x2d877d3: jmp    2d876f8
    0x2d877d8: jmp    2d87801
    0x2d877da: mov    rbx,rax
    0x2d877dd: lea    rdi,[rsp+0x20]
    0x2d877e2: call   1e2f960 <Localization::String::~String()@plt>
    0x2d877e7: mov    rdi,rbx
    0x2d877ea: call   1f76d40 <_Unwind_Resume@plt>
    0x2d877ef: mov    rbx,rax
    0x2d877f2: lea    rdi,[rsp+0xa0]
    0x2d877fa: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d877ff: jmp    2d87804
    0x2d87801: mov    rbx,rax
    0x2d87804: lea    rdi,[rsp+0x20]
    0x2d87809: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d8780e: mov    rdi,rbx
    0x2d87811: call   1f76d40 <_Unwind_Resume@plt>
    0x2d87816: mov    rbx,rax
    0x2d87819: lea    rdi,[rsp+0x8]
    0x2d8781e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d87823: mov    rdi,rbx
    0x2d87826: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d875a0";
}
// XP2 pending 0x2d879e0
void GameCore::Unit::Commands::HeroKillWeakerUnit::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d879e0: push   rbp
    0x2d879e1: push   r15
    0x2d879e3: push   r14
    0x2d879e5: push   r13
    0x2d879e7: push   r12
    0x2d879e9: push   rbx
    0x2d879ea: sub    rsp,0x48
    0x2d879ee: mov    r14,rdx
    0x2d879f1: mov    r13,rsi
    0x2d879f4: mov    rbx,rdi
    0x2d879f7: test   r13,r13
    0x2d879fa: je     2d87c48
    0x2d87a00: mov    rdi,r13
    0x2d87a03: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d87a08: mov    ebp,eax
    0x2d87a0a: mov    esi,0x1
    0x2d87a0f: mov    rdi,r13
    0x2d87a12: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2d87a17: mov    DWORD PTR [rsp+0xc],eax
    0x2d87a1b: mov    rax,QWORD PTR [r14+0x8]
    0x2d87a1f: mov    QWORD PTR [rsp+0x18],rax
    0x2d87a24: mov    rax,QWORD PTR [r14+0x10]
    0x2d87a28: mov    QWORD PTR [rsp+0x20],rax
    0x2d87a2d: test   rax,rax
    0x2d87a30: je     2d87a3b
    0x2d87a32: lock add QWORD PTR [rax+0x8],0x1
    0x2d87a3b: lea    rdi,[rsp+0x18]
    0x2d87a40: call   1ef27a0 <GameCore::Unit::Commands::HeroKillWeakerUnit::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d87a45: lea    rsi,[rax+0xc]
    0x2d87a49: lea    rdi,[rsp+0x10]
    0x2d87a4e: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d87a53: lea    rdi,[rsp+0x18]
    0x2d87a58: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d87a5d: lea    rdi,[rsp+0x10]
    0x2d87a62: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d87a67: test   al,al
    0x2d87a69: je     2d87c48
    0x2d87a6f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d87a74: test   rax,rax
    0x2d87a77: je     2d87c48
    0x2d87a7d: mov    QWORD PTR [rsp+0x28],rbx
    0x2d87a82: mov    rcx,QWORD PTR [rax]
    0x2d87a85: mov    rdi,rax
    0x2d87a88: call   QWORD PTR [rcx+0xc0]
    0x2d87a8e: lea    rsi,[rsp+0x10]
    0x2d87a93: mov    rdi,rax
    0x2d87a96: call   1ed2780 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&) const@plt>
    0x2d87a9b: mov    r15,rax
    0x2d87a9e: mov    rdi,rsp
    0x2d87aa1: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2d87aa6: mov    rdi,r15
    0x2d87aa9: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d87aae: mov    rbx,rax
    0x2d87ab1: mov    rdi,r15
    0x2d87ab4: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d87ab9: mov    r15,rax
    0x2d87abc: cmp    rbx,r15
    0x2d87abf: je     2d87b49
    0x2d87ac5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d87ad0: mov    rdi,rbx
    0x2d87ad3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d87ad8: cmp    eax,ebp
    0x2d87ada: je     2d87b40
    0x2d87adc: mov    rdi,rbx
    0x2d87adf: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d87ae4: mov    r12,rax
    0x2d87ae7: test   r12,r12
    0x2d87aea: je     2d87b40
    0x2d87aec: mov    rdi,r12
    0x2d87aef: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d87af4: test   al,al
    0x2d87af6: je     2d87b40
    0x2d87af8: mov    esi,0x1
    0x2d87afd: mov    rdi,r12
    0x2d87b00: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2d87b05: cmp    eax,DWORD PTR [rsp+0xc]
    0x2d87b09: jge    2d87b40
    0x2d87b0b: mov    rdi,rsp
    0x2d87b0e: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x2d87b13: test   al,al
    0x2d87b15: je     2d87b22
    0x2d87b17: mov    rdi,rsp
    0x2d87b1a: mov    rsi,rbx
    0x2d87b1d: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d87b22: mov    rdi,r12
    0x2d87b25: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2d87b2a: mov    r12d,eax
    0x2d87b2d: mov    rdi,r13
    0x2d87b30: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2d87b35: cmp    r12d,eax
    0x2d87b38: je     2d87c57
    0x2d87b3e: xchg   ax,ax
    0x2d87b40: add    rbx,0x8
    0x2d87b44: cmp    r15,rbx
    0x2d87b47: jne    2d87ad0
    0x2d87b49: mov    rdi,rsp
    0x2d87b4c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d87b51: test   al,al
    0x2d87b53: je     2d87c48
    0x2d87b59: mov    rbp,rsp
    0x2d87b5c: mov    rdi,rbp
    0x2d87b5f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d87b64: mov    edi,eax
    0x2d87b66: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d87b6b: mov    r15,rax
    0x2d87b6e: mov    rdi,r15
    0x2d87b71: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d87b76: mov    rbx,rax
    0x2d87b79: mov    rdi,rbp
    0x2d87b7c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d87b81: mov    rdi,rbx
    0x2d87b84: mov    esi,eax
    0x2d87b86: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2d87b8b: mov    rbp,rax
    0x2d87b8e: test   rbp,rbp
    0x2d87b91: je     2d87c48
    0x2d87b97: lea    rdi,[rsp+0x38]
    0x2d87b9c: mov    esi,0x58692e31
    0x2d87ba1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d87ba6: mov    rdi,rbp
    0x2d87ba9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d87bae: mov    r12,rax
    0x2d87bb1: mov    rdi,r13
    0x2d87bb4: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d87bb9: mov    ebx,eax
    0x2d87bbb: mov    rdi,r13
    0x2d87bbe: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d87bc3: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d87bc8: mov    rsi,r12
    0x2d87bcb: mov    edx,ebx
    0x2d87bcd: mov    ecx,eax
    0x2d87bcf: call   1fa9170 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int, int)@plt>
    0x2d87bd4: mov    rdi,r15
    0x2d87bd7: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d87bdc: mov    rdi,rax
    0x2d87bdf: mov    rsi,rbp
    0x2d87be2: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2d87be7: lea    rdi,[rsp+0x30]
    0x2d87bec: mov    esi,0x81748a58
    0x2d87bf1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d87bf6: lea    r15,[rsp+0x40]
    0x2d87bfb: mov    rdi,r15
    0x2d87bfe: mov    rsi,r13
    0x2d87c01: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d87c06: mov    rdi,r13
    0x2d87c09: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d87c0e: mov    rbp,rax
    0x2d87c11: mov    rdi,r13
    0x2d87c14: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d87c19: mov    ebx,eax
    0x2d87c1b: mov    rdi,r13
    0x2d87c1e: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d87c23: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d87c28: mov    rsi,r15
    0x2d87c2b: mov    rdx,rbp
    0x2d87c2e: mov    ecx,ebx
    0x2d87c30: mov    r8d,eax
    0x2d87c33: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d87c38: mov    rdi,QWORD PTR [rsp+0x28]
    0x2d87c3d: mov    rsi,r13
    0x2d87c40: mov    rdx,r14
    0x2d87c43: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d87c48: add    rsp,0x48
    0x2d87c4c: pop    rbx
    0x2d87c4d: pop    r12
    0x2d87c4f: pop    r13
    0x2d87c51: pop    r14
    0x2d87c53: pop    r15
    0x2d87c55: pop    rbp
    0x2d87c56: ret
    0x2d87c57: mov    rdi,rsp
    0x2d87c5a: mov    rsi,rbx
    0x2d87c5d: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d87c62: jmp    2d87b49
    0x2d87c67: mov    rbx,rax
    0x2d87c6a: lea    rdi,[rsp+0x18]
    0x2d87c6f: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d87c74: mov    rdi,rbx
    0x2d87c77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d879e0";
}
// XP2 pending 0x2d87c80
GameCore::SharedParameters::InstanceRef GameCore::Unit::Commands::HeroKillWeakerUnit::MakeParameters() const {
    /* XP2 assembly
    0x2d87c80: push   rbp
    0x2d87c81: push   r14
    0x2d87c83: push   rbx
    0x2d87c84: mov    rbx,rdi
    0x2d87c87: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d87c8c: mov    r14d,eax
    0x2d87c8f: lea    rdx,[rip+0x20ad5e]        # 2f929f4 <typeinfo name for GameCore::Unit::Commands::HeroGrantRandomTechBoost+0x34>
    0x2d87c96: mov    edi,0x18
    0x2d87c9b: mov    ecx,0xc4
    0x2d87ca0: mov    r8d,0x33
    0x2d87ca6: xor    r9d,r9d
    0x2d87ca9: mov    esi,r14d
    0x2d87cac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d87cb1: mov    rbp,rax
    0x2d87cb4: xorps  xmm0,xmm0
    0x2d87cb7: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d87cbb: mov    QWORD PTR [rbp+0x10],0x0
    0x2d87cc3: mov    rdi,rbp
    0x2d87cc6: call   1f8f9e0 <GameCore::SharedParameters::SingleLocation::SingleLocation()@plt>
    0x2d87ccb: xor    edx,edx
    0x2d87ccd: mov    rdi,rbx
    0x2d87cd0: mov    rsi,rbp
    0x2d87cd3: call   1e7ad70 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::SharedParameters::SingleLocation>(GameCore::SharedParameters::SingleLocation*, std::__1::enable_if<is_convertible<GameCore::SharedParameters::SingleLocation*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d87cd8: mov    rax,rbx
    0x2d87cdb: pop    rbx
    0x2d87cdc: pop    r14
    0x2d87cde: pop    rbp
    0x2d87cdf: ret
    0x2d87ce0: mov    rbx,rax
    0x2d87ce3: lea    rdx,[rip+0x20ad0a]        # 2f929f4 <typeinfo name for GameCore::Unit::Commands::HeroGrantRandomTechBoost+0x34>
    0x2d87cea: mov    ecx,0xc4
    0x2d87cef: mov    r8d,0x33
    0x2d87cf5: xor    r9d,r9d
    0x2d87cf8: mov    rdi,rbp
    0x2d87cfb: mov    esi,r14d
    0x2d87cfe: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d87d03: mov    rdi,rbx
    0x2d87d06: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d87c80";
}
// XP2 pending 0x2d87d10
bool GameCore::Unit::Commands::HeroKillWeakerUnit::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d87d10: push   r14
    0x2d87d12: push   rbx
    0x2d87d13: sub    rsp,0x18
    0x2d87d17: mov    rbx,rsi
    0x2d87d1a: mov    r14,rdi
    0x2d87d1d: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d87d22: mov    rcx,QWORD PTR [rax]
    0x2d87d25: mov    esi,0x19d6e65c
    0x2d87d2a: mov    rdi,rax
    0x2d87d2d: call   QWORD PTR [rcx+0x90]
    0x2d87d33: mov    DWORD PTR [rbx],eax
    0x2d87d35: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d87d3a: mov    rcx,QWORD PTR [rax]
    0x2d87d3d: mov    rdi,rax
    0x2d87d40: mov    rsi,rbx
    0x2d87d43: call   QWORD PTR [rcx+0xa0]
    0x2d87d49: mov    rax,QWORD PTR [rbx+0x8]
    0x2d87d4d: mov    QWORD PTR [rsp+0x8],rax
    0x2d87d52: mov    rax,QWORD PTR [rbx+0x10]
    0x2d87d56: mov    QWORD PTR [rsp+0x10],rax
    0x2d87d5b: test   rax,rax
    0x2d87d5e: je     2d87d69
    0x2d87d60: lock add QWORD PTR [rax+0x8],0x1
    0x2d87d69: lea    rbx,[rsp+0x8]
    0x2d87d6e: mov    rdi,rbx
    0x2d87d71: call   1e7b5c0 <GameCore::Unit::Commands::HeroKillWeakerUnit::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d87d76: lea    rdi,[rax+0xc]
    0x2d87d7a: mov    rsi,r14
    0x2d87d7d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d87d82: mov    rdi,rbx
    0x2d87d85: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d87d8a: mov    al,0x1
    0x2d87d8c: add    rsp,0x18
    0x2d87d90: pop    rbx
    0x2d87d91: pop    r14
    0x2d87d93: ret
    */
    throw "TODO: reconstruct 0x2d87d10";
}
// XP2 pending 0x2d87ed0
GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * GameCore::Unit::Commands::HeroKillWeakerUnit::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d87ed0: mov    rax,QWORD PTR [rdi]
    0x2d87ed3: ret
    */
    throw "TODO: reconstruct 0x2d87ed0";
}
// XP2 pending 0x2d87ec0
const GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * GameCore::Unit::Commands::HeroKillWeakerUnit::GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d87ec0: mov    rax,QWORD PTR [rdi]
    0x2d87ec3: ret
    */
    throw "TODO: reconstruct 0x2d87ec0";
}
// XP2 pending 0x2d87850
bool GameCore::Unit::Commands::HeroKillWeakerUnit::PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d87850: push   rbp
    0x2d87851: push   r15
    0x2d87853: push   r14
    0x2d87855: push   r13
    0x2d87857: push   r12
    0x2d87859: push   rbx
    0x2d8785a: push   rax
    0x2d8785b: mov    rbx,rsi
    0x2d8785e: mov    r12,rdi
    0x2d87861: mov    rdi,rbx
    0x2d87864: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x2d87869: test   eax,eax
    0x2d8786b: je     2d879bd
    0x2d87871: mov    rdi,r12
    0x2d87874: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d87879: mov    edi,eax
    0x2d8787b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d87880: mov    r15,rax
    0x2d87883: mov    rdi,r15
    0x2d87886: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2d8788b: mov    rbp,rax
    0x2d8788e: mov    r14,rsp
    0x2d87891: mov    rdi,r14
    0x2d87894: mov    rsi,rbx
    0x2d87897: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d8789c: mov    rdi,rbp
    0x2d8789f: mov    rsi,r14
    0x2d878a2: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d878a7: test   al,al
    0x2d878a9: je     2d879bd
    0x2d878af: mov    esi,0x1
    0x2d878b4: mov    rdi,r12
    0x2d878b7: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2d878bc: mov    r14d,eax
    0x2d878bf: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d878c4: test   rax,rax
    0x2d878c7: je     2d879bd
    0x2d878cd: mov    rcx,QWORD PTR [rax]
    0x2d878d0: mov    rdi,rax
    0x2d878d3: call   QWORD PTR [rcx+0xc0]
    0x2d878d9: mov    r13,rax
    0x2d878dc: mov    rdi,r12
    0x2d878df: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d878e4: mov    ebp,eax
    0x2d878e6: mov    r12,rsp
    0x2d878e9: mov    rdi,r12
    0x2d878ec: mov    rsi,rbx
    0x2d878ef: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d878f4: mov    rdi,r13
    0x2d878f7: mov    rsi,r12
    0x2d878fa: mov    edx,ebp
    0x2d878fc: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d87901: mov    rbx,rax
    0x2d87904: mov    rdi,rbx
    0x2d87907: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d8790c: mov    rbp,rax
    0x2d8790f: mov    rdi,rbx
    0x2d87912: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d87917: mov    r12,rax
    0x2d8791a: cmp    rbp,r12
    0x2d8791d: je     2d879bd
    0x2d87923: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d87930: mov    rdi,r15
    0x2d87933: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d87938: mov    rbx,rax
    0x2d8793b: mov    rdi,rbp
    0x2d8793e: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d87943: mov    rdi,rbx
    0x2d87946: mov    esi,eax
    0x2d87948: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d8794d: test   al,al
    0x2d8794f: je     2d879b0
    0x2d87951: mov    rdi,rbp
    0x2d87954: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d87959: mov    edi,eax
    0x2d8795b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d87960: mov    rdi,rax
    0x2d87963: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2d87968: mov    rbx,rax
    0x2d8796b: mov    rdi,rbp
    0x2d8796e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d87973: mov    rdi,rbx
    0x2d87976: mov    esi,eax
    0x2d87978: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2d8797d: mov    rbx,rax
    0x2d87980: test   rbx,rbx
    0x2d87983: je     2d879b0
    0x2d87985: mov    rdi,rbx
    0x2d87988: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d8798d: test   al,al
    0x2d8798f: je     2d879b0
    0x2d87991: mov    esi,0x1
    0x2d87996: mov    rdi,rbx
    0x2d87999: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2d8799e: cmp    eax,r14d
    0x2d879a1: jl     2d879ce
    0x2d879a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d879b0: add    rbp,0x8
    0x2d879b4: cmp    r12,rbp
    0x2d879b7: jne    2d87930
    0x2d879bd: xor    eax,eax
    0x2d879bf: add    rsp,0x8
    0x2d879c3: pop    rbx
    0x2d879c4: pop    r12
    0x2d879c6: pop    r13
    0x2d879c8: pop    r14
    0x2d879ca: pop    r15
    0x2d879cc: pop    rbp
    0x2d879cd: ret
    0x2d879ce: mov    al,0x1
    0x2d879d0: jmp    2d879bf
    */
    throw "TODO: reconstruct 0x2d87850";
}
#endif // XP2 scaffold
