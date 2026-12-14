
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroDestroyDevelopment
// XP2 pending 0x2d85e70
GameCore::Unit::Commands::HeroDestroyDevelopment::~HeroDestroyDevelopment() {
    /* XP2 assembly
    0x2d85e70: push   rbx
    0x2d85e71: mov    rbx,rdi
    0x2d85e74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d85e79: mov    rdi,rbx
    0x2d85e7c: pop    rbx
    0x2d85e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d85e70";
}
// XP2 pending 0x2d85800
void GameCore::Unit::Commands::HeroDestroyDevelopment::Register() {
    /* XP2 assembly
    0x2d85800: push   r14
    0x2d85802: push   rbx
    0x2d85803: sub    rsp,0x68
    0x2d85807: xorps  xmm0,xmm0
    0x2d8580a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8580f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d85814: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d85819: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8581e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d85823: movaps XMMWORD PTR [rsp],xmm0
    0x2d85827: mov    QWORD PTR [rsp+0x60],0x0
    0x2d85830: mov    rdi,rsp
    0x2d85833: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d85838: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8583d: mov    rbx,rax
    0x2d85840: mov    rax,QWORD PTR [rbx]
    0x2d85843: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8584a: call   1ec5180 <GameCore::Unit::Commands::HeroDestroyDevelopment::Create()@plt>
    0x2d8584f: mov    rdi,rbx
    0x2d85852: mov    rsi,rax
    0x2d85855: call   r14
    0x2d85858: mov    rdi,rsp
    0x2d8585b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d85860: add    rsp,0x68
    0x2d85864: pop    rbx
    0x2d85865: pop    r14
    0x2d85867: ret
    0x2d85868: mov    rbx,rax
    0x2d8586b: mov    rdi,rsp
    0x2d8586e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d85873: mov    rdi,rbx
    0x2d85876: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85800";
}
// XP2 pending 0x2d85880
GameCore::Unit::Commands::HeroDestroyDevelopment * GameCore::Unit::Commands::HeroDestroyDevelopment::Create() {
    /* XP2 assembly
    0x2d85880: push   rbp
    0x2d85881: push   r14
    0x2d85883: push   rbx
    0x2d85884: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d85889: mov    ebp,eax
    0x2d8588b: lea    rdx,[rip+0x20ccb2]        # 2f92544 <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0x34>
    0x2d85892: mov    edi,0x28
    0x2d85897: mov    ecx,0x24
    0x2d8589c: mov    r8d,0x33
    0x2d858a2: xor    r9d,r9d
    0x2d858a5: mov    esi,ebp
    0x2d858a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d858ac: mov    rbx,rax
    0x2d858af: mov    rdi,rbx
    0x2d858b2: call   1e865f0 <GameCore::Unit::Commands::HeroDestroyDevelopment::HeroDestroyDevelopment()@plt>
    0x2d858b7: mov    rax,rbx
    0x2d858ba: pop    rbx
    0x2d858bb: pop    r14
    0x2d858bd: pop    rbp
    0x2d858be: ret
    0x2d858bf: mov    r14,rax
    0x2d858c2: lea    rdx,[rip+0x20cc7b]        # 2f92544 <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0x34>
    0x2d858c9: mov    ecx,0x24
    0x2d858ce: mov    r8d,0x33
    0x2d858d4: xor    r9d,r9d
    0x2d858d7: mov    rdi,rbx
    0x2d858da: mov    esi,ebp
    0x2d858dc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d858e1: mov    rdi,r14
    0x2d858e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85880";
}
// XP2 pending 0x2d858f0
GameCore::Unit::Commands::HeroDestroyDevelopment::HeroDestroyDevelopment() {
    /* XP2 assembly
    0x2d858f0: push   r14
    0x2d858f2: push   rbx
    0x2d858f3: push   rax
    0x2d858f4: mov    rbx,rdi
    0x2d858f7: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d858fc: mov    rax,QWORD PTR [rip+0xd89abd]        # 3b0f3c0 <vtable for GameCore::Unit::Commands::HeroDestroyDevelopment+0x12e80>
    0x2d85903: add    rax,0x10
    0x2d85907: mov    QWORD PTR [rbx],rax
    0x2d8590a: mov    DWORD PTR [rbx+0xc],0x55fbb654
    0x2d85911: mov    rdi,rbx
    0x2d85914: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d85919: add    rsp,0x8
    0x2d8591d: pop    rbx
    0x2d8591e: pop    r14
    0x2d85920: ret
    0x2d85921: mov    r14,rax
    0x2d85924: mov    rdi,rbx
    0x2d85927: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8592c: mov    rdi,r14
    0x2d8592f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d858f0";
}
// XP2 pending 0x2d85940
bool GameCore::Unit::Commands::HeroDestroyDevelopment::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d85940: push   rbp
    0x2d85941: push   r15
    0x2d85943: push   r14
    0x2d85945: push   r13
    0x2d85947: push   r12
    0x2d85949: push   rbx
    0x2d8594a: sub    rsp,0xa8
    0x2d85951: mov    rbx,r8
    0x2d85954: mov    r15d,ecx
    0x2d85957: mov    rbp,rsi
    0x2d8595a: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d8595f: test   al,al
    0x2d85961: je     2d85ac4
    0x2d85967: lea    rdi,[rsp+0x8]
    0x2d8596c: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d85971: mov    rdi,rbp
    0x2d85974: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d85979: mov    rdi,rsp
    0x2d8597c: mov    rsi,rax
    0x2d8597f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d85984: mov    rdi,rsp
    0x2d85987: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d8598c: test   al,al
    0x2d8598e: je     2d85ac8
    0x2d85994: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d85999: test   rax,rax
    0x2d8599c: je     2d85ac8
    0x2d859a2: mov    rcx,QWORD PTR [rax]
    0x2d859a5: mov    rsi,rsp
    0x2d859a8: mov    rdi,rax
    0x2d859ab: call   QWORD PTR [rcx+0x78]
    0x2d859ae: mov    r14,rax
    0x2d859b1: test   r14,r14
    0x2d859b4: je     2d85ac8
    0x2d859ba: mov    rdi,rbp
    0x2d859bd: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d859c2: mov    edi,eax
    0x2d859c4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d859c9: mov    rdi,rax
    0x2d859cc: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d859d1: mov    rbp,rax
    0x2d859d4: mov    rdi,r14
    0x2d859d7: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d859dc: mov    rdi,rbp
    0x2d859df: mov    esi,eax
    0x2d859e1: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d859e6: test   al,al
    0x2d859e8: je     2d85ae8
    0x2d859ee: mov    rdi,r14
    0x2d859f1: call   1e97590 <GameCore::Map::Plot::Instance::GetDistrictType() const@plt>
    0x2d859f6: cmp    eax,0xffffffff
    0x2d859f9: je     2d85b0a
    0x2d859ff: mov    rdi,rsp
    0x2d85a02: call   1e176a0 <GameCore::City::CManager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d85a07: mov    rbp,rax
    0x2d85a0a: test   rbp,rbp
    0x2d85a0d: je     2d85ac8
    0x2d85a13: mov    rdi,rbp
    0x2d85a16: call   1eb3f80 <GameCore::District::Instance::IsCityCenter() const@plt>
    0x2d85a1b: mov    r13b,0x1
    0x2d85a1e: test   al,al
    0x2d85a20: je     2d85a4f
    0x2d85a22: lea    rsi,[rip+0x20cbb7]        # 2f925e0 <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0xd0>
    0x2d85a29: lea    rdi,[rsp+0x28]
    0x2d85a2e: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d85a33: lea    rdi,[rsp+0x8]
    0x2d85a38: lea    rsi,[rsp+0x28]
    0x2d85a3d: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d85a42: lea    rdi,[rsp+0x28]
    0x2d85a47: call   1e2f960 <Localization::String::~String()@plt>
    0x2d85a4c: xor    r13d,r13d
    0x2d85a4f: mov    rdi,rbp
    0x2d85a52: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2d85a57: test   al,al
    0x2d85a59: je     2d85a88
    0x2d85a5b: lea    rsi,[rip+0x20cbaa]        # 2f9260c <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0xfc>
    0x2d85a62: lea    rdi,[rsp+0x28]
    0x2d85a67: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d85a6c: lea    rdi,[rsp+0x8]
    0x2d85a71: lea    rsi,[rsp+0x28]
    0x2d85a76: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d85a7b: lea    rdi,[rsp+0x28]
    0x2d85a80: call   1e2f960 <Localization::String::~String()@plt>
    0x2d85a85: xor    r13d,r13d
    0x2d85a88: mov    rax,QWORD PTR [r14]
    0x2d85a8b: mov    rdi,r14
    0x2d85a8e: call   QWORD PTR [rax+0x38]
    0x2d85a91: mov    rdi,rax
    0x2d85a94: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x2d85a99: cmp    eax,0xffffffff
    0x2d85a9c: je     2d85b37
    0x2d85aa2: lea    rsi,[rip+0x20cb92]        # 2f9263b <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0x12b>
    0x2d85aa9: lea    rdi,[rsp+0x28]
    0x2d85aae: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d85ab3: lea    rdi,[rsp+0x8]
    0x2d85ab8: lea    rsi,[rsp+0x28]
    0x2d85abd: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d85ac2: jmp    2d85b2a
    0x2d85ac4: xor    ebx,ebx
    0x2d85ac6: jmp    2d85ad4
    0x2d85ac8: xor    ebx,ebx
    0x2d85aca: lea    rdi,[rsp+0x8]
    0x2d85acf: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d85ad4: mov    eax,ebx
    0x2d85ad6: add    rsp,0xa8
    0x2d85add: pop    rbx
    0x2d85ade: pop    r12
    0x2d85ae0: pop    r13
    0x2d85ae2: pop    r14
    0x2d85ae4: pop    r15
    0x2d85ae6: pop    rbp
    0x2d85ae7: ret
    0x2d85ae8: lea    rsi,[rip+0x20c635]        # 2f92124 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0x94>
    0x2d85aef: lea    rdi,[rsp+0x28]
    0x2d85af4: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d85af9: lea    rdi,[rsp+0x8]
    0x2d85afe: lea    rsi,[rsp+0x28]
    0x2d85b03: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d85b08: jmp    2d85b2a
    0x2d85b0a: lea    rsi,[rip+0x20caa2]        # 2f925b3 <typeinfo name for GameCore::Unit::Commands::HeroCreateRandomResource+0xa3>
    0x2d85b11: lea    rdi,[rsp+0x28]
    0x2d85b16: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d85b1b: lea    rdi,[rsp+0x8]
    0x2d85b20: lea    rsi,[rsp+0x28]
    0x2d85b25: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d85b2a: lea    rdi,[rsp+0x28]
    0x2d85b2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2d85b34: xor    r13d,r13d
    0x2d85b37: test   rbx,rbx
    0x2d85b3a: je     2d85ba0
    0x2d85b3c: test   r13b,r13b
    0x2d85b3f: jne    2d85ba0
    0x2d85b41: lea    rdi,[rsp+0x8]
    0x2d85b46: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d85b4b: test   eax,eax
    0x2d85b4d: je     2d85ba0
    0x2d85b4f: lea    r14,[rsp+0x8]
    0x2d85b54: mov    rdi,r14
    0x2d85b57: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d85b5c: mov    rbp,rax
    0x2d85b5f: mov    rdi,r14
    0x2d85b62: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d85b67: mov    r14,rax
    0x2d85b6a: cmp    rbp,r14
    0x2d85b6d: je     2d85ba0
    0x2d85b6f: lea    r12,[rsp+0x28]
    0x2d85b74: mov    rdi,r12
    0x2d85b77: mov    rsi,rbp
    0x2d85b7a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d85b7f: mov    esi,0x87150719
    0x2d85b84: mov    rdi,rbx
    0x2d85b87: mov    rdx,r12
    0x2d85b8a: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d85b8f: mov    rdi,r12
    0x2d85b92: call   1e2f960 <Localization::String::~String()@plt>
    0x2d85b97: sub    rbp,0xffffffffffffff80
    0x2d85b9b: cmp    r14,rbp
    0x2d85b9e: jne    2d85b74
    0x2d85ba0: test   r13b,r13b
    0x2d85ba3: setne  bl
    0x2d85ba6: or     bl,r15b
    0x2d85ba9: jmp    2d85aca
    0x2d85bae: jmp    2d85bce
    0x2d85bb0: jmp    2d85bdd
    0x2d85bb2: jmp    2d85bce
    0x2d85bb4: jmp    2d85bdd
    0x2d85bb6: jmp    2d85bce
    0x2d85bb8: jmp    2d85bdd
    0x2d85bba: jmp    2d85bce
    0x2d85bbc: jmp    2d85bdd
    0x2d85bbe: jmp    2d85bce
    0x2d85bc0: jmp    2d85bdd
    0x2d85bc2: jmp    2d85bdd
    0x2d85bc4: jmp    2d85bdd
    0x2d85bc6: jmp    2d85bdd
    0x2d85bc8: jmp    2d85bdd
    0x2d85bca: jmp    2d85bdd
    0x2d85bcc: jmp    2d85bdd
    0x2d85bce: mov    rbx,rax
    0x2d85bd1: lea    rdi,[rsp+0x28]
    0x2d85bd6: call   1e2f960 <Localization::String::~String()@plt>
    0x2d85bdb: jmp    2d85be0
    0x2d85bdd: mov    rbx,rax
    0x2d85be0: lea    rdi,[rsp+0x8]
    0x2d85be5: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d85bea: mov    rdi,rbx
    0x2d85bed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85940";
}
// XP2 pending 0x2d85c00
void GameCore::Unit::Commands::HeroDestroyDevelopment::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d85c00: push   rbp
    0x2d85c01: push   r15
    0x2d85c03: push   r14
    0x2d85c05: push   r13
    0x2d85c07: push   r12
    0x2d85c09: push   rbx
    0x2d85c0a: sub    rsp,0x48
    0x2d85c0e: mov    r12,rdx
    0x2d85c11: mov    r15,rsi
    0x2d85c14: mov    rbx,rdi
    0x2d85c17: test   r15,r15
    0x2d85c1a: je     2d85df9
    0x2d85c20: mov    rdi,r15
    0x2d85c23: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d85c28: lea    rbp,[rsp+0x40]
    0x2d85c2d: mov    rdi,rbp
    0x2d85c30: mov    rsi,rax
    0x2d85c33: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d85c38: mov    rdi,rbp
    0x2d85c3b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d85c40: test   al,al
    0x2d85c42: je     2d85df9
    0x2d85c48: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d85c4d: test   rax,rax
    0x2d85c50: je     2d85df9
    0x2d85c56: mov    rcx,QWORD PTR [rax]
    0x2d85c59: lea    rsi,[rsp+0x40]
    0x2d85c5e: mov    rdi,rax
    0x2d85c61: call   QWORD PTR [rcx+0x78]
    0x2d85c64: mov    rbp,rax
    0x2d85c67: test   rbp,rbp
    0x2d85c6a: je     2d85df9
    0x2d85c70: mov    rax,QWORD PTR [rbp+0x0]
    0x2d85c74: mov    rdi,rbp
    0x2d85c77: call   QWORD PTR [rax+0x38]
    0x2d85c7a: mov    r14,rsp
    0x2d85c7d: mov    rdi,r14
    0x2d85c80: mov    rsi,rax
    0x2d85c83: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d85c88: mov    rdi,r14
    0x2d85c8b: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d85c90: mov    r13,rax
    0x2d85c93: test   r13,r13
    0x2d85c96: je     2d85df9
    0x2d85c9c: mov    r14,rsp
    0x2d85c9f: mov    rdi,r14
    0x2d85ca2: mov    rsi,rbp
    0x2d85ca5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d85caa: mov    rdi,r14
    0x2d85cad: call   1f68720 <GameCore::City::CManager::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d85cb2: mov    r14,rax
    0x2d85cb5: test   r14,r14
    0x2d85cb8: je     2d85df9
    0x2d85cbe: mov    QWORD PTR [rsp+0x18],rbx
    0x2d85cc3: mov    QWORD PTR [rsp+0x20],r12
    0x2d85cc8: mov    rdi,rsp
    0x2d85ccb: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2d85cd0: mov    rdi,r13
    0x2d85cd3: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d85cd8: mov    r12,rax
    0x2d85cdb: mov    rdi,rbp
    0x2d85cde: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d85ce3: mov    rdx,rsp
    0x2d85ce6: mov    rdi,r12
    0x2d85ce9: mov    esi,eax
    0x2d85ceb: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2d85cf0: mov    rbx,r14
    0x2d85cf3: mov    r14,rsp
    0x2d85cf6: mov    rdi,r14
    0x2d85cf9: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2d85cfe: mov    rbp,rax
    0x2d85d01: mov    rdi,r14
    0x2d85d04: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2d85d09: mov    r12,rax
    0x2d85d0c: cmp    rbp,r12
    0x2d85d0f: je     2d85d40
    0x2d85d11: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d85d20: mov    r14d,DWORD PTR [rbp+0x0]
    0x2d85d24: mov    rdi,r13
    0x2d85d27: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d85d2c: mov    rdi,rax
    0x2d85d2f: mov    esi,r14d
    0x2d85d32: call   1fb9538 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d85d37: add    rbp,0x4
    0x2d85d3b: cmp    r12,rbp
    0x2d85d3e: jne    2d85d20
    0x2d85d40: mov    rdi,r13
    0x2d85d43: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2d85d48: mov    r13,rax
    0x2d85d4b: mov    rdi,rbx
    0x2d85d4e: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2d85d53: mov    ebp,eax
    0x2d85d55: mov    rdi,rbx
    0x2d85d58: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2d85d5d: lea    rdi,[rsp+0x38]
    0x2d85d62: mov    rsi,rax
    0x2d85d65: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d85d6a: mov    rdi,r15
    0x2d85d6d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d85d72: lea    rdx,[rsp+0x38]
    0x2d85d77: mov    ecx,0x1
    0x2d85d7c: mov    r9d,0xffffffff
    0x2d85d82: mov    rdi,r13
    0x2d85d85: mov    esi,ebp
    0x2d85d87: mov    r8d,eax
    0x2d85d8a: call   1e302b0 <GameCore::City::Districts::SetPillaged(GameCore::DistrictTypes, GameCore::PlotCoord, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2d85d8f: lea    rdi,[rsp+0x30]
    0x2d85d94: mov    esi,0x4d091d3d
    0x2d85d99: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d85d9e: lea    rdi,[rsp+0x28]
    0x2d85da3: mov    rsi,r15
    0x2d85da6: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d85dab: mov    rdi,r15
    0x2d85dae: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d85db3: mov    r14,rax
    0x2d85db6: mov    rdi,r15
    0x2d85db9: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d85dbe: mov    ebp,eax
    0x2d85dc0: mov    rdi,r15
    0x2d85dc3: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d85dc8: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d85dcd: lea    rsi,[rsp+0x28]
    0x2d85dd2: mov    rdx,r14
    0x2d85dd5: mov    ecx,ebp
    0x2d85dd7: mov    r8d,eax
    0x2d85dda: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d85ddf: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d85de4: mov    rsi,r15
    0x2d85de7: mov    rdx,QWORD PTR [rsp+0x20]
    0x2d85dec: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d85df1: mov    rdi,rsp
    0x2d85df4: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d85df9: add    rsp,0x48
    0x2d85dfd: pop    rbx
    0x2d85dfe: pop    r12
    0x2d85e00: pop    r13
    0x2d85e02: pop    r14
    0x2d85e04: pop    r15
    0x2d85e06: pop    rbp
    0x2d85e07: ret
    0x2d85e08: jmp    2d85e0c
    0x2d85e0a: jmp    2d85e0c
    0x2d85e0c: mov    rbx,rax
    0x2d85e0f: mov    rdi,rsp
    0x2d85e12: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d85e17: mov    rdi,rbx
    0x2d85e1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85c00";
}
// XP2 pending 0x2d85e20
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroDestroyDevelopment::MakeRequest() {
    /* XP2 assembly
    0x2d85e20: push   r14
    0x2d85e22: push   rbx
    0x2d85e23: push   rax
    0x2d85e24: mov    rbx,rdi
    0x2d85e27: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d85e2c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d85e31: mov    rcx,QWORD PTR [rax]
    0x2d85e34: mov    esi,0x55fbb654
    0x2d85e39: mov    rdi,rax
    0x2d85e3c: call   QWORD PTR [rcx+0x90]
    0x2d85e42: mov    DWORD PTR [rbx],eax
    0x2d85e44: mov    rax,rbx
    0x2d85e47: add    rsp,0x8
    0x2d85e4b: pop    rbx
    0x2d85e4c: pop    r14
    0x2d85e4e: ret
    0x2d85e4f: mov    r14,rax
    0x2d85e52: mov    rdi,rbx
    0x2d85e55: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d85e5a: mov    rdi,r14
    0x2d85e5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85e20";
}
#endif // XP2 scaffold
