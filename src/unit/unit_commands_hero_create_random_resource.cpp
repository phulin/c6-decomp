
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroCreateRandomResource
// XP2 pending 0x2d853a0
GameCore::Unit::Commands::HeroCreateRandomResource::~HeroCreateRandomResource() {
    /* XP2 assembly
    0x2d853a0: push   rbx
    0x2d853a1: mov    rbx,rdi
    0x2d853a4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d853a9: mov    rdi,rbx
    0x2d853ac: pop    rbx
    0x2d853ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d853a0";
}
// XP2 pending 0x2d84b60
void GameCore::Unit::Commands::HeroCreateRandomResource::Register() {
    /* XP2 assembly
    0x2d84b60: push   r14
    0x2d84b62: push   rbx
    0x2d84b63: sub    rsp,0x68
    0x2d84b67: xorps  xmm0,xmm0
    0x2d84b6a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d84b6f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d84b74: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d84b79: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d84b7e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d84b83: movaps XMMWORD PTR [rsp],xmm0
    0x2d84b87: mov    QWORD PTR [rsp+0x60],0x0
    0x2d84b90: mov    rdi,rsp
    0x2d84b93: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d84b98: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d84b9d: mov    rbx,rax
    0x2d84ba0: mov    rax,QWORD PTR [rbx]
    0x2d84ba3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d84baa: call   1ed7920 <GameCore::Unit::Commands::HeroCreateRandomResource::Create()@plt>
    0x2d84baf: mov    rdi,rbx
    0x2d84bb2: mov    rsi,rax
    0x2d84bb5: call   r14
    0x2d84bb8: mov    rdi,rsp
    0x2d84bbb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d84bc0: add    rsp,0x68
    0x2d84bc4: pop    rbx
    0x2d84bc5: pop    r14
    0x2d84bc7: ret
    0x2d84bc8: mov    rbx,rax
    0x2d84bcb: mov    rdi,rsp
    0x2d84bce: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d84bd3: mov    rdi,rbx
    0x2d84bd6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84b60";
}
// XP2 pending 0x2d84be0
GameCore::Unit::Commands::HeroCreateRandomResource * GameCore::Unit::Commands::HeroCreateRandomResource::Create() {
    /* XP2 assembly
    0x2d84be0: push   rbp
    0x2d84be1: push   r14
    0x2d84be3: push   rbx
    0x2d84be4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d84be9: mov    ebp,eax
    0x2d84beb: lea    rdx,[rip+0x20d77e]        # 2f92370 <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0x30>
    0x2d84bf2: mov    edi,0x28
    0x2d84bf7: mov    ecx,0x22
    0x2d84bfc: mov    r8d,0x33
    0x2d84c02: xor    r9d,r9d
    0x2d84c05: mov    esi,ebp
    0x2d84c07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d84c0c: mov    rbx,rax
    0x2d84c0f: mov    rdi,rbx
    0x2d84c12: call   1ef54c0 <GameCore::Unit::Commands::HeroCreateRandomResource::HeroCreateRandomResource()@plt>
    0x2d84c17: mov    rax,rbx
    0x2d84c1a: pop    rbx
    0x2d84c1b: pop    r14
    0x2d84c1d: pop    rbp
    0x2d84c1e: ret
    0x2d84c1f: mov    r14,rax
    0x2d84c22: lea    rdx,[rip+0x20d747]        # 2f92370 <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0x30>
    0x2d84c29: mov    ecx,0x22
    0x2d84c2e: mov    r8d,0x33
    0x2d84c34: xor    r9d,r9d
    0x2d84c37: mov    rdi,rbx
    0x2d84c3a: mov    esi,ebp
    0x2d84c3c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d84c41: mov    rdi,r14
    0x2d84c44: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84be0";
}
// XP2 pending 0x2d84c50
GameCore::Unit::Commands::HeroCreateRandomResource::HeroCreateRandomResource() {
    /* XP2 assembly
    0x2d84c50: push   r14
    0x2d84c52: push   rbx
    0x2d84c53: push   rax
    0x2d84c54: mov    rbx,rdi
    0x2d84c57: call   1e2d9d0 <GameCore::Unit::Commands::HeroBaseHandler::HeroBaseHandler()@plt>
    0x2d84c5c: mov    rax,QWORD PTR [rip+0xd82405]        # 3b07068 <vtable for GameCore::Unit::Commands::HeroCreateRandomResource+0xabb8>
    0x2d84c63: add    rax,0x10
    0x2d84c67: mov    QWORD PTR [rbx],rax
    0x2d84c6a: mov    DWORD PTR [rbx+0xc],0xdfda903b
    0x2d84c71: mov    rdi,rbx
    0x2d84c74: call   1e91630 <GameCore::Unit::Commands::HeroBaseHandler::Initialize()@plt>
    0x2d84c79: add    rsp,0x8
    0x2d84c7d: pop    rbx
    0x2d84c7e: pop    r14
    0x2d84c80: ret
    0x2d84c81: mov    r14,rax
    0x2d84c84: mov    rdi,rbx
    0x2d84c87: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d84c8c: mov    rdi,r14
    0x2d84c8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84c50";
}
// XP2 pending 0x2d84ca0
bool GameCore::Unit::Commands::HeroCreateRandomResource::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d84ca0: push   rbp
    0x2d84ca1: push   r15
    0x2d84ca3: push   r14
    0x2d84ca5: push   r12
    0x2d84ca7: push   rbx
    0x2d84ca8: sub    rsp,0xb0
    0x2d84caf: mov    r14,r8
    0x2d84cb2: mov    ebp,ecx
    0x2d84cb4: mov    rbx,rsi
    0x2d84cb7: call   1ed46e0 <GameCore::Unit::Commands::HeroBaseHandler::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)@plt>
    0x2d84cbc: test   al,al
    0x2d84cbe: je     2d84d3f
    0x2d84cc0: lea    rdi,[rsp+0x10]
    0x2d84cc5: call   1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    0x2d84cca: mov    rdi,rbx
    0x2d84ccd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d84cd2: lea    rdi,[rsp+0x8]
    0x2d84cd7: mov    rsi,rax
    0x2d84cda: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d84cdf: lea    rdi,[rsp+0x8]
    0x2d84ce4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d84ce9: test   al,al
    0x2d84ceb: je     2d84d43
    0x2d84ced: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d84cf2: test   rax,rax
    0x2d84cf5: je     2d84d43
    0x2d84cf7: mov    rcx,QWORD PTR [rax]
    0x2d84cfa: lea    rsi,[rsp+0x8]
    0x2d84cff: mov    rdi,rax
    0x2d84d02: call   QWORD PTR [rcx+0x78]
    0x2d84d05: mov    r15,rax
    0x2d84d08: test   r15,r15
    0x2d84d0b: je     2d84d43
    0x2d84d0d: mov    rdi,r15
    0x2d84d10: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d84d15: cmp    eax,0xffffffff
    0x2d84d18: je     2d84d61
    0x2d84d1a: lea    rsi,[rip+0x20d6c0]        # 2f923e1 <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0xa1>
    0x2d84d21: lea    rdi,[rsp+0x30]
    0x2d84d26: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d84d2b: lea    rdi,[rsp+0x10]
    0x2d84d30: lea    rsi,[rsp+0x30]
    0x2d84d35: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d84d3a: jmp    2d84e2f
    0x2d84d3f: xor    ebp,ebp
    0x2d84d41: jmp    2d84d4f
    0x2d84d43: xor    ebp,ebp
    0x2d84d45: lea    rdi,[rsp+0x10]
    0x2d84d4a: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d84d4f: mov    eax,ebp
    0x2d84d51: add    rsp,0xb0
    0x2d84d58: pop    rbx
    0x2d84d59: pop    r12
    0x2d84d5b: pop    r14
    0x2d84d5d: pop    r15
    0x2d84d5f: pop    rbp
    0x2d84d60: ret
    0x2d84d61: mov    rdi,r15
    0x2d84d64: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d84d69: cmp    eax,0xffffffff
    0x2d84d6c: je     2d84d93
    0x2d84d6e: lea    rsi,[rip+0x20d694]        # 2f92409 <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0xc9>
    0x2d84d75: lea    rdi,[rsp+0x30]
    0x2d84d7a: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d84d7f: lea    rdi,[rsp+0x10]
    0x2d84d84: lea    rsi,[rsp+0x30]
    0x2d84d89: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d84d8e: jmp    2d84e2f
    0x2d84d93: mov    rdi,r15
    0x2d84d96: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d84d9b: cmp    eax,0xffffffff
    0x2d84d9e: je     2d84dc2
    0x2d84da0: lea    rsi,[rip+0x20d68b]        # 2f92432 <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0xf2>
    0x2d84da7: lea    rdi,[rsp+0x30]
    0x2d84dac: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d84db1: lea    rdi,[rsp+0x10]
    0x2d84db6: lea    rsi,[rsp+0x30]
    0x2d84dbb: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d84dc0: jmp    2d84e2f
    0x2d84dc2: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d84dc7: mov    r12,rax
    0x2d84dca: mov    rdi,r12
    0x2d84dcd: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x2d84dd2: mov    rbx,rax
    0x2d84dd5: mov    rdi,r12
    0x2d84dd8: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x2d84ddd: mov    r12,rax
    0x2d84de0: cmp    rbx,r12
    0x2d84de3: je     2d84e0f
    0x2d84de5: add    rbx,0x8
    0x2d84de9: mov    rdi,QWORD PTR [rbx-0x8]
    0x2d84ded: mov    rsi,r15
    0x2d84df0: call   1f04640 <GameCore::Unit::Commands::HeroCreateRandomResource::ResourceIsValidAtTarget(GameCore::Definition::Resource const*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d84df5: cmp    r12,rbx
    0x2d84df8: sete   cl
    0x2d84dfb: or     cl,al
    0x2d84dfd: add    rbx,0x8
    0x2d84e01: test   cl,cl
    0x2d84e03: je     2d84de9
    0x2d84e05: mov    cl,0x1
    0x2d84e07: test   al,al
    0x2d84e09: jne    2d84eae
    0x2d84e0f: lea    rsi,[rip+0x20d648]        # 2f9245e <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0x11e>
    0x2d84e16: lea    rdi,[rsp+0x30]
    0x2d84e1b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d84e20: lea    rdi,[rsp+0x10]
    0x2d84e25: lea    rsi,[rsp+0x30]
    0x2d84e2a: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x2d84e2f: lea    rdi,[rsp+0x30]
    0x2d84e34: call   1e2f960 <Localization::String::~String()@plt>
    0x2d84e39: test   r14,r14
    0x2d84e3c: je     2d84eac
    0x2d84e3e: lea    rdi,[rsp+0x10]
    0x2d84e43: call   1e32370 <eastl::vector<Localization::String, eastl::allocator>::size() const@plt>
    0x2d84e48: test   eax,eax
    0x2d84e4a: je     2d84eac
    0x2d84e4c: lea    r15,[rsp+0x10]
    0x2d84e51: mov    rdi,r15
    0x2d84e54: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x2d84e59: mov    rbx,rax
    0x2d84e5c: mov    rdi,r15
    0x2d84e5f: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x2d84e64: mov    r15,rax
    0x2d84e67: cmp    rbx,r15
    0x2d84e6a: je     2d84eac
    0x2d84e6c: lea    r12,[rsp+0x30]
    0x2d84e71: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d84e80: mov    rdi,r12
    0x2d84e83: mov    rsi,rbx
    0x2d84e86: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2d84e8b: mov    esi,0x87150719
    0x2d84e90: mov    rdi,r14
    0x2d84e93: mov    rdx,r12
    0x2d84e96: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d84e9b: mov    rdi,r12
    0x2d84e9e: call   1e2f960 <Localization::String::~String()@plt>
    0x2d84ea3: sub    rbx,0xffffffffffffff80
    0x2d84ea7: cmp    r15,rbx
    0x2d84eaa: jne    2d84e80
    0x2d84eac: xor    ecx,ecx
    0x2d84eae: or     bpl,cl
    0x2d84eb1: jmp    2d84d45
    0x2d84eb6: jmp    2d84ed2
    0x2d84eb8: jmp    2d84ee1
    0x2d84eba: jmp    2d84ee1
    0x2d84ebc: jmp    2d84ed2
    0x2d84ebe: jmp    2d84ee1
    0x2d84ec0: jmp    2d84ed2
    0x2d84ec2: jmp    2d84ee1
    0x2d84ec4: jmp    2d84ed2
    0x2d84ec6: jmp    2d84ee1
    0x2d84ec8: jmp    2d84ee1
    0x2d84eca: jmp    2d84ee1
    0x2d84ecc: jmp    2d84ee1
    0x2d84ece: jmp    2d84ee1
    0x2d84ed0: jmp    2d84ee1
    0x2d84ed2: mov    rbx,rax
    0x2d84ed5: lea    rdi,[rsp+0x30]
    0x2d84eda: call   1e2f960 <Localization::String::~String()@plt>
    0x2d84edf: jmp    2d84ee4
    0x2d84ee1: mov    rbx,rax
    0x2d84ee4: lea    rdi,[rsp+0x10]
    0x2d84ee9: call   1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    0x2d84eee: mov    rdi,rbx
    0x2d84ef1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84ca0";
}
// XP2 pending 0x2d84f80
void GameCore::Unit::Commands::HeroCreateRandomResource::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d84f80: push   rbp
    0x2d84f81: push   r15
    0x2d84f83: push   r14
    0x2d84f85: push   r13
    0x2d84f87: push   r12
    0x2d84f89: push   rbx
    0x2d84f8a: sub    rsp,0x88
    0x2d84f91: mov    r14,rdx
    0x2d84f94: mov    rbp,rsi
    0x2d84f97: mov    r15,rdi
    0x2d84f9a: test   rbp,rbp
    0x2d84f9d: je     2d85209
    0x2d84fa3: mov    rdi,rbp
    0x2d84fa6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d84fab: lea    rbx,[rsp+0x10]
    0x2d84fb0: mov    rdi,rbx
    0x2d84fb3: mov    rsi,rax
    0x2d84fb6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d84fbb: mov    rdi,rbx
    0x2d84fbe: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d84fc3: test   al,al
    0x2d84fc5: je     2d85209
    0x2d84fcb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d84fd0: mov    r12,rax
    0x2d84fd3: test   r12,r12
    0x2d84fd6: je     2d85209
    0x2d84fdc: mov    rax,QWORD PTR [r12]
    0x2d84fe0: lea    rsi,[rsp+0x10]
    0x2d84fe5: mov    rdi,r12
    0x2d84fe8: call   QWORD PTR [rax+0x78]
    0x2d84feb: mov    r13,rax
    0x2d84fee: test   r13,r13
    0x2d84ff1: je     2d85209
    0x2d84ff7: mov    QWORD PTR [rsp+0x18],r15
    0x2d84ffc: mov    QWORD PTR [rsp+0x28],rbp
    0x2d85001: mov    QWORD PTR [rsp+0x20],r14
    0x2d85006: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x2d8500b: mov    rdi,rax
    0x2d8500e: call   1f0a100 <GameCore::Game::Economic::Manager::IsActive() const@plt>
    0x2d85013: mov    BYTE PTR [rsp+0x7],al
    0x2d85017: lea    rdi,[rsp+0x58]
    0x2d8501c: call   1e305b0 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedVector()@plt>
    0x2d85021: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2d85026: mov    rbp,rax
    0x2d85029: mov    rdi,rbp
    0x2d8502c: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x2d85031: mov    r14,rax
    0x2d85034: mov    rdi,rbp
    0x2d85037: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x2d8503c: mov    r15,rax
    0x2d8503f: cmp    r14,r15
    0x2d85042: je     2d850d9
    0x2d85048: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d85050: mov    rbp,QWORD PTR [r14]
    0x2d85053: cmp    BYTE PTR [rsp+0x7],0x0
    0x2d85058: je     2d85078
    0x2d8505a: mov    rax,QWORD PTR [r12]
    0x2d8505e: mov    rbx,QWORD PTR [rax+0x130]
    0x2d85065: mov    rdi,rbp
    0x2d85068: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x2d8506d: mov    rdi,r12
    0x2d85070: mov    esi,eax
    0x2d85072: call   rbx
    0x2d85074: test   eax,eax
    0x2d85076: jle    2d850cc
    0x2d85078: mov    rdi,rbp
    0x2d8507b: mov    rsi,r13
    0x2d8507e: call   1f04640 <GameCore::Unit::Commands::HeroCreateRandomResource::ResourceIsValidAtTarget(GameCore::Definition::Resource const*, GameCore::Map::Plot::Instance const*)@plt>
    0x2d85083: test   al,al
    0x2d85085: je     2d850cc
    0x2d85087: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d8508c: mov    esi,0x14
    0x2d85091: mov    rdi,rax
    0x2d85094: lea    rdx,[rip+0x20d3f3]        # 2f9248e <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0x14e>
    0x2d8509b: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2d850a0: mov    rbx,r13
    0x2d850a3: movzx  r13d,ax
    0x2d850a7: add    r13d,0x5a
    0x2d850ab: mov    rdi,rbp
    0x2d850ae: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x2d850b3: mov    DWORD PTR [rsp+0x40],eax
    0x2d850b7: lea    rdi,[rsp+0x58]
    0x2d850bc: lea    rsi,[rsp+0x40]
    0x2d850c1: mov    edx,r13d
    0x2d850c4: call   1ebc850 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::push_back(GameCore::ResourceTypes const&, int)@plt>
    0x2d850c9: mov    r13,rbx
    0x2d850cc: add    r14,0x8
    0x2d850d0: cmp    r15,r14
    0x2d850d3: jne    2d85050
    0x2d850d9: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x2d850de: mov    rdx,QWORD PTR [rip+0xd97563]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2d850e5: lea    rdi,[rsp+0x40]
    0x2d850ea: xor    ecx,ecx
    0x2d850ec: mov    rsi,rax
    0x2d850ef: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2d850f4: mov    r15,QWORD PTR [rsp+0x28]
    0x2d850f9: lea    rdx,[rip+0x20d3c7]        # 2f924c7 <typeinfo name for GameCore::Unit::Commands::HeroCompleteDistrict+0x187>
    0x2d85100: lea    rdi,[rsp+0x58]
    0x2d85105: lea    rsi,[rsp+0x40]
    0x2d8510a: call   1f35980 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2d8510f: mov    ebp,eax
    0x2d85111: cmp    ebp,0xffffffff
    0x2d85114: je     2d851ff
    0x2d8511a: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2d8511f: mov    rbx,rax
    0x2d85122: mov    rax,QWORD PTR [rbx]
    0x2d85125: lea    rsi,[rsp+0x10]
    0x2d8512a: mov    rdi,rbx
    0x2d8512d: call   QWORD PTR [rax+0x70]
    0x2d85130: mov    r14,rax
    0x2d85133: mov    rdi,rbx
    0x2d85136: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2d8513b: mov    ecx,0x1
    0x2d85140: mov    rdi,rax
    0x2d85143: mov    rsi,r14
    0x2d85146: mov    edx,ebp
    0x2d85148: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2d8514d: lea    rdi,[rsp+0x38]
    0x2d85152: mov    esi,0x869c969e
    0x2d85157: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d8515c: lea    rdi,[rsp+0x8]
    0x2d85161: mov    rsi,r15
    0x2d85164: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d85169: mov    rdi,r15
    0x2d8516c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d85171: mov    rbp,rax
    0x2d85174: mov    rdi,r14
    0x2d85177: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2d8517c: mov    ebx,eax
    0x2d8517e: mov    rdi,r14
    0x2d85181: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2d85186: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d8518b: lea    rsi,[rsp+0x8]
    0x2d85190: mov    rdx,rbp
    0x2d85193: mov    ecx,ebx
    0x2d85195: mov    r8d,eax
    0x2d85198: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d8519d: lea    rdi,[rsp+0x30]
    0x2d851a2: mov    esi,0x81748a58
    0x2d851a7: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d851ac: lea    rdi,[rsp+0x8]
    0x2d851b1: mov    rsi,r15
    0x2d851b4: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d851b9: mov    rdi,r15
    0x2d851bc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d851c1: mov    rbx,rax
    0x2d851c4: mov    rdi,r15
    0x2d851c7: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d851cc: mov    ebp,eax
    0x2d851ce: mov    rdi,r15
    0x2d851d1: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d851d6: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d851db: lea    rsi,[rsp+0x8]
    0x2d851e0: mov    rdx,rbx
    0x2d851e3: mov    ecx,ebp
    0x2d851e5: mov    r8d,eax
    0x2d851e8: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d851ed: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d851f2: mov    rsi,r15
    0x2d851f5: mov    rdx,QWORD PTR [rsp+0x20]
    0x2d851fa: call   1f4e3d0 <GameCore::Unit::Commands::HeroBaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d851ff: lea    rdi,[rsp+0x58]
    0x2d85204: call   1ea67a0 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::~WeightedVector()@plt>
    0x2d85209: add    rsp,0x88
    0x2d85210: pop    rbx
    0x2d85211: pop    r12
    0x2d85213: pop    r13
    0x2d85215: pop    r14
    0x2d85217: pop    r15
    0x2d85219: pop    rbp
    0x2d8521a: ret
    0x2d8521b: jmp    2d8522b
    0x2d8521d: jmp    2d8522b
    0x2d8521f: jmp    2d8522b
    0x2d85221: jmp    2d8522b
    0x2d85223: jmp    2d8522b
    0x2d85225: jmp    2d8522b
    0x2d85227: jmp    2d8522b
    0x2d85229: jmp    2d8522b
    0x2d8522b: mov    rbx,rax
    0x2d8522e: lea    rdi,[rsp+0x58]
    0x2d85233: call   1ea67a0 <GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::~WeightedVector()@plt>
    0x2d85238: mov    rdi,rbx
    0x2d8523b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d84f80";
}
// XP2 pending 0x2d85240
GameCore::Unit::Commands::Request GameCore::Unit::Commands::HeroCreateRandomResource::MakeRequest() {
    /* XP2 assembly
    0x2d85240: push   r14
    0x2d85242: push   rbx
    0x2d85243: push   rax
    0x2d85244: mov    rbx,rdi
    0x2d85247: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d8524c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d85251: mov    rcx,QWORD PTR [rax]
    0x2d85254: mov    esi,0xdfda903b
    0x2d85259: mov    rdi,rax
    0x2d8525c: call   QWORD PTR [rcx+0x90]
    0x2d85262: mov    DWORD PTR [rbx],eax
    0x2d85264: mov    rax,rbx
    0x2d85267: add    rsp,0x8
    0x2d8526b: pop    rbx
    0x2d8526c: pop    r14
    0x2d8526e: ret
    0x2d8526f: mov    r14,rax
    0x2d85272: mov    rdi,rbx
    0x2d85275: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8527a: mov    rdi,r14
    0x2d8527d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d85240";
}
// XP2 pending 0x2d84f00
bool GameCore::Unit::Commands::HeroCreateRandomResource::ResourceIsValidAtTarget(const GameCore::Definition::Resource * pkResourceInfo, const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d84f00: push   r15
    0x2d84f02: push   r14
    0x2d84f04: push   rbx
    0x2d84f05: mov    r14,rsi
    0x2d84f08: mov    rbx,rdi
    0x2d84f0b: test   rbx,rbx
    0x2d84f0e: je     2d84f77
    0x2d84f10: mov    rdi,rbx
    0x2d84f13: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x2d84f18: cmp    eax,0xa3fcd07b
    0x2d84f1d: je     2d84f2e
    0x2d84f1f: mov    rdi,rbx
    0x2d84f22: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x2d84f27: cmp    eax,0xa9f06a65
    0x2d84f2c: jne    2d84f77
    0x2d84f2e: mov    rdi,rbx
    0x2d84f31: call   1f67b40 <GameCore::Definition::Resource::GetFrequency() const@plt>
    0x2d84f36: test   eax,eax
    0x2d84f38: jg     2d84f46
    0x2d84f3a: mov    rdi,rbx
    0x2d84f3d: call   1f6b330 <GameCore::Definition::Resource::GetSeaFrequency() const@plt>
    0x2d84f42: test   eax,eax
    0x2d84f44: jle    2d84f77
    0x2d84f46: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d84f4b: test   rax,rax
    0x2d84f4e: je     2d84f77
    0x2d84f50: mov    rdi,rax
    0x2d84f53: call   1e60920 <GameCore::Map::Instance::GetResourceBuilder() const@plt>
    0x2d84f58: mov    r15,rax
    0x2d84f5b: mov    rdi,rbx
    0x2d84f5e: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x2d84f63: xor    ecx,ecx
    0x2d84f65: mov    rdi,r15
    0x2d84f68: mov    rsi,r14
    0x2d84f6b: mov    edx,eax
    0x2d84f6d: pop    rbx
    0x2d84f6e: pop    r14
    0x2d84f70: pop    r15
    0x2d84f72: jmp    1f87900 <GameCore::Map::Resource::Builder::CanHaveResource(GameCore::Map::Plot::Instance const*, GameCore::ResourceTypes, bool) const@plt>
    0x2d84f77: xor    eax,eax
    0x2d84f79: pop    rbx
    0x2d84f7a: pop    r14
    0x2d84f7c: pop    r15
    0x2d84f7e: ret
    */
    throw "TODO: reconstruct 0x2d84f00";
}
#endif // XP2 scaffold
