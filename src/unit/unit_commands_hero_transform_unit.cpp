
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroTransformUnit
// XP2 pending 0x2d8a8f0
GameCore::Unit::Commands::HeroTransformUnit::~HeroTransformUnit() {
    /* XP2 assembly
    0x2d8a8f0: push   rbx
    0x2d8a8f1: mov    rbx,rdi
    0x2d8a8f4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8a8f9: mov    rdi,rbx
    0x2d8a8fc: pop    rbx
    0x2d8a8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8a8f0";
}
// XP2 pending 0x2d89da0
void GameCore::Unit::Commands::HeroTransformUnit::Register() {
    /* XP2 assembly
    0x2d89da0: push   r14
    0x2d89da2: push   rbx
    0x2d89da3: sub    rsp,0x68
    0x2d89da7: xorps  xmm0,xmm0
    0x2d89daa: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d89daf: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d89db4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d89db9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d89dbe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d89dc3: movaps XMMWORD PTR [rsp],xmm0
    0x2d89dc7: mov    QWORD PTR [rsp+0x60],0x0
    0x2d89dd0: mov    rdi,rsp
    0x2d89dd3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d89dd8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d89ddd: mov    rbx,rax
    0x2d89de0: mov    rax,QWORD PTR [rbx]
    0x2d89de3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d89dea: call   1fa3a80 <GameCore::Unit::Commands::HeroTransformUnit::Create()@plt>
    0x2d89def: mov    rdi,rbx
    0x2d89df2: mov    rsi,rax
    0x2d89df5: call   r14
    0x2d89df8: mov    rdi,rsp
    0x2d89dfb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d89e00: add    rsp,0x68
    0x2d89e04: pop    rbx
    0x2d89e05: pop    r14
    0x2d89e07: ret
    0x2d89e08: mov    rbx,rax
    0x2d89e0b: mov    rdi,rsp
    0x2d89e0e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d89e13: mov    rdi,rbx
    0x2d89e16: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89da0";
}
// XP2 pending 0x2d89e20
GameCore::Unit::Commands::HeroTransformUnit * GameCore::Unit::Commands::HeroTransformUnit::Create() {
    /* XP2 assembly
    0x2d89e20: push   rbp
    0x2d89e21: push   r14
    0x2d89e23: push   rbx
    0x2d89e24: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d89e29: mov    ebp,eax
    0x2d89e2b: lea    rdx,[rip+0x2092e6]        # 2f93118 <typeinfo name for GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x78>
    0x2d89e32: mov    edi,0x30
    0x2d89e37: mov    ecx,0x28
    0x2d89e3c: mov    r8d,0x33
    0x2d89e42: xor    r9d,r9d
    0x2d89e45: mov    esi,ebp
    0x2d89e47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d89e4c: mov    rbx,rax
    0x2d89e4f: mov    rdi,rbx
    0x2d89e52: call   1f06eb0 <GameCore::Unit::Commands::HeroTransformUnit::HeroTransformUnit()@plt>
    0x2d89e57: mov    rax,rbx
    0x2d89e5a: pop    rbx
    0x2d89e5b: pop    r14
    0x2d89e5d: pop    rbp
    0x2d89e5e: ret
    0x2d89e5f: mov    r14,rax
    0x2d89e62: lea    rdx,[rip+0x2092af]        # 2f93118 <typeinfo name for GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x78>
    0x2d89e69: mov    ecx,0x28
    0x2d89e6e: mov    r8d,0x33
    0x2d89e74: xor    r9d,r9d
    0x2d89e77: mov    rdi,rbx
    0x2d89e7a: mov    esi,ebp
    0x2d89e7c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d89e81: mov    rdi,r14
    0x2d89e84: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89e20";
}
// XP2 pending 0x2d89e90
GameCore::Unit::Commands::HeroTransformUnit::HeroTransformUnit() {
    /* XP2 assembly
    0x2d89e90: push   r14
    0x2d89e92: push   rbx
    0x2d89e93: push   rax
    0x2d89e94: mov    rbx,rdi
    0x2d89e97: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d89e9c: mov    rax,QWORD PTR [rip+0xd8177d]        # 3b0b620 <vtable for GameCore::Unit::Commands::HeroTransformUnit+0xeae0>
    0x2d89ea3: add    rax,0x10
    0x2d89ea7: mov    QWORD PTR [rbx],rax
    0x2d89eaa: mov    DWORD PTR [rbx+0x24],0xa
    0x2d89eb1: mov    DWORD PTR [rbx+0xc],0xa46efbb1
    0x2d89eb8: mov    WORD PTR [rbx+0x12],0x100
    0x2d89ebe: mov    DWORD PTR [rbx+0x18],0x1
    0x2d89ec5: lea    rdi,[rip+0x2092b6]        # 2f93182 <typeinfo name for GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0xe2>
    0x2d89ecc: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d89ed1: mov    DWORD PTR [rbx+0x28],eax
    0x2d89ed4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d89ed9: mov    esi,DWORD PTR [rbx+0x28]
    0x2d89edc: mov    rdi,rax
    0x2d89edf: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d89ee4: test   rax,rax
    0x2d89ee7: je     2d89efb
    0x2d89ee9: mov    rdi,rax
    0x2d89eec: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2d89ef1: mov    edi,eax
    0x2d89ef3: call   1ebc620 <GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(GameCore::UnitTypes)@plt>
    0x2d89ef8: mov    DWORD PTR [rbx+0x24],eax
    0x2d89efb: mov    rdi,rbx
    0x2d89efe: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d89f03: add    rsp,0x8
    0x2d89f07: pop    rbx
    0x2d89f08: pop    r14
    0x2d89f0a: ret
    0x2d89f0b: jmp    2d89f0f
    0x2d89f0d: jmp    2d89f0f
    0x2d89f0f: mov    r14,rax
    0x2d89f12: mov    rdi,rbx
    0x2d89f15: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d89f1a: mov    rdi,r14
    0x2d89f1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89e90";
}
// XP2 pending 0x2d89f30
bool GameCore::Unit::Commands::HeroTransformUnit::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d89f30: push   rbp
    0x2d89f31: push   r15
    0x2d89f33: push   r14
    0x2d89f35: push   r13
    0x2d89f37: push   r12
    0x2d89f39: push   rbx
    0x2d89f3a: sub    rsp,0x108
    0x2d89f41: mov    r15,r8
    0x2d89f44: mov    r14d,ecx
    0x2d89f47: mov    rbp,rdx
    0x2d89f4a: mov    r13,rsi
    0x2d89f4d: mov    rbx,rdi
    0x2d89f50: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d89f55: test   al,al
    0x2d89f57: je     2d8a0a0
    0x2d89f5d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d89f62: mov    esi,DWORD PTR [rbx+0x28]
    0x2d89f65: mov    rdi,rax
    0x2d89f68: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d89f6d: test   rax,rax
    0x2d89f70: je     2d8a0a0
    0x2d89f76: mov    rdi,r13
    0x2d89f79: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d89f7e: lea    rdi,[rsp+0x30]
    0x2d89f83: mov    rsi,rax
    0x2d89f86: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d89f8b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d89f90: mov    r12,rax
    0x2d89f93: test   r12,r12
    0x2d89f96: je     2d8a0a0
    0x2d89f9c: mov    rax,QWORD PTR [r12]
    0x2d89fa0: mov    rdi,r12
    0x2d89fa3: call   QWORD PTR [rax+0xc0]
    0x2d89fa9: lea    rdi,[rsp+0x18]
    0x2d89fae: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d89fb3: cmp    QWORD PTR [rbp+0x8],0x0
    0x2d89fb8: je     2d8a006
    0x2d89fba: mov    rax,QWORD PTR [rbp+0x8]
    0x2d89fbe: mov    QWORD PTR [rsp+0x20],rax
    0x2d89fc3: mov    rax,QWORD PTR [rbp+0x10]
    0x2d89fc7: mov    QWORD PTR [rsp+0x28],rax
    0x2d89fcc: test   rax,rax
    0x2d89fcf: je     2d89fda
    0x2d89fd1: lock add QWORD PTR [rax+0x8],0x1
    0x2d89fda: lea    rdi,[rsp+0x20]
    0x2d89fdf: call   1ece3b0 <GameCore::Unit::Commands::HeroTransformUnit::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d89fe4: lea    rsi,[rax+0xc]
    0x2d89fe8: lea    rdi,[rsp+0x50]
    0x2d89fed: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d89ff2: mov    rax,QWORD PTR [rsp+0x50]
    0x2d89ff7: mov    QWORD PTR [rsp+0x18],rax
    0x2d89ffc: lea    rdi,[rsp+0x20]
    0x2d8a001: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8a006: lea    rdi,[rsp+0x18]
    0x2d8a00b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8a010: test   al,al
    0x2d8a012: je     2d8a0b6
    0x2d8a018: mov    rax,QWORD PTR [r12]
    0x2d8a01c: lea    rsi,[rsp+0x18]
    0x2d8a021: mov    rdi,r12
    0x2d8a024: call   QWORD PTR [rax+0x78]
    0x2d8a027: test   rax,rax
    0x2d8a02a: je     2d8a041
    0x2d8a02c: mov    rdi,rbx
    0x2d8a02f: mov    rsi,r13
    0x2d8a032: mov    rdx,rax
    0x2d8a035: call   1e2d280 <GameCore::Unit::Commands::HeroTransformUnit::PlotHasValidTarget(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const&)@plt>
    0x2d8a03a: mov    bpl,0x1
    0x2d8a03d: test   al,al
    0x2d8a03f: jne    2d8a043
    0x2d8a041: xor    ebp,ebp
    0x2d8a043: mov    rdi,r13
    0x2d8a046: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d8a04b: lea    rdx,[rsp+0x18]
    0x2d8a050: mov    rdi,r12
    0x2d8a053: mov    rsi,rax
    0x2d8a056: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2d8a05b: cmp    eax,0x2
    0x2d8a05e: setl   bl
    0x2d8a061: and    bl,bpl
    0x2d8a064: test   r15,r15
    0x2d8a067: je     2d8a09b
    0x2d8a069: test   bl,bl
    0x2d8a06b: jne    2d8a09b
    0x2d8a06d: lea    rsi,[rip+0x2080b0]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d8a074: lea    rbp,[rsp+0x50]
    0x2d8a079: mov    rdi,rbp
    0x2d8a07c: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d8a081: mov    esi,0x87150719
    0x2d8a086: mov    rdi,r15
    0x2d8a089: mov    rdx,rbp
    0x2d8a08c: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d8a091: lea    rdi,[rsp+0x50]
    0x2d8a096: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8a09b: or     bl,r14b
    0x2d8a09e: jmp    2d8a0a2
    0x2d8a0a0: xor    ebx,ebx
    0x2d8a0a2: mov    eax,ebx
    0x2d8a0a4: add    rsp,0x108
    0x2d8a0ab: pop    rbx
    0x2d8a0ac: pop    r12
    0x2d8a0ae: pop    r13
    0x2d8a0b0: pop    r14
    0x2d8a0b2: pop    r15
    0x2d8a0b4: pop    rbp
    0x2d8a0b5: ret
    0x2d8a0b6: lea    rbp,[rsp+0x50]
    0x2d8a0bb: mov    rdi,rbp
    0x2d8a0be: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x2d8a0c3: mov    esi,0x20
    0x2d8a0c8: mov    rdi,rbp
    0x2d8a0cb: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d8a0d0: mov    QWORD PTR [rsp+0x38],rbx
    0x2d8a0d5: mov    QWORD PTR [rsp+0x40],r13
    0x2d8a0da: mov    QWORD PTR [rsp+0x48],rbp
    0x2d8a0df: mov    rax,QWORD PTR [rsp+0x48]
    0x2d8a0e4: mov    QWORD PTR [rsp+0x10],rax
    0x2d8a0e9: movups xmm0,XMMWORD PTR [rsp+0x38]
    0x2d8a0ee: movups XMMWORD PTR [rsp],xmm0
    0x2d8a0f2: lea    rbx,[rsp+0xd0]
    0x2d8a0fa: mov    rdi,rbx
    0x2d8a0fd: call   2d8a1f0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::Commands::HeroTransformUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0, void>(GameCore::Unit::Commands::HeroTransformUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0)>
    0x2d8a102: lea    rsi,[rsp+0x30]
    0x2d8a107: mov    edx,0x1
    0x2d8a10c: mov    rdi,r12
    0x2d8a10f: mov    rcx,rbx
    0x2d8a112: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2d8a117: lea    rdi,[rsp+0xd0]
    0x2d8a11f: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d8a124: lea    rdi,[rsp+0x50]
    0x2d8a129: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d8a12e: test   eax,eax
    0x2d8a130: je     2d8a17a
    0x2d8a132: test   r15,r15
    0x2d8a135: je     2d8a169
    0x2d8a137: mov    rax,QWORD PTR [r15]
    0x2d8a13a: mov    r14,QWORD PTR [rax+0xf0]
    0x2d8a141: lea    rbx,[rsp+0x50]
    0x2d8a146: mov    rdi,rbx
    0x2d8a149: call   1e8c920 <eastl::vector<unsigned int, eastl::allocator>::front()@plt>
    0x2d8a14e: mov    rbp,rax
    0x2d8a151: mov    rdi,rbx
    0x2d8a154: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d8a159: mov    esi,0x7341ab55
    0x2d8a15e: mov    rdi,r15
    0x2d8a161: mov    rdx,rbp
    0x2d8a164: mov    ecx,eax
    0x2d8a166: call   r14
    0x2d8a169: lea    rdi,[rsp+0x50]
    0x2d8a16e: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d8a173: mov    bl,0x1
    0x2d8a175: jmp    2d8a0a2
    0x2d8a17a: lea    rdi,[rsp+0x50]
    0x2d8a17f: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d8a184: xor    ebx,ebx
    0x2d8a186: test   r15,r15
    0x2d8a189: jne    2d8a069
    0x2d8a18f: jmp    2d8a09b
    0x2d8a194: jmp    2d8a1bd
    0x2d8a196: mov    rbx,rax
    0x2d8a199: lea    rdi,[rsp+0x50]
    0x2d8a19e: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8a1a3: mov    rdi,rbx
    0x2d8a1a6: call   1f76d40 <_Unwind_Resume@plt>
    0x2d8a1ab: mov    rbx,rax
    0x2d8a1ae: lea    rdi,[rsp+0xd0]
    0x2d8a1b6: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2d8a1bb: jmp    2d8a1c0
    0x2d8a1bd: mov    rbx,rax
    0x2d8a1c0: lea    rdi,[rsp+0x50]
    0x2d8a1c5: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x2d8a1ca: mov    rdi,rbx
    0x2d8a1cd: call   1f76d40 <_Unwind_Resume@plt>
    0x2d8a1d2: mov    rbx,rax
    0x2d8a1d5: lea    rdi,[rsp+0x20]
    0x2d8a1da: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8a1df: mov    rdi,rbx
    0x2d8a1e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d89f30";
}
// XP2 pending 0x2d8a3e0
void GameCore::Unit::Commands::HeroTransformUnit::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d8a3e0: push   rbp
    0x2d8a3e1: push   r15
    0x2d8a3e3: push   r14
    0x2d8a3e5: push   r13
    0x2d8a3e7: push   r12
    0x2d8a3e9: push   rbx
    0x2d8a3ea: sub    rsp,0x68
    0x2d8a3ee: mov    rbx,rdx
    0x2d8a3f1: mov    r14,rsi
    0x2d8a3f4: mov    rbp,rdi
    0x2d8a3f7: test   r14,r14
    0x2d8a3fa: je     2d8a625
    0x2d8a400: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d8a405: mov    esi,DWORD PTR [rbp+0x28]
    0x2d8a408: mov    rdi,rax
    0x2d8a40b: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d8a410: test   rax,rax
    0x2d8a413: je     2d8a625
    0x2d8a419: mov    rax,QWORD PTR [rbx+0x8]
    0x2d8a41d: mov    QWORD PTR [rsp+0x18],rax
    0x2d8a422: mov    rax,QWORD PTR [rbx+0x10]
    0x2d8a426: mov    QWORD PTR [rsp+0x20],rax
    0x2d8a42b: test   rax,rax
    0x2d8a42e: je     2d8a439
    0x2d8a430: lock add QWORD PTR [rax+0x8],0x1
    0x2d8a439: lea    rdi,[rsp+0x18]
    0x2d8a43e: call   1ece3b0 <GameCore::Unit::Commands::HeroTransformUnit::GetParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d8a443: lea    rsi,[rax+0xc]
    0x2d8a447: lea    rdi,[rsp+0x10]
    0x2d8a44c: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2d8a451: lea    rdi,[rsp+0x18]
    0x2d8a456: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8a45b: lea    rdi,[rsp+0x10]
    0x2d8a460: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8a465: test   al,al
    0x2d8a467: je     2d8a625
    0x2d8a46d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d8a472: mov    r15,rax
    0x2d8a475: test   r15,r15
    0x2d8a478: je     2d8a625
    0x2d8a47e: mov    QWORD PTR [rsp],rbp
    0x2d8a482: mov    QWORD PTR [rsp+0x38],rbx
    0x2d8a487: mov    rdi,r14
    0x2d8a48a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8a48f: mov    edi,eax
    0x2d8a491: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d8a496: mov    rdi,rax
    0x2d8a499: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d8a49e: mov    QWORD PTR [rsp+0x28],rax
    0x2d8a4a3: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2d8a4a8: mov    QWORD PTR [rsp+0x30],rax
    0x2d8a4ad: mov    rax,QWORD PTR [r15]
    0x2d8a4b0: mov    rdi,r15
    0x2d8a4b3: call   QWORD PTR [rax+0xc0]
    0x2d8a4b9: mov    rbp,rax
    0x2d8a4bc: mov    rdi,r14
    0x2d8a4bf: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d8a4c4: lea    rsi,[rsp+0x10]
    0x2d8a4c9: mov    rdi,rbp
    0x2d8a4cc: mov    edx,eax
    0x2d8a4ce: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d8a4d3: mov    rbx,rax
    0x2d8a4d6: mov    rdi,rbx
    0x2d8a4d9: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d8a4de: mov    rbp,rax
    0x2d8a4e1: mov    rdi,rbx
    0x2d8a4e4: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d8a4e9: mov    r13,rax
    0x2d8a4ec: cmp    rbp,r13
    0x2d8a4ef: je     2d8a5c3
    0x2d8a4f5: lea    r12,[rsp+0x8]
    0x2d8a4fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2d8a500: mov    rdi,rbp
    0x2d8a503: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d8a508: mov    r15,rax
    0x2d8a50b: test   r15,r15
    0x2d8a50e: je     2d8a52f
    0x2d8a510: mov    rdi,r15
    0x2d8a513: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d8a518: mov    rdi,r12
    0x2d8a51b: mov    rsi,rax
    0x2d8a51e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d8a523: mov    rdi,r12
    0x2d8a526: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8a52b: test   al,al
    0x2d8a52d: jne    2d8a53d
    0x2d8a52f: add    rbp,0x8
    0x2d8a533: cmp    r13,rbp
    0x2d8a536: jne    2d8a500
    0x2d8a538: jmp    2d8a5c3
    0x2d8a53d: mov    rdi,r15
    0x2d8a540: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2d8a545: mov    r12d,eax
    0x2d8a548: mov    rbx,QWORD PTR [rsp+0x30]
    0x2d8a54d: mov    rax,QWORD PTR [rbx]
    0x2d8a550: xor    edx,edx
    0x2d8a552: mov    rdi,rbx
    0x2d8a555: mov    rsi,r15
    0x2d8a558: call   QWORD PTR [rax+0x70]
    0x2d8a55b: lea    rbp,[rsp+0x48]
    0x2d8a560: mov    rdi,rbp
    0x2d8a563: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2d8a568: mov    rax,QWORD PTR [rsp]
    0x2d8a56c: mov    eax,DWORD PTR [rax+0x28]
    0x2d8a56f: mov    DWORD PTR [rsp+0x4c],eax
    0x2d8a573: mov    edx,DWORD PTR [rsp+0x8]
    0x2d8a577: mov    ecx,DWORD PTR [rsp+0xc]
    0x2d8a57b: xor    r8d,r8d
    0x2d8a57e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2d8a583: mov    rsi,rbp
    0x2d8a586: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2d8a58b: mov    rbp,rax
    0x2d8a58e: mov    rdi,rbp
    0x2d8a591: mov    esi,r12d
    0x2d8a594: call   1f4c960 <GameCore::Unit::Instance::SetDamage(int)@plt>
    0x2d8a599: mov    rax,QWORD PTR [rbx]
    0x2d8a59c: mov    rdi,rbx
    0x2d8a59f: mov    rsi,rbp
    0x2d8a5a2: call   QWORD PTR [rax+0xa8]
    0x2d8a5a8: mov    rax,QWORD PTR [rbx]
    0x2d8a5ab: mov    r15,QWORD PTR [rax+0xa0]
    0x2d8a5b2: mov    rdi,rbp
    0x2d8a5b5: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x2d8a5ba: mov    rdi,rbx
    0x2d8a5bd: mov    rsi,rax
    0x2d8a5c0: call   r15
    0x2d8a5c3: lea    rdi,[rsp+0x40]
    0x2d8a5c8: mov    esi,0x81748a58
    0x2d8a5cd: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d8a5d2: lea    r15,[rsp+0x48]
    0x2d8a5d7: mov    rdi,r15
    0x2d8a5da: mov    rsi,r14
    0x2d8a5dd: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d8a5e2: mov    rdi,r14
    0x2d8a5e5: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d8a5ea: mov    rbp,rax
    0x2d8a5ed: mov    rdi,r14
    0x2d8a5f0: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d8a5f5: mov    ebx,eax
    0x2d8a5f7: mov    rdi,r14
    0x2d8a5fa: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d8a5ff: mov    rdi,QWORD PTR [rsp+0x40]
    0x2d8a604: mov    rsi,r15
    0x2d8a607: mov    rdx,rbp
    0x2d8a60a: mov    ecx,ebx
    0x2d8a60c: mov    r8d,eax
    0x2d8a60f: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d8a614: mov    rdi,QWORD PTR [rsp]
    0x2d8a618: mov    rsi,r14
    0x2d8a61b: mov    rdx,QWORD PTR [rsp+0x38]
    0x2d8a620: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d8a625: add    rsp,0x68
    0x2d8a629: pop    rbx
    0x2d8a62a: pop    r12
    0x2d8a62c: pop    r13
    0x2d8a62e: pop    r14
    0x2d8a630: pop    r15
    0x2d8a632: pop    rbp
    0x2d8a633: ret
    0x2d8a634: mov    rbx,rax
    0x2d8a637: lea    rdi,[rsp+0x18]
    0x2d8a63c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8a641: mov    rdi,rbx
    0x2d8a644: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8a3e0";
}
// XP2 pending 0x2d8a650
Localization::String GameCore::Unit::Commands::HeroTransformUnit::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d8a650: push   r14
    0x2d8a652: push   rbx
    0x2d8a653: push   rax
    0x2d8a654: mov    rbx,rsi
    0x2d8a657: mov    r14,rdi
    0x2d8a65a: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d8a65f: mov    esi,DWORD PTR [rbx+0x24]
    0x2d8a662: mov    rdi,r14
    0x2d8a665: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8a66a: mov    rax,r14
    0x2d8a66d: add    rsp,0x8
    0x2d8a671: pop    rbx
    0x2d8a672: pop    r14
    0x2d8a674: ret
    0x2d8a675: mov    rbx,rax
    0x2d8a678: mov    rdi,r14
    0x2d8a67b: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8a680: mov    rdi,rbx
    0x2d8a683: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8a650";
}
// XP2 pending 0x2d8a690
GameCore::SharedParameters::InstanceRef GameCore::Unit::Commands::HeroTransformUnit::MakeParameters() const {
    /* XP2 assembly
    0x2d8a690: push   rbp
    0x2d8a691: push   r14
    0x2d8a693: push   rbx
    0x2d8a694: mov    rbx,rdi
    0x2d8a697: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8a69c: mov    r14d,eax
    0x2d8a69f: lea    rdx,[rip+0x208a72]        # 2f93118 <typeinfo name for GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x78>
    0x2d8a6a6: mov    edi,0x18
    0x2d8a6ab: mov    ecx,0xcb
    0x2d8a6b0: mov    r8d,0x33
    0x2d8a6b6: xor    r9d,r9d
    0x2d8a6b9: mov    esi,r14d
    0x2d8a6bc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8a6c1: mov    rbp,rax
    0x2d8a6c4: xorps  xmm0,xmm0
    0x2d8a6c7: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d8a6cb: mov    QWORD PTR [rbp+0x10],0x0
    0x2d8a6d3: mov    rdi,rbp
    0x2d8a6d6: call   1f8f9e0 <GameCore::SharedParameters::SingleLocation::SingleLocation()@plt>
    0x2d8a6db: xor    edx,edx
    0x2d8a6dd: mov    rdi,rbx
    0x2d8a6e0: mov    rsi,rbp
    0x2d8a6e3: call   1e7ad70 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::SharedParameters::SingleLocation>(GameCore::SharedParameters::SingleLocation*, std::__1::enable_if<is_convertible<GameCore::SharedParameters::SingleLocation*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d8a6e8: mov    rax,rbx
    0x2d8a6eb: pop    rbx
    0x2d8a6ec: pop    r14
    0x2d8a6ee: pop    rbp
    0x2d8a6ef: ret
    0x2d8a6f0: mov    rbx,rax
    0x2d8a6f3: lea    rdx,[rip+0x208a1e]        # 2f93118 <typeinfo name for GameCore::Unit::Commands::HeroRestoreUnitMoves::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x78>
    0x2d8a6fa: mov    ecx,0xcb
    0x2d8a6ff: mov    r8d,0x33
    0x2d8a705: xor    r9d,r9d
    0x2d8a708: mov    rdi,rbp
    0x2d8a70b: mov    esi,r14d
    0x2d8a70e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d8a713: mov    rdi,rbx
    0x2d8a716: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8a690";
}
// XP2 pending 0x2d8a720
bool GameCore::Unit::Commands::HeroTransformUnit::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d8a720: push   r14
    0x2d8a722: push   rbx
    0x2d8a723: sub    rsp,0x18
    0x2d8a727: mov    rbx,rsi
    0x2d8a72a: mov    r14,rdi
    0x2d8a72d: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8a732: mov    rcx,QWORD PTR [rax]
    0x2d8a735: mov    esi,0xa46efbb1
    0x2d8a73a: mov    rdi,rax
    0x2d8a73d: call   QWORD PTR [rcx+0x90]
    0x2d8a743: mov    DWORD PTR [rbx],eax
    0x2d8a745: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8a74a: mov    rcx,QWORD PTR [rax]
    0x2d8a74d: mov    rdi,rax
    0x2d8a750: mov    rsi,rbx
    0x2d8a753: call   QWORD PTR [rcx+0xa0]
    0x2d8a759: mov    rax,QWORD PTR [rbx+0x8]
    0x2d8a75d: mov    QWORD PTR [rsp+0x8],rax
    0x2d8a762: mov    rax,QWORD PTR [rbx+0x10]
    0x2d8a766: mov    QWORD PTR [rsp+0x10],rax
    0x2d8a76b: test   rax,rax
    0x2d8a76e: je     2d8a779
    0x2d8a770: lock add QWORD PTR [rax+0x8],0x1
    0x2d8a779: lea    rbx,[rsp+0x8]
    0x2d8a77e: mov    rdi,rbx
    0x2d8a781: call   1e615f0 <GameCore::Unit::Commands::HeroTransformUnit::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d8a786: lea    rdi,[rax+0xc]
    0x2d8a78a: mov    rsi,r14
    0x2d8a78d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d8a792: mov    rdi,rbx
    0x2d8a795: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8a79a: mov    al,0x1
    0x2d8a79c: add    rsp,0x18
    0x2d8a7a0: pop    rbx
    0x2d8a7a1: pop    r14
    0x2d8a7a3: ret
    */
    throw "TODO: reconstruct 0x2d8a720";
}
// XP2 pending 0x2d8a8e0
GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * GameCore::Unit::Commands::HeroTransformUnit::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d8a8e0: mov    rax,QWORD PTR [rdi]
    0x2d8a8e3: ret
    */
    throw "TODO: reconstruct 0x2d8a8e0";
}
// XP2 pending 0x2d8a8d0
const GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * GameCore::Unit::Commands::HeroTransformUnit::GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d8a8d0: mov    rax,QWORD PTR [rdi]
    0x2d8a8d3: ret
    */
    throw "TODO: reconstruct 0x2d8a8d0";
}
// XP2 pending 0x2d8a220
bool GameCore::Unit::Commands::HeroTransformUnit::PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot) {
    /* XP2 assembly
    0x2d8a220: push   rbp
    0x2d8a221: push   r15
    0x2d8a223: push   r14
    0x2d8a225: push   r13
    0x2d8a227: push   r12
    0x2d8a229: push   rbx
    0x2d8a22a: push   rax
    0x2d8a22b: mov    r12,rdx
    0x2d8a22e: mov    r15,rsi
    0x2d8a231: mov    r14,rdi
    0x2d8a234: mov    rdi,r12
    0x2d8a237: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x2d8a23c: test   eax,eax
    0x2d8a23e: je     2d8a38d
    0x2d8a244: mov    rdi,r15
    0x2d8a247: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8a24c: mov    edi,eax
    0x2d8a24e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d8a253: mov    rdi,rax
    0x2d8a256: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2d8a25b: mov    rbx,rax
    0x2d8a25e: mov    r13,rsp
    0x2d8a261: mov    rdi,r13
    0x2d8a264: mov    rsi,r12
    0x2d8a267: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d8a26c: mov    rdi,rbx
    0x2d8a26f: mov    rsi,r13
    0x2d8a272: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d8a277: test   al,al
    0x2d8a279: je     2d8a38d
    0x2d8a27f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d8a284: test   rax,rax
    0x2d8a287: je     2d8a38d
    0x2d8a28d: mov    rcx,QWORD PTR [rax]
    0x2d8a290: mov    rdi,rax
    0x2d8a293: call   QWORD PTR [rcx+0xc0]
    0x2d8a299: mov    rbx,rax
    0x2d8a29c: mov    rdi,r15
    0x2d8a29f: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2d8a2a4: mov    ebp,eax
    0x2d8a2a6: mov    r13,rsp
    0x2d8a2a9: mov    rdi,r13
    0x2d8a2ac: mov    rsi,r12
    0x2d8a2af: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d8a2b4: mov    rdi,rbx
    0x2d8a2b7: mov    rsi,r13
    0x2d8a2ba: mov    edx,ebp
    0x2d8a2bc: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2d8a2c1: mov    rbp,rax
    0x2d8a2c4: mov    rdi,rbp
    0x2d8a2c7: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d8a2cc: mov    rbx,rax
    0x2d8a2cf: mov    rdi,rbp
    0x2d8a2d2: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d8a2d7: mov    r12,rax
    0x2d8a2da: cmp    rbx,r12
    0x2d8a2dd: je     2d8a38d
    0x2d8a2e3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d8a2f0: mov    rdi,rbx
    0x2d8a2f3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d8a2f8: mov    ebp,eax
    0x2d8a2fa: mov    rdi,r15
    0x2d8a2fd: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d8a302: cmp    ebp,eax
    0x2d8a304: jne    2d8a380
    0x2d8a306: mov    rdi,rbx
    0x2d8a309: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d8a30e: mov    ebp,eax
    0x2d8a310: mov    rdi,r15
    0x2d8a313: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2d8a318: cmp    ebp,eax
    0x2d8a31a: je     2d8a380
    0x2d8a31c: mov    rdi,rbx
    0x2d8a31f: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2d8a324: mov    r13,rax
    0x2d8a327: test   r13,r13
    0x2d8a32a: je     2d8a380
    0x2d8a32c: mov    rdi,r13
    0x2d8a32f: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d8a334: mov    rdi,rax
    0x2d8a337: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2d8a33c: cmp    eax,DWORD PTR [r14+0x28]
    0x2d8a340: je     2d8a380
    0x2d8a342: mov    rdi,r13
    0x2d8a345: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d8a34a: test   al,al
    0x2d8a34c: je     2d8a380
    0x2d8a34e: mov    rdi,r13
    0x2d8a351: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2d8a356: cmp    eax,0x2
    0x2d8a359: jne    2d8a380
    0x2d8a35b: mov    rdi,r13
    0x2d8a35e: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2d8a363: test   rax,rax
    0x2d8a366: je     2d8a380
    0x2d8a368: mov    rdi,rax
    0x2d8a36b: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x2d8a370: cmp    eax,0x1
    0x2d8a373: jbe    2d8a3a0
    0x2d8a375: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d8a380: add    rbx,0x8
    0x2d8a384: cmp    r12,rbx
    0x2d8a387: jne    2d8a2f0
    0x2d8a38d: xor    ebx,ebx
    0x2d8a38f: mov    eax,ebx
    0x2d8a391: add    rsp,0x8
    0x2d8a395: pop    rbx
    0x2d8a396: pop    r12
    0x2d8a398: pop    r13
    0x2d8a39a: pop    r14
    0x2d8a39c: pop    r15
    0x2d8a39e: pop    rbp
    0x2d8a39f: ret
    0x2d8a3a0: mov    rdi,r13
    0x2d8a3a3: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x2d8a3a8: test   al,al
    0x2d8a3aa: jne    2d8a38d
    0x2d8a3ac: mov    rdi,r13
    0x2d8a3af: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d8a3b4: mov    bl,0x1
    0x2d8a3b6: test   rax,rax
    0x2d8a3b9: je     2d8a38f
    0x2d8a3bb: mov    rdi,rax
    0x2d8a3be: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x2d8a3c3: test   rax,rax
    0x2d8a3c6: je     2d8a38f
    0x2d8a3c8: mov    rdi,rax
    0x2d8a3cb: call   1f92d60 <GameCore::Definition::UnitPromotionClass::GetTypeHash() const@plt>
    0x2d8a3d0: cmp    eax,0xd3ca786
    0x2d8a3d5: je     2d8a38d
    0x2d8a3d7: jmp    2d8a38f
    */
    throw "TODO: reconstruct 0x2d8a220";
}
#endif // XP2 scaffold
