
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroNavalGoldRaid
// XP2 pending 0x2d88aa0
GameCore::Unit::Commands::HeroNavalGoldRaid::~HeroNavalGoldRaid() {
    /* XP2 assembly
    0x2d88aa0: push   rbx
    0x2d88aa1: mov    rbx,rdi
    0x2d88aa4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d88aa9: mov    rdi,rbx
    0x2d88aac: pop    rbx
    0x2d88aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d88aa0";
}
// XP2 pending 0x2d87f00
void GameCore::Unit::Commands::HeroNavalGoldRaid::Register() {
    /* XP2 assembly
    0x2d87f00: push   r14
    0x2d87f02: push   rbx
    0x2d87f03: sub    rsp,0x68
    0x2d87f07: xorps  xmm0,xmm0
    0x2d87f0a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d87f0f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d87f14: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d87f19: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d87f1e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d87f23: movaps XMMWORD PTR [rsp],xmm0
    0x2d87f27: mov    QWORD PTR [rsp+0x60],0x0
    0x2d87f30: mov    rdi,rsp
    0x2d87f33: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d87f38: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d87f3d: mov    rbx,rax
    0x2d87f40: mov    rax,QWORD PTR [rbx]
    0x2d87f43: mov    r14,QWORD PTR [rax+0xc0]
    0x2d87f4a: call   1f03d30 <GameCore::Unit::Commands::HeroNavalGoldRaid::Create()@plt>
    0x2d87f4f: mov    rdi,rbx
    0x2d87f52: mov    rsi,rax
    0x2d87f55: call   r14
    0x2d87f58: mov    rdi,rsp
    0x2d87f5b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d87f60: add    rsp,0x68
    0x2d87f64: pop    rbx
    0x2d87f65: pop    r14
    0x2d87f67: ret
    0x2d87f68: mov    rbx,rax
    0x2d87f6b: mov    rdi,rsp
    0x2d87f6e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d87f73: mov    rdi,rbx
    0x2d87f76: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d87f00";
}
// XP2 pending 0x2d87f80
GameCore::Unit::Commands::HeroNavalGoldRaid * GameCore::Unit::Commands::HeroNavalGoldRaid::Create() {
    /* XP2 assembly
    0x2d87f80: push   rbp
    0x2d87f81: push   r14
    0x2d87f83: push   rbx
    0x2d87f84: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d87f89: mov    ebp,eax
    0x2d87f8b: lea    rdx,[rip+0x20ac44]        # 2f92bd6 <typeinfo name for GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x76>
    0x2d87f92: mov    edi,0x28
    0x2d87f97: mov    ecx,0x26
    0x2d87f9c: mov    r8d,0x33
    0x2d87fa2: xor    r9d,r9d
    0x2d87fa5: mov    esi,ebp
    0x2d87fa7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d87fac: mov    rbx,rax
    0x2d87faf: mov    rdi,rbx
    0x2d87fb2: call   1f4e390 <GameCore::Unit::Commands::HeroNavalGoldRaid::HeroNavalGoldRaid()@plt>
    0x2d87fb7: mov    rax,rbx
    0x2d87fba: pop    rbx
    0x2d87fbb: pop    r14
    0x2d87fbd: pop    rbp
    0x2d87fbe: ret
    0x2d87fbf: mov    r14,rax
    0x2d87fc2: lea    rdx,[rip+0x20ac0d]        # 2f92bd6 <typeinfo name for GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x76>
    0x2d87fc9: mov    ecx,0x26
    0x2d87fce: mov    r8d,0x33
    0x2d87fd4: xor    r9d,r9d
    0x2d87fd7: mov    rdi,rbx
    0x2d87fda: mov    esi,ebp
    0x2d87fdc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d87fe1: mov    rdi,r14
    0x2d87fe4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d87f80";
}
// XP2 pending 0x2d87ff0
GameCore::Unit::Commands::HeroNavalGoldRaid::HeroNavalGoldRaid() {
    /* XP2 assembly
    0x2d87ff0: push   r14
    0x2d87ff2: push   rbx
    0x2d87ff3: push   rax
    0x2d87ff4: mov    rbx,rdi
    0x2d87ff7: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d87ffc: mov    rax,QWORD PTR [rip+0xd8bcb5]        # 3b13cb8 <vtable for GameCore::Unit::Commands::HeroNavalGoldRaid+0x17428>
    0x2d88003: add    rax,0x10
    0x2d88007: mov    QWORD PTR [rbx],rax
    0x2d8800a: mov    DWORD PTR [rbx+0xc],0x9b988476
    0x2d88011: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d88016: mov    esi,DWORD PTR [rbx+0xc]
    0x2d88019: mov    rdi,rax
    0x2d8801c: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d88021: test   rax,rax
    0x2d88024: je     2d8803e
    0x2d88026: mov    esi,0xef58e16a
    0x2d8802b: mov    rdi,rax
    0x2d8802e: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d88033: mov    rdi,rax
    0x2d88036: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d8803b: mov    DWORD PTR [rbx+0x24],eax
    0x2d8803e: mov    rdi,rbx
    0x2d88041: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d88046: add    rsp,0x8
    0x2d8804a: pop    rbx
    0x2d8804b: pop    r14
    0x2d8804d: ret
    0x2d8804e: mov    r14,rax
    0x2d88051: mov    rdi,rbx
    0x2d88054: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d88059: mov    rdi,r14
    0x2d8805c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d87ff0";
}
// XP2 pending 0x2d88070
bool GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d88070: push   rbp
    0x2d88071: push   r15
    0x2d88073: push   r14
    0x2d88075: push   r13
    0x2d88077: push   r12
    0x2d88079: push   rbx
    0x2d8807a: sub    rsp,0xd8
    0x2d88081: mov    r15,r8
    0x2d88084: mov    r14d,ecx
    0x2d88087: mov    rbx,rdx
    0x2d8808a: mov    rbp,rsi
    0x2d8808d: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d88092: test   al,al
    0x2d88094: je     2d881b9
    0x2d8809a: mov    rdi,rbp
    0x2d8809d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d880a2: lea    rdi,[rsp+0x18]
    0x2d880a7: mov    rsi,rax
    0x2d880aa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d880af: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d880b4: mov    r12,rax
    0x2d880b7: test   r12,r12
    0x2d880ba: je     2d881b9
    0x2d880c0: mov    rax,QWORD PTR [r12]
    0x2d880c4: mov    rdi,r12
    0x2d880c7: call   QWORD PTR [rax+0xc0]
    0x2d880cd: mov    rdi,rsp
    0x2d880d0: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d880d5: cmp    QWORD PTR [rbx+0x8],0x0
    0x2d880da: je     2d88127
    0x2d880dc: mov    rax,QWORD PTR [rbx+0x8]
    0x2d880e0: mov    QWORD PTR [rsp+0x8],rax
    0x2d880e5: mov    rax,QWORD PTR [rbx+0x10]
    0x2d880e9: mov    QWORD PTR [rsp+0x10],rax
    0x2d880ee: test   rax,rax
    0x2d880f1: je     2d880fc
    0x2d880f3: lock add QWORD PTR [rax+0x8],0x1
    0x2d880fc: lea    rdi,[rsp+0x8]
    0x2d88101: call   1fb5230 <GameCore::Unit::Commands::HeroNavalGoldRaid::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d88106: lea    rsi,[rax+0xc]
    0x2d8810a: lea    rdi,[rsp+0x20]
    0x2d8810f: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d88114: mov    rax,QWORD PTR [rsp+0x20]
    0x2d88119: mov    QWORD PTR [rsp],rax
    0x2d8811d: lea    rdi,[rsp+0x8]
    0x2d88122: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d88127: mov    rdi,rsp
    0x2d8812a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8812f: test   al,al
    0x2d88131: je     2d881cf
    0x2d88137: mov    rax,QWORD PTR [r12]
    0x2d8813b: mov    rsi,rsp
    0x2d8813e: mov    rdi,r12
    0x2d88141: call   QWORD PTR [rax+0x78]
    0x2d88144: test   rax,rax
    0x2d88147: je     2d8815b
    0x2d88149: mov    rdi,rbp
    0x2d8814c: mov    rsi,rax
    0x2d8814f: call   1e6e4c0 <GameCore::Unit::Commands::HeroNavalGoldRaid::PlotHasValidTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d88154: mov    r13b,0x1
    0x2d88157: test   al,al
    0x2d88159: jne    2d8815e
    0x2d8815b: xor    r13d,r13d
    0x2d8815e: mov    rdi,rbp
    0x2d88161: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d88166: mov    rdx,rsp
    0x2d88169: mov    rdi,r12
    0x2d8816c: mov    rsi,rax
    0x2d8816f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2d88174: cmp    eax,0x2
    0x2d88177: setl   bl
    0x2d8817a: and    bl,r13b
    0x2d8817d: test   r15,r15
    0x2d88180: je     2d881b4
    0x2d88182: test   bl,bl
    0x2d88184: jne    2d881b4
    0x2d88186: lea    rsi,[rip+0x209f97]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d8818d: lea    rbp,[rsp+0x20]
    0x2d88192: mov    rdi,rbp
    0x2d88195: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d8819a: mov    esi,0x87150719
    0x2d8819f: mov    rdi,r15
    0x2d881a2: mov    rdx,rbp
    0x2d881a5: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d881aa: lea    rdi,[rsp+0x20]
    0x2d881af: call   1e2f960 <Localization::String::~String()@plt>
    0x2d881b4: or     bl,r14b
    0x2d881b7: jmp    2d881bb
    0x2d881b9: xor    ebx,ebx
    0x2d881bb: mov    eax,ebx
    0x2d881bd: add    rsp,0xd8
    0x2d881c4: pop    rbx
    0x2d881c5: pop    r12
    0x2d881c7: pop    r13
    0x2d881c9: pop    r14
    0x2d881cb: pop    r15
    0x2d881cd: pop    rbp
    0x2d881ce: ret
    0x2d881cf: lea    rbx,[rsp+0x20]
    0x2d881d4: mov    rdi,rbx
    0x2d881d7: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x2d881dc: mov    esi,0x20
    0x2d881e1: mov    rdi,rbx
    0x2d881e4: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d881e9: lea    rbx,[rsp+0xa0]
    0x2d881f1: lea    rdx,[rsp+0x20]
    0x2d881f6: mov    rdi,rbx
    0x2d881f9: mov    rsi,rbp
    0x2d881fc: call   2d882f0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0, void>(GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0)>
    0x2d88201: lea    rsi,[rsp+0x18]
    0x2d88206: mov    edx,0x1
    0x2d8820b: mov    rdi,r12
    0x2d8820e: mov    rcx,rbx
    0x2d88211: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2d88216: lea    rdi,[rsp+0xa0]
    0x2d8821e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d88223: lea    rdi,[rsp+0x20]
    0x2d88228: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d8822d: test   eax,eax
    0x2d8822f: je     2d88279
    0x2d88231: test   r15,r15
    0x2d88234: je     2d88268
    0x2d88236: mov    rax,QWORD PTR [r15]
    0x2d88239: mov    r14,QWORD PTR [rax+0xf0]
    0x2d88240: lea    rbx,[rsp+0x20]
    0x2d88245: mov    rdi,rbx
    0x2d88248: call   1e8c920 <eastl::vector<unsigned int, eastl::allocator>::front()@plt>
    0x2d8824d: mov    rbp,rax
    0x2d88250: mov    rdi,rbx
    0x2d88253: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d88258: mov    esi,0x7341ab55
    0x2d8825d: mov    rdi,r15
    0x2d88260: mov    rdx,rbp
    0x2d88263: mov    ecx,eax
    0x2d88265: call   r14
    0x2d88268: lea    rdi,[rsp+0x20]
    0x2d8826d: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d88272: mov    bl,0x1
    0x2d88274: jmp    2d881bb
    0x2d88279: lea    rdi,[rsp+0x20]
    0x2d8827e: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d88283: xor    ebx,ebx
    0x2d88285: test   r15,r15
    0x2d88288: jne    2d88182
    0x2d8828e: jmp    2d881b4
    0x2d88293: jmp    2d882bc
    0x2d88295: mov    rbx,rax
    0x2d88298: lea    rdi,[rsp+0x20]
    0x2d8829d: call   1e2f960 <Localization::String::~String()@plt>
    0x2d882a2: mov    rdi,rbx
    0x2d882a5: call   1f76d40 <_Unwind_Resume@plt>
    0x2d882aa: mov    rbx,rax
    0x2d882ad: lea    rdi,[rsp+0xa0]
    0x2d882b5: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d882ba: jmp    2d882bf
    0x2d882bc: mov    rbx,rax
    0x2d882bf: lea    rdi,[rsp+0x20]
    0x2d882c4: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d882c9: mov    rdi,rbx
    0x2d882cc: call   1f76d40 <_Unwind_Resume@plt>
    0x2d882d1: mov    rbx,rax
    0x2d882d4: lea    rdi,[rsp+0x8]
    0x2d882d9: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d882de: mov    rdi,rbx
    0x2d882e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88070";
}
// XP2 pending 0x2d88480
void GameCore::Unit::Commands::HeroNavalGoldRaid::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d88480: push   rbp
    0x2d88481: push   r15
    0x2d88483: push   r14
    0x2d88485: push   r13
    0x2d88487: push   r12
    0x2d88489: push   rbx
    0x2d8848a: sub    rsp,0xd8
    0x2d88491: mov    r14,rdx
    0x2d88494: mov    r13,rsi
    0x2d88497: mov    r15,rdi
    0x2d8849a: test   r13,r13
    0x2d8849d: je     2d886f5
    0x2d884a3: mov    rax,QWORD PTR [r14+0x8]
    0x2d884a7: mov    QWORD PTR [rsp+0x10],rax
    0x2d884ac: mov    rax,QWORD PTR [r14+0x10]
    0x2d884b0: mov    QWORD PTR [rsp+0x18],rax
    0x2d884b5: test   rax,rax
    0x2d884b8: je     2d884c3
    0x2d884ba: lock add QWORD PTR [rax+0x8],0x1
    0x2d884c3: lea    rdi,[rsp+0x10]
    0x2d884c8: call   1fb5230 <GameCore::Unit::Commands::HeroNavalGoldRaid::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d884cd: lea    rsi,[rax+0xc]
    0x2d884d1: mov    rdi,rsp
    0x2d884d4: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d884d9: lea    rdi,[rsp+0x10]
    0x2d884de: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d884e3: mov    rdi,rsp
    0x2d884e6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d884eb: test   al,al
    0x2d884ed: je     2d886f5
    0x2d884f3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d884f8: mov    rbx,rax
    0x2d884fb: test   rbx,rbx
    0x2d884fe: je     2d886f5
    0x2d88504: mov    rdi,r13
    0x2d88507: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8850c: mov    edi,eax
    0x2d8850e: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d88513: mov    r12,rax
    0x2d88516: mov    rax,QWORD PTR [rbx]
    0x2d88519: mov    rdi,rbx
    0x2d8851c: call   QWORD PTR [rax+0xc0]
    0x2d88522: mov    rbx,rax
    0x2d88525: mov    rdi,r13
    0x2d88528: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d8852d: mov    rsi,rsp
    0x2d88530: mov    rdi,rbx
    0x2d88533: mov    edx,eax
    0x2d88535: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d8853a: mov    rbp,rax
    0x2d8853d: mov    rdi,rbp
    0x2d88540: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2d88545: test   eax,eax
    0x2d88547: mov    QWORD PTR [rsp+0x8],r15
    0x2d8854c: je     2d88596
    0x2d8854e: mov    rdi,rbp
    0x2d88551: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d88556: mov    rbx,rax
    0x2d88559: mov    rdi,rbp
    0x2d8855c: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d88561: mov    rbp,rax
    0x2d88564: cmp    rbx,rbp
    0x2d88567: je     2d88596
    0x2d88569: nop    DWORD PTR [rax+0x0]
    0x2d88570: mov    rdi,rbx
    0x2d88573: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d88578: test   rax,rax
    0x2d8857b: je     2d8858d
    0x2d8857d: mov    rdi,rax
    0x2d88580: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2d88585: test   eax,eax
    0x2d88587: je     2d88707
    0x2d8858d: add    rbx,0x8
    0x2d88591: cmp    rbp,rbx
    0x2d88594: jne    2d88570
    0x2d88596: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2d8859b: mov    rdi,rax
    0x2d8859e: call   1f639f0 <GameCore::Barbarian::Manager::EditClansManager()@plt>
    0x2d885a3: mov    rbx,rax
    0x2d885a6: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x2d885ab: test   al,al
    0x2d885ad: je     2d885d9
    0x2d885af: lea    rbp,[rsp+0x50]
    0x2d885b4: mov    rsi,rsp
    0x2d885b7: mov    rdi,rbp
    0x2d885ba: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d885bf: mov    rdi,r13
    0x2d885c2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d885c7: mov    rdi,rbx
    0x2d885ca: mov    rsi,rbp
    0x2d885cd: mov    edx,eax
    0x2d885cf: mov    rcx,r13
    0x2d885d2: call   1e29160 <GameCore::Barbarian::ClansManager::ClearCamp(GameCore::PlotCoord, GameCore::PlayerTypes, GameCore::Unit::Instance*)@plt>
    0x2d885d7: jmp    2d88600
    0x2d885d9: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d885de: mov    rcx,QWORD PTR [rax]
    0x2d885e1: mov    rsi,rsp
    0x2d885e4: mov    rdi,rax
    0x2d885e7: call   QWORD PTR [rcx+0x70]
    0x2d885ea: mov    rbx,rax
    0x2d885ed: call   1f5a4b0 <GameCore::Rules::Improvements::Get()@plt>
    0x2d885f2: mov    rdi,rax
    0x2d885f5: mov    rsi,r13
    0x2d885f8: mov    rdx,rbx
    0x2d885fb: call   1f054e0 <GameCore::Rules::Improvements::Instance::UnitActivateImprovement(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d88600: lea    rdi,[rsp+0x40]
    0x2d88605: mov    esi,0x202a89dd
    0x2d8860a: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d8860f: lea    rbx,[rsp+0x58]
    0x2d88614: mov    rdi,rbx
    0x2d88617: mov    rsi,r13
    0x2d8861a: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8861f: mov    ecx,DWORD PTR [rsp]
    0x2d88622: mov    r8d,DWORD PTR [rsp+0x4]
    0x2d88627: mov    rdi,QWORD PTR [rsp+0x40]
    0x2d8862c: mov    rdx,rsp
    0x2d8862f: mov    rsi,rbx
    0x2d88632: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d88637: mov    rax,QWORD PTR [r15]
    0x2d8863a: mov    rbx,QWORD PTR [rax+0x50]
    0x2d8863e: mov    rdi,r12
    0x2d88641: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d88646: mov    edx,DWORD PTR [r15+0x24]
    0x2d8864a: mov    ecx,0x1
    0x2d8864f: mov    rdi,r15
    0x2d88652: mov    esi,eax
    0x2d88654: call   rbx
    0x2d88656: mov    ebx,eax
    0x2d88658: mov    rax,QWORD PTR [rip+0xd843a1]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2d8865f: mov    ebp,DWORD PTR [rax]
    0x2d88661: mov    r15,r12
    0x2d88664: lea    r12,[rsp+0x38]
    0x2d88669: mov    rdi,r12
    0x2d8866c: mov    esi,ebx
    0x2d8866e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d88673: mov    rdi,r15
    0x2d88676: mov    esi,ebp
    0x2d88678: mov    rdx,r12
    0x2d8867b: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x2d88680: lea    rsi,[rip+0x168e34]        # 2ef14bb <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x29b>
    0x2d88687: lea    rbp,[rsp+0x58]
    0x2d8868c: mov    rdi,rbp
    0x2d8868f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d88694: mov    rdi,rbp
    0x2d88697: mov    esi,ebx
    0x2d88699: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8869e: lea    rdi,[rsp+0x30]
    0x2d886a3: mov    esi,0x45b517d6
    0x2d886a8: xor    edx,edx
    0x2d886aa: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d886af: lea    rdi,[rsp+0x28]
    0x2d886b4: mov    rsi,r13
    0x2d886b7: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d886bc: mov    rdi,r13
    0x2d886bf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d886c4: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d886c9: lea    rsi,[rsp+0x28]
    0x2d886ce: lea    rcx,[rsp+0x58]
    0x2d886d3: mov    rdx,rax
    0x2d886d6: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2d886db: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d886e0: mov    rsi,r13
    0x2d886e3: mov    rdx,r14
    0x2d886e6: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d886eb: lea    rdi,[rsp+0x58]
    0x2d886f0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d886f5: add    rsp,0xd8
    0x2d886fc: pop    rbx
    0x2d886fd: pop    r12
    0x2d886ff: pop    r13
    0x2d88701: pop    r14
    0x2d88703: pop    r15
    0x2d88705: pop    rbp
    0x2d88706: ret
    0x2d88707: mov    rdi,rbx
    0x2d8870a: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d8870f: mov    rbx,rax
    0x2d88712: lea    rdi,[rsp+0x48]
    0x2d88717: mov    esi,0x202a89dd
    0x2d8871c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d88721: lea    rdi,[rsp+0x58]
    0x2d88726: mov    rsi,r13
    0x2d88729: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8872e: mov    rdi,rbx
    0x2d88731: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d88736: mov    QWORD PTR [rsp+0x20],rax
    0x2d8873b: mov    rdi,rbx
    0x2d8873e: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d88743: mov    ebp,eax
    0x2d88745: mov    rdi,rbx
    0x2d88748: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d8874d: mov    rdi,QWORD PTR [rsp+0x48]
    0x2d88752: lea    rsi,[rsp+0x58]
    0x2d88757: mov    rdx,QWORD PTR [rsp+0x20]
    0x2d8875c: mov    ecx,ebp
    0x2d8875e: mov    r8d,eax
    0x2d88761: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d88766: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d8876b: mov    rbp,rax
    0x2d8876e: mov    rax,QWORD PTR [rbp+0x0]
    0x2d88772: mov    r15,QWORD PTR [rax+0x78]
    0x2d88776: mov    rdi,r12
    0x2d88779: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d8877e: mov    edx,0x32
    0x2d88783: mov    rdi,rbp
    0x2d88786: mov    rsi,rbx
    0x2d88789: mov    ecx,eax
    0x2d8878b: call   r15
    0x2d8878e: mov    r15,QWORD PTR [rsp+0x8]
    0x2d88793: jmp    2d88637
    0x2d88798: jmp    2d8879a
    0x2d8879a: mov    rbx,rax
    0x2d8879d: lea    rdi,[rsp+0x58]
    0x2d887a2: call   1e2f960 <Localization::String::~String()@plt>
    0x2d887a7: mov    rdi,rbx
    0x2d887aa: call   1f76d40 <_Unwind_Resume@plt>
    0x2d887af: mov    rbx,rax
    0x2d887b2: lea    rdi,[rsp+0x10]
    0x2d887b7: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d887bc: mov    rdi,rbx
    0x2d887bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88480";
}
// XP2 pending 0x2d887d0
Localization::String GameCore::Unit::Commands::HeroNavalGoldRaid::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d887d0: push   rbp
    0x2d887d1: push   r15
    0x2d887d3: push   r14
    0x2d887d5: push   r12
    0x2d887d7: push   rbx
    0x2d887d8: mov    r14,rcx
    0x2d887db: mov    ebp,edx
    0x2d887dd: mov    rbx,rsi
    0x2d887e0: mov    r15,rdi
    0x2d887e3: mov    rax,QWORD PTR [rbx]
    0x2d887e6: mov    edx,DWORD PTR [rbx+0x24]
    0x2d887e9: mov    ecx,0x1
    0x2d887ee: mov    rdi,rbx
    0x2d887f1: mov    esi,ebp
    0x2d887f3: call   QWORD PTR [rax+0x50]
    0x2d887f6: mov    r12d,eax
    0x2d887f9: mov    rdi,r15
    0x2d887fc: mov    rsi,rbx
    0x2d887ff: mov    edx,ebp
    0x2d88801: mov    rcx,r14
    0x2d88804: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d88809: mov    rdi,r15
    0x2d8880c: mov    esi,r12d
    0x2d8880f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d88814: mov    rax,r15
    0x2d88817: pop    rbx
    0x2d88818: pop    r12
    0x2d8881a: pop    r14
    0x2d8881c: pop    r15
    0x2d8881e: pop    rbp
    0x2d8881f: ret
    0x2d88820: mov    rbx,rax
    0x2d88823: mov    rdi,r15
    0x2d88826: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8882b: mov    rdi,rbx
    0x2d8882e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d887d0";
}
// XP2 pending 0x2d88840
GameCore::SharedParameters::InstanceRef GameCore::Unit::Commands::HeroNavalGoldRaid::MakeParameters() const {
    /* XP2 assembly
    0x2d88840: push   rbp
    0x2d88841: push   r14
    0x2d88843: push   rbx
    0x2d88844: mov    rbx,rdi
    0x2d88847: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8884c: mov    r14d,eax
    0x2d8884f: lea    rdx,[rip+0x20a380]        # 2f92bd6 <typeinfo name for GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x76>
    0x2d88856: mov    edi,0x18
    0x2d8885b: mov    ecx,0xd2
    0x2d88860: mov    r8d,0x33
    0x2d88866: xor    r9d,r9d
    0x2d88869: mov    esi,r14d
    0x2d8886c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d88871: mov    rbp,rax
    0x2d88874: xorps  xmm0,xmm0
    0x2d88877: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d8887b: mov    QWORD PTR [rbp+0x10],0x0
    0x2d88883: mov    rdi,rbp
    0x2d88886: call   1f8f9e0 <GameCore::SharedParameters::SingleLocation::SingleLocation()@plt>
    0x2d8888b: xor    edx,edx
    0x2d8888d: mov    rdi,rbx
    0x2d88890: mov    rsi,rbp
    0x2d88893: call   1e7ad70 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::SharedParameters::SingleLocation>(GameCore::SharedParameters::SingleLocation*, std::__1::enable_if<is_convertible<GameCore::SharedParameters::SingleLocation*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d88898: mov    rax,rbx
    0x2d8889b: pop    rbx
    0x2d8889c: pop    r14
    0x2d8889e: pop    rbp
    0x2d8889f: ret
    0x2d888a0: mov    rbx,rax
    0x2d888a3: lea    rdx,[rip+0x20a32c]        # 2f92bd6 <typeinfo name for GameCore::Unit::Commands::HeroKillWeakerUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x76>
    0x2d888aa: mov    ecx,0xd2
    0x2d888af: mov    r8d,0x33
    0x2d888b5: xor    r9d,r9d
    0x2d888b8: mov    rdi,rbp
    0x2d888bb: mov    esi,r14d
    0x2d888be: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d888c3: mov    rdi,rbx
    0x2d888c6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88840";
}
// XP2 pending 0x2d888d0
bool GameCore::Unit::Commands::HeroNavalGoldRaid::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d888d0: push   r14
    0x2d888d2: push   rbx
    0x2d888d3: sub    rsp,0x18
    0x2d888d7: mov    rbx,rsi
    0x2d888da: mov    r14,rdi
    0x2d888dd: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d888e2: mov    rcx,QWORD PTR [rax]
    0x2d888e5: mov    esi,0x9b988476
    0x2d888ea: mov    rdi,rax
    0x2d888ed: call   QWORD PTR [rcx+0x90]
    0x2d888f3: mov    DWORD PTR [rbx],eax
    0x2d888f5: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d888fa: mov    rcx,QWORD PTR [rax]
    0x2d888fd: mov    rdi,rax
    0x2d88900: mov    rsi,rbx
    0x2d88903: call   QWORD PTR [rcx+0xa0]
    0x2d88909: mov    rax,QWORD PTR [rbx+0x8]
    0x2d8890d: mov    QWORD PTR [rsp+0x8],rax
    0x2d88912: mov    rax,QWORD PTR [rbx+0x10]
    0x2d88916: mov    QWORD PTR [rsp+0x10],rax
    0x2d8891b: test   rax,rax
    0x2d8891e: je     2d88929
    0x2d88920: lock add QWORD PTR [rax+0x8],0x1
    0x2d88929: lea    rbx,[rsp+0x8]
    0x2d8892e: mov    rdi,rbx
    0x2d88931: call   1fa7720 <GameCore::Unit::Commands::HeroNavalGoldRaid::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d88936: lea    rdi,[rax+0xc]
    0x2d8893a: mov    rsi,r14
    0x2d8893d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d88942: mov    rdi,rbx
    0x2d88945: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8894a: mov    al,0x1
    0x2d8894c: add    rsp,0x18
    0x2d88950: pop    rbx
    0x2d88951: pop    r14
    0x2d88953: ret
    */
    throw "TODO: reconstruct 0x2d888d0";
}
// XP2 pending 0x2d88a90
GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * GameCore::Unit::Commands::HeroNavalGoldRaid::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d88a90: mov    rax,QWORD PTR [rdi]
    0x2d88a93: ret
    */
    throw "TODO: reconstruct 0x2d88a90";
}
// XP2 pending 0x2d88a80
const GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * GameCore::Unit::Commands::HeroNavalGoldRaid::GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d88a80: mov    rax,QWORD PTR [rdi]
    0x2d88a83: ret
    */
    throw "TODO: reconstruct 0x2d88a80";
}
// XP2 pending 0x2d88310
bool GameCore::Unit::Commands::HeroNavalGoldRaid::PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d88310: push   rbp
    0x2d88311: push   r15
    0x2d88313: push   r14
    0x2d88315: push   r13
    0x2d88317: push   r12
    0x2d88319: push   rbx
    0x2d8831a: sub    rsp,0x18
    0x2d8831e: mov    r14,rsi
    0x2d88321: mov    r12,rdi
    0x2d88324: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d88329: mov    edi,eax
    0x2d8832b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d88330: mov    r15,rax
    0x2d88333: mov    rdi,r15
    0x2d88336: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2d8833b: mov    rbx,rax
    0x2d8833e: lea    r13,[rsp+0x10]
    0x2d88343: mov    rdi,r13
    0x2d88346: mov    rsi,r14
    0x2d88349: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d8834e: mov    rdi,rbx
    0x2d88351: mov    rsi,r13
    0x2d88354: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d88359: test   al,al
    0x2d8835b: je     2d88461
    0x2d88361: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d88366: test   rax,rax
    0x2d88369: je     2d88461
    0x2d8836f: mov    rcx,QWORD PTR [rax]
    0x2d88372: mov    rdi,rax
    0x2d88375: call   QWORD PTR [rcx+0xc0]
    0x2d8837b: mov    rbx,rax
    0x2d8837e: mov    rdi,r12
    0x2d88381: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d88386: mov    ebp,eax
    0x2d88388: lea    r12,[rsp+0x10]
    0x2d8838d: mov    rdi,r12
    0x2d88390: mov    rsi,r14
    0x2d88393: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d88398: mov    rdi,rbx
    0x2d8839b: mov    rsi,r12
    0x2d8839e: mov    edx,ebp
    0x2d883a0: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d883a5: mov    rbp,rax
    0x2d883a8: mov    rdi,rbp
    0x2d883ab: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d883b0: mov    rbx,rax
    0x2d883b3: mov    rdi,rbp
    0x2d883b6: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d883bb: mov    r12,rax
    0x2d883be: cmp    rbx,r12
    0x2d883c1: je     2d88429
    0x2d883c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d883d0: mov    rdi,r15
    0x2d883d3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d883d8: mov    rbp,rax
    0x2d883db: mov    rdi,rbx
    0x2d883de: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d883e3: mov    rdi,rbp
    0x2d883e6: mov    esi,eax
    0x2d883e8: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d883ed: test   al,al
    0x2d883ef: je     2d88420
    0x2d883f1: mov    rdi,rbx
    0x2d883f4: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d883f9: mov    r13,rax
    0x2d883fc: test   r13,r13
    0x2d883ff: je     2d88420
    0x2d88401: mov    rdi,r13
    0x2d88404: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d88409: test   al,al
    0x2d8840b: je     2d88420
    0x2d8840d: mov    rdi,r13
    0x2d88410: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2d88415: test   eax,eax
    0x2d88417: je     2d88472
    0x2d88419: nop    DWORD PTR [rax+0x0]
    0x2d88420: add    rbx,0x8
    0x2d88424: cmp    r12,rbx
    0x2d88427: jne    2d883d0
    0x2d88429: mov    rdi,r14
    0x2d8842c: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d88431: mov    ebx,eax
    0x2d88433: cmp    ebx,0xffffffff
    0x2d88436: je     2d88461
    0x2d88438: lea    rdi,[rip+0x1fff13]        # 2f88352 <GameSummaryRepository_CurrentVersion+0xce2>
    0x2d8843f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d88444: lea    rdi,[rsp+0x8]
    0x2d88449: mov    esi,eax
    0x2d8844b: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2d88450: mov    edi,DWORD PTR [rsp+0x8]
    0x2d88454: call   1f2b4e0 <GameCore::ImprovementTypes GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(GameCore::HashID)@plt>
    0x2d88459: mov    ecx,eax
    0x2d8845b: mov    al,0x1
    0x2d8845d: cmp    ebx,ecx
    0x2d8845f: je     2d88463
    0x2d88461: xor    eax,eax
    0x2d88463: add    rsp,0x18
    0x2d88467: pop    rbx
    0x2d88468: pop    r12
    0x2d8846a: pop    r13
    0x2d8846c: pop    r14
    0x2d8846e: pop    r15
    0x2d88470: pop    rbp
    0x2d88471: ret
    0x2d88472: mov    al,0x1
    0x2d88474: jmp    2d88463
    */
    throw "TODO: reconstruct 0x2d88310";
}
#endif // XP2 scaffold
