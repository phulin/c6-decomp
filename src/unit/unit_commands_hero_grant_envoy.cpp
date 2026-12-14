
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroGrantEnvoy
// XP2 pending 0x2d86cc0
GameCore::Unit::Commands::HeroGrantEnvoy::~HeroGrantEnvoy() {
    /* XP2 assembly
    0x2d86cc0: push   rbx
    0x2d86cc1: mov    rbx,rdi
    0x2d86cc4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d86cc9: mov    rdi,rbx
    0x2d86ccc: pop    rbx
    0x2d86ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d86cc0";
}
// XP2 pending 0x2d86560
void GameCore::Unit::Commands::HeroGrantEnvoy::Register() {
    /* XP2 assembly
    0x2d86560: push   r14
    0x2d86562: push   rbx
    0x2d86563: sub    rsp,0x68
    0x2d86567: xorps  xmm0,xmm0
    0x2d8656a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8656f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d86574: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d86579: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8657e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d86583: movaps XMMWORD PTR [rsp],xmm0
    0x2d86587: mov    QWORD PTR [rsp+0x60],0x0
    0x2d86590: mov    rdi,rsp
    0x2d86593: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d86598: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8659d: mov    rbx,rax
    0x2d865a0: mov    rax,QWORD PTR [rbx]
    0x2d865a3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d865aa: call   1eda260 <GameCore::Unit::Commands::HeroGrantEnvoy::Create()@plt>
    0x2d865af: mov    rdi,rbx
    0x2d865b2: mov    rsi,rax
    0x2d865b5: call   r14
    0x2d865b8: mov    rdi,rsp
    0x2d865bb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d865c0: add    rsp,0x68
    0x2d865c4: pop    rbx
    0x2d865c5: pop    r14
    0x2d865c7: ret
    0x2d865c8: mov    rbx,rax
    0x2d865cb: mov    rdi,rsp
    0x2d865ce: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d865d3: mov    rdi,rbx
    0x2d865d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86560";
}
// XP2 pending 0x2d865e0
GameCore::Unit::Commands::HeroGrantEnvoy * GameCore::Unit::Commands::HeroGrantEnvoy::Create() {
    /* XP2 assembly
    0x2d865e0: push   rbp
    0x2d865e1: push   r14
    0x2d865e3: push   rbx
    0x2d865e4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d865e9: mov    ebp,eax
    0x2d865eb: lea    rdx,[rip+0x20c21f]        # 2f92811 <typeinfo name for GameCore::Unit::Commands::HeroForceLevyMilitary+0x31>
    0x2d865f2: mov    edi,0x28
    0x2d865f7: mov    ecx,0x23
    0x2d865fc: mov    r8d,0x33
    0x2d86602: xor    r9d,r9d
    0x2d86605: mov    esi,ebp
    0x2d86607: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8660c: mov    rbx,rax
    0x2d8660f: mov    rdi,rbx
    0x2d86612: call   1eca610 <GameCore::Unit::Commands::HeroGrantEnvoy::HeroGrantEnvoy()@plt>
    0x2d86617: mov    rax,rbx
    0x2d8661a: pop    rbx
    0x2d8661b: pop    r14
    0x2d8661d: pop    rbp
    0x2d8661e: ret
    0x2d8661f: mov    r14,rax
    0x2d86622: lea    rdx,[rip+0x20c1e8]        # 2f92811 <typeinfo name for GameCore::Unit::Commands::HeroForceLevyMilitary+0x31>
    0x2d86629: mov    ecx,0x23
    0x2d8662e: mov    r8d,0x33
    0x2d86634: xor    r9d,r9d
    0x2d86637: mov    rdi,rbx
    0x2d8663a: mov    esi,ebp
    0x2d8663c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d86641: mov    rdi,r14
    0x2d86644: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d865e0";
}
// XP2 pending 0x2d86650
GameCore::Unit::Commands::HeroGrantEnvoy::HeroGrantEnvoy() {
    /* XP2 assembly
    0x2d86650: push   r14
    0x2d86652: push   rbx
    0x2d86653: push   rax
    0x2d86654: mov    rbx,rdi
    0x2d86657: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d8665c: mov    rax,QWORD PTR [rip+0xd920f5]        # 3b18758 <vtable for GameCore::Unit::Commands::HeroGrantEnvoy+0x1c0f8>
    0x2d86663: add    rax,0x10
    0x2d86667: mov    QWORD PTR [rbx],rax
    0x2d8666a: mov    DWORD PTR [rbx+0x24],0x1
    0x2d86671: mov    DWORD PTR [rbx+0xc],0xbd267d77
    0x2d86678: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d8667d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d86680: mov    rdi,rax
    0x2d86683: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d86688: test   rax,rax
    0x2d8668b: je     2d866a5
    0x2d8668d: mov    esi,0xd96c32e
    0x2d86692: mov    rdi,rax
    0x2d86695: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d8669a: mov    rdi,rax
    0x2d8669d: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d866a2: mov    DWORD PTR [rbx+0x24],eax
    0x2d866a5: mov    rdi,rbx
    0x2d866a8: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d866ad: add    rsp,0x8
    0x2d866b1: pop    rbx
    0x2d866b2: pop    r14
    0x2d866b4: ret
    0x2d866b5: mov    r14,rax
    0x2d866b8: mov    rdi,rbx
    0x2d866bb: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d866c0: mov    rdi,r14
    0x2d866c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86650";
}
// XP2 pending 0x2d866d0
bool GameCore::Unit::Commands::HeroGrantEnvoy::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d866d0: push   rbp
    0x2d866d1: push   r15
    0x2d866d3: push   r14
    0x2d866d5: push   r13
    0x2d866d7: push   r12
    0x2d866d9: push   rbx
    0x2d866da: sub    rsp,0xb8
    0x2d866e1: mov    r15,r8
    0x2d866e4: mov    ebx,ecx
    0x2d866e6: mov    r14,rsi
    0x2d866e9: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d866ee: test   al,al
    0x2d866f0: je     2d86831
    0x2d866f6: mov    rdi,r14
    0x2d866f9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d866fe: lea    rbp,[rsp+0x10]
    0x2d86703: mov    rdi,rbp
    0x2d86706: mov    rsi,rax
    0x2d86709: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d8670e: mov    rdi,rbp
    0x2d86711: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d86716: test   al,al
    0x2d86718: je     2d86831
    0x2d8671e: lea    rdi,[rsp+0x18]
    0x2d86723: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d86728: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d8672d: mov    r12,rax
    0x2d86730: xor    ebp,ebp
    0x2d86732: test   r12,r12
    0x2d86735: je     2d86882
    0x2d8673b: mov    DWORD PTR [rsp+0xc],ebx
    0x2d8673f: lea    rbx,[rsp+0x10]
    0x2d86744: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d86750: mov    rdi,r12
    0x2d86753: mov    rsi,rbx
    0x2d86756: mov    edx,ebp
    0x2d86758: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d8675d: test   rax,rax
    0x2d86760: je     2d867b9
    0x2d86762: mov    rdi,r14
    0x2d86765: mov    rsi,rax
    0x2d86768: call   1eaaac0 <GameCore::Unit::Commands::HeroGrantEnvoy::AnalyzePlotTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d8676d: cmp    eax,0x295106dc
    0x2d86772: je     2d86790
    0x2d86774: cmp    eax,0xda37b136
    0x2d86779: je     2d86847
    0x2d8677f: cmp    eax,0x4e5bd999
    0x2d86784: jne    2d867b9
    0x2d86786: jmp    2d86847
    0x2d8678b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d86790: lea    r13,[rsp+0x38]
    0x2d86795: mov    rdi,r13
    0x2d86798: lea    rsi,[rip+0x20c0d9]        # 2f92878 <typeinfo name for GameCore::Unit::Commands::HeroForceLevyMilitary+0x98>
    0x2d8679f: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d867a4: lea    rdi,[rsp+0x18]
    0x2d867a9: mov    rsi,r13
    0x2d867ac: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d867b1: mov    rdi,r13
    0x2d867b4: call   1e2f960 <Localization::String::~String()@plt>
    0x2d867b9: add    ebp,0x1
    0x2d867bc: cmp    ebp,0x6
    0x2d867bf: jb     2d86750
    0x2d867c1: test   r15,r15
    0x2d867c4: mov    ebx,DWORD PTR [rsp+0xc]
    0x2d867c8: je     2d8687d
    0x2d867ce: lea    rdi,[rsp+0x18]
    0x2d867d3: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d867d8: test   eax,eax
    0x2d867da: je     2d86850
    0x2d867dc: lea    rbp,[rsp+0x18]
    0x2d867e1: mov    rdi,rbp
    0x2d867e4: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d867e9: mov    rbx,rax
    0x2d867ec: mov    rdi,rbp
    0x2d867ef: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d867f4: mov    r12,rax
    0x2d867f7: cmp    rbx,r12
    0x2d867fa: je     2d8682d
    0x2d867fc: lea    rbp,[rsp+0x38]
    0x2d86801: mov    rdi,rbp
    0x2d86804: mov    rsi,rbx
    0x2d86807: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d8680c: mov    esi,0x87150719
    0x2d86811: mov    rdi,r15
    0x2d86814: mov    rdx,rbp
    0x2d86817: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8681c: mov    rdi,rbp
    0x2d8681f: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86824: sub    rbx,0xffffffffffffff80
    0x2d86828: cmp    r12,rbx
    0x2d8682b: jne    2d86801
    0x2d8682d: xor    ebp,ebp
    0x2d8682f: jmp    2d8684a
    0x2d86831: xor    ebp,ebp
    0x2d86833: mov    eax,ebp
    0x2d86835: add    rsp,0xb8
    0x2d8683c: pop    rbx
    0x2d8683d: pop    r12
    0x2d8683f: pop    r13
    0x2d86841: pop    r14
    0x2d86843: pop    r15
    0x2d86845: pop    rbp
    0x2d86846: ret
    0x2d86847: mov    bpl,0x1
    0x2d8684a: mov    ebx,DWORD PTR [rsp+0xc]
    0x2d8684e: jmp    2d8687f
    0x2d86850: lea    rsi,[rip+0x20b8cd]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d86857: lea    rdi,[rsp+0x38]
    0x2d8685c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d86861: lea    rdx,[rsp+0x38]
    0x2d86866: mov    esi,0x87150719
    0x2d8686b: mov    rdi,r15
    0x2d8686e: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d86873: lea    rdi,[rsp+0x38]
    0x2d86878: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8687d: xor    ebp,ebp
    0x2d8687f: or     bpl,bl
    0x2d86882: lea    rdi,[rsp+0x18]
    0x2d86887: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d8688c: jmp    2d86833
    0x2d8688e: jmp    2d86898
    0x2d86890: jmp    2d868ab
    0x2d86892: jmp    2d868ab
    0x2d86894: jmp    2d86898
    0x2d86896: jmp    2d868ab
    0x2d86898: mov    rbx,rax
    0x2d8689b: lea    rdi,[rsp+0x38]
    0x2d868a0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d868a5: jmp    2d868ae
    0x2d868a7: jmp    2d868ab
    0x2d868a9: jmp    2d868ab
    0x2d868ab: mov    rbx,rax
    0x2d868ae: lea    rdi,[rsp+0x18]
    0x2d868b3: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d868b8: mov    rdi,rbx
    0x2d868bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d866d0";
}
// XP2 pending 0x2d86970
void GameCore::Unit::Commands::HeroGrantEnvoy::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d86970: push   rbp
    0x2d86971: push   r15
    0x2d86973: push   r14
    0x2d86975: push   r13
    0x2d86977: push   r12
    0x2d86979: push   rbx
    0x2d8697a: sub    rsp,0xc8
    0x2d86981: mov    r14,rdx
    0x2d86984: mov    r12,rsi
    0x2d86987: mov    r15,rdi
    0x2d8698a: test   r12,r12
    0x2d8698d: je     2d86bd3
    0x2d86993: mov    rdi,r12
    0x2d86996: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d8699b: lea    rbx,[rsp+0x40]
    0x2d869a0: mov    rdi,rbx
    0x2d869a3: mov    rsi,rax
    0x2d869a6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d869ab: mov    rdi,rbx
    0x2d869ae: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d869b3: test   al,al
    0x2d869b5: je     2d86bd3
    0x2d869bb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d869c0: mov    rbp,rax
    0x2d869c3: test   rbp,rbp
    0x2d869c6: je     2d86bd3
    0x2d869cc: mov    QWORD PTR [rsp+0x18],r14
    0x2d869d1: xor    ebx,ebx
    0x2d869d3: lea    r14,[rsp+0x40]
    0x2d869d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d869e0: mov    rdi,rbp
    0x2d869e3: mov    rsi,r14
    0x2d869e6: mov    edx,ebx
    0x2d869e8: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d869ed: mov    r13,rax
    0x2d869f0: test   r13,r13
    0x2d869f3: je     2d86a07
    0x2d869f5: mov    rdi,r12
    0x2d869f8: mov    rsi,r13
    0x2d869fb: call   1eaaac0 <GameCore::Unit::Commands::HeroGrantEnvoy::AnalyzePlotTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d86a00: cmp    eax,0xda37b136
    0x2d86a05: je     2d86a14
    0x2d86a07: add    ebx,0x1
    0x2d86a0a: cmp    ebx,0x6
    0x2d86a0d: jb     2d869e0
    0x2d86a0f: jmp    2d86b72
    0x2d86a14: mov    rdi,r12
    0x2d86a17: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d86a1c: mov    edi,eax
    0x2d86a1e: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d86a23: mov    r14,rax
    0x2d86a26: mov    rdi,r13
    0x2d86a29: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d86a2e: mov    edi,eax
    0x2d86a30: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d86a35: mov    QWORD PTR [rsp+0x10],rax
    0x2d86a3a: mov    rdi,rax
    0x2d86a3d: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2d86a42: mov    rdi,rax
    0x2d86a45: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2d86a4a: mov    ebx,eax
    0x2d86a4c: mov    rdi,r12
    0x2d86a4f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d86a54: cmp    ebx,eax
    0x2d86a56: jne    2d86b11
    0x2d86a5c: mov    rax,QWORD PTR [r15]
    0x2d86a5f: mov    rbx,QWORD PTR [rax+0x50]
    0x2d86a63: mov    rdi,r14
    0x2d86a66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d86a6b: mov    edx,DWORD PTR [r15+0x24]
    0x2d86a6f: mov    ecx,0x1
    0x2d86a74: mov    rdi,r15
    0x2d86a77: mov    esi,eax
    0x2d86a79: call   rbx
    0x2d86a7b: mov    ebx,eax
    0x2d86a7d: mov    rax,QWORD PTR [rip+0xd88ff4]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2d86a84: mov    rbp,r14
    0x2d86a87: mov    r14d,DWORD PTR [rax]
    0x2d86a8a: mov    rdi,rsp
    0x2d86a8d: mov    esi,ebx
    0x2d86a8f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d86a94: mov    QWORD PTR [rsp+0x8],rbp
    0x2d86a99: mov    rdi,rbp
    0x2d86a9c: mov    esi,r14d
    0x2d86a9f: mov    rdx,rsp
    0x2d86aa2: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x2d86aa7: lea    rsi,[rip+0x20bdf3]        # 2f928a1 <typeinfo name for GameCore::Unit::Commands::HeroForceLevyMilitary+0xc1>
    0x2d86aae: lea    rbp,[rsp+0x48]
    0x2d86ab3: mov    rdi,rbp
    0x2d86ab6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d86abb: mov    rdi,rbp
    0x2d86abe: mov    esi,ebx
    0x2d86ac0: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d86ac5: lea    rdi,[rsp+0x38]
    0x2d86aca: mov    esi,0x45b517d6
    0x2d86acf: xor    edx,edx
    0x2d86ad1: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d86ad6: lea    rdi,[rsp+0x30]
    0x2d86adb: mov    rsi,r12
    0x2d86ade: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d86ae3: mov    rdi,r12
    0x2d86ae6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d86aeb: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d86af0: lea    rsi,[rsp+0x30]
    0x2d86af5: lea    rcx,[rsp+0x48]
    0x2d86afa: mov    rdx,rax
    0x2d86afd: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2d86b02: lea    rdi,[rsp+0x48]
    0x2d86b07: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86b0c: mov    r14,QWORD PTR [rsp+0x8]
    0x2d86b11: lea    rdi,[rsp+0x28]
    0x2d86b16: mov    esi,0x956ea850
    0x2d86b1b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d86b20: lea    rbx,[rsp+0x48]
    0x2d86b25: mov    rdi,rbx
    0x2d86b28: mov    rsi,r13
    0x2d86b2b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d86b30: mov    rdi,r13
    0x2d86b33: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2d86b38: mov    ebp,eax
    0x2d86b3a: mov    rdi,r13
    0x2d86b3d: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2d86b42: mov    rdi,QWORD PTR [rsp+0x28]
    0x2d86b47: mov    rsi,rbx
    0x2d86b4a: mov    edx,ebp
    0x2d86b4c: mov    ecx,eax
    0x2d86b4e: call   1fa9170 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int, int)@plt>
    0x2d86b53: mov    rdi,r14
    0x2d86b56: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2d86b5b: mov    rbx,rax
    0x2d86b5e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d86b63: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d86b68: mov    rdi,rbx
    0x2d86b6b: mov    esi,eax
    0x2d86b6d: call   1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    0x2d86b72: lea    rdi,[rsp+0x20]
    0x2d86b77: mov    esi,0x81748a58
    0x2d86b7c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d86b81: lea    r14,[rsp+0x48]
    0x2d86b86: mov    rdi,r14
    0x2d86b89: mov    rsi,r12
    0x2d86b8c: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d86b91: mov    rdi,r12
    0x2d86b94: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d86b99: mov    rbp,rax
    0x2d86b9c: mov    rdi,r12
    0x2d86b9f: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d86ba4: mov    ebx,eax
    0x2d86ba6: mov    rdi,r12
    0x2d86ba9: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d86bae: mov    rdi,QWORD PTR [rsp+0x20]
    0x2d86bb3: mov    rsi,r14
    0x2d86bb6: mov    rdx,rbp
    0x2d86bb9: mov    ecx,ebx
    0x2d86bbb: mov    r8d,eax
    0x2d86bbe: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d86bc3: mov    rdi,r15
    0x2d86bc6: mov    rsi,r12
    0x2d86bc9: mov    rdx,QWORD PTR [rsp+0x18]
    0x2d86bce: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d86bd3: add    rsp,0xc8
    0x2d86bda: pop    rbx
    0x2d86bdb: pop    r12
    0x2d86bdd: pop    r13
    0x2d86bdf: pop    r14
    0x2d86be1: pop    r15
    0x2d86be3: pop    rbp
    0x2d86be4: ret
    0x2d86be5: jmp    2d86be7
    0x2d86be7: mov    rbx,rax
    0x2d86bea: lea    rdi,[rsp+0x48]
    0x2d86bef: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86bf4: mov    rdi,rbx
    0x2d86bf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86970";
}
// XP2 pending 0x2d86c00
Localization::String GameCore::Unit::Commands::HeroGrantEnvoy::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d86c00: push   rbp
    0x2d86c01: push   r15
    0x2d86c03: push   r14
    0x2d86c05: push   r12
    0x2d86c07: push   rbx
    0x2d86c08: mov    r14,rcx
    0x2d86c0b: mov    ebp,edx
    0x2d86c0d: mov    rbx,rsi
    0x2d86c10: mov    r15,rdi
    0x2d86c13: mov    rax,QWORD PTR [rbx]
    0x2d86c16: mov    edx,DWORD PTR [rbx+0x24]
    0x2d86c19: mov    ecx,0x1
    0x2d86c1e: mov    rdi,rbx
    0x2d86c21: mov    esi,ebp
    0x2d86c23: call   QWORD PTR [rax+0x50]
    0x2d86c26: mov    r12d,eax
    0x2d86c29: mov    rdi,r15
    0x2d86c2c: mov    rsi,rbx
    0x2d86c2f: mov    edx,ebp
    0x2d86c31: mov    rcx,r14
    0x2d86c34: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d86c39: mov    rdi,r15
    0x2d86c3c: mov    esi,r12d
    0x2d86c3f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d86c44: mov    rax,r15
    0x2d86c47: pop    rbx
    0x2d86c48: pop    r12
    0x2d86c4a: pop    r14
    0x2d86c4c: pop    r15
    0x2d86c4e: pop    rbp
    0x2d86c4f: ret
    0x2d86c50: mov    rbx,rax
    0x2d86c53: mov    rdi,r15
    0x2d86c56: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86c5b: mov    rdi,rbx
    0x2d86c5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86c00";
}
// XP2 pending 0x2d86c70
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroGrantEnvoy::MakeRequest() {
    /* XP2 assembly
    0x2d86c70: push   r14
    0x2d86c72: push   rbx
    0x2d86c73: push   rax
    0x2d86c74: mov    rbx,rdi
    0x2d86c77: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d86c7c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d86c81: mov    rcx,QWORD PTR [rax]
    0x2d86c84: mov    esi,0xbd267d77
    0x2d86c89: mov    rdi,rax
    0x2d86c8c: call   QWORD PTR [rcx+0x90]
    0x2d86c92: mov    DWORD PTR [rbx],eax
    0x2d86c94: mov    rax,rbx
    0x2d86c97: add    rsp,0x8
    0x2d86c9b: pop    rbx
    0x2d86c9c: pop    r14
    0x2d86c9e: ret
    0x2d86c9f: mov    r14,rax
    0x2d86ca2: mov    rdi,rbx
    0x2d86ca5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d86caa: mov    rdi,r14
    0x2d86cad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86c70";
}
// XP2 pending 0x2d868c0
GameCore::Unit::Commands::HeroBaseHandler::TargetResult GameCore::Unit::Commands::HeroGrantEnvoy::AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d868c0: push   r15
    0x2d868c2: push   r14
    0x2d868c4: push   rbx
    0x2d868c5: sub    rsp,0x10
    0x2d868c9: mov    rbx,rsi
    0x2d868cc: mov    r14,rdi
    0x2d868cf: mov    rdi,rbx
    0x2d868d2: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x2d868d7: mov    ecx,eax
    0x2d868d9: mov    eax,0x2dd33302
    0x2d868de: test   cl,cl
    0x2d868e0: je     2d86966
    0x2d868e6: mov    rdi,rbx
    0x2d868e9: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d868ee: mov    edi,eax
    0x2d868f0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d868f5: mov    r15,rax
    0x2d868f8: mov    rdi,r15
    0x2d868fb: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2d86900: mov    ecx,eax
    0x2d86902: mov    eax,0x2dd33302
    0x2d86907: test   cl,cl
    0x2d86909: je     2d86966
    0x2d8690b: mov    rdi,r15
    0x2d8690e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d86913: mov    r15,rax
    0x2d86916: mov    rdi,r14
    0x2d86919: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8691e: mov    rdi,r15
    0x2d86921: mov    esi,eax
    0x2d86923: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d86928: mov    ecx,eax
    0x2d8692a: mov    eax,0x295106dc
    0x2d8692f: test   cl,cl
    0x2d86931: jne    2d86966
    0x2d86933: mov    rax,QWORD PTR [rbx]
    0x2d86936: mov    rdi,rbx
    0x2d86939: call   QWORD PTR [rax+0x38]
    0x2d8693c: lea    rbx,[rsp+0x8]
    0x2d86941: mov    rdi,rbx
    0x2d86944: mov    rsi,rax
    0x2d86947: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d8694c: mov    rdi,rbx
    0x2d8694f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d86954: mov    rcx,rax
    0x2d86957: mov    eax,0xda37b136
    0x2d8695c: test   rcx,rcx
    0x2d8695f: jne    2d86966
    0x2d86961: mov    eax,0x2dd33302
    0x2d86966: add    rsp,0x10
    0x2d8696a: pop    rbx
    0x2d8696b: pop    r14
    0x2d8696d: pop    r15
    0x2d8696f: ret
    */
    throw "TODO: reconstruct 0x2d868c0";
}
#endif // XP2 scaffold
