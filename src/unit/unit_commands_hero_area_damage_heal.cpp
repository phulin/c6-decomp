
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroAreaDamageHeal
// XP2 pending 0x2d84130
GameCore::Unit::Commands::HeroAreaDamageHeal::~HeroAreaDamageHeal() {
    /* XP2 assembly
    0x2d84130: push   rbx
    0x2d84131: mov    rbx,rdi
    0x2d84134: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d84139: mov    rdi,rbx
    0x2d8413c: pop    rbx
    0x2d8413d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d84130";
}
// XP2 pending 0x2d83940
void GameCore::Unit::Commands::HeroAreaDamageHeal::Register() {
    /* XP2 assembly
    0x2d83940: push   r14
    0x2d83942: push   rbx
    0x2d83943: sub    rsp,0x68
    0x2d83947: xorps  xmm0,xmm0
    0x2d8394a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8394f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d83954: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d83959: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8395e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d83963: movaps XMMWORD PTR [rsp],xmm0
    0x2d83967: mov    QWORD PTR [rsp+0x60],0x0
    0x2d83970: mov    rdi,rsp
    0x2d83973: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d83978: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8397d: mov    rbx,rax
    0x2d83980: mov    rax,QWORD PTR [rbx]
    0x2d83983: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8398a: call   1fa3d60 <GameCore::Unit::Commands::HeroAreaDamageHeal::Create()@plt>
    0x2d8398f: mov    rdi,rbx
    0x2d83992: mov    rsi,rax
    0x2d83995: call   r14
    0x2d83998: mov    rdi,rsp
    0x2d8399b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d839a0: add    rsp,0x68
    0x2d839a4: pop    rbx
    0x2d839a5: pop    r14
    0x2d839a7: ret
    0x2d839a8: mov    rbx,rax
    0x2d839ab: mov    rdi,rsp
    0x2d839ae: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d839b3: mov    rdi,rbx
    0x2d839b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d83940";
}
// XP2 pending 0x2d839c0
GameCore::Unit::Commands::HeroAreaDamageHeal * GameCore::Unit::Commands::HeroAreaDamageHeal::Create() {
    /* XP2 assembly
    0x2d839c0: push   rbp
    0x2d839c1: push   r14
    0x2d839c3: push   rbx
    0x2d839c4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d839c9: mov    ebp,eax
    0x2d839cb: lea    rdx,[rip+0x20e6e7]        # 2f920b9 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x29>
    0x2d839d2: mov    edi,0x28
    0x2d839d7: mov    ecx,0x20
    0x2d839dc: mov    r8d,0x33
    0x2d839e2: xor    r9d,r9d
    0x2d839e5: mov    esi,ebp
    0x2d839e7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d839ec: mov    rbx,rax
    0x2d839ef: mov    rdi,rbx
    0x2d839f2: call   1f0e6a0 <GameCore::Unit::Commands::HeroAreaDamageHeal::HeroAreaDamageHeal()@plt>
    0x2d839f7: mov    rax,rbx
    0x2d839fa: pop    rbx
    0x2d839fb: pop    r14
    0x2d839fd: pop    rbp
    0x2d839fe: ret
    0x2d839ff: mov    r14,rax
    0x2d83a02: lea    rdx,[rip+0x20e6b0]        # 2f920b9 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x29>
    0x2d83a09: mov    ecx,0x20
    0x2d83a0e: mov    r8d,0x33
    0x2d83a14: xor    r9d,r9d
    0x2d83a17: mov    rdi,rbx
    0x2d83a1a: mov    esi,ebp
    0x2d83a1c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d83a21: mov    rdi,r14
    0x2d83a24: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d839c0";
}
// XP2 pending 0x2d83a30
GameCore::Unit::Commands::HeroAreaDamageHeal::HeroAreaDamageHeal() {
    /* XP2 assembly
    0x2d83a30: push   r14
    0x2d83a32: push   rbx
    0x2d83a33: push   rax
    0x2d83a34: mov    rbx,rdi
    0x2d83a37: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d83a3c: mov    rax,QWORD PTR [rip+0xd8fa55]        # 3b13498 <vtable for GameCore::Unit::Commands::HeroAreaDamageHeal+0x17198>
    0x2d83a43: add    rax,0x10
    0x2d83a47: mov    QWORD PTR [rbx],rax
    0x2d83a4a: mov    DWORD PTR [rbx+0xc],0x2b5d4664
    0x2d83a51: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d83a56: mov    esi,DWORD PTR [rbx+0xc]
    0x2d83a59: mov    rdi,rax
    0x2d83a5c: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d83a61: test   rax,rax
    0x2d83a64: je     2d83a7e
    0x2d83a66: mov    esi,0xef75826b
    0x2d83a6b: mov    rdi,rax
    0x2d83a6e: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d83a73: mov    rdi,rax
    0x2d83a76: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d83a7b: mov    DWORD PTR [rbx+0x24],eax
    0x2d83a7e: mov    rdi,rbx
    0x2d83a81: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d83a86: add    rsp,0x8
    0x2d83a8a: pop    rbx
    0x2d83a8b: pop    r14
    0x2d83a8d: ret
    0x2d83a8e: mov    r14,rax
    0x2d83a91: mov    rdi,rbx
    0x2d83a94: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d83a99: mov    rdi,r14
    0x2d83a9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d83a30";
}
// XP2 pending 0x2d83ab0
bool GameCore::Unit::Commands::HeroAreaDamageHeal::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d83ab0: push   rbp
    0x2d83ab1: push   r15
    0x2d83ab3: push   r14
    0x2d83ab5: push   r13
    0x2d83ab7: push   r12
    0x2d83ab9: push   rbx
    0x2d83aba: sub    rsp,0x88
    0x2d83ac1: mov    r15,r8
    0x2d83ac4: mov    r14d,ecx
    0x2d83ac7: mov    r12,rsi
    0x2d83aca: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d83acf: test   al,al
    0x2d83ad1: je     2d83b78
    0x2d83ad7: mov    rdi,r12
    0x2d83ada: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d83adf: mov    rbx,rsp
    0x2d83ae2: mov    rdi,rbx
    0x2d83ae5: mov    rsi,rax
    0x2d83ae8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d83aed: mov    rdi,rbx
    0x2d83af0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d83af5: test   al,al
    0x2d83af7: je     2d83b78
    0x2d83afd: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d83b02: mov    rbx,rax
    0x2d83b05: xor    ebp,ebp
    0x2d83b07: test   rbx,rbx
    0x2d83b0a: je     2d83b7a
    0x2d83b0c: mov    r13,rsp
    0x2d83b0f: nop
    0x2d83b10: mov    rdi,rbx
    0x2d83b13: mov    rsi,r13
    0x2d83b16: mov    edx,ebp
    0x2d83b18: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d83b1d: test   rax,rax
    0x2d83b20: je     2d83b31
    0x2d83b22: mov    rdi,r12
    0x2d83b25: mov    rsi,rax
    0x2d83b28: call   1ea0310 <GameCore::Unit::Commands::HeroAreaDamageHeal::PlotHasValidTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d83b2d: test   al,al
    0x2d83b2f: jne    2d83b8e
    0x2d83b31: add    ebp,0x1
    0x2d83b34: cmp    ebp,0x6
    0x2d83b37: jb     2d83b10
    0x2d83b39: xor    ebp,ebp
    0x2d83b3b: test   r15,r15
    0x2d83b3e: je     2d83b73
    0x2d83b40: test   bpl,bpl
    0x2d83b43: jne    2d83b73
    0x2d83b45: lea    rsi,[rip+0x20e5d8]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d83b4c: lea    rbx,[rsp+0x8]
    0x2d83b51: mov    rdi,rbx
    0x2d83b54: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d83b59: mov    esi,0x87150719
    0x2d83b5e: mov    rdi,r15
    0x2d83b61: mov    rdx,rbx
    0x2d83b64: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d83b69: lea    rdi,[rsp+0x8]
    0x2d83b6e: call   1e2f960 <Localization::String::~String()@plt>
    0x2d83b73: or     bpl,r14b
    0x2d83b76: jmp    2d83b7a
    0x2d83b78: xor    ebp,ebp
    0x2d83b7a: mov    eax,ebp
    0x2d83b7c: add    rsp,0x88
    0x2d83b83: pop    rbx
    0x2d83b84: pop    r12
    0x2d83b86: pop    r13
    0x2d83b88: pop    r14
    0x2d83b8a: pop    r15
    0x2d83b8c: pop    rbp
    0x2d83b8d: ret
    0x2d83b8e: mov    bpl,0x1
    0x2d83b91: test   r15,r15
    0x2d83b94: jne    2d83b40
    0x2d83b96: jmp    2d83b73
    0x2d83b98: mov    rbx,rax
    0x2d83b9b: lea    rdi,[rsp+0x8]
    0x2d83ba0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d83ba5: mov    rdi,rbx
    0x2d83ba8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d83ab0";
}
// XP2 pending 0x2d83d40
void GameCore::Unit::Commands::HeroAreaDamageHeal::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d83d40: push   rbp
    0x2d83d41: push   r15
    0x2d83d43: push   r14
    0x2d83d45: push   r13
    0x2d83d47: push   r12
    0x2d83d49: push   rbx
    0x2d83d4a: sub    rsp,0x78
    0x2d83d4e: mov    r14,rdx
    0x2d83d51: mov    r12,rsi
    0x2d83d54: mov    QWORD PTR [rsp+0x8],rdi
    0x2d83d59: test   r12,r12
    0x2d83d5c: je     2d84084
    0x2d83d62: mov    rdi,r12
    0x2d83d65: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d83d6a: lea    rbp,[rsp+0x68]
    0x2d83d6f: mov    rdi,rbp
    0x2d83d72: mov    rsi,rax
    0x2d83d75: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d83d7a: mov    rdi,rbp
    0x2d83d7d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d83d82: test   al,al
    0x2d83d84: je     2d84084
    0x2d83d8a: mov    rdi,r12
    0x2d83d8d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d83d92: mov    edi,eax
    0x2d83d94: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d83d99: mov    rdi,rax
    0x2d83d9c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d83da1: mov    QWORD PTR [rsp+0x48],rax
    0x2d83da6: mov    rdi,r12
    0x2d83da9: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d83dae: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d83db3: mov    rbx,rax
    0x2d83db6: test   rbx,rbx
    0x2d83db9: je     2d84084
    0x2d83dbf: mov    QWORD PTR [rsp+0x30],r14
    0x2d83dc4: mov    rax,QWORD PTR [rbx]
    0x2d83dc7: mov    rdi,rbx
    0x2d83dca: call   QWORD PTR [rax+0xc0]
    0x2d83dd0: mov    r15,rax
    0x2d83dd3: xor    eax,eax
    0x2d83dd5: lea    r13,[rsp+0x70]
    0x2d83dda: mov    QWORD PTR [rsp+0x18],r12
    0x2d83ddf: mov    QWORD PTR [rsp+0x38],rbx
    0x2d83de4: mov    QWORD PTR [rsp+0x40],r15
    0x2d83de9: nop    DWORD PTR [rax+0x0]
    0x2d83df0: lea    r14,[rsp+0x28]
    0x2d83df5: mov    rdi,r14
    0x2d83df8: mov    rsi,rbx
    0x2d83dfb: lea    rdx,[rsp+0x68]
    0x2d83e00: mov    DWORD PTR [rsp+0x10],eax
    0x2d83e04: mov    ecx,eax
    0x2d83e06: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d83e0b: mov    rdi,r14
    0x2d83e0e: mov    rbx,rsp
    0x2d83e11: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d83e16: test   al,al
    0x2d83e18: je     2d8400c
    0x2d83e1e: mov    rdi,r15
    0x2d83e21: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2d83e26: test   eax,eax
    0x2d83e28: jle    2d8400c
    0x2d83e2e: xor    ebp,ebp
    0x2d83e30: mov    rdi,r15
    0x2d83e33: lea    rsi,[rsp+0x28]
    0x2d83e38: mov    DWORD PTR [rsp+0x14],ebp
    0x2d83e3c: mov    edx,ebp
    0x2d83e3e: call   1f934b0 <GameCore::Map::UnitContainer::GetUnitsByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x2d83e43: mov    rbp,rax
    0x2d83e46: mov    rdi,rbp
    0x2d83e49: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d83e4e: mov    r15,rax
    0x2d83e51: mov    rdi,rbp
    0x2d83e54: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d83e59: mov    r14,rax
    0x2d83e5c: cmp    r15,r14
    0x2d83e5f: mov    QWORD PTR [rsp+0x20],r14
    0x2d83e64: je     2d83ff0
    0x2d83e6a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d83e70: mov    rdi,r13
    0x2d83e73: mov    rsi,r15
    0x2d83e76: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2d83e7b: mov    rdi,rbx
    0x2d83e7e: mov    rsi,r12
    0x2d83e81: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d83e86: mov    rdi,r13
    0x2d83e89: mov    rsi,rbx
    0x2d83e8c: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2d83e91: test   al,al
    0x2d83e93: jne    2d83fe3
    0x2d83e99: mov    rdi,r13
    0x2d83e9c: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d83ea1: mov    ebp,eax
    0x2d83ea3: mov    rdi,r12
    0x2d83ea6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d83eab: mov    rdi,r13
    0x2d83eae: cmp    ebp,eax
    0x2d83eb0: jne    2d83f40
    0x2d83eb6: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d83ebb: mov    rbp,rax
    0x2d83ebe: test   rbp,rbp
    0x2d83ec1: je     2d83fe3
    0x2d83ec7: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d83ecc: mov    r8,QWORD PTR [rax]
    0x2d83ecf: xor    edx,edx
    0x2d83ed1: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d83ed6: sub    edx,DWORD PTR [rcx+0x24]
    0x2d83ed9: mov    ecx,0xffffffff
    0x2d83ede: mov    rdi,rax
    0x2d83ee1: mov    rsi,rbp
    0x2d83ee4: call   QWORD PTR [r8+0x78]
    0x2d83ee8: mov    esi,0xef523425
    0x2d83eed: lea    rdi,[rsp+0x60]
    0x2d83ef2: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d83ef7: mov    rdi,rbx
    0x2d83efa: mov    rsi,rbp
    0x2d83efd: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d83f02: mov    rdi,rbp
    0x2d83f05: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d83f0a: mov    rbx,rax
    0x2d83f0d: mov    rdi,rbp
    0x2d83f10: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d83f15: mov    r14d,eax
    0x2d83f18: mov    rdi,rbp
    0x2d83f1b: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d83f20: mov    rdi,QWORD PTR [rsp+0x60]
    0x2d83f25: mov    rsi,rsp
    0x2d83f28: mov    rdx,rbx
    0x2d83f2b: mov    ecx,r14d
    0x2d83f2e: mov    r14,QWORD PTR [rsp+0x20]
    0x2d83f33: mov    rbx,rsp
    0x2d83f36: mov    r12,QWORD PTR [rsp+0x18]
    0x2d83f3b: jmp    2d83fdb
    0x2d83f40: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d83f45: mov    rdi,QWORD PTR [rsp+0x48]
    0x2d83f4a: mov    esi,eax
    0x2d83f4c: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d83f51: test   al,al
    0x2d83f53: je     2d83fe3
    0x2d83f59: mov    rdi,r13
    0x2d83f5c: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d83f61: mov    rbp,rax
    0x2d83f64: test   rbp,rbp
    0x2d83f67: je     2d83fe3
    0x2d83f69: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d83f6e: mov    r8,QWORD PTR [rax]
    0x2d83f71: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d83f76: mov    edx,DWORD PTR [rcx+0x24]
    0x2d83f79: mov    ecx,0xffffffff
    0x2d83f7e: mov    rdi,rax
    0x2d83f81: mov    rsi,rbp
    0x2d83f84: call   QWORD PTR [r8+0x78]
    0x2d83f88: mov    esi,0xb085ed8d
    0x2d83f8d: lea    rdi,[rsp+0x58]
    0x2d83f92: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d83f97: mov    rdi,rbx
    0x2d83f9a: mov    rsi,rbp
    0x2d83f9d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d83fa2: mov    rdi,rbp
    0x2d83fa5: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d83faa: mov    rbx,rax
    0x2d83fad: mov    rdi,rbp
    0x2d83fb0: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d83fb5: mov    r14d,eax
    0x2d83fb8: mov    rdi,rbp
    0x2d83fbb: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d83fc0: mov    rdi,QWORD PTR [rsp+0x58]
    0x2d83fc5: mov    rsi,rsp
    0x2d83fc8: mov    rdx,rbx
    0x2d83fcb: mov    r12,QWORD PTR [rsp+0x18]
    0x2d83fd0: mov    ecx,r14d
    0x2d83fd3: mov    r14,QWORD PTR [rsp+0x20]
    0x2d83fd8: mov    rbx,rsp
    0x2d83fdb: mov    r8d,eax
    0x2d83fde: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d83fe3: add    r15,0x8
    0x2d83fe7: cmp    r14,r15
    0x2d83fea: jne    2d83e70
    0x2d83ff0: mov    ebp,DWORD PTR [rsp+0x14]
    0x2d83ff4: add    ebp,0x1
    0x2d83ff7: mov    r15,QWORD PTR [rsp+0x40]
    0x2d83ffc: mov    rdi,r15
    0x2d83fff: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2d84004: cmp    ebp,eax
    0x2d84006: jl     2d83e30
    0x2d8400c: mov    eax,DWORD PTR [rsp+0x10]
    0x2d84010: add    eax,0x1
    0x2d84013: cmp    eax,0x6
    0x2d84016: mov    rbx,QWORD PTR [rsp+0x38]
    0x2d8401b: jne    2d83df0
    0x2d84021: lea    rdi,[rsp+0x50]
    0x2d84026: mov    esi,0x81748a58
    0x2d8402b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d84030: lea    r14,[rsp+0x28]
    0x2d84035: mov    rdi,r14
    0x2d84038: mov    rsi,r12
    0x2d8403b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d84040: mov    rdi,r12
    0x2d84043: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d84048: mov    r15,rax
    0x2d8404b: mov    rdi,r12
    0x2d8404e: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d84053: mov    ebp,eax
    0x2d84055: mov    rdi,r12
    0x2d84058: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d8405d: mov    rdi,QWORD PTR [rsp+0x50]
    0x2d84062: mov    rsi,r14
    0x2d84065: mov    rdx,r15
    0x2d84068: mov    ecx,ebp
    0x2d8406a: mov    r8d,eax
    0x2d8406d: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d84072: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d84077: mov    rsi,r12
    0x2d8407a: mov    rdx,QWORD PTR [rsp+0x30]
    0x2d8407f: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d84084: add    rsp,0x78
    0x2d84088: pop    rbx
    0x2d84089: pop    r12
    0x2d8408b: pop    r13
    0x2d8408d: pop    r14
    0x2d8408f: pop    r15
    0x2d84091: pop    rbp
    0x2d84092: ret
    */
    throw "TODO: reconstruct 0x2d83d40";
}
// XP2 pending 0x2d840a0
Localization::String GameCore::Unit::Commands::HeroAreaDamageHeal::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d840a0: push   r14
    0x2d840a2: push   rbx
    0x2d840a3: push   rax
    0x2d840a4: mov    rbx,rsi
    0x2d840a7: mov    r14,rdi
    0x2d840aa: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d840af: mov    esi,DWORD PTR [rbx+0x24]
    0x2d840b2: mov    rdi,r14
    0x2d840b5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d840ba: mov    rax,r14
    0x2d840bd: add    rsp,0x8
    0x2d840c1: pop    rbx
    0x2d840c2: pop    r14
    0x2d840c4: ret
    0x2d840c5: mov    rbx,rax
    0x2d840c8: mov    rdi,r14
    0x2d840cb: call   1e2f960 <Localization::String::~String()@plt>
    0x2d840d0: mov    rdi,rbx
    0x2d840d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d840a0";
}
// XP2 pending 0x2d840e0
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroAreaDamageHeal::MakeRequest() {
    /* XP2 assembly
    0x2d840e0: push   r14
    0x2d840e2: push   rbx
    0x2d840e3: push   rax
    0x2d840e4: mov    rbx,rdi
    0x2d840e7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d840ec: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d840f1: mov    rcx,QWORD PTR [rax]
    0x2d840f4: mov    esi,0x2b5d4664
    0x2d840f9: mov    rdi,rax
    0x2d840fc: call   QWORD PTR [rcx+0x90]
    0x2d84102: mov    DWORD PTR [rbx],eax
    0x2d84104: mov    rax,rbx
    0x2d84107: add    rsp,0x8
    0x2d8410b: pop    rbx
    0x2d8410c: pop    r14
    0x2d8410e: ret
    0x2d8410f: mov    r14,rax
    0x2d84112: mov    rdi,rbx
    0x2d84115: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8411a: mov    rdi,r14
    0x2d8411d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d840e0";
}
// XP2 pending 0x2d83bb0
bool GameCore::Unit::Commands::HeroAreaDamageHeal::PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d83bb0: push   rbp
    0x2d83bb1: push   r15
    0x2d83bb3: push   r14
    0x2d83bb5: push   r13
    0x2d83bb7: push   r12
    0x2d83bb9: push   rbx
    0x2d83bba: sub    rsp,0x18
    0x2d83bbe: mov    rbx,rsi
    0x2d83bc1: mov    r15,rdi
    0x2d83bc4: mov    rdi,rbx
    0x2d83bc7: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x2d83bcc: test   eax,eax
    0x2d83bce: je     2d83d27
    0x2d83bd4: mov    rdi,r15
    0x2d83bd7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d83bdc: mov    edi,eax
    0x2d83bde: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d83be3: mov    QWORD PTR [rsp+0x10],rax
    0x2d83be8: mov    rdi,rax
    0x2d83beb: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2d83bf0: mov    rbp,rax
    0x2d83bf3: lea    r12,[rsp+0x8]
    0x2d83bf8: mov    rdi,r12
    0x2d83bfb: mov    rsi,rbx
    0x2d83bfe: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d83c03: mov    rdi,rbp
    0x2d83c06: mov    rsi,r12
    0x2d83c09: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d83c0e: test   al,al
    0x2d83c10: je     2d83d27
    0x2d83c16: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d83c1b: test   rax,rax
    0x2d83c1e: je     2d83d27
    0x2d83c24: mov    rcx,QWORD PTR [rax]
    0x2d83c27: mov    rdi,rax
    0x2d83c2a: call   QWORD PTR [rcx+0xc0]
    0x2d83c30: mov    r12,rax
    0x2d83c33: mov    rdi,r15
    0x2d83c36: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d83c3b: mov    ebp,eax
    0x2d83c3d: lea    r13,[rsp+0x8]
    0x2d83c42: mov    rdi,r13
    0x2d83c45: mov    rsi,rbx
    0x2d83c48: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d83c4d: mov    rdi,r12
    0x2d83c50: mov    rsi,r13
    0x2d83c53: mov    edx,ebp
    0x2d83c55: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d83c5a: mov    rbp,rax
    0x2d83c5d: mov    rdi,rbp
    0x2d83c60: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d83c65: mov    rbx,rax
    0x2d83c68: mov    rdi,rbp
    0x2d83c6b: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d83c70: mov    r12,rax
    0x2d83c73: cmp    rbx,r12
    0x2d83c76: je     2d83d27
    0x2d83c7c: lea    rbp,[rsp+0x8]
    0x2d83c81: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d83c90: mov    rdi,rbp
    0x2d83c93: mov    rsi,r15
    0x2d83c96: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d83c9b: mov    rdi,rbx
    0x2d83c9e: mov    rsi,rbp
    0x2d83ca1: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2d83ca6: test   al,al
    0x2d83ca8: jne    2d83d1a
    0x2d83caa: mov    rdi,rbx
    0x2d83cad: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d83cb2: mov    r13,rax
    0x2d83cb5: mov    rdi,r13
    0x2d83cb8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d83cbd: mov    r14d,eax
    0x2d83cc0: mov    rdi,r15
    0x2d83cc3: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d83cc8: cmp    r14d,eax
    0x2d83ccb: jne    2d83ce5
    0x2d83ccd: mov    rdi,r13
    0x2d83cd0: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2d83cd5: test   al,al
    0x2d83cd7: jne    2d83ce5
    0x2d83cd9: mov    rdi,r13
    0x2d83cdc: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2d83ce1: test   eax,eax
    0x2d83ce3: jg     2d83d38
    0x2d83ce5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d83cea: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d83cef: mov    r14,rbp
    0x2d83cf2: mov    rbp,rax
    0x2d83cf5: mov    rdi,r13
    0x2d83cf8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d83cfd: mov    rdi,rbp
    0x2d83d00: mov    rbp,r14
    0x2d83d03: mov    esi,eax
    0x2d83d05: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d83d0a: test   al,al
    0x2d83d0c: je     2d83d1a
    0x2d83d0e: mov    rdi,r13
    0x2d83d11: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2d83d16: test   al,al
    0x2d83d18: je     2d83d38
    0x2d83d1a: add    rbx,0x8
    0x2d83d1e: cmp    r12,rbx
    0x2d83d21: jne    2d83c90
    0x2d83d27: xor    eax,eax
    0x2d83d29: add    rsp,0x18
    0x2d83d2d: pop    rbx
    0x2d83d2e: pop    r12
    0x2d83d30: pop    r13
    0x2d83d32: pop    r14
    0x2d83d34: pop    r15
    0x2d83d36: pop    rbp
    0x2d83d37: ret
    0x2d83d38: mov    al,0x1
    0x2d83d3a: jmp    2d83d29
    */
    throw "TODO: reconstruct 0x2d83bb0";
}
#endif // XP2 scaffold
