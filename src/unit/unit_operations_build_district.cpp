
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildDistrict
// XP2 pending 0x2d97040
GameCore::Unit::Operations::BuildDistrict::~BuildDistrict() {
    /* XP2 assembly
    0x2d97040: push   rbx
    0x2d97041: mov    rbx,rdi
    0x2d97044: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d97049: mov    rdi,rbx
    0x2d9704c: pop    rbx
    0x2d9704d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d97040";
}
// XP2 pending 0x2d968a0
void GameCore::Unit::Operations::BuildDistrict::Register() {
    /* XP2 assembly
    0x2d968a0: push   r14
    0x2d968a2: push   rbx
    0x2d968a3: push   rax
    0x2d968a4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d968a9: mov    rbx,rax
    0x2d968ac: mov    rax,QWORD PTR [rbx]
    0x2d968af: mov    r14,QWORD PTR [rax+0xb8]
    0x2d968b6: call   1ed0050 <GameCore::Unit::Operations::BuildDistrict::Create()@plt>
    0x2d968bb: mov    rdi,rbx
    0x2d968be: mov    rsi,rax
    0x2d968c1: mov    rax,r14
    0x2d968c4: add    rsp,0x8
    0x2d968c8: pop    rbx
    0x2d968c9: pop    r14
    0x2d968cb: jmp    rax
    */
    throw "TODO: reconstruct 0x2d968a0";
}
// XP2 pending 0x2d968d0
GameCore::Unit::Operations::BuildDistrict * GameCore::Unit::Operations::BuildDistrict::Create() {
    /* XP2 assembly
    0x2d968d0: push   rbx
    0x2d968d1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d968d6: lea    rdx,[rip+0x1fe41d]        # 2f94cfa <typeinfo name for GameCore::Unit::Operations::BaseHandler+0x2a>
    0x2d968dd: mov    edi,0x10
    0x2d968e2: mov    ecx,0x2a
    0x2d968e7: mov    r8d,0x33
    0x2d968ed: xor    r9d,r9d
    0x2d968f0: mov    esi,eax
    0x2d968f2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d968f7: mov    rbx,rax
    0x2d968fa: mov    rdi,rbx
    0x2d968fd: call   1e07590 <GameCore::Unit::Operations::BuildDistrict::BuildDistrict()@plt>
    0x2d96902: mov    rax,rbx
    0x2d96905: pop    rbx
    0x2d96906: ret
    */
    throw "TODO: reconstruct 0x2d968d0";
}
// XP2 pending 0x2d96f80
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::BuildDistrict::GetOperationHash() {
    /* XP2 assembly
    0x2d96f80: xor    eax,eax
    0x2d96f82: ret
    */
    throw "TODO: reconstruct 0x2d96f80";
}
// XP2 pending 0x2d96910
GameCore::UnitOperationTypes GameCore::Unit::Operations::BuildDistrict::GetOperationType() {
    /* XP2 assembly
    0x2d96910: push   r14
    0x2d96912: push   rbx
    0x2d96913: push   rax
    0x2d96914: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d96919: mov    rbx,rax
    0x2d9691c: mov    rax,QWORD PTR [rbx]
    0x2d9691f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d96926: call   1f390a0 <GameCore::Unit::Operations::BuildDistrict::GetOperationHash()@plt>
    0x2d9692b: mov    rdi,rbx
    0x2d9692e: mov    esi,eax
    0x2d96930: mov    rax,r14
    0x2d96933: add    rsp,0x8
    0x2d96937: pop    rbx
    0x2d96938: pop    r14
    0x2d9693a: jmp    rax
    */
    throw "TODO: reconstruct 0x2d96910";
}
// XP2 pending 0x2d96a50
GameCore::Unit::Operations::BuildDistrict::BuildDistrict() {
    /* XP2 assembly
    0x2d96a50: push   rbx
    0x2d96a51: mov    rbx,rdi
    0x2d96a54: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2d96a59: mov    rax,QWORD PTR [rip+0xd89828]        # 3b20288 <vtable for GameCore::Unit::Operations::BuildDistrict+0x22358>
    0x2d96a60: add    rax,0x10
    0x2d96a64: mov    QWORD PTR [rbx],rax
    0x2d96a67: mov    DWORD PTR [rbx+0xc],0x0
    0x2d96a6e: pop    rbx
    0x2d96a6f: ret
    */
    throw "TODO: reconstruct 0x2d96a50";
}
// XP2 pending 0x2d96a70
bool GameCore::Unit::Operations::BuildDistrict::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d96a70: push   rbp
    0x2d96a71: push   r15
    0x2d96a73: push   r14
    0x2d96a75: push   r13
    0x2d96a77: push   r12
    0x2d96a79: push   rbx
    0x2d96a7a: push   rax
    0x2d96a7b: mov    r14,rcx
    0x2d96a7e: mov    r15,rdx
    0x2d96a81: mov    r12,rsi
    0x2d96a84: mov    rbx,rdi
    0x2d96a87: mov    rdi,r12
    0x2d96a8a: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2d96a8f: test   eax,eax
    0x2d96a91: jle    2d96bbb
    0x2d96a97: mov    rdi,r12
    0x2d96a9a: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2d96a9f: test   al,al
    0x2d96aa1: jne    2d96bbb
    0x2d96aa7: mov    rdi,r12
    0x2d96aaa: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2d96aaf: test   al,al
    0x2d96ab1: je     2d96bbb
    0x2d96ab7: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2d96abc: mov    r13,rax
    0x2d96abf: mov    rax,QWORD PTR [rbx]
    0x2d96ac2: mov    rsi,QWORD PTR [r15+0x8]
    0x2d96ac6: mov    rdi,rbx
    0x2d96ac9: call   QWORD PTR [rax+0x90]
    0x2d96acf: mov    esi,DWORD PTR [rax+0xc]
    0x2d96ad2: mov    rdi,r13
    0x2d96ad5: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2d96ada: mov    r15,rax
    0x2d96add: test   r15,r15
    0x2d96ae0: je     2d96bbb
    0x2d96ae6: mov    rdi,r15
    0x2d96ae9: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x2d96aee: mov    rbx,rax
    0x2d96af1: test   rbx,rbx
    0x2d96af4: je     2d96b2c
    0x2d96af6: mov    rdi,r12
    0x2d96af9: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d96afe: mov    edi,eax
    0x2d96b00: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d96b05: mov    r13,rax
    0x2d96b08: mov    rdi,rbx
    0x2d96b0b: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2d96b10: mov    ebx,eax
    0x2d96b12: mov    rdi,r13
    0x2d96b15: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d96b1a: mov    rdi,rax
    0x2d96b1d: mov    esi,ebx
    0x2d96b1f: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2d96b24: test   al,al
    0x2d96b26: je     2d96bbb
    0x2d96b2c: mov    rdi,r15
    0x2d96b2f: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x2d96b34: mov    rbx,rax
    0x2d96b37: test   rbx,rbx
    0x2d96b3a: je     2d96b6e
    0x2d96b3c: mov    rdi,r12
    0x2d96b3f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d96b44: mov    edi,eax
    0x2d96b46: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d96b4b: mov    r13,rax
    0x2d96b4e: mov    rdi,rbx
    0x2d96b51: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2d96b56: mov    ebx,eax
    0x2d96b58: mov    rdi,r13
    0x2d96b5b: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d96b60: mov    rdi,rax
    0x2d96b63: mov    esi,ebx
    0x2d96b65: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2d96b6a: test   al,al
    0x2d96b6c: je     2d96bbb
    0x2d96b6e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d96b73: mov    rdi,rax
    0x2d96b76: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2d96b7b: mov    rbx,rax
    0x2d96b7e: mov    rdi,r15
    0x2d96b81: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x2d96b86: mov    ebp,eax
    0x2d96b88: mov    rdi,r12
    0x2d96b8b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d96b90: sub    rsp,0x8
    0x2d96b94: mov    r8d,0x0
    0x2d96b9a: mov    r9d,0x0
    0x2d96ba0: mov    rdi,rbx
    0x2d96ba3: mov    rsi,r14
    0x2d96ba6: mov    edx,ebp
    0x2d96ba8: mov    ecx,eax
    0x2d96baa: push   0x0
    0x2d96bac: push   0x0
    0x2d96bae: push   0x0
    0x2d96bb0: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x2d96bb5: add    rsp,0x28
    0x2d96bb9: jmp    2d96bc1
    0x2d96bbb: xor    eax,eax
    0x2d96bbd: add    rsp,0x8
    0x2d96bc1: pop    rbx
    0x2d96bc2: pop    r12
    0x2d96bc4: pop    r13
    0x2d96bc6: pop    r14
    0x2d96bc8: pop    r15
    0x2d96bca: pop    rbp
    0x2d96bcb: ret
    */
    throw "TODO: reconstruct 0x2d96a70";
}
// XP2 pending 0x2d96bd0
void GameCore::Unit::Operations::BuildDistrict::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2d96bd0: push   rbp
    0x2d96bd1: push   r15
    0x2d96bd3: push   r14
    0x2d96bd5: push   r13
    0x2d96bd7: push   r12
    0x2d96bd9: push   rbx
    0x2d96bda: sub    rsp,0x68
    0x2d96bde: mov    rbx,rcx
    0x2d96be1: mov    r12,rsi
    0x2d96be4: mov    rbp,rdi
    0x2d96be7: mov    rax,QWORD PTR [rbp+0x0]
    0x2d96beb: mov    rsi,QWORD PTR [rdx+0x8]
    0x2d96bef: call   QWORD PTR [rax+0x90]
    0x2d96bf5: mov    r13d,DWORD PTR [rax+0xc]
    0x2d96bf9: mov    edi,r13d
    0x2d96bfc: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d96c01: cmp    eax,0xffffffff
    0x2d96c04: je     2d96ebc
    0x2d96c0a: mov    QWORD PTR [rsp+0x20],rbx
    0x2d96c0f: mov    rdi,r12
    0x2d96c12: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d96c17: mov    edi,eax
    0x2d96c19: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2d96c1e: test   al,al
    0x2d96c20: je     2d96c53
    0x2d96c22: lea    rdi,[rsp+0x60]
    0x2d96c27: mov    esi,0xb6b48d9c
    0x2d96c2c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d96c31: mov    rdi,r12
    0x2d96c34: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d96c39: mov    r15d,eax
    0x2d96c3c: mov    rdi,r12
    0x2d96c3f: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d96c44: mov    rdi,QWORD PTR [rsp+0x60]
    0x2d96c49: mov    esi,r15d
    0x2d96c4c: mov    edx,eax
    0x2d96c4e: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2d96c53: mov    rdi,r12
    0x2d96c56: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d96c5b: mov    edi,eax
    0x2d96c5d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d96c62: mov    QWORD PTR [rsp+0x18],rax
    0x2d96c67: mov    rdi,r12
    0x2d96c6a: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d96c6f: mov    rdi,rax
    0x2d96c72: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d96c77: mov    DWORD PTR [rsp+0x14],eax
    0x2d96c7b: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d96c80: mov    rdi,rax
    0x2d96c83: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d96c88: mov    r15,rax
    0x2d96c8b: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d96c90: mov    r14,rax
    0x2d96c93: mov    rax,QWORD PTR [r14]
    0x2d96c96: mov    rbx,QWORD PTR [rax+0x70]
    0x2d96c9a: mov    rdi,r12
    0x2d96c9d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d96ca2: mov    rdi,r14
    0x2d96ca5: mov    rsi,rax
    0x2d96ca8: call   rbx
    0x2d96caa: mov    rbx,rax
    0x2d96cad: mov    rdi,r12
    0x2d96cb0: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d96cb5: mov    rdi,r15
    0x2d96cb8: mov    rsi,rbx
    0x2d96cbb: mov    edx,r13d
    0x2d96cbe: mov    ecx,eax
    0x2d96cc0: call   1e5f6e0 <GameCore::Map::Improvement::Builder::SetDistrictType(GameCore::Map::Plot::Instance*, GameCore::DistrictTypes, GameCore::PlayerTypes)@plt>
    0x2d96cc5: mov    rax,QWORD PTR [rbp+0x0]
    0x2d96cc9: mov    rdi,rbp
    0x2d96ccc: call   QWORD PTR [rax+0x10]
    0x2d96ccf: lea    rdi,[rsp+0x58]
    0x2d96cd4: mov    esi,0x3d4006f2
    0x2d96cd9: mov    edx,eax
    0x2d96cdb: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d96ce0: lea    rbx,[rsp+0x8]
    0x2d96ce5: mov    rdi,rbx
    0x2d96ce8: mov    rsi,r12
    0x2d96ceb: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d96cf0: mov    rdi,QWORD PTR [rsp+0x58]
    0x2d96cf5: mov    rsi,rbx
    0x2d96cf8: mov    edx,r13d
    0x2d96cfb: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d96d00: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d96d05: mov    rbx,rax
    0x2d96d08: mov    rdi,r12
    0x2d96d0b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d96d10: mov    rdi,rbx
    0x2d96d13: mov    rsi,rax
    0x2d96d16: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d96d1b: mov    r13d,eax
    0x2d96d1e: test   r13b,r13b
    0x2d96d21: je     2d96d54
    0x2d96d23: lea    rdi,[rsp+0x50]
    0x2d96d28: mov    esi,0x981a9186
    0x2d96d2d: mov    edx,0xb164c04c
    0x2d96d32: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d96d37: lea    rbx,[rsp+0x8]
    0x2d96d3c: mov    rdi,rbx
    0x2d96d3f: mov    rsi,r12
    0x2d96d42: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d96d47: mov    rdi,QWORD PTR [rsp+0x50]
    0x2d96d4c: mov    rsi,rbx
    0x2d96d4f: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2d96d54: mov    rdi,r12
    0x2d96d57: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d96d5c: mov    rdi,rax
    0x2d96d5f: call   1f68720 <GameCore::City::CManager::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d96d64: mov    rbp,rax
    0x2d96d67: test   rbp,rbp
    0x2d96d6a: je     2d96df7
    0x2d96d70: mov    esi,0x1
    0x2d96d75: mov    edx,0x1
    0x2d96d7a: mov    rdi,rbp
    0x2d96d7d: call   1e513d0 <GameCore::City::Manager::SetComplete(GameCore::District::Instance*, bool, bool)@plt>
    0x2d96d82: lea    rdi,[rsp+0x48]
    0x2d96d87: mov    esi,0xc3183902
    0x2d96d8c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d96d91: lea    rbx,[rsp+0x8]
    0x2d96d96: mov    rdi,rbx
    0x2d96d99: mov    rsi,rbp
    0x2d96d9c: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2d96da1: mov    rdi,rbp
    0x2d96da4: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2d96da9: mov    rdi,QWORD PTR [rsp+0x48]
    0x2d96dae: mov    ecx,0x64
    0x2d96db3: xor    r8d,r8d
    0x2d96db6: mov    rsi,rbx
    0x2d96db9: mov    rdx,rax
    0x2d96dbc: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d96dc1: test   r13b,r13b
    0x2d96dc4: je     2d96df7
    0x2d96dc6: lea    rdi,[rsp+0x40]
    0x2d96dcb: mov    esi,0x28d6ebbe
    0x2d96dd0: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d96dd5: lea    rbx,[rsp+0x8]
    0x2d96dda: mov    rdi,rbx
    0x2d96ddd: mov    rsi,rbp
    0x2d96de0: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2d96de5: mov    rdi,QWORD PTR [rsp+0x40]
    0x2d96dea: mov    edx,0x2
    0x2d96def: mov    rsi,rbx
    0x2d96df2: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d96df7: cmp    DWORD PTR [rsp+0x14],0xffffffff
    0x2d96dfc: mov    rbp,QWORD PTR [rsp+0x20]
    0x2d96e01: je     2d96e52
    0x2d96e03: test   r13b,r13b
    0x2d96e06: je     2d96e2e
    0x2d96e08: lea    rdi,[rsp+0x38]
    0x2d96e0d: mov    esi,0xf391d7b3
    0x2d96e12: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d96e17: mov    rdi,r12
    0x2d96e1a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d96e1f: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d96e24: xor    edx,edx
    0x2d96e26: mov    rsi,rax
    0x2d96e29: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2d96e2e: lea    rdi,[rsp+0x30]
    0x2d96e33: mov    esi,0xb1a27578
    0x2d96e38: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d96e3d: mov    rdi,r12
    0x2d96e40: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d96e45: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d96e4a: mov    rsi,rax
    0x2d96e4d: call   1ed12f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&)@plt>
    0x2d96e52: mov    esi,0xffffffff
    0x2d96e57: mov    rdi,r12
    0x2d96e5a: call   1f2c0f0 <GameCore::Unit::Instance::ChangeBuildCharges(int)@plt>
    0x2d96e5f: mov    rdi,r12
    0x2d96e62: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2d96e67: test   eax,eax
    0x2d96e69: jle    2d96e75
    0x2d96e6b: mov    rdi,r12
    0x2d96e6e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2d96e73: jmp    2d96eb8
    0x2d96e75: lea    rdi,[rsp+0x28]
    0x2d96e7a: mov    esi,0xc1300ee7
    0x2d96e7f: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d96e84: lea    rbx,[rsp+0x8]
    0x2d96e89: mov    rdi,rbx
    0x2d96e8c: mov    rsi,r12
    0x2d96e8f: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d96e94: mov    rdi,QWORD PTR [rsp+0x28]
    0x2d96e99: xor    edx,edx
    0x2d96e9b: mov    rsi,rbx
    0x2d96e9e: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d96ea3: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d96ea8: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d96ead: mov    rdi,rax
    0x2d96eb0: mov    rsi,r12
    0x2d96eb3: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2d96eb8: mov    BYTE PTR [rbp+0x1],0x1
    0x2d96ebc: add    rsp,0x68
    0x2d96ec0: pop    rbx
    0x2d96ec1: pop    r12
    0x2d96ec3: pop    r13
    0x2d96ec5: pop    r14
    0x2d96ec7: pop    r15
    0x2d96ec9: pop    rbp
    0x2d96eca: ret
    */
    throw "TODO: reconstruct 0x2d96bd0";
}
// XP2 pending 0x2d97060
GameCore::Unit::Operations::BuildDistrict::ClassParameters * GameCore::Unit::Operations::BuildDistrict::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2d97060: mov    rax,rsi
    0x2d97063: ret
    */
    throw "TODO: reconstruct 0x2d97060";
}
// XP2 pending 0x2d97070
const GameCore::Unit::Operations::BuildDistrict::ClassParameters * GameCore::Unit::Operations::BuildDistrict::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2d97070: mov    rax,rsi
    0x2d97073: ret
    */
    throw "TODO: reconstruct 0x2d97070";
}
// XP2 pending 0x2d96ef0
GameCore::SharedParameters::InstanceRef GameCore::Unit::Operations::BuildDistrict::MakeParameters() const {
    /* XP2 assembly
    0x2d96ef0: push   rbp
    0x2d96ef1: push   r14
    0x2d96ef3: push   rbx
    0x2d96ef4: mov    rbx,rdi
    0x2d96ef7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d96efc: mov    r14d,eax
    0x2d96eff: lea    rdx,[rip+0x1fddf4]        # 2f94cfa <typeinfo name for GameCore::Unit::Operations::BaseHandler+0x2a>
    0x2d96f06: mov    edi,0x10
    0x2d96f0b: mov    ecx,0x102
    0x2d96f10: mov    r8d,0x33
    0x2d96f16: xor    r9d,r9d
    0x2d96f19: mov    esi,r14d
    0x2d96f1c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d96f21: mov    rbp,rax
    0x2d96f24: xorps  xmm0,xmm0
    0x2d96f27: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d96f2b: mov    rdi,rbp
    0x2d96f2e: call   1e6da40 <GameCore::Unit::Operations::BuildDistrict::ClassParameters::ClassParameters()@plt>
    0x2d96f33: xor    edx,edx
    0x2d96f35: mov    rdi,rbx
    0x2d96f38: mov    rsi,rbp
    0x2d96f3b: call   1ef3a00 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::Unit::Operations::BuildDistrict::ClassParameters>(GameCore::Unit::Operations::BuildDistrict::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::Unit::Operations::BuildDistrict::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d96f40: mov    rax,rbx
    0x2d96f43: pop    rbx
    0x2d96f44: pop    r14
    0x2d96f46: pop    rbp
    0x2d96f47: ret
    0x2d96f48: mov    rbx,rax
    0x2d96f4b: lea    rdx,[rip+0x1fdda8]        # 2f94cfa <typeinfo name for GameCore::Unit::Operations::BaseHandler+0x2a>
    0x2d96f52: mov    ecx,0x102
    0x2d96f57: mov    r8d,0x33
    0x2d96f5d: xor    r9d,r9d
    0x2d96f60: mov    rdi,rbp
    0x2d96f63: mov    esi,r14d
    0x2d96f66: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d96f6b: mov    rdi,rbx
    0x2d96f6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d96ef0";
}
// XP2 pending 0x2d96ed0
GameCore::DistrictTypes GameCore::Unit::Operations::BuildDistrict::GetRequestDistrictType(const GameCore::SharedParameters::InstanceRef pkOperationRequest) {
    /* XP2 assembly
    0x2d96ed0: mov    rax,QWORD PTR [rdi]
    0x2d96ed3: mov    eax,DWORD PTR [rax+0xc]
    0x2d96ed6: ret
    */
    throw "TODO: reconstruct 0x2d96ed0";
}
// XP2 pending 0x2d96ee0
void GameCore::Unit::Operations::BuildDistrict::SetAsRequestDistrictType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::DistrictTypes eDistrictType) {
    /* XP2 assembly
    0x2d96ee0: mov    rax,QWORD PTR [rdi]
    0x2d96ee3: mov    DWORD PTR [rax+0xc],esi
    0x2d96ee6: ret
    */
    throw "TODO: reconstruct 0x2d96ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildDistrict::ClassParameters
// XP2 pending 0x2d96f90
GameCore::Unit::Operations::BuildDistrict::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2d96f90: push   rbx
    0x2d96f91: mov    rbx,rdi
    0x2d96f94: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d96f99: mov    rax,QWORD PTR [rip+0xd78750]        # 3b0f6f0 <vtable for GameCore::Unit::Operations::BuildDistrict::ClassParameters+0x116e8>
    0x2d96fa0: add    rax,0x10
    0x2d96fa4: mov    QWORD PTR [rbx],rax
    0x2d96fa7: pop    rbx
    0x2d96fa8: ret
    */
    throw "TODO: reconstruct 0x2d96f90";
}
// XP2 pending 0x2d97020
GameCore::Unit::Operations::BuildDistrict::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d97020: push   rbx
    0x2d97021: mov    rbx,rdi
    0x2d97024: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d97029: mov    rdi,rbx
    0x2d9702c: pop    rbx
    0x2d9702d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d97020";
}
// XP2 pending 0x2d96980
bool GameCore::Unit::Operations::BuildDistrict::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d96980: push   r14
    0x2d96982: push   rbx
    0x2d96983: push   rax
    0x2d96984: mov    rbx,rsi
    0x2d96987: mov    r14,rdi
    0x2d9698a: lea    rsi,[rsp+0x4]
    0x2d9698f: mov    rdi,rbx
    0x2d96992: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d96997: lea    rsi,[r14+0x8]
    0x2d9699b: mov    rdi,rbx
    0x2d9699e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d969a3: lea    rsi,[r14+0xc]
    0x2d969a7: mov    rdi,rbx
    0x2d969aa: call   1ef73c0 <Serialization::operator>>(Serialization::IStream&, GameCore::DistrictTypes&)@plt>
    0x2d969af: mov    al,0x1
    0x2d969b1: add    rsp,0x8
    0x2d969b5: pop    rbx
    0x2d969b6: pop    r14
    0x2d969b8: ret
    */
    throw "TODO: reconstruct 0x2d96980";
}
// XP2 pending 0x2d96940
bool GameCore::Unit::Operations::BuildDistrict::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d96940: push   r14
    0x2d96942: push   rbx
    0x2d96943: push   rax
    0x2d96944: mov    rbx,rsi
    0x2d96947: mov    r14,rdi
    0x2d9694a: lea    rsi,[rip+0x1fe43f]        # 2f94d90 <GameCore::Unit::Operations::CurrentVersion>
    0x2d96951: mov    rdi,rbx
    0x2d96954: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d96959: lea    rsi,[r14+0x8]
    0x2d9695d: mov    rdi,rbx
    0x2d96960: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d96965: lea    rsi,[r14+0xc]
    0x2d96969: mov    rdi,rbx
    0x2d9696c: call   1f9dd10 <Serialization::operator<<(Serialization::OStream&, GameCore::DistrictTypes const&)@plt>
    0x2d96971: mov    al,0x1
    0x2d96973: add    rsp,0x8
    0x2d96977: pop    rbx
    0x2d96978: pop    r14
    0x2d9697a: ret
    */
    throw "TODO: reconstruct 0x2d96940";
}
// XP2 pending 0x2d969c0
bool GameCore::Unit::Operations::BuildDistrict::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x2d969c0: push   rbx
    0x2d969c1: mov    rax,rsi
    0x2d969c4: mov    rbx,rdi
    0x2d969c7: mov    rcx,QWORD PTR [rax]
    0x2d969ca: mov    esi,0x72206d37
    0x2d969cf: mov    rdi,rax
    0x2d969d2: call   QWORD PTR [rcx+0x60]
    0x2d969d5: test   rax,rax
    0x2d969d8: je     2d969ec
    0x2d969da: mov    rdi,rax
    0x2d969dd: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x2d969e2: mov    edi,DWORD PTR [rax]
    0x2d969e4: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d969e9: mov    DWORD PTR [rbx+0xc],eax
    0x2d969ec: mov    al,0x1
    0x2d969ee: pop    rbx
    0x2d969ef: ret
    */
    throw "TODO: reconstruct 0x2d969c0";
}
// XP2 pending 0x2d969f0
AutoVariableString GameCore::Unit::Operations::BuildDistrict::ClassParameters::toString() const {
    /* XP2 assembly
    0x2d969f0: push   rbp
    0x2d969f1: push   r14
    0x2d969f3: push   rbx
    0x2d969f4: mov    r14,rsi
    0x2d969f7: mov    rbx,rdi
    0x2d969fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d969ff: mov    esi,0x80
    0x2d96a04: mov    rdi,rbx
    0x2d96a07: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d96a0c: mov    ebp,DWORD PTR [r14+0xc]
    0x2d96a10: mov    edi,ebp
    0x2d96a12: call   1ec4cb0 <GameCore::Types::GetName(GameCore::DistrictTypes)@plt>
    0x2d96a17: mov    rcx,rax
    0x2d96a1a: mov    r8d,DWORD PTR [r14+0x8]
    0x2d96a1e: lea    rsi,[rip+0x1fe33e]        # 2f94d63 <typeinfo name for GameCore::Unit::Operations::BaseHandler+0x93>
    0x2d96a25: xor    eax,eax
    0x2d96a27: mov    rdi,rbx
    0x2d96a2a: mov    edx,ebp
    0x2d96a2c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d96a31: mov    rax,rbx
    0x2d96a34: pop    rbx
    0x2d96a35: pop    r14
    0x2d96a37: pop    rbp
    0x2d96a38: ret
    0x2d96a39: mov    rbp,rax
    0x2d96a3c: mov    rdi,rbx
    0x2d96a3f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d96a44: mov    rdi,rbp
    0x2d96a47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d969f0";
}
#endif // XP2 scaffold
