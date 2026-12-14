
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroResourceInspire
// XP2 pending 0x2d893c0
GameCore::Unit::Commands::HeroResourceInspire::~HeroResourceInspire() {
    /* XP2 assembly
    0x2d893c0: push   rbx
    0x2d893c1: mov    rbx,rdi
    0x2d893c4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d893c9: mov    rdi,rbx
    0x2d893cc: pop    rbx
    0x2d893cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d893c0";
}
// XP2 pending 0x2d88ac0
void GameCore::Unit::Commands::HeroResourceInspire::Register() {
    /* XP2 assembly
    0x2d88ac0: push   r14
    0x2d88ac2: push   rbx
    0x2d88ac3: sub    rsp,0x68
    0x2d88ac7: xorps  xmm0,xmm0
    0x2d88aca: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d88acf: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d88ad4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d88ad9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d88ade: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d88ae3: movaps XMMWORD PTR [rsp],xmm0
    0x2d88ae7: mov    QWORD PTR [rsp+0x60],0x0
    0x2d88af0: mov    rdi,rsp
    0x2d88af3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d88af8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d88afd: mov    rbx,rax
    0x2d88b00: mov    rax,QWORD PTR [rbx]
    0x2d88b03: mov    r14,QWORD PTR [rax+0xc0]
    0x2d88b0a: call   1e086a0 <GameCore::Unit::Commands::HeroResourceInspire::Create()@plt>
    0x2d88b0f: mov    rdi,rbx
    0x2d88b12: mov    rsi,rax
    0x2d88b15: call   r14
    0x2d88b18: mov    rdi,rsp
    0x2d88b1b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d88b20: add    rsp,0x68
    0x2d88b24: pop    rbx
    0x2d88b25: pop    r14
    0x2d88b27: ret
    0x2d88b28: mov    rbx,rax
    0x2d88b2b: mov    rdi,rsp
    0x2d88b2e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d88b33: mov    rdi,rbx
    0x2d88b36: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88ac0";
}
// XP2 pending 0x2d88b40
GameCore::Unit::Commands::HeroResourceInspire * GameCore::Unit::Commands::HeroResourceInspire::Create() {
    /* XP2 assembly
    0x2d88b40: push   rbp
    0x2d88b41: push   r14
    0x2d88b43: push   rbx
    0x2d88b44: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d88b49: mov    ebp,eax
    0x2d88b4b: lea    rdx,[rip+0x20a263]        # 2f92db5 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x75>
    0x2d88b52: mov    edi,0x30
    0x2d88b57: mov    ecx,0x22
    0x2d88b5c: mov    r8d,0x33
    0x2d88b62: xor    r9d,r9d
    0x2d88b65: mov    esi,ebp
    0x2d88b67: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d88b6c: mov    rbx,rax
    0x2d88b6f: mov    rdi,rbx
    0x2d88b72: call   1ea5bb0 <GameCore::Unit::Commands::HeroResourceInspire::HeroResourceInspire()@plt>
    0x2d88b77: mov    rax,rbx
    0x2d88b7a: pop    rbx
    0x2d88b7b: pop    r14
    0x2d88b7d: pop    rbp
    0x2d88b7e: ret
    0x2d88b7f: mov    r14,rax
    0x2d88b82: lea    rdx,[rip+0x20a22c]        # 2f92db5 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x75>
    0x2d88b89: mov    ecx,0x22
    0x2d88b8e: mov    r8d,0x33
    0x2d88b94: xor    r9d,r9d
    0x2d88b97: mov    rdi,rbx
    0x2d88b9a: mov    esi,ebp
    0x2d88b9c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d88ba1: mov    rdi,r14
    0x2d88ba4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88b40";
}
// XP2 pending 0x2d88bb0
GameCore::Unit::Commands::HeroResourceInspire::HeroResourceInspire() {
    /* XP2 assembly
    0x2d88bb0: push   r14
    0x2d88bb2: push   rbx
    0x2d88bb3: push   rax
    0x2d88bb4: mov    rbx,rdi
    0x2d88bb7: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d88bbc: mov    rax,QWORD PTR [rip+0xd92215]        # 3b1add8 <vtable for GameCore::Unit::Commands::HeroResourceInspire+0x1e438>
    0x2d88bc3: add    rax,0x10
    0x2d88bc7: mov    QWORD PTR [rbx],rax
    0x2d88bca: mov    DWORD PTR [rbx+0xc],0x5ea3895f
    0x2d88bd1: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d88bd6: mov    esi,DWORD PTR [rbx+0xc]
    0x2d88bd9: mov    rdi,rax
    0x2d88bdc: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d88be1: mov    r14,rax
    0x2d88be4: test   r14,r14
    0x2d88be7: je     2d88c19
    0x2d88be9: mov    esi,0xb831a0cc
    0x2d88bee: mov    rdi,r14
    0x2d88bf1: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d88bf6: mov    rdi,rax
    0x2d88bf9: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d88bfe: mov    DWORD PTR [rbx+0x24],eax
    0x2d88c01: mov    esi,0x698f0d8f
    0x2d88c06: mov    rdi,r14
    0x2d88c09: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d88c0e: mov    rdi,rax
    0x2d88c11: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d88c16: mov    DWORD PTR [rbx+0x28],eax
    0x2d88c19: mov    rdi,rbx
    0x2d88c1c: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d88c21: add    rsp,0x8
    0x2d88c25: pop    rbx
    0x2d88c26: pop    r14
    0x2d88c28: ret
    0x2d88c29: mov    r14,rax
    0x2d88c2c: mov    rdi,rbx
    0x2d88c2f: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d88c34: mov    rdi,r14
    0x2d88c37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88bb0";
}
// XP2 pending 0x2d88c40
bool GameCore::Unit::Commands::HeroResourceInspire::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d88c40: push   rbp
    0x2d88c41: push   r15
    0x2d88c43: push   r14
    0x2d88c45: push   rbx
    0x2d88c46: push   rax
    0x2d88c47: mov    rbx,r8
    0x2d88c4a: mov    r14d,ecx
    0x2d88c4d: mov    rbp,rsi
    0x2d88c50: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d88c55: test   al,al
    0x2d88c57: je     2d88ca9
    0x2d88c59: mov    rdi,rbp
    0x2d88c5c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d88c61: mov    r15,rsp
    0x2d88c64: mov    rdi,r15
    0x2d88c67: mov    rsi,rax
    0x2d88c6a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d88c6f: mov    rdi,r15
    0x2d88c72: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d88c77: test   al,al
    0x2d88c79: je     2d88ca9
    0x2d88c7b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d88c80: test   rax,rax
    0x2d88c83: je     2d88ca9
    0x2d88c85: mov    rcx,QWORD PTR [rax]
    0x2d88c88: mov    rsi,rsp
    0x2d88c8b: mov    rdi,rax
    0x2d88c8e: call   QWORD PTR [rcx+0x78]
    0x2d88c91: test   rax,rax
    0x2d88c94: je     2d88ca9
    0x2d88c96: mov    rdi,rbp
    0x2d88c99: mov    rsi,rax
    0x2d88c9c: mov    rdx,rbx
    0x2d88c9f: call   1e84f30 <GameCore::Unit::Commands::HeroResourceInspire::PlotHasValidTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&, Data::TypedVariantMap*)@plt>
    0x2d88ca4: or     al,r14b
    0x2d88ca7: jmp    2d88cab
    0x2d88ca9: xor    eax,eax
    0x2d88cab: add    rsp,0x8
    0x2d88caf: pop    rbx
    0x2d88cb0: pop    r14
    0x2d88cb2: pop    r15
    0x2d88cb4: pop    rbp
    0x2d88cb5: ret
    */
    throw "TODO: reconstruct 0x2d88c40";
}
// XP2 pending 0x2d88f50
void GameCore::Unit::Commands::HeroResourceInspire::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d88f50: push   rbp
    0x2d88f51: push   r15
    0x2d88f53: push   r14
    0x2d88f55: push   r13
    0x2d88f57: push   r12
    0x2d88f59: push   rbx
    0x2d88f5a: sub    rsp,0xe8
    0x2d88f61: mov    r12,rdx
    0x2d88f64: mov    r15,rsi
    0x2d88f67: mov    r13,rdi
    0x2d88f6a: test   r15,r15
    0x2d88f6d: je     2d892a9
    0x2d88f73: mov    rdi,r15
    0x2d88f76: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d88f7b: lea    rbp,[rsp+0x20]
    0x2d88f80: mov    rdi,rbp
    0x2d88f83: mov    rsi,rax
    0x2d88f86: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d88f8b: mov    rdi,rbp
    0x2d88f8e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d88f93: test   al,al
    0x2d88f95: je     2d892a9
    0x2d88f9b: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d88fa0: mov    rbp,rax
    0x2d88fa3: mov    rax,QWORD PTR [rbp+0x0]
    0x2d88fa7: lea    rsi,[rsp+0x20]
    0x2d88fac: mov    rdi,rbp
    0x2d88faf: call   QWORD PTR [rax+0x70]
    0x2d88fb2: mov    rbx,rax
    0x2d88fb5: mov    rdi,rbp
    0x2d88fb8: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2d88fbd: mov    edx,0xffffffff
    0x2d88fc2: xor    ecx,ecx
    0x2d88fc4: mov    rdi,rax
    0x2d88fc7: mov    rsi,rbx
    0x2d88fca: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2d88fcf: mov    rdi,rbx
    0x2d88fd2: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d88fd7: cmp    eax,0xffffffff
    0x2d88fda: je     2d89002
    0x2d88fdc: mov    rdi,rbp
    0x2d88fdf: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d88fe4: mov    edx,0xffffffff
    0x2d88fe9: mov    ecx,0xffffffff
    0x2d88fee: mov    r8d,0xffffffff
    0x2d88ff4: xor    r9d,r9d
    0x2d88ff7: mov    rdi,rax
    0x2d88ffa: mov    rsi,rbx
    0x2d88ffd: call   1eff830 <GameCore::Map::Improvement::Builder::SetImprovementType(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes, bool)@plt>
    0x2d89002: mov    QWORD PTR [rsp+0x30],rbx
    0x2d89007: mov    rax,QWORD PTR [r13+0x0]
    0x2d8900b: mov    rbx,QWORD PTR [rax+0x50]
    0x2d8900f: mov    rdi,r15
    0x2d89012: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d89017: mov    edx,DWORD PTR [r13+0x24]
    0x2d8901b: mov    ecx,0x1
    0x2d89020: mov    rdi,r13
    0x2d89023: mov    esi,eax
    0x2d89025: call   rbx
    0x2d89027: mov    r14d,eax
    0x2d8902a: mov    rax,QWORD PTR [r13+0x0]
    0x2d8902e: mov    rbx,QWORD PTR [rax+0x50]
    0x2d89032: mov    rdi,r15
    0x2d89035: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8903a: mov    edx,DWORD PTR [r13+0x28]
    0x2d8903e: mov    ecx,0x1
    0x2d89043: mov    rdi,r13
    0x2d89046: mov    esi,eax
    0x2d89048: call   rbx
    0x2d8904a: mov    ebx,eax
    0x2d8904c: mov    rdi,r15
    0x2d8904f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d89054: mov    edi,eax
    0x2d89056: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d8905b: mov    QWORD PTR [rsp+0x18],rax
    0x2d89060: test   r14d,r14d
    0x2d89063: jle    2d89111
    0x2d89069: mov    DWORD PTR [rsp+0x14],ebx
    0x2d8906d: mov    QWORD PTR [rsp+0x28],r13
    0x2d89072: mov    rbx,r12
    0x2d89075: mov    rax,QWORD PTR [rip+0xd8a9cc]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x2d8907c: mov    r12d,DWORD PTR [rax]
    0x2d8907f: lea    r13,[rsp+0x60]
    0x2d89084: mov    rdi,r13
    0x2d89087: mov    esi,r14d
    0x2d8908a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d8908f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d89094: mov    esi,r12d
    0x2d89097: mov    rdx,r13
    0x2d8909a: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x2d8909f: lea    rsi,[rip+0x209d7b]        # 2f92e21 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0xe1>
    0x2d890a6: lea    rbp,[rsp+0x68]
    0x2d890ab: mov    rdi,rbp
    0x2d890ae: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d890b3: mov    rdi,rbp
    0x2d890b6: mov    esi,r14d
    0x2d890b9: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d890be: lea    rdi,[rsp+0x58]
    0x2d890c3: mov    esi,0x45b517d6
    0x2d890c8: xor    edx,edx
    0x2d890ca: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d890cf: lea    rdi,[rsp+0x8]
    0x2d890d4: mov    rsi,r15
    0x2d890d7: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d890dc: mov    rdi,r15
    0x2d890df: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d890e4: mov    rdi,QWORD PTR [rsp+0x58]
    0x2d890e9: lea    rsi,[rsp+0x8]
    0x2d890ee: lea    rcx,[rsp+0x68]
    0x2d890f3: mov    rdx,rax
    0x2d890f6: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2d890fb: lea    rdi,[rsp+0x68]
    0x2d89100: call   1e2f960 <Localization::String::~String()@plt>
    0x2d89105: mov    r12,rbx
    0x2d89108: mov    r13,QWORD PTR [rsp+0x28]
    0x2d8910d: mov    ebx,DWORD PTR [rsp+0x14]
    0x2d89111: test   ebx,ebx
    0x2d89113: jle    2d891a5
    0x2d89119: mov    rax,QWORD PTR [rip+0xd93dd0]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x2d89120: mov    ebp,DWORD PTR [rax]
    0x2d89122: lea    r14,[rsp+0x50]
    0x2d89127: mov    rdi,r14
    0x2d8912a: mov    esi,ebx
    0x2d8912c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d89131: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d89136: mov    esi,ebp
    0x2d89138: mov    rdx,r14
    0x2d8913b: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x2d89140: lea    rsi,[rip+0x209cfd]        # 2f92e44 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x104>
    0x2d89147: lea    rbp,[rsp+0x68]
    0x2d8914c: mov    rdi,rbp
    0x2d8914f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d89154: mov    rdi,rbp
    0x2d89157: mov    esi,ebx
    0x2d89159: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8915e: lea    rdi,[rsp+0x48]
    0x2d89163: mov    esi,0x45b517d6
    0x2d89168: xor    edx,edx
    0x2d8916a: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d8916f: lea    rdi,[rsp+0x8]
    0x2d89174: mov    rsi,r15
    0x2d89177: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8917c: mov    rdi,r15
    0x2d8917f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d89184: mov    rdi,QWORD PTR [rsp+0x48]
    0x2d89189: lea    rsi,[rsp+0x8]
    0x2d8918e: lea    rcx,[rsp+0x68]
    0x2d89193: mov    rdx,rax
    0x2d89196: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2d8919b: lea    rdi,[rsp+0x68]
    0x2d891a0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d891a5: lea    rdi,[rsp+0x40]
    0x2d891aa: mov    esi,0x81748a58
    0x2d891af: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d891b4: lea    r14,[rsp+0x68]
    0x2d891b9: mov    rdi,r14
    0x2d891bc: mov    rsi,r15
    0x2d891bf: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d891c4: mov    rdi,r15
    0x2d891c7: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d891cc: mov    rbp,rax
    0x2d891cf: mov    rdi,r15
    0x2d891d2: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d891d7: mov    ebx,eax
    0x2d891d9: mov    rdi,r15
    0x2d891dc: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d891e1: mov    rdi,QWORD PTR [rsp+0x40]
    0x2d891e6: mov    rsi,r14
    0x2d891e9: mov    rdx,rbp
    0x2d891ec: mov    ecx,ebx
    0x2d891ee: mov    r8d,eax
    0x2d891f1: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d891f6: lea    rdi,[rsp+0x38]
    0x2d891fb: mov    esi,0x1f1c4132
    0x2d89200: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d89205: mov    rdi,r15
    0x2d89208: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d8920d: mov    ebx,eax
    0x2d8920f: mov    rdi,r15
    0x2d89212: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d89217: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d8921c: lea    rsi,[rsp+0x20]
    0x2d89221: mov    edx,ebx
    0x2d89223: mov    ecx,eax
    0x2d89225: call   1fa9170 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int, int)@plt>
    0x2d8922a: cmp    DWORD PTR [r13+0x1c],0x0
    0x2d8922f: mov    rbx,QWORD PTR [rsp+0x30]
    0x2d89234: jle    2d8929b
    0x2d89236: mov    rdi,rbx
    0x2d89239: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d8923e: mov    ebp,eax
    0x2d89240: cmp    ebp,0xffffffff
    0x2d89243: je     2d8929b
    0x2d89245: mov    rdi,r15
    0x2d89248: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8924d: cmp    ebp,eax
    0x2d8924f: je     2d8929b
    0x2d89251: mov    rdi,rbx
    0x2d89254: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d89259: mov    edi,eax
    0x2d8925b: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d89260: mov    rdi,rax
    0x2d89263: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2d89268: mov    r14,rax
    0x2d8926b: mov    rdi,r15
    0x2d8926e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d89273: mov    ebp,eax
    0x2d89275: mov    ebx,DWORD PTR [r13+0x1c]
    0x2d89279: mov    rax,QWORD PTR [r15]
    0x2d8927c: mov    rdi,r15
    0x2d8927f: call   QWORD PTR [rax+0x30]
    0x2d89282: lea    rcx,[rip+0x209bde]        # 2f92e67 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x127>
    0x2d89289: xor    r9d,r9d
    0x2d8928c: mov    rdi,r14
    0x2d8928f: mov    esi,ebp
    0x2d89291: mov    edx,ebx
    0x2d89293: mov    r8,rax
    0x2d89296: call   1f367d0 <GameCore::Player::Diplomacy::ApplyGrievancesFromPlayer(GameCore::PlayerTypes, int, char const*, char const*, bool)@plt>
    0x2d8929b: mov    rdi,r13
    0x2d8929e: mov    rsi,r15
    0x2d892a1: mov    rdx,r12
    0x2d892a4: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d892a9: add    rsp,0xe8
    0x2d892b0: pop    rbx
    0x2d892b1: pop    r12
    0x2d892b3: pop    r13
    0x2d892b5: pop    r14
    0x2d892b7: pop    r15
    0x2d892b9: pop    rbp
    0x2d892ba: ret
    0x2d892bb: jmp    2d892c1
    0x2d892bd: jmp    2d892c1
    0x2d892bf: jmp    2d892c1
    0x2d892c1: mov    rbx,rax
    0x2d892c4: lea    rdi,[rsp+0x68]
    0x2d892c9: call   1e2f960 <Localization::String::~String()@plt>
    0x2d892ce: mov    rdi,rbx
    0x2d892d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88f50";
}
// XP2 pending 0x2d892e0
Localization::String GameCore::Unit::Commands::HeroResourceInspire::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d892e0: push   rbp
    0x2d892e1: push   r15
    0x2d892e3: push   r14
    0x2d892e5: push   r13
    0x2d892e7: push   r12
    0x2d892e9: push   rbx
    0x2d892ea: push   rax
    0x2d892eb: mov    r14,rcx
    0x2d892ee: mov    ebp,edx
    0x2d892f0: mov    rbx,rsi
    0x2d892f3: mov    r12,rdi
    0x2d892f6: mov    rax,QWORD PTR [rbx]
    0x2d892f9: mov    edx,DWORD PTR [rbx+0x24]
    0x2d892fc: mov    ecx,0x1
    0x2d89301: mov    rdi,rbx
    0x2d89304: mov    esi,ebp
    0x2d89306: call   QWORD PTR [rax+0x50]
    0x2d89309: mov    r13d,eax
    0x2d8930c: mov    rax,QWORD PTR [rbx]
    0x2d8930f: mov    edx,DWORD PTR [rbx+0x28]
    0x2d89312: mov    ecx,0x1
    0x2d89317: mov    rdi,rbx
    0x2d8931a: mov    esi,ebp
    0x2d8931c: call   QWORD PTR [rax+0x50]
    0x2d8931f: mov    r15d,eax
    0x2d89322: mov    rdi,r12
    0x2d89325: mov    rsi,rbx
    0x2d89328: mov    edx,ebp
    0x2d8932a: mov    rcx,r14
    0x2d8932d: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d89332: mov    rdi,r12
    0x2d89335: mov    esi,r13d
    0x2d89338: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8933d: mov    rdi,r12
    0x2d89340: mov    esi,r15d
    0x2d89343: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d89348: mov    rax,r12
    0x2d8934b: add    rsp,0x8
    0x2d8934f: pop    rbx
    0x2d89350: pop    r12
    0x2d89352: pop    r13
    0x2d89354: pop    r14
    0x2d89356: pop    r15
    0x2d89358: pop    rbp
    0x2d89359: ret
    0x2d8935a: mov    rbx,rax
    0x2d8935d: mov    rdi,r12
    0x2d89360: call   1e2f960 <Localization::String::~String()@plt>
    0x2d89365: mov    rdi,rbx
    0x2d89368: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d892e0";
}
// XP2 pending 0x2d89370
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroResourceInspire::MakeRequest() {
    /* XP2 assembly
    0x2d89370: push   r14
    0x2d89372: push   rbx
    0x2d89373: push   rax
    0x2d89374: mov    rbx,rdi
    0x2d89377: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d8937c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d89381: mov    rcx,QWORD PTR [rax]
    0x2d89384: mov    esi,0x5ea3895f
    0x2d89389: mov    rdi,rax
    0x2d8938c: call   QWORD PTR [rcx+0x90]
    0x2d89392: mov    DWORD PTR [rbx],eax
    0x2d89394: mov    rax,rbx
    0x2d89397: add    rsp,0x8
    0x2d8939b: pop    rbx
    0x2d8939c: pop    r14
    0x2d8939e: ret
    0x2d8939f: mov    r14,rax
    0x2d893a2: mov    rdi,rbx
    0x2d893a5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d893aa: mov    rdi,r14
    0x2d893ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89370";
}
// XP2 pending 0x2d88cc0
bool GameCore::Unit::Commands::HeroResourceInspire::PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d88cc0: push   rbp
    0x2d88cc1: push   r15
    0x2d88cc3: push   r14
    0x2d88cc5: push   r12
    0x2d88cc7: push   rbx
    0x2d88cc8: sub    rsp,0xa0
    0x2d88ccf: mov    r14,rdx
    0x2d88cd2: mov    r12,rsi
    0x2d88cd5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d88cda: mov    edi,eax
    0x2d88cdc: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d88ce1: mov    r15,rax
    0x2d88ce4: mov    rdi,r15
    0x2d88ce7: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2d88cec: mov    rbp,rax
    0x2d88cef: lea    rbx,[rsp+0x20]
    0x2d88cf4: mov    rdi,rbx
    0x2d88cf7: mov    rsi,r12
    0x2d88cfa: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d88cff: mov    rdi,rbp
    0x2d88d02: mov    rsi,rbx
    0x2d88d05: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d88d0a: test   al,al
    0x2d88d0c: je     2d88e43
    0x2d88d12: mov    rdi,rsp
    0x2d88d15: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d88d1a: mov    rdi,r12
    0x2d88d1d: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d88d22: mov    ebp,eax
    0x2d88d24: cmp    ebp,0xffffffff
    0x2d88d27: je     2d88e4b
    0x2d88d2d: mov    rdi,r12
    0x2d88d30: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x2d88d35: mov    bl,0x1
    0x2d88d37: test   al,al
    0x2d88d39: je     2d88d6a
    0x2d88d3b: test   r14,r14
    0x2d88d3e: je     2d88d68
    0x2d88d40: lea    rsi,[rip+0x209899]        # 2f925e0 <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0xd0>
    0x2d88d47: lea    rdi,[rsp+0x20]
    0x2d88d4c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d88d51: mov    rdi,rsp
    0x2d88d54: lea    rsi,[rsp+0x20]
    0x2d88d59: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d88d5e: lea    rdi,[rsp+0x20]
    0x2d88d63: call   1e2f960 <Localization::String::~String()@plt>
    0x2d88d68: xor    ebx,ebx
    0x2d88d6a: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d88d6f: mov    rdi,rax
    0x2d88d72: mov    esi,ebp
    0x2d88d74: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2d88d79: test   rax,rax
    0x2d88d7c: je     2d88eee
    0x2d88d82: mov    rdi,rax
    0x2d88d85: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x2d88d8a: cmp    eax,0xa3fcd07b
    0x2d88d8f: je     2d88dc7
    0x2d88d91: cmp    eax,0xa9f06a65
    0x2d88d96: je     2d88dc7
    0x2d88d98: test   r14,r14
    0x2d88d9b: je     2d88dc5
    0x2d88d9d: lea    rsi,[rip+0x20a0f1]        # 2f92e95 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x155>
    0x2d88da4: lea    rdi,[rsp+0x20]
    0x2d88da9: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d88dae: mov    rdi,rsp
    0x2d88db1: lea    rsi,[rsp+0x20]
    0x2d88db6: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d88dbb: lea    rdi,[rsp+0x20]
    0x2d88dc0: call   1e2f960 <Localization::String::~String()@plt>
    0x2d88dc5: xor    ebx,ebx
    0x2d88dc7: mov    rdi,r12
    0x2d88dca: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d88dcf: cmp    eax,0xffffffff
    0x2d88dd2: je     2d88e7e
    0x2d88dd8: mov    rdi,r15
    0x2d88ddb: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d88de0: mov    rbp,rax
    0x2d88de3: mov    rdi,r12
    0x2d88de6: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d88deb: mov    rdi,rbp
    0x2d88dee: mov    esi,eax
    0x2d88df0: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2d88df5: test   al,al
    0x2d88df7: jne    2d88e1a
    0x2d88df9: mov    rdi,r15
    0x2d88dfc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d88e01: mov    rbp,rax
    0x2d88e04: mov    rdi,r12
    0x2d88e07: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d88e0c: mov    rdi,rbp
    0x2d88e0f: mov    esi,eax
    0x2d88e11: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x2d88e16: test   al,al
    0x2d88e18: je     2d88e7e
    0x2d88e1a: test   r14,r14
    0x2d88e1d: je     2d88eee
    0x2d88e23: lea    rsi,[rip+0x20a0a8]        # 2f92ed2 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x192>
    0x2d88e2a: lea    rdi,[rsp+0x20]
    0x2d88e2f: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d88e34: mov    rdi,rsp
    0x2d88e37: lea    rsi,[rsp+0x20]
    0x2d88e3c: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d88e41: jmp    2d88e72
    0x2d88e43: xor    r12d,r12d
    0x2d88e46: jmp    2d88ef9
    0x2d88e4b: test   r14,r14
    0x2d88e4e: je     2d88eee
    0x2d88e54: lea    rsi,[rip+0x20a03a]        # 2f92e95 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x155>
    0x2d88e5b: lea    rdi,[rsp+0x20]
    0x2d88e60: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d88e65: mov    rdi,rsp
    0x2d88e68: lea    rsi,[rsp+0x20]
    0x2d88e6d: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d88e72: lea    rdi,[rsp+0x20]
    0x2d88e77: call   1e2f960 <Localization::String::~String()@plt>
    0x2d88e7c: xor    ebx,ebx
    0x2d88e7e: test   bl,bl
    0x2d88e80: setne  r12b
    0x2d88e84: test   r14,r14
    0x2d88e87: je     2d88ef1
    0x2d88e89: test   bl,bl
    0x2d88e8b: jne    2d88ef1
    0x2d88e8d: mov    rdi,rsp
    0x2d88e90: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d88e95: test   eax,eax
    0x2d88e97: je     2d88ef1
    0x2d88e99: mov    rbx,rsp
    0x2d88e9c: mov    rdi,rbx
    0x2d88e9f: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d88ea4: mov    rbp,rax
    0x2d88ea7: mov    rdi,rbx
    0x2d88eaa: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d88eaf: mov    r15,rax
    0x2d88eb2: cmp    rbp,r15
    0x2d88eb5: je     2d88ef1
    0x2d88eb7: lea    rbx,[rsp+0x20]
    0x2d88ebc: nop    DWORD PTR [rax+0x0]
    0x2d88ec0: mov    rdi,rbx
    0x2d88ec3: mov    rsi,rbp
    0x2d88ec6: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d88ecb: mov    esi,0x87150719
    0x2d88ed0: mov    rdi,r14
    0x2d88ed3: mov    rdx,rbx
    0x2d88ed6: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d88edb: mov    rdi,rbx
    0x2d88ede: call   1e2f960 <Localization::String::~String()@plt>
    0x2d88ee3: sub    rbp,0xffffffffffffff80
    0x2d88ee7: cmp    r15,rbp
    0x2d88eea: jne    2d88ec0
    0x2d88eec: jmp    2d88ef1
    0x2d88eee: xor    r12d,r12d
    0x2d88ef1: mov    rdi,rsp
    0x2d88ef4: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d88ef9: mov    eax,r12d
    0x2d88efc: add    rsp,0xa0
    0x2d88f03: pop    rbx
    0x2d88f04: pop    r12
    0x2d88f06: pop    r14
    0x2d88f08: pop    r15
    0x2d88f0a: pop    rbp
    0x2d88f0b: ret
    0x2d88f0c: jmp    2d88f22
    0x2d88f0e: jmp    2d88f31
    0x2d88f10: jmp    2d88f22
    0x2d88f12: jmp    2d88f31
    0x2d88f14: jmp    2d88f22
    0x2d88f16: jmp    2d88f31
    0x2d88f18: jmp    2d88f22
    0x2d88f1a: jmp    2d88f31
    0x2d88f1c: jmp    2d88f31
    0x2d88f1e: jmp    2d88f31
    0x2d88f20: jmp    2d88f31
    0x2d88f22: mov    rbx,rax
    0x2d88f25: lea    rdi,[rsp+0x20]
    0x2d88f2a: call   1e2f960 <Localization::String::~String()@plt>
    0x2d88f2f: jmp    2d88f34
    0x2d88f31: mov    rbx,rax
    0x2d88f34: mov    rdi,rsp
    0x2d88f37: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d88f3c: mov    rdi,rbx
    0x2d88f3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d88cc0";
}
#endif // XP2 scaffold
