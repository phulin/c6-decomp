
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::PetTheDog
// XP2 pending 0x2d8e340
GameCore::Unit::Commands::PetTheDog::~PetTheDog() {
    /* XP2 assembly
    0x2d8e340: push   rbx
    0x2d8e341: mov    rbx,rdi
    0x2d8e344: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8e349: mov    rdi,rbx
    0x2d8e34c: pop    rbx
    0x2d8e34d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8e340";
}
// XP2 pending 0x2d8de90
void GameCore::Unit::Commands::PetTheDog::Register() {
    /* XP2 assembly
    0x2d8de90: push   r14
    0x2d8de92: push   rbx
    0x2d8de93: sub    rsp,0x68
    0x2d8de97: xorps  xmm0,xmm0
    0x2d8de9a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8de9f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d8dea4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d8dea9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8deae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d8deb3: movaps XMMWORD PTR [rsp],xmm0
    0x2d8deb7: mov    QWORD PTR [rsp+0x60],0x0
    0x2d8dec0: mov    rdi,rsp
    0x2d8dec3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d8dec8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8decd: mov    rbx,rax
    0x2d8ded0: mov    rax,QWORD PTR [rbx]
    0x2d8ded3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8deda: call   1f39ad0 <GameCore::Unit::Commands::PetTheDog::Create()@plt>
    0x2d8dedf: mov    rdi,rbx
    0x2d8dee2: mov    rsi,rax
    0x2d8dee5: call   r14
    0x2d8dee8: mov    rdi,rsp
    0x2d8deeb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8def0: add    rsp,0x68
    0x2d8def4: pop    rbx
    0x2d8def5: pop    r14
    0x2d8def7: ret
    0x2d8def8: mov    rbx,rax
    0x2d8defb: mov    rdi,rsp
    0x2d8defe: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8df03: mov    rdi,rbx
    0x2d8df06: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8de90";
}
// XP2 pending 0x2d8df10
GameCore::Unit::Commands::PetTheDog * GameCore::Unit::Commands::PetTheDog::Create() {
    /* XP2 assembly
    0x2d8df10: push   rbx
    0x2d8df11: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8df16: lea    rdx,[rip+0x205b73]        # 2f93a90 <typeinfo name for GameCore::Unit::Commands::Paradrop::IsDepartingFromAirfield(GameCore::Unit::Instance const*, GameCore::PlotCoord)::$_1+0x60>
    0x2d8df1d: mov    edi,0x18
    0x2d8df22: mov    ecx,0x18
    0x2d8df27: mov    r8d,0x33
    0x2d8df2d: xor    r9d,r9d
    0x2d8df30: mov    esi,eax
    0x2d8df32: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8df37: mov    rbx,rax
    0x2d8df3a: mov    rdi,rbx
    0x2d8df3d: call   1ece910 <GameCore::Unit::Commands::PetTheDog::PetTheDog()@plt>
    0x2d8df42: mov    rax,rbx
    0x2d8df45: pop    rbx
    0x2d8df46: ret
    */
    throw "TODO: reconstruct 0x2d8df10";
}
// XP2 pending 0x2d8df50
GameCore::Unit::Commands::PetTheDog::PetTheDog() {
    /* XP2 assembly
    0x2d8df50: push   rbx
    0x2d8df51: mov    rbx,rdi
    0x2d8df54: call   1f4b4a0 <GameCore::Unit::Commands::BaseHandler::BaseHandler()@plt>
    0x2d8df59: mov    rax,QWORD PTR [rip+0xd87cd8]        # 3b15c38 <vtable for GameCore::Unit::Commands::PetTheDog+0x18b28>
    0x2d8df60: add    rax,0x10
    0x2d8df64: mov    QWORD PTR [rbx],rax
    0x2d8df67: mov    QWORD PTR [rbx+0xc],0xffffffffba044881
    0x2d8df6f: mov    WORD PTR [rbx+0x14],0x0
    0x2d8df75: pop    rbx
    0x2d8df76: ret
    */
    throw "TODO: reconstruct 0x2d8df50";
}
// XP2 pending 0x2d8df80
bool GameCore::Unit::Commands::PetTheDog::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d8df80: push   rbp
    0x2d8df81: push   r15
    0x2d8df83: push   r14
    0x2d8df85: push   r13
    0x2d8df87: push   r12
    0x2d8df89: push   rbx
    0x2d8df8a: sub    rsp,0x88
    0x2d8df91: mov    r14,r8
    0x2d8df94: mov    r12d,ecx
    0x2d8df97: mov    rbx,rsi
    0x2d8df9a: mov    r15,rdi
    0x2d8df9d: test   rbx,rbx
    0x2d8dfa0: je     2d8e145
    0x2d8dfa6: mov    rdi,rbx
    0x2d8dfa9: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2d8dfae: test   rax,rax
    0x2d8dfb1: je     2d8e145
    0x2d8dfb7: mov    rdi,rbx
    0x2d8dfba: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d8dfbf: test   rax,rax
    0x2d8dfc2: je     2d8e145
    0x2d8dfc8: mov    rdi,rbx
    0x2d8dfcb: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2d8dfd0: test   al,al
    0x2d8dfd2: je     2d8e145
    0x2d8dfd8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d8dfdd: mov    rcx,QWORD PTR [rax]
    0x2d8dfe0: mov    rdi,rax
    0x2d8dfe3: call   QWORD PTR [rcx+0xc0]
    0x2d8dfe9: mov    rbp,rax
    0x2d8dfec: lea    r13,[rsp+0x8]
    0x2d8dff1: mov    rdi,r13
    0x2d8dff4: mov    rsi,rbx
    0x2d8dff7: call   1fa2900 <GameCore::Unit::IInstance::GetLayeredLocation() const@plt>
    0x2d8dffc: mov    rdi,rbp
    0x2d8dfff: mov    rsi,r13
    0x2d8e002: call   1ec0b70 <GameCore::Map::UnitContainer::GetUnits(GameCore::LayeredPlotCoord const&) const@plt>
    0x2d8e007: mov    r13,rax
    0x2d8e00a: mov    rdi,rbx
    0x2d8e00d: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2d8e012: xor    ebp,ebp
    0x2d8e014: xor    edx,edx
    0x2d8e016: mov    rdi,rax
    0x2d8e019: mov    rsi,r13
    0x2d8e01c: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x2d8e021: mov    r13d,eax
    0x2d8e024: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2d8e029: mov    rdi,rax
    0x2d8e02c: call   1e6f280 <GameCore::Game::GlobalParameters::PLOT_UNIT_LIMIT() const@plt>
    0x2d8e031: cmp    r13d,eax
    0x2d8e034: ja     2d8e147
    0x2d8e03a: mov    ebp,DWORD PTR [r15+0x10]
    0x2d8e03e: cmp    ebp,0xffffffff
    0x2d8e041: jne    2d8e08b
    0x2d8e043: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d8e048: mov    rbp,rax
    0x2d8e04b: lea    rdi,[rip+0x205a9f]        # 2f93af1 <typeinfo name for GameCore::Unit::Commands::Paradrop::IsDepartingFromAirfield(GameCore::Unit::Instance const*, GameCore::PlotCoord)::$_1+0xc1>
    0x2d8e052: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d8e057: mov    rdi,rbp
    0x2d8e05a: mov    esi,eax
    0x2d8e05c: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d8e061: test   rax,rax
    0x2d8e064: je     2d8e07e
    0x2d8e066: mov    rdi,rax
    0x2d8e069: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2d8e06e: mov    ebp,eax
    0x2d8e070: mov    DWORD PTR [r15+0x10],ebp
    0x2d8e074: cmp    ebp,0xffffffff
    0x2d8e077: jne    2d8e08b
    0x2d8e079: jmp    2d8e145
    0x2d8e07e: mov    ebp,DWORD PTR [r15+0x10]
    0x2d8e082: cmp    ebp,0xffffffff
    0x2d8e085: je     2d8e145
    0x2d8e08b: mov    rdi,rbx
    0x2d8e08e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d8e093: cmp    ebp,eax
    0x2d8e095: sete   bpl
    0x2d8e099: jne    2d8e147
    0x2d8e09f: test   r12b,r12b
    0x2d8e0a2: jne    2d8e147
    0x2d8e0a8: cmp    BYTE PTR [r15+0x14],0x0
    0x2d8e0ad: jne    2d8e110
    0x2d8e0af: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d8e0b4: test   rax,rax
    0x2d8e0b7: je     2d8e110
    0x2d8e0b9: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d8e0be: lea    rdi,[rsp+0x8]
    0x2d8e0c3: mov    rsi,rax
    0x2d8e0c6: call   1edb270 <GameCore::Configuration::Game::Instance::GetEnabledMods() const@plt>
    0x2d8e0cb: mov    rbp,QWORD PTR [rsp+0x8]
    0x2d8e0d0: mov    rbx,QWORD PTR [rsp+0x10]
    0x2d8e0d5: cmp    rbp,rbx
    0x2d8e0d8: je     2d8e101
    0x2d8e0da: lea    r12,[rip+0x205a1b]        # 2f93afc <typeinfo name for GameCore::Unit::Commands::Paradrop::IsDepartingFromAirfield(GameCore::Unit::Instance const*, GameCore::PlotCoord)::$_1+0xcc>
    0x2d8e0e1: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d8e0e5: mov    rsi,r12
    0x2d8e0e8: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d8e0ed: test   eax,eax
    0x2d8e0ef: je     2d8e0fc
    0x2d8e0f1: add    rbp,0x10
    0x2d8e0f5: cmp    rbx,rbp
    0x2d8e0f8: jne    2d8e0e1
    0x2d8e0fa: jmp    2d8e101
    0x2d8e0fc: mov    BYTE PTR [r15+0x15],0x1
    0x2d8e101: lea    rdi,[rsp+0x8]
    0x2d8e106: call   1ec4d90 <std::__1::__vector_base<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::~__vector_base()@plt>
    0x2d8e10b: mov    BYTE PTR [r15+0x14],0x1
    0x2d8e110: cmp    BYTE PTR [r15+0x15],0x0
    0x2d8e115: je     2d8e15b
    0x2d8e117: lea    rsi,[rip+0x205a03]        # 2f93b21 <typeinfo name for GameCore::Unit::Commands::Paradrop::IsDepartingFromAirfield(GameCore::Unit::Instance const*, GameCore::PlotCoord)::$_1+0xf1>
    0x2d8e11e: lea    rbx,[rsp+0x8]
    0x2d8e123: mov    rdi,rbx
    0x2d8e126: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d8e12b: mov    esi,0x87150719
    0x2d8e130: mov    rdi,r14
    0x2d8e133: mov    rdx,rbx
    0x2d8e136: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8e13b: lea    rdi,[rsp+0x8]
    0x2d8e140: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8e145: xor    ebp,ebp
    0x2d8e147: mov    eax,ebp
    0x2d8e149: add    rsp,0x88
    0x2d8e150: pop    rbx
    0x2d8e151: pop    r12
    0x2d8e153: pop    r13
    0x2d8e155: pop    r14
    0x2d8e157: pop    r15
    0x2d8e159: pop    rbp
    0x2d8e15a: ret
    0x2d8e15b: mov    bpl,0x1
    0x2d8e15e: jmp    2d8e147
    0x2d8e160: mov    rbx,rax
    0x2d8e163: lea    rdi,[rsp+0x8]
    0x2d8e168: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8e16d: mov    rdi,rbx
    0x2d8e170: call   1f76d40 <_Unwind_Resume@plt>
    0x2d8e175: mov    rbx,rax
    0x2d8e178: lea    rdi,[rsp+0x8]
    0x2d8e17d: call   1ec4d90 <std::__1::__vector_base<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::~__vector_base()@plt>
    0x2d8e182: mov    rdi,rbx
    0x2d8e185: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8df80";
}
// XP2 pending 0x2d8e190
void GameCore::Unit::Commands::PetTheDog::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d8e190: push   rbp
    0x2d8e191: push   r15
    0x2d8e193: push   r14
    0x2d8e195: push   r12
    0x2d8e197: push   rbx
    0x2d8e198: sub    rsp,0x60
    0x2d8e19c: mov    r14,rdx
    0x2d8e19f: mov    rbx,rsi
    0x2d8e1a2: mov    r15,rdi
    0x2d8e1a5: mov    rdi,rbx
    0x2d8e1a8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8e1ad: mov    edi,eax
    0x2d8e1af: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d8e1b4: mov    rdi,rbx
    0x2d8e1b7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8e1bc: mov    edi,eax
    0x2d8e1be: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2d8e1c3: test   al,al
    0x2d8e1c5: je     2d8e1f6
    0x2d8e1c7: lea    rdi,[rsp+0x10]
    0x2d8e1cc: mov    esi,0xb6b48d9c
    0x2d8e1d1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d8e1d6: mov    rdi,rbx
    0x2d8e1d9: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d8e1de: mov    ebp,eax
    0x2d8e1e0: mov    rdi,rbx
    0x2d8e1e3: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d8e1e8: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d8e1ed: mov    esi,ebp
    0x2d8e1ef: mov    edx,eax
    0x2d8e1f1: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2d8e1f6: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d8e1fb: mov    rbp,rax
    0x2d8e1fe: mov    rdi,rbx
    0x2d8e201: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d8e206: mov    rdi,rbp
    0x2d8e209: mov    rsi,rax
    0x2d8e20c: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d8e211: test   al,al
    0x2d8e213: je     2d8e2a4
    0x2d8e219: lea    rdi,[rsp+0x8]
    0x2d8e21e: mov    esi,0x981a9186
    0x2d8e223: mov    edx,0xe8cb814e
    0x2d8e228: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d8e22d: lea    rbp,[rsp+0x38]
    0x2d8e232: mov    rdi,rbp
    0x2d8e235: mov    rsi,rbx
    0x2d8e238: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8e23d: lea    rdi,[rsp+0x40]
    0x2d8e242: mov    esi,0xf0548bb7
    0x2d8e247: mov    rdx,rbp
    0x2d8e24a: call   1e83070 <GameCore::Reporting::Value::Value(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x2d8e24f: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d8e254: mov    r12,rax
    0x2d8e257: mov    rdi,rbx
    0x2d8e25a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d8e25f: mov    rdi,r12
    0x2d8e262: mov    rsi,rax
    0x2d8e265: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d8e26a: movzx  edx,al
    0x2d8e26d: lea    rdi,[rsp+0x18]
    0x2d8e272: mov    esi,0x6e3a8f43
    0x2d8e277: call   1e9f570 <GameCore::Reporting::Value::Value(unsigned int, bool)@plt>
    0x2d8e27c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d8e281: lea    rsi,[rsp+0x40]
    0x2d8e286: lea    rdx,[rsp+0x18]
    0x2d8e28b: call   1e578a0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2d8e290: lea    rdi,[rsp+0x18]
    0x2d8e295: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d8e29a: lea    rdi,[rsp+0x40]
    0x2d8e29f: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d8e2a4: mov    rdi,r15
    0x2d8e2a7: mov    rsi,rbx
    0x2d8e2aa: mov    rdx,r14
    0x2d8e2ad: call   1f34c60 <GameCore::Unit::Commands::BaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d8e2b2: add    rsp,0x60
    0x2d8e2b6: pop    rbx
    0x2d8e2b7: pop    r12
    0x2d8e2b9: pop    r14
    0x2d8e2bb: pop    r15
    0x2d8e2bd: pop    rbp
    0x2d8e2be: ret
    0x2d8e2bf: mov    rbx,rax
    0x2d8e2c2: lea    rdi,[rsp+0x18]
    0x2d8e2c7: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d8e2cc: jmp    2d8e2d1
    0x2d8e2ce: mov    rbx,rax
    0x2d8e2d1: lea    rdi,[rsp+0x40]
    0x2d8e2d6: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d8e2db: mov    rdi,rbx
    0x2d8e2de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8e190";
}
// XP2 pending 0x2d8e2f0
GameCore::Unit::Commands::Request GameCore::Unit::Commands::PetTheDog::MakeRequest() {
    /* XP2 assembly
    0x2d8e2f0: push   r14
    0x2d8e2f2: push   rbx
    0x2d8e2f3: push   rax
    0x2d8e2f4: mov    rbx,rdi
    0x2d8e2f7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d8e2fc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8e301: mov    rcx,QWORD PTR [rax]
    0x2d8e304: mov    esi,0xba044881
    0x2d8e309: mov    rdi,rax
    0x2d8e30c: call   QWORD PTR [rcx+0x90]
    0x2d8e312: mov    DWORD PTR [rbx],eax
    0x2d8e314: mov    rax,rbx
    0x2d8e317: add    rsp,0x8
    0x2d8e31b: pop    rbx
    0x2d8e31c: pop    r14
    0x2d8e31e: ret
    0x2d8e31f: mov    r14,rax
    0x2d8e322: mov    rdi,rbx
    0x2d8e325: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8e32a: mov    rdi,r14
    0x2d8e32d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8e2f0";
}
#endif // XP2 scaffold
