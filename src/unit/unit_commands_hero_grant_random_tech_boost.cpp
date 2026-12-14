
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroGrantRandomTechBoost
// XP2 pending 0x2d87400
GameCore::Unit::Commands::HeroGrantRandomTechBoost::~HeroGrantRandomTechBoost() {
    /* XP2 assembly
    0x2d87400: push   rbx
    0x2d87401: mov    rbx,rdi
    0x2d87404: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d87409: mov    rdi,rbx
    0x2d8740c: pop    rbx
    0x2d8740d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d87400";
}
// XP2 pending 0x2d86ce0
void GameCore::Unit::Commands::HeroGrantRandomTechBoost::Register() {
    /* XP2 assembly
    0x2d86ce0: push   r14
    0x2d86ce2: push   rbx
    0x2d86ce3: sub    rsp,0x68
    0x2d86ce7: xorps  xmm0,xmm0
    0x2d86cea: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d86cef: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d86cf4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d86cf9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d86cfe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d86d03: movaps XMMWORD PTR [rsp],xmm0
    0x2d86d07: mov    QWORD PTR [rsp+0x60],0x0
    0x2d86d10: mov    rdi,rsp
    0x2d86d13: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d86d18: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d86d1d: mov    rbx,rax
    0x2d86d20: mov    rax,QWORD PTR [rbx]
    0x2d86d23: mov    r14,QWORD PTR [rax+0xc0]
    0x2d86d2a: call   1f9e940 <GameCore::Unit::Commands::HeroGrantRandomTechBoost::Create()@plt>
    0x2d86d2f: mov    rdi,rbx
    0x2d86d32: mov    rsi,rax
    0x2d86d35: call   r14
    0x2d86d38: mov    rdi,rsp
    0x2d86d3b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d86d40: add    rsp,0x68
    0x2d86d44: pop    rbx
    0x2d86d45: pop    r14
    0x2d86d47: ret
    0x2d86d48: mov    rbx,rax
    0x2d86d4b: mov    rdi,rsp
    0x2d86d4e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d86d53: mov    rdi,rbx
    0x2d86d56: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86ce0";
}
// XP2 pending 0x2d86d60
GameCore::Unit::Commands::HeroGrantRandomTechBoost * GameCore::Unit::Commands::HeroGrantRandomTechBoost::Create() {
    /* XP2 assembly
    0x2d86d60: push   rbp
    0x2d86d61: push   r14
    0x2d86d63: push   rbx
    0x2d86d64: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d86d69: mov    ebp,eax
    0x2d86d6b: lea    rdx,[rip+0x20bb88]        # 2f928fa <typeinfo name for GameCore::Unit::Commands::HeroGrantEnvoy+0x2a>
    0x2d86d72: mov    edi,0x28
    0x2d86d77: mov    ecx,0x24
    0x2d86d7c: mov    r8d,0x33
    0x2d86d82: xor    r9d,r9d
    0x2d86d85: mov    esi,ebp
    0x2d86d87: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d86d8c: mov    rbx,rax
    0x2d86d8f: mov    rdi,rbx
    0x2d86d92: call   1dff100 <GameCore::Unit::Commands::HeroGrantRandomTechBoost::HeroGrantRandomTechBoost()@plt>
    0x2d86d97: mov    rax,rbx
    0x2d86d9a: pop    rbx
    0x2d86d9b: pop    r14
    0x2d86d9d: pop    rbp
    0x2d86d9e: ret
    0x2d86d9f: mov    r14,rax
    0x2d86da2: lea    rdx,[rip+0x20bb51]        # 2f928fa <typeinfo name for GameCore::Unit::Commands::HeroGrantEnvoy+0x2a>
    0x2d86da9: mov    ecx,0x24
    0x2d86dae: mov    r8d,0x33
    0x2d86db4: xor    r9d,r9d
    0x2d86db7: mov    rdi,rbx
    0x2d86dba: mov    esi,ebp
    0x2d86dbc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d86dc1: mov    rdi,r14
    0x2d86dc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86d60";
}
// XP2 pending 0x2d86dd0
GameCore::Unit::Commands::HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    /* XP2 assembly
    0x2d86dd0: push   r14
    0x2d86dd2: push   rbx
    0x2d86dd3: push   rax
    0x2d86dd4: mov    rbx,rdi
    0x2d86dd7: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d86ddc: mov    rax,QWORD PTR [rip+0xd9a80d]        # 3b215f0 <vtable for GameCore::Unit::Commands::HeroGrantRandomTechBoost+0x24f00>
    0x2d86de3: add    rax,0x10
    0x2d86de7: mov    QWORD PTR [rbx],rax
    0x2d86dea: mov    DWORD PTR [rbx+0xc],0xa3acd12f
    0x2d86df1: mov    rdi,rbx
    0x2d86df4: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d86df9: add    rsp,0x8
    0x2d86dfd: pop    rbx
    0x2d86dfe: pop    r14
    0x2d86e00: ret
    0x2d86e01: mov    r14,rax
    0x2d86e04: mov    rdi,rbx
    0x2d86e07: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d86e0c: mov    rdi,r14
    0x2d86e0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86dd0";
}
// XP2 pending 0x2d86e20
bool GameCore::Unit::Commands::HeroGrantRandomTechBoost::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d86e20: push   rbp
    0x2d86e21: push   r15
    0x2d86e23: push   r14
    0x2d86e25: push   r13
    0x2d86e27: push   r12
    0x2d86e29: push   rbx
    0x2d86e2a: sub    rsp,0xb8
    0x2d86e31: mov    r15,r8
    0x2d86e34: mov    ebx,ecx
    0x2d86e36: mov    r14,rsi
    0x2d86e39: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d86e3e: test   al,al
    0x2d86e40: je     2d87033
    0x2d86e46: mov    rdi,r14
    0x2d86e49: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d86e4e: lea    rbp,[rsp+0x8]
    0x2d86e53: mov    rdi,rbp
    0x2d86e56: mov    rsi,rax
    0x2d86e59: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d86e5e: mov    rdi,rbp
    0x2d86e61: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d86e66: test   al,al
    0x2d86e68: je     2d87033
    0x2d86e6e: lea    rdi,[rsp+0x10]
    0x2d86e73: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d86e78: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d86e7d: mov    r12,rax
    0x2d86e80: xor    ebp,ebp
    0x2d86e82: test   r12,r12
    0x2d86e85: je     2d8708e
    0x2d86e8b: mov    DWORD PTR [rsp+0x4],ebx
    0x2d86e8f: nop
    0x2d86e90: mov    rdi,r12
    0x2d86e93: lea    rsi,[rsp+0x8]
    0x2d86e98: mov    edx,ebp
    0x2d86e9a: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d86e9f: mov    r13,rax
    0x2d86ea2: test   r13,r13
    0x2d86ea5: je     2d86fb0
    0x2d86eab: mov    rdi,r14
    0x2d86eae: mov    rsi,r13
    0x2d86eb1: call   1e19760 <GameCore::Unit::Commands::HeroGrantRandomTechBoost::AnalyzePlotTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d86eb6: cmp    eax,0x4e5bd998
    0x2d86ebb: jg     2d86f30
    0x2d86ebd: cmp    eax,0x35aacf1c
    0x2d86ec2: jne    2d86f97
    0x2d86ec8: mov    rax,QWORD PTR [r13+0x0]
    0x2d86ecc: mov    rdi,r13
    0x2d86ecf: call   QWORD PTR [rax+0x38]
    0x2d86ed2: lea    rbx,[rsp+0x30]
    0x2d86ed7: mov    rdi,rbx
    0x2d86eda: mov    rsi,rax
    0x2d86edd: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d86ee2: mov    rdi,rbx
    0x2d86ee5: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d86eea: mov    rbx,rax
    0x2d86eed: lea    r13,[rsp+0x38]
    0x2d86ef2: mov    rdi,r13
    0x2d86ef5: lea    rsi,[rip+0x20ba6f]        # 2f9296b <typeinfo name for GameCore::Unit::Commands::HeroGrantEnvoy+0x9b>
    0x2d86efc: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d86f01: mov    rax,QWORD PTR [rbx]
    0x2d86f04: mov    rdi,rbx
    0x2d86f07: call   QWORD PTR [rax+0x30]
    0x2d86f0a: mov    rdi,r13
    0x2d86f0d: mov    rsi,rax
    0x2d86f10: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d86f15: lea    rdi,[rsp+0x10]
    0x2d86f1a: mov    rsi,r13
    0x2d86f1d: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d86f22: jmp    2d86f8d
    0x2d86f24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d86f30: cmp    eax,0x70e2896f
    0x2d86f35: jne    2d86fa3
    0x2d86f37: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d86f3c: mov    rbx,rax
    0x2d86f3f: mov    rdi,r13
    0x2d86f42: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d86f47: mov    rdi,rbx
    0x2d86f4a: mov    esi,eax
    0x2d86f4c: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2d86f51: mov    rbx,rax
    0x2d86f54: test   rbx,rbx
    0x2d86f57: je     2d86fb0
    0x2d86f59: lea    r13,[rsp+0x38]
    0x2d86f5e: mov    rdi,r13
    0x2d86f61: lea    rsi,[rip+0x20ba2a]        # 2f92992 <typeinfo name for GameCore::Unit::Commands::HeroGrantEnvoy+0xc2>
    0x2d86f68: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d86f6d: mov    rdi,rbx
    0x2d86f70: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x2d86f75: mov    rdi,r13
    0x2d86f78: mov    rsi,rax
    0x2d86f7b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2d86f80: lea    rdi,[rsp+0x10]
    0x2d86f85: mov    rsi,r13
    0x2d86f88: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d86f8d: mov    rdi,r13
    0x2d86f90: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86f95: jmp    2d86fb0
    0x2d86f97: cmp    eax,0xda37b136
    0x2d86f9c: jne    2d86fb0
    0x2d86f9e: jmp    2d87049
    0x2d86fa3: cmp    eax,0x4e5bd999
    0x2d86fa8: je     2d87049
    0x2d86fae: xchg   ax,ax
    0x2d86fb0: add    ebp,0x1
    0x2d86fb3: cmp    ebp,0x6
    0x2d86fb6: jb     2d86e90
    0x2d86fbc: test   r15,r15
    0x2d86fbf: je     2d87053
    0x2d86fc5: lea    rdi,[rsp+0x10]
    0x2d86fca: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d86fcf: test   eax,eax
    0x2d86fd1: mov    r14d,DWORD PTR [rsp+0x4]
    0x2d86fd6: je     2d8705c
    0x2d86fdc: lea    rbp,[rsp+0x10]
    0x2d86fe1: mov    rdi,rbp
    0x2d86fe4: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d86fe9: mov    rbx,rax
    0x2d86fec: mov    rdi,rbp
    0x2d86fef: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d86ff4: mov    r12,rax
    0x2d86ff7: cmp    rbx,r12
    0x2d86ffa: je     2d87089
    0x2d87000: lea    rbp,[rsp+0x38]
    0x2d87005: mov    rdi,rbp
    0x2d87008: mov    rsi,rbx
    0x2d8700b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d87010: mov    esi,0x87150719
    0x2d87015: mov    rdi,r15
    0x2d87018: mov    rdx,rbp
    0x2d8701b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d87020: mov    rdi,rbp
    0x2d87023: call   1e2f960 <Localization::String::~String()@plt>
    0x2d87028: sub    rbx,0xffffffffffffff80
    0x2d8702c: cmp    r12,rbx
    0x2d8702f: jne    2d87005
    0x2d87031: jmp    2d87089
    0x2d87033: xor    ebp,ebp
    0x2d87035: mov    eax,ebp
    0x2d87037: add    rsp,0xb8
    0x2d8703e: pop    rbx
    0x2d8703f: pop    r12
    0x2d87041: pop    r13
    0x2d87043: pop    r14
    0x2d87045: pop    r15
    0x2d87047: pop    rbp
    0x2d87048: ret
    0x2d87049: mov    bpl,0x1
    0x2d8704c: mov    r14d,DWORD PTR [rsp+0x4]
    0x2d87051: jmp    2d8708b
    0x2d87053: xor    ebp,ebp
    0x2d87055: mov    r14d,DWORD PTR [rsp+0x4]
    0x2d8705a: jmp    2d8708b
    0x2d8705c: lea    rsi,[rip+0x20b0c1]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d87063: lea    rdi,[rsp+0x38]
    0x2d87068: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d8706d: lea    rdx,[rsp+0x38]
    0x2d87072: mov    esi,0x87150719
    0x2d87077: mov    rdi,r15
    0x2d8707a: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8707f: lea    rdi,[rsp+0x38]
    0x2d87084: call   1e2f960 <Localization::String::~String()@plt>
    0x2d87089: xor    ebp,ebp
    0x2d8708b: or     bpl,r14b
    0x2d8708e: lea    rdi,[rsp+0x10]
    0x2d87093: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d87098: jmp    2d87035
    0x2d8709a: jmp    2d870b0
    0x2d8709c: jmp    2d870c1
    0x2d8709e: jmp    2d870c1
    0x2d870a0: jmp    2d870b0
    0x2d870a2: jmp    2d870c1
    0x2d870a4: jmp    2d870c1
    0x2d870a6: jmp    2d870c1
    0x2d870a8: jmp    2d870c1
    0x2d870aa: jmp    2d870b0
    0x2d870ac: jmp    2d870c1
    0x2d870ae: jmp    2d870c1
    0x2d870b0: mov    rbx,rax
    0x2d870b3: lea    rdi,[rsp+0x38]
    0x2d870b8: call   1e2f960 <Localization::String::~String()@plt>
    0x2d870bd: jmp    2d870c4
    0x2d870bf: jmp    2d870c1
    0x2d870c1: mov    rbx,rax
    0x2d870c4: lea    rdi,[rsp+0x10]
    0x2d870c9: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d870ce: mov    rdi,rbx
    0x2d870d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d86e20";
}
// XP2 pending 0x2d871e0
void GameCore::Unit::Commands::HeroGrantRandomTechBoost::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d871e0: push   rbp
    0x2d871e1: push   r15
    0x2d871e3: push   r14
    0x2d871e5: push   r13
    0x2d871e7: push   r12
    0x2d871e9: push   rbx
    0x2d871ea: sub    rsp,0x28
    0x2d871ee: mov    r14,rdx
    0x2d871f1: mov    r12,rsi
    0x2d871f4: mov    r15,rdi
    0x2d871f7: test   r12,r12
    0x2d871fa: je     2d8739a
    0x2d87200: mov    rdi,r12
    0x2d87203: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d87208: mov    rbx,rsp
    0x2d8720b: mov    rdi,rbx
    0x2d8720e: mov    rsi,rax
    0x2d87211: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d87216: mov    rdi,rbx
    0x2d87219: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8721e: test   al,al
    0x2d87220: je     2d8739a
    0x2d87226: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d8722b: mov    rbx,rax
    0x2d8722e: test   rbx,rbx
    0x2d87231: je     2d8739a
    0x2d87237: mov    QWORD PTR [rsp+0x10],r15
    0x2d8723c: mov    QWORD PTR [rsp+0x18],r14
    0x2d87241: xor    r13d,r13d
    0x2d87244: mov    rbp,rsp
    0x2d87247: xor    r15d,r15d
    0x2d8724a: mov    QWORD PTR [rsp+0x8],rbx
    0x2d8724f: nop
    0x2d87250: mov    rdi,rbx
    0x2d87253: mov    rsi,rbp
    0x2d87256: mov    edx,r15d
    0x2d87259: call   1e57500 <GameCore::Map::IInstance::GetAdjacentPlot(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d8725e: mov    r14,rax
    0x2d87261: test   r14,r14
    0x2d87264: je     2d87331
    0x2d8726a: mov    rdi,r12
    0x2d8726d: mov    rsi,r14
    0x2d87270: call   1e19760 <GameCore::Unit::Commands::HeroGrantRandomTechBoost::AnalyzePlotTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d87275: cmp    eax,0x4e5bd999
    0x2d8727a: je     2d872d0
    0x2d8727c: cmp    eax,0xda37b136
    0x2d87281: jne    2d87331
    0x2d87287: mov    rax,QWORD PTR [r14]
    0x2d8728a: mov    rdi,r14
    0x2d8728d: call   QWORD PTR [rax+0x38]
    0x2d87290: lea    r14,[rsp+0x20]
    0x2d87295: mov    rdi,r14
    0x2d87298: mov    rsi,rax
    0x2d8729b: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d872a0: mov    rdi,r14
    0x2d872a3: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d872a8: mov    rdi,rax
    0x2d872ab: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x2d872b0: mov    rcx,QWORD PTR [rax]
    0x2d872b3: mov    esi,0x75c9cf38
    0x2d872b8: mov    edx,0x1
    0x2d872bd: mov    rdi,rax
    0x2d872c0: call   QWORD PTR [rcx+0x88]
    0x2d872c6: add    r13d,0x1
    0x2d872ca: jmp    2d87331
    0x2d872cc: nop    DWORD PTR [rax+0x0]
    0x2d872d0: mov    rbp,r12
    0x2d872d3: mov    ebx,r13d
    0x2d872d6: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d872db: mov    r13,rax
    0x2d872de: mov    rax,QWORD PTR [r13+0x0]
    0x2d872e2: mov    r12,QWORD PTR [rax+0x40]
    0x2d872e6: mov    rdi,r14
    0x2d872e9: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d872ee: mov    rdi,r13
    0x2d872f1: mov    esi,eax
    0x2d872f3: call   r12
    0x2d872f6: test   rax,rax
    0x2d872f9: je     2d87323
    0x2d872fb: mov    rcx,QWORD PTR [rax]
    0x2d872fe: mov    rdi,rax
    0x2d87301: call   QWORD PTR [rcx+0x60]
    0x2d87304: mov    rcx,QWORD PTR [rax]
    0x2d87307: mov    esi,0x75c9cf38
    0x2d8730c: mov    edx,0x1
    0x2d87311: mov    rdi,rax
    0x2d87314: call   QWORD PTR [rcx+0x88]
    0x2d8731a: mov    r13d,ebx
    0x2d8731d: add    r13d,0x1
    0x2d87321: jmp    2d87326
    0x2d87323: mov    r13d,ebx
    0x2d87326: mov    r12,rbp
    0x2d87329: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d8732e: mov    rbp,rsp
    0x2d87331: add    r15d,0x1
    0x2d87335: cmp    r15d,0x6
    0x2d87339: jne    2d87250
    0x2d8733f: mov    rdi,r12
    0x2d87342: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d87347: mov    edi,eax
    0x2d87349: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d8734e: mov    rbx,rax
    0x2d87351: mov    rdi,rbx
    0x2d87354: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2d87359: mov    r14d,eax
    0x2d8735c: call   1f0b670 <GameCore::Rules::Era::Get()@plt>
    0x2d87361: mov    rdi,rax
    0x2d87364: mov    esi,r14d
    0x2d87367: call   1e70ae0 <GameCore::Rules::Era::Shared::Instance::GetNextEra(GameCore::EraTypes)@plt>
    0x2d8736c: mov    r15d,eax
    0x2d8736f: mov    rdi,rbx
    0x2d87372: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2d87377: mov    rdi,rax
    0x2d8737a: mov    esi,r13d
    0x2d8737d: mov    edx,r14d
    0x2d87380: mov    ecx,r15d
    0x2d87383: call   1f46100 <GameCore::Player::Techs::GrantRandomBoostsByEra(int, GameCore::EraTypes, GameCore::EraTypes)@plt>
    0x2d87388: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d8738d: mov    rsi,r12
    0x2d87390: mov    rdx,QWORD PTR [rsp+0x18]
    0x2d87395: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d8739a: add    rsp,0x28
    0x2d8739e: pop    rbx
    0x2d8739f: pop    r12
    0x2d873a1: pop    r13
    0x2d873a3: pop    r14
    0x2d873a5: pop    r15
    0x2d873a7: pop    rbp
    0x2d873a8: ret
    */
    throw "TODO: reconstruct 0x2d871e0";
}
// XP2 pending 0x2d873b0
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroGrantRandomTechBoost::MakeRequest() {
    /* XP2 assembly
    0x2d873b0: push   r14
    0x2d873b2: push   rbx
    0x2d873b3: push   rax
    0x2d873b4: mov    rbx,rdi
    0x2d873b7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d873bc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d873c1: mov    rcx,QWORD PTR [rax]
    0x2d873c4: mov    esi,0xa3acd12f
    0x2d873c9: mov    rdi,rax
    0x2d873cc: call   QWORD PTR [rcx+0x90]
    0x2d873d2: mov    DWORD PTR [rbx],eax
    0x2d873d4: mov    rax,rbx
    0x2d873d7: add    rsp,0x8
    0x2d873db: pop    rbx
    0x2d873dc: pop    r14
    0x2d873de: ret
    0x2d873df: mov    r14,rax
    0x2d873e2: mov    rdi,rbx
    0x2d873e5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d873ea: mov    rdi,r14
    0x2d873ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d873b0";
}
// XP2 pending 0x2d870e0
GameCore::Unit::Commands::HeroBaseHandler::TargetResult GameCore::Unit::Commands::HeroGrantRandomTechBoost::AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d870e0: push   rbp
    0x2d870e1: push   r14
    0x2d870e3: push   rbx
    0x2d870e4: sub    rsp,0x10
    0x2d870e8: mov    rbx,rsi
    0x2d870eb: mov    rbp,rdi
    0x2d870ee: mov    rdi,rbx
    0x2d870f1: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x2d870f6: test   al,al
    0x2d870f8: je     2d87112
    0x2d870fa: mov    rdi,rbx
    0x2d870fd: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d87102: mov    r14d,eax
    0x2d87105: mov    rdi,rbp
    0x2d87108: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8710d: cmp    r14d,eax
    0x2d87110: jne    2d8717c
    0x2d87112: mov    rdi,rbx
    0x2d87115: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d8711a: mov    r14d,eax
    0x2d8711d: mov    ebp,0x2dd33302
    0x2d87122: cmp    r14d,0xffffffff
    0x2d87126: je     2d871ca
    0x2d8712c: lea    rdi,[rip+0x20121f]        # 2f88352 <GameSummaryRepository_CurrentVersion+0xce2>
    0x2d87133: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d87138: mov    rdi,rsp
    0x2d8713b: mov    esi,eax
    0x2d8713d: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2d87142: mov    edi,DWORD PTR [rsp]
    0x2d87145: call   1f2b4e0 <GameCore::ImprovementTypes GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(GameCore::HashID)@plt>
    0x2d8714a: cmp    r14d,eax
    0x2d8714d: jne    2d871ca
    0x2d8714f: mov    rax,QWORD PTR [rbx]
    0x2d87152: mov    rdi,rbx
    0x2d87155: call   QWORD PTR [rax+0x50]
    0x2d87158: mov    rcx,QWORD PTR [rax]
    0x2d8715b: mov    esi,0x75c9cf38
    0x2d87160: mov    rdi,rax
    0x2d87163: call   QWORD PTR [rcx+0x70]
    0x2d87166: mov    rdi,rax
    0x2d87169: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d8716e: test   al,al
    0x2d87170: mov    eax,0x70e2896f
    0x2d87175: mov    ebp,0x4e5bd999
    0x2d8717a: jmp    2d871c7
    0x2d8717c: mov    rax,QWORD PTR [rbx]
    0x2d8717f: mov    rdi,rbx
    0x2d87182: call   QWORD PTR [rax+0x38]
    0x2d87185: lea    rbx,[rsp+0x8]
    0x2d8718a: mov    rdi,rbx
    0x2d8718d: mov    rsi,rax
    0x2d87190: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d87195: mov    rdi,rbx
    0x2d87198: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d8719d: mov    rdi,rax
    0x2d871a0: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x2d871a5: mov    rcx,QWORD PTR [rax]
    0x2d871a8: mov    esi,0x75c9cf38
    0x2d871ad: mov    rdi,rax
    0x2d871b0: call   QWORD PTR [rcx+0x70]
    0x2d871b3: mov    rdi,rax
    0x2d871b6: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d871bb: test   al,al
    0x2d871bd: mov    eax,0x35aacf1c
    0x2d871c2: mov    ebp,0xda37b136
    0x2d871c7: cmovne ebp,eax
    0x2d871ca: mov    eax,ebp
    0x2d871cc: add    rsp,0x10
    0x2d871d0: pop    rbx
    0x2d871d1: pop    r14
    0x2d871d3: pop    rbp
    0x2d871d4: ret
    */
    throw "TODO: reconstruct 0x2d870e0";
}
#endif // XP2 scaffold
