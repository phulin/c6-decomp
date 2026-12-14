
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IWorldCongress
// XP2 pending 0x27b60c0
void GameCore::Cache::Lua::IWorldCongress::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27b60c0: push   rbp
    0x27b60c1: push   rbx
    0x27b60c2: push   rax
    0x27b60c3: mov    ebp,esi
    0x27b60c5: mov    rbx,rdi
    0x27b60c8: mov    rsi,QWORD PTR [rip+0x1366369]        # 3b1c438 <GameCore::Cache::Lua::IWorldCongress::lGetResolutions(lua_State*)+0x13661d8>
    0x27b60cf: lea    rcx,[rip+0x75e838]        # 2f1490e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x4e>
    0x27b60d6: xor    edx,edx
    0x27b60d8: xor    r8d,r8d
    0x27b60db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b60e0: lea    rdx,[rip+0x75e828]        # 2f1490f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x4f>
    0x27b60e7: mov    rdi,rbx
    0x27b60ea: mov    esi,ebp
    0x27b60ec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b60f1: mov    rsi,QWORD PTR [rip+0x1352c88]        # 3b08d80 <GameCore::Cache::Lua::IWorldCongress::lGetVotesandFavorCost(lua_State*)+0x1351f60>
    0x27b60f8: lea    rcx,[rip+0x75e81f]        # 2f1491e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x5e>
    0x27b60ff: xor    edx,edx
    0x27b6101: xor    r8d,r8d
    0x27b6104: mov    rdi,rbx
    0x27b6107: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b610c: lea    rdx,[rip+0x75e80c]        # 2f1491f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x5f>
    0x27b6113: mov    rdi,rbx
    0x27b6116: mov    esi,ebp
    0x27b6118: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b611d: mov    rsi,QWORD PTR [rip+0x135511c]        # 3b0b240 <GameCore::Cache::Lua::IWorldCongress::lGetMeetingStatus(lua_State*)+0x13542a0>
    0x27b6124: lea    rcx,[rip+0x75e809]        # 2f14934 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x74>
    0x27b612b: xor    edx,edx
    0x27b612d: xor    r8d,r8d
    0x27b6130: mov    rdi,rbx
    0x27b6133: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b6138: lea    rdx,[rip+0x75e7f6]        # 2f14935 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x75>
    0x27b613f: mov    rdi,rbx
    0x27b6142: mov    esi,ebp
    0x27b6144: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b6149: mov    rsi,QWORD PTR [rip+0x136b350]        # 3b214a0 <GameCore::Cache::Lua::IWorldCongress::lGetProposals(lua_State*)+0x136a3f0>
    0x27b6150: lea    rcx,[rip+0x75e7ef]        # 2f14946 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x86>
    0x27b6157: xor    edx,edx
    0x27b6159: xor    r8d,r8d
    0x27b615c: mov    rdi,rbx
    0x27b615f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b6164: lea    rdx,[rip+0x75e7dc]        # 2f14947 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x87>
    0x27b616b: mov    rdi,rbx
    0x27b616e: mov    esi,ebp
    0x27b6170: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b6175: mov    rsi,QWORD PTR [rip+0x13526ec]        # 3b08868 <GameCore::Cache::Lua::IWorldCongress::lGetEmergencies(lua_State*)+0x1350638>
    0x27b617c: lea    rcx,[rip+0x75e7d1]        # 2f14954 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x94>
    0x27b6183: xor    edx,edx
    0x27b6185: xor    r8d,r8d
    0x27b6188: mov    rdi,rbx
    0x27b618b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b6190: lea    rdx,[rip+0x75e7be]        # 2f14955 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x95>
    0x27b6197: mov    rdi,rbx
    0x27b619a: mov    esi,ebp
    0x27b619c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b61a1: mov    rsi,QWORD PTR [rip+0x1368428]        # 3b1e5d0 <GameCore::Cache::Lua::IWorldCongress::lIsInSession(lua_State*)+0x1365ab0>
    0x27b61a8: lea    rcx,[rip+0x75e7b5]        # 2f14964 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xa4>
    0x27b61af: xor    edx,edx
    0x27b61b1: xor    r8d,r8d
    0x27b61b4: mov    rdi,rbx
    0x27b61b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b61bc: lea    rdx,[rip+0x75e7a2]        # 2f14965 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xa5>
    0x27b61c3: mov    rdi,rbx
    0x27b61c6: mov    esi,ebp
    0x27b61c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b61cd: mov    rsi,QWORD PTR [rip+0x135cd9c]        # 3b12f70 <GameCore::Cache::Lua::IWorldCongress::lGetReview(lua_State*)+0x135a410>
    0x27b61d4: lea    rcx,[rip+0x75e796]        # 2f14971 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xb1>
    0x27b61db: xor    edx,edx
    0x27b61dd: xor    r8d,r8d
    0x27b61e0: mov    rdi,rbx
    0x27b61e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b61e8: lea    rdx,[rip+0x75e783]        # 2f14972 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xb2>
    0x27b61ef: mov    rdi,rbx
    0x27b61f2: mov    esi,ebp
    0x27b61f4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b61f9: mov    rsi,QWORD PTR [rip+0x135b990]        # 3b11b90 <GameCore::Cache::Lua::IWorldCongress::lGetTurnsUntilSpecialSessionAllowed(lua_State*)+0x1357cd0>
    0x27b6200: lea    rcx,[rip+0x75e775]        # 2f1497c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xbc>
    0x27b6207: xor    edx,edx
    0x27b6209: xor    r8d,r8d
    0x27b620c: mov    rdi,rbx
    0x27b620f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b6214: lea    rdx,[rip+0x75e762]        # 2f1497d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xbd>
    0x27b621b: mov    rdi,rbx
    0x27b621e: mov    esi,ebp
    0x27b6220: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b6225: mov    rsi,QWORD PTR [rip+0x1350434]        # 3b06660 <GameCore::Cache::Lua::IWorldCongress::lGetPreviousVotesOnResolution(lua_State*)+0x134c760>
    0x27b622c: lea    rcx,[rip+0x75e76d]        # 2f149a0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xe0>
    0x27b6233: xor    edx,edx
    0x27b6235: xor    r8d,r8d
    0x27b6238: mov    rdi,rbx
    0x27b623b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b6240: lea    rdx,[rip+0x75e75a]        # 2f149a1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xe1>
    0x27b6247: mov    rdi,rbx
    0x27b624a: mov    esi,ebp
    0x27b624c: add    rsp,0x8
    0x27b6250: pop    rbx
    0x27b6251: pop    rbp
    0x27b6252: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b60c0";
}
// XP2 pending 0x27ba6a0
void GameCore::Cache::Lua::IWorldCongress::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27ba6a0: jmp    1e6e250 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27ba6a0";
}
// XP2 pending 0x27ba9d0
const char * GameCore::Cache::Lua::IWorldCongress::GetTypeName() {
    /* XP2 assembly
    0x27ba9d0: lea    rax,[rip+0x75a11b]        # 2f14af2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x232>
    0x27ba9d7: ret
    */
    throw "TODO: reconstruct 0x27ba9d0";
}
// XP2 pending 0x27b6260
int32 GameCore::Cache::Lua::IWorldCongress::lGetResolutions(lua_State * L) {
    /* XP2 assembly
    0x27b6260: push   rbp
    0x27b6261: push   r15
    0x27b6263: push   r14
    0x27b6265: push   r13
    0x27b6267: push   r12
    0x27b6269: push   rbx
    0x27b626a: sub    rsp,0x308
    0x27b6271: mov    r12,rdi
    0x27b6274: mov    esi,0x1
    0x27b6279: mov    edx,0x1
    0x27b627e: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b6283: mov    r14,rax
    0x27b6286: mov    esi,0x2
    0x27b628b: mov    rdi,r12
    0x27b628e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b6293: mov    r13d,eax
    0x27b6296: test   r14,r14
    0x27b6299: je     27b6b03
    0x27b629f: lea    rbx,[rsp+0x68]
    0x27b62a4: mov    rdi,rbx
    0x27b62a7: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b62ac: mov    rdi,r14
    0x27b62af: mov    rsi,rbx
    0x27b62b2: mov    edx,r13d
    0x27b62b5: call   1e7df90 <GameCore::Cache::Congress::Manager::GetResolutions(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x27b62ba: mov    ebx,eax
    0x27b62bc: lea    rdi,[rsp+0x68]
    0x27b62c1: call   1e55a70 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b62c6: lea    rdi,[rsp+0x58]
    0x27b62cb: mov    ecx,0x1
    0x27b62d0: mov    rsi,r12
    0x27b62d3: mov    edx,eax
    0x27b62d5: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b62da: lea    rdx,[rip+0x75e6dd]        # 2f149be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xfe>
    0x27b62e1: lea    rdi,[rsp+0x108]
    0x27b62e9: lea    rsi,[rsp+0x58]
    0x27b62ee: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b62f3: lea    rdi,[rsp+0x108]
    0x27b62fb: mov    DWORD PTR [rsp+0x54],ebx
    0x27b62ff: mov    esi,ebx
    0x27b6301: call   1e5e2b0 <Lua::Table::Field const& Lua::Table::Field::operator=<unsigned int>(unsigned int)@plt>
    0x27b6306: lea    rdi,[rsp+0x108]
    0x27b630e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6313: lea    rdi,[rsp+0x68]
    0x27b6318: call   1e55a70 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b631d: test   eax,eax
    0x27b631f: je     27b6ade
    0x27b6325: xor    r15d,r15d
    0x27b6328: lea    rbp,[rsp+0x68]
    0x27b632d: lea    rbx,[rsp+0x8]
    0x27b6332: cmp    DWORD PTR [rsp+0x54],0xb52a667b
    0x27b633a: mov    QWORD PTR [rsp+0x30],r15
    0x27b633f: jne    27b67a0
    0x27b6345: xor    edx,edx
    0x27b6347: mov    ecx,0x5
    0x27b634c: lea    rdi,[rsp+0x20]
    0x27b6351: mov    rsi,r12
    0x27b6354: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b6359: mov    rdi,rbp
    0x27b635c: mov    rsi,r15
    0x27b635f: call   1ec4040 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b6364: mov    ecx,DWORD PTR [rax]
    0x27b6366: lea    rbp,[rsp+0x38]
    0x27b636b: mov    rdi,rbp
    0x27b636e: mov    rsi,r14
    0x27b6371: mov    edx,r13d
    0x27b6374: call   1e171a0 <GameCore::Cache::Congress::Manager::GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes, GameCore::ResolutionTypes) const@plt>
    0x27b6379: mov    rdi,rbp
    0x27b637c: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b6381: xor    ecx,ecx
    0x27b6383: lea    rdi,[rsp+0xa0]
    0x27b638b: mov    rsi,r12
    0x27b638e: mov    edx,eax
    0x27b6390: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b6395: mov    QWORD PTR [rsp+0xb8],r12
    0x27b639d: mov    DWORD PTR [rsp+0x50],r13d
    0x27b63a2: mov    rdi,rbp
    0x27b63a5: call   1f5c030 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b63aa: mov    rdi,rbp
    0x27b63ad: mov    rbp,rax
    0x27b63b0: call   1f125e0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b63b5: mov    r15,rax
    0x27b63b8: cmp    rbp,r15
    0x27b63bb: je     27b6414
    0x27b63bd: mov    ebx,0x1
    0x27b63c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b63d0: mov    rdi,rbp
    0x27b63d3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b63d8: mov    r13,rax
    0x27b63db: lea    r12,[rsp+0x2f0]
    0x27b63e3: mov    rdi,r12
    0x27b63e6: lea    rsi,[rsp+0xa0]
    0x27b63ee: mov    edx,ebx
    0x27b63f0: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b63f5: mov    rdi,r12
    0x27b63f8: mov    rsi,r13
    0x27b63fb: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b6400: mov    rdi,r12
    0x27b6403: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6408: add    rbp,0x8
    0x27b640c: add    ebx,0x1
    0x27b640f: cmp    r15,rbp
    0x27b6412: jne    27b63d0
    0x27b6414: lea    rbx,[rsp+0x208]
    0x27b641c: mov    rdi,rbx
    0x27b641f: lea    rsi,[rsp+0xa0]
    0x27b6427: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b642c: lea    rbp,[rsp+0x2d8]
    0x27b6434: mov    rdi,rbp
    0x27b6437: lea    rsi,[rsp+0x20]
    0x27b643c: lea    rdx,[rip+0x75e581]        # 2f149c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x104>
    0x27b6443: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6448: mov    rdi,rbp
    0x27b644b: mov    rsi,rbx
    0x27b644e: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b6453: mov    rdi,rbp
    0x27b6456: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b645b: mov    rdi,rbx
    0x27b645e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6463: lea    rbp,[rsp+0x8]
    0x27b6468: mov    rdi,rbp
    0x27b646b: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b6470: lea    rbx,[rsp+0xf0]
    0x27b6478: mov    rdi,rbx
    0x27b647b: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b6480: lea    rdi,[rsp+0x68]
    0x27b6485: mov    rsi,QWORD PTR [rsp+0x30]
    0x27b648a: call   1ec4040 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b648f: mov    esi,DWORD PTR [rax]
    0x27b6491: mov    rdi,r14
    0x27b6494: mov    rdx,rbp
    0x27b6497: mov    rcx,rbx
    0x27b649a: call   1ea9990 <GameCore::Cache::Congress::Manager::GetResolutionFavored(GameCore::ResolutionTypes, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27b649f: mov    rdi,rbp
    0x27b64a2: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b64a7: xor    ecx,ecx
    0x27b64a9: lea    rdi,[rsp+0x90]
    0x27b64b1: mov    r12,QWORD PTR [rsp+0xb8]
    0x27b64b9: mov    rsi,r12
    0x27b64bc: mov    edx,eax
    0x27b64be: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b64c3: mov    QWORD PTR [rsp+0xb0],r14
    0x27b64cb: mov    rdi,rbp
    0x27b64ce: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b64d3: mov    rbx,rax
    0x27b64d6: mov    rdi,rbp
    0x27b64d9: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b64de: mov    r15,rax
    0x27b64e1: cmp    rbx,r15
    0x27b64e4: lea    r14,[rsp+0x2c0]
    0x27b64ec: je     27b6534
    0x27b64ee: mov    ebp,0x1
    0x27b64f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b6500: mov    r13d,DWORD PTR [rbx]
    0x27b6503: mov    rdi,r14
    0x27b6506: lea    rsi,[rsp+0x90]
    0x27b650e: mov    edx,ebp
    0x27b6510: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b6515: mov    rdi,r14
    0x27b6518: mov    esi,r13d
    0x27b651b: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b6520: mov    rdi,r14
    0x27b6523: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6528: add    rbx,0x4
    0x27b652c: add    ebp,0x1
    0x27b652f: cmp    r15,rbx
    0x27b6532: jne    27b6500
    0x27b6534: lea    rbx,[rsp+0x1f8]
    0x27b653c: mov    rdi,rbx
    0x27b653f: lea    rsi,[rsp+0x90]
    0x27b6547: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b654c: lea    rbp,[rsp+0x2a8]
    0x27b6554: mov    rdi,rbp
    0x27b6557: lea    rsi,[rsp+0x20]
    0x27b655c: lea    rdx,[rip+0x75e471]        # 2f149d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x114>
    0x27b6563: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6568: mov    rdi,rbp
    0x27b656b: mov    rsi,rbx
    0x27b656e: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b6573: mov    rdi,rbp
    0x27b6576: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b657b: mov    rdi,rbx
    0x27b657e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6583: lea    rbp,[rsp+0xf0]
    0x27b658b: mov    rdi,rbp
    0x27b658e: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b6593: xor    ecx,ecx
    0x27b6595: lea    rdi,[rsp+0x80]
    0x27b659d: mov    rsi,r12
    0x27b65a0: mov    edx,eax
    0x27b65a2: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b65a7: mov    rdi,rbp
    0x27b65aa: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b65af: mov    rbx,rax
    0x27b65b2: mov    rdi,rbp
    0x27b65b5: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b65ba: mov    r15,rax
    0x27b65bd: cmp    rbx,r15
    0x27b65c0: lea    r14,[rsp+0x290]
    0x27b65c8: je     27b6604
    0x27b65ca: mov    ebp,0x1
    0x27b65cf: nop
    0x27b65d0: mov    r13d,DWORD PTR [rbx]
    0x27b65d3: mov    rdi,r14
    0x27b65d6: lea    rsi,[rsp+0x80]
    0x27b65de: mov    edx,ebp
    0x27b65e0: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b65e5: mov    rdi,r14
    0x27b65e8: mov    esi,r13d
    0x27b65eb: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b65f0: mov    rdi,r14
    0x27b65f3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b65f8: add    rbx,0x4
    0x27b65fc: add    ebp,0x1
    0x27b65ff: cmp    r15,rbx
    0x27b6602: jne    27b65d0
    0x27b6604: lea    rdi,[rsp+0xe0]
    0x27b660c: lea    rsi,[rsp+0x80]
    0x27b6614: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b6619: mov    r13d,DWORD PTR [rsp+0x50]
    0x27b661e: mov    r15,QWORD PTR [rsp+0x30]
    0x27b6623: mov    r14,QWORD PTR [rsp+0xb0]
    0x27b662b: lea    rbx,[rsp+0x278]
    0x27b6633: mov    rdi,rbx
    0x27b6636: lea    rsi,[rsp+0x20]
    0x27b663b: lea    rdx,[rip+0x75e3a3]        # 2f149e5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x125>
    0x27b6642: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6647: mov    rdi,rbx
    0x27b664a: mov    rbp,rbx
    0x27b664d: lea    rbx,[rsp+0xe0]
    0x27b6655: mov    rsi,rbx
    0x27b6658: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b665d: mov    rdi,rbp
    0x27b6660: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6665: mov    rdi,rbx
    0x27b6668: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b666d: lea    rdi,[rsp+0x68]
    0x27b6672: mov    rsi,r15
    0x27b6675: call   1ec4040 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b667a: mov    esi,DWORD PTR [rax]
    0x27b667c: mov    rdi,r14
    0x27b667f: call   1f7f700 <GameCore::Cache::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes) const@plt>
    0x27b6684: mov    rbx,rax
    0x27b6687: lea    rbp,[rsp+0x260]
    0x27b668f: mov    rdi,rbp
    0x27b6692: lea    rsi,[rsp+0x20]
    0x27b6697: lea    rdx,[rip+0x75e35b]        # 2f149f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x139>
    0x27b669e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b66a3: mov    rdi,rbp
    0x27b66a6: mov    rsi,rbx
    0x27b66a9: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b66ae: mov    rdi,rbp
    0x27b66b1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b66b6: lea    rdi,[rsp+0x68]
    0x27b66bb: mov    rsi,r15
    0x27b66be: call   1ec4040 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b66c3: mov    ebx,DWORD PTR [rax]
    0x27b66c5: lea    rdi,[rsp+0x1e0]
    0x27b66cd: lea    rsi,[rsp+0x20]
    0x27b66d2: lea    rdx,[rip+0x7aab45]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x27b66d9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b66de: lea    rbp,[rsp+0x1e0]
    0x27b66e6: mov    rdi,rbp
    0x27b66e9: mov    esi,ebx
    0x27b66eb: call   1f6ab90 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::ResolutionTypes>(GameCore::ResolutionTypes)@plt>
    0x27b66f0: mov    rdi,rbp
    0x27b66f3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b66f8: lea    rdi,[rsp+0xd0]
    0x27b6700: lea    rsi,[rsp+0x20]
    0x27b6705: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b670a: lea    edx,[r15+0x1]
    0x27b670e: lea    rbp,[rsp+0x248]
    0x27b6716: mov    rdi,rbp
    0x27b6719: lea    rsi,[rsp+0x58]
    0x27b671e: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27b6723: mov    rdi,rbp
    0x27b6726: lea    rbx,[rsp+0xd0]
    0x27b672e: mov    rsi,rbx
    0x27b6731: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b6736: mov    rdi,rbp
    0x27b6739: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b673e: mov    rdi,rbx
    0x27b6741: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6746: lea    rdi,[rsp+0x80]
    0x27b674e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6753: lea    rdi,[rsp+0x90]
    0x27b675b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6760: lea    rdi,[rsp+0xf0]
    0x27b6768: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b676d: lea    rbx,[rsp+0x8]
    0x27b6772: mov    rdi,rbx
    0x27b6775: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b677a: lea    rdi,[rsp+0xa0]
    0x27b6782: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6787: lea    rdi,[rsp+0x38]
    0x27b678c: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6791: lea    rdi,[rsp+0x20]
    0x27b6796: jmp    27b6abd
    0x27b679b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27b67a0: xor    edx,edx
    0x27b67a2: mov    ecx,0x9
    0x27b67a7: mov    rdi,rbx
    0x27b67aa: mov    rsi,r12
    0x27b67ad: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b67b2: mov    rdi,rbp
    0x27b67b5: mov    rsi,r15
    0x27b67b8: call   1ec4040 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b67bd: mov    r15d,DWORD PTR [rax]
    0x27b67c0: xor    ecx,ecx
    0x27b67c2: lea    rbx,[rsp+0x38]
    0x27b67c7: mov    rdi,rbx
    0x27b67ca: mov    rsi,r14
    0x27b67cd: mov    edx,r15d
    0x27b67d0: call   1e0dca0 <GameCore::Cache::Congress::Manager::GetResolutionSummary(GameCore::ResolutionTypes, bool) const@plt>
    0x27b67d5: mov    rdi,rbx
    0x27b67d8: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b67dd: cmp    eax,0x5
    0x27b67e0: jne    27b6b19
    0x27b67e6: lea    rdi,[rsp+0x1c8]
    0x27b67ee: lea    rsi,[rsp+0x8]
    0x27b67f3: lea    rdx,[rip+0x7aaa24]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x27b67fa: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b67ff: lea    rbx,[rsp+0x1c8]
    0x27b6807: mov    rdi,rbx
    0x27b680a: mov    esi,r15d
    0x27b680d: call   1f6ab90 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::ResolutionTypes>(GameCore::ResolutionTypes)@plt>
    0x27b6812: mov    rdi,rbx
    0x27b6815: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b681a: mov    rdi,r14
    0x27b681d: mov    esi,r15d
    0x27b6820: call   1f7f700 <GameCore::Cache::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes) const@plt>
    0x27b6825: mov    rbx,rax
    0x27b6828: lea    rdi,[rsp+0x1b0]
    0x27b6830: lea    rsi,[rsp+0x8]
    0x27b6835: lea    rdx,[rip+0x75e1bd]        # 2f149f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x139>
    0x27b683c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6841: lea    rbp,[rsp+0x1b0]
    0x27b6849: mov    rdi,rbp
    0x27b684c: mov    rsi,rbx
    0x27b684f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b6854: mov    rdi,rbp
    0x27b6857: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b685c: xor    esi,esi
    0x27b685e: lea    rdi,[rsp+0x38]
    0x27b6863: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b6868: mov    rdi,rax
    0x27b686b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b6870: mov    rbx,rax
    0x27b6873: lea    rbp,[rsp+0x230]
    0x27b687b: mov    rdi,rbp
    0x27b687e: lea    rsi,[rsp+0x8]
    0x27b6883: lea    rdx,[rip+0x75e17a]        # 2f14a04 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x144>
    0x27b688a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b688f: mov    rdi,rbp
    0x27b6892: mov    rsi,rbx
    0x27b6895: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b689a: mov    rdi,rbp
    0x27b689d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b68a2: mov    esi,0x1
    0x27b68a7: lea    rdi,[rsp+0x38]
    0x27b68ac: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b68b1: mov    rdi,rax
    0x27b68b4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b68b9: mov    rbx,rax
    0x27b68bc: lea    rdi,[rsp+0x198]
    0x27b68c4: lea    rsi,[rsp+0x8]
    0x27b68c9: lea    rdx,[rip+0x75e141]        # 2f14a11 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x151>
    0x27b68d0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b68d5: lea    rbp,[rsp+0x198]
    0x27b68dd: mov    rdi,rbp
    0x27b68e0: mov    rsi,rbx
    0x27b68e3: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b68e8: mov    rdi,rbp
    0x27b68eb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b68f0: mov    esi,0x2
    0x27b68f5: lea    rdi,[rsp+0x38]
    0x27b68fa: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b68ff: mov    rdi,rax
    0x27b6902: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b6907: mov    rbx,rax
    0x27b690a: lea    rdi,[rsp+0x180]
    0x27b6912: lea    rsi,[rsp+0x8]
    0x27b6917: lea    rdx,[rip+0x75e18e]        # 2f14aac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1ec>
    0x27b691e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6923: lea    rbp,[rsp+0x180]
    0x27b692b: mov    rdi,rbp
    0x27b692e: mov    rsi,rbx
    0x27b6931: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b6936: mov    rdi,rbp
    0x27b6939: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b693e: mov    esi,0x3
    0x27b6943: lea    rdi,[rsp+0x38]
    0x27b6948: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b694d: mov    rdi,rax
    0x27b6950: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b6955: mov    rbx,rax
    0x27b6958: lea    rdi,[rsp+0x168]
    0x27b6960: lea    rsi,[rsp+0x8]
    0x27b6965: lea    rdx,[rip+0x75e0b4]        # 2f14a20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x160>
    0x27b696c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6971: lea    rbp,[rsp+0x168]
    0x27b6979: mov    rdi,rbp
    0x27b697c: mov    rsi,rbx
    0x27b697f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b6984: mov    rdi,rbp
    0x27b6987: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b698c: mov    esi,0x4
    0x27b6991: lea    rdi,[rsp+0x38]
    0x27b6996: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b699b: mov    rdi,rax
    0x27b699e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b69a3: mov    rbx,rax
    0x27b69a6: lea    rdi,[rsp+0x150]
    0x27b69ae: lea    rsi,[rsp+0x8]
    0x27b69b3: lea    rdx,[rip+0x75e074]        # 2f14a2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x16e>
    0x27b69ba: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b69bf: lea    rbp,[rsp+0x150]
    0x27b69c7: mov    rdi,rbp
    0x27b69ca: mov    rsi,rbx
    0x27b69cd: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b69d2: mov    rdi,rbp
    0x27b69d5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b69da: mov    rdi,r14
    0x27b69dd: mov    esi,r15d
    0x27b69e0: call   1f8a9c0 <GameCore::Cache::Congress::Manager::GetResolutionWinningPlayer(GameCore::ResolutionTypes) const@plt>
    0x27b69e5: mov    ebx,eax
    0x27b69e7: lea    rdi,[rsp+0x138]
    0x27b69ef: lea    rsi,[rsp+0x8]
    0x27b69f4: lea    rdx,[rip+0x75e03f]        # 2f14a3a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x17a>
    0x27b69fb: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6a00: lea    rbp,[rsp+0x138]
    0x27b6a08: mov    rdi,rbp
    0x27b6a0b: mov    esi,ebx
    0x27b6a0d: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b6a12: mov    rdi,rbp
    0x27b6a15: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6a1a: mov    rdi,r14
    0x27b6a1d: call   1f96fc0 <GameCore::Cache::Congress::Manager::AreResolutionsNew() const@plt>
    0x27b6a22: mov    ebx,eax
    0x27b6a24: lea    rdi,[rsp+0x120]
    0x27b6a2c: lea    rsi,[rsp+0x8]
    0x27b6a31: lea    rdx,[rip+0x75e009]        # 2f14a41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x181>
    0x27b6a38: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6a3d: movzx  esi,bl
    0x27b6a40: lea    rbx,[rsp+0x120]
    0x27b6a48: mov    rdi,rbx
    0x27b6a4b: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x27b6a50: mov    rdi,rbx
    0x27b6a53: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6a58: lea    rdi,[rsp+0xc0]
    0x27b6a60: lea    rsi,[rsp+0x8]
    0x27b6a65: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b6a6a: mov    r15,QWORD PTR [rsp+0x30]
    0x27b6a6f: lea    edx,[r15+0x1]
    0x27b6a73: lea    rbp,[rsp+0x218]
    0x27b6a7b: mov    rdi,rbp
    0x27b6a7e: lea    rsi,[rsp+0x58]
    0x27b6a83: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27b6a88: mov    rdi,rbp
    0x27b6a8b: lea    rbx,[rsp+0xc0]
    0x27b6a93: mov    rsi,rbx
    0x27b6a96: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b6a9b: mov    rdi,rbp
    0x27b6a9e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6aa3: mov    rdi,rbx
    0x27b6aa6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6aab: lea    rdi,[rsp+0x38]
    0x27b6ab0: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6ab5: lea    rbx,[rsp+0x8]
    0x27b6aba: mov    rdi,rbx
    0x27b6abd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6ac2: add    r15,0x1
    0x27b6ac6: lea    rbp,[rsp+0x68]
    0x27b6acb: mov    rdi,rbp
    0x27b6ace: call   1e55a70 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b6ad3: mov    eax,eax
    0x27b6ad5: cmp    r15,rax
    0x27b6ad8: jb     27b6332
    0x27b6ade: mov    ebx,0x1
    0x27b6ae3: lea    rdi,[rsp+0x58]
    0x27b6ae8: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b6aed: lea    rdi,[rsp+0x58]
    0x27b6af2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6af7: lea    rdi,[rsp+0x68]
    0x27b6afc: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6b01: jmp    27b6b05
    0x27b6b03: xor    ebx,ebx
    0x27b6b05: mov    eax,ebx
    0x27b6b07: add    rsp,0x308
    0x27b6b0e: pop    rbx
    0x27b6b0f: pop    r12
    0x27b6b11: pop    r13
    0x27b6b13: pop    r14
    0x27b6b15: pop    r15
    0x27b6b17: pop    rbp
    0x27b6b18: ret
    0x27b6b19: lea    rdi,[rsp+0x38]
    0x27b6b1e: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6b23: lea    rdi,[rsp+0x8]
    0x27b6b28: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6b2d: xor    ebx,ebx
    0x27b6b2f: jmp    27b6aed
    0x27b6b31: mov    rbx,rax
    0x27b6b34: lea    rdi,[rsp+0x108]
    0x27b6b3c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6b41: jmp    27b6dff
    0x27b6b46: mov    rbx,rax
    0x27b6b49: jmp    27b6e09
    0x27b6b4e: mov    rbx,rax
    0x27b6b51: jmp    27b6e09
    0x27b6b56: jmp    27b6d4e
    0x27b6b5b: mov    rbx,rax
    0x27b6b5e: lea    rdi,[rsp+0x248]
    0x27b6b66: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6b6b: jmp    27b6b70
    0x27b6b6d: mov    rbx,rax
    0x27b6b70: lea    rdi,[rsp+0xd0]
    0x27b6b78: jmp    27b6bc1
    0x27b6b7a: mov    rbx,rax
    0x27b6b7d: lea    rdi,[rsp+0x1e0]
    0x27b6b85: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6b8a: jmp    27b6d6b
    0x27b6b8f: mov    rbx,rax
    0x27b6b92: lea    rdi,[rsp+0x260]
    0x27b6b9a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6b9f: jmp    27b6d6b
    0x27b6ba4: mov    rbx,rax
    0x27b6ba7: lea    rdi,[rsp+0x278]
    0x27b6baf: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6bb4: jmp    27b6bb9
    0x27b6bb6: mov    rbx,rax
    0x27b6bb9: lea    rdi,[rsp+0xe0]
    0x27b6bc1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6bc6: jmp    27b6d6b
    0x27b6bcb: jmp    27b6d8c
    0x27b6bd0: mov    rbx,rax
    0x27b6bd3: lea    rdi,[rsp+0x2a8]
    0x27b6bdb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6be0: lea    rdi,[rsp+0x1f8]
    0x27b6be8: jmp    27b6d73
    0x27b6bed: mov    rbx,rax
    0x27b6bf0: lea    rdi,[rsp+0x1f8]
    0x27b6bf8: jmp    27b6d73
    0x27b6bfd: jmp    27b6d8c
    0x27b6c02: mov    rbx,rax
    0x27b6c05: lea    rdi,[rsp+0x218]
    0x27b6c0d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6c12: jmp    27b6c17
    0x27b6c14: mov    rbx,rax
    0x27b6c17: lea    rdi,[rsp+0xc0]
    0x27b6c1f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6c24: jmp    27b6deb
    0x27b6c29: mov    rbx,rax
    0x27b6c2c: jmp    27b6d9c
    0x27b6c31: mov    rbx,rax
    0x27b6c34: jmp    27b6d9c
    0x27b6c39: mov    rbx,rax
    0x27b6c3c: lea    rdi,[rsp+0x120]
    0x27b6c44: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6c49: jmp    27b6deb
    0x27b6c4e: mov    rbx,rax
    0x27b6c51: jmp    27b6da9
    0x27b6c56: jmp    27b6dc7
    0x27b6c5b: mov    rbx,rax
    0x27b6c5e: lea    rdi,[rsp+0x2d8]
    0x27b6c66: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6c6b: jmp    27b6c85
    0x27b6c6d: mov    rbx,rax
    0x27b6c70: lea    rdi,[rsp+0x138]
    0x27b6c78: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6c7d: jmp    27b6deb
    0x27b6c82: mov    rbx,rax
    0x27b6c85: lea    rdi,[rsp+0x208]
    0x27b6c8d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6c92: jmp    27b6dca
    0x27b6c97: jmp    27b6dc7
    0x27b6c9c: jmp    27b6d68
    0x27b6ca1: mov    rbx,rax
    0x27b6ca4: lea    rdi,[rsp+0x150]
    0x27b6cac: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6cb1: jmp    27b6deb
    0x27b6cb6: mov    rbx,rax
    0x27b6cb9: lea    rdi,[rsp+0x168]
    0x27b6cc1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6cc6: jmp    27b6deb
    0x27b6ccb: mov    rbx,rax
    0x27b6cce: lea    rdi,[rsp+0x180]
    0x27b6cd6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6cdb: jmp    27b6deb
    0x27b6ce0: mov    rbx,rax
    0x27b6ce3: lea    rdi,[rsp+0x198]
    0x27b6ceb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6cf0: jmp    27b6deb
    0x27b6cf5: mov    rbx,rax
    0x27b6cf8: lea    rdi,[rsp+0x230]
    0x27b6d00: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6d05: jmp    27b6deb
    0x27b6d0a: mov    rbx,rax
    0x27b6d0d: lea    rdi,[rsp+0x1b0]
    0x27b6d15: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6d1a: jmp    27b6deb
    0x27b6d1f: mov    rbx,rax
    0x27b6d22: lea    rdi,[rsp+0x1c8]
    0x27b6d2a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6d2f: jmp    27b6deb
    0x27b6d34: mov    rbx,rax
    0x27b6d37: jmp    27b6dd7
    0x27b6d3c: mov    rbx,rax
    0x27b6d3f: jmp    27b6df5
    0x27b6d44: mov    rbx,rax
    0x27b6d47: jmp    27b6de1
    0x27b6d4c: jmp    27b6d4e
    0x27b6d4e: mov    rbx,rax
    0x27b6d51: jmp    27b6dff
    0x27b6d56: mov    rbx,rax
    0x27b6d59: lea    rdi,[rsp+0x290]
    0x27b6d61: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6d66: jmp    27b6d6b
    0x27b6d68: mov    rbx,rax
    0x27b6d6b: lea    rdi,[rsp+0x80]
    0x27b6d73: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6d78: jmp    27b6d8f
    0x27b6d7a: mov    rbx,rax
    0x27b6d7d: lea    rdi,[rsp+0x2c0]
    0x27b6d85: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6d8a: jmp    27b6d8f
    0x27b6d8c: mov    rbx,rax
    0x27b6d8f: lea    rdi,[rsp+0x90]
    0x27b6d97: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6d9c: lea    rdi,[rsp+0xf0]
    0x27b6da4: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6da9: lea    rdi,[rsp+0x8]
    0x27b6dae: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6db3: jmp    27b6dca
    0x27b6db5: mov    rbx,rax
    0x27b6db8: lea    rdi,[rsp+0x2f0]
    0x27b6dc0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6dc5: jmp    27b6dca
    0x27b6dc7: mov    rbx,rax
    0x27b6dca: lea    rdi,[rsp+0xa0]
    0x27b6dd2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6dd7: lea    rdi,[rsp+0x38]
    0x27b6ddc: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6de1: lea    rdi,[rsp+0x20]
    0x27b6de6: jmp    27b6dfa
    0x27b6de8: mov    rbx,rax
    0x27b6deb: lea    rdi,[rsp+0x38]
    0x27b6df0: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6df5: lea    rdi,[rsp+0x8]
    0x27b6dfa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6dff: lea    rdi,[rsp+0x58]
    0x27b6e04: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6e09: lea    rdi,[rsp+0x68]
    0x27b6e0e: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6e13: mov    rdi,rbx
    0x27b6e16: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b6260";
}
// XP2 pending 0x27b70b0
int32 GameCore::Cache::Lua::IWorldCongress::lGetProposals(lua_State * L) {
    /* XP2 assembly
    0x27b70b0: push   rbp
    0x27b70b1: push   r15
    0x27b70b3: push   r14
    0x27b70b5: push   r13
    0x27b70b7: push   r12
    0x27b70b9: push   rbx
    0x27b70ba: sub    rsp,0x4d8
    0x27b70c1: mov    r15,rdi
    0x27b70c4: mov    esi,0x1
    0x27b70c9: mov    edx,0x1
    0x27b70ce: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b70d3: mov    rbx,rax
    0x27b70d6: mov    esi,0x2
    0x27b70db: mov    rdi,r15
    0x27b70de: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b70e3: mov    ebp,eax
    0x27b70e5: test   rbx,rbx
    0x27b70e8: je     27b7786
    0x27b70ee: lea    rdi,[rsp+0x98]
    0x27b70f6: call   1ec2210 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b70fb: lea    rdi,[rsp+0x100]
    0x27b7103: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b7108: lea    rdi,[rsp+0xe8]
    0x27b7110: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b7115: lea    rdi,[rsp+0xb0]
    0x27b711d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b7122: mov    DWORD PTR [rsp],0x0
    0x27b7129: lea    rsi,[rsp+0x98]
    0x27b7131: lea    rdx,[rsp+0x100]
    0x27b7139: lea    rcx,[rsp+0xe8]
    0x27b7141: lea    r9,[rsp+0xb0]
    0x27b7149: mov    rdi,rbx
    0x27b714c: mov    r8d,ebp
    0x27b714f: call   1e03700 <GameCore::Cache::Congress::Manager::GetDiscussions(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, bool) const@plt>
    0x27b7154: mov    ebx,eax
    0x27b7156: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x27b715b: mov    r13,rax
    0x27b715e: call   1e91da0 <GameCore::Definitions::GetProposalTypeDefinitions()@plt>
    0x27b7163: mov    rbp,rax
    0x27b7166: cmp    ebx,0x2c2337c1
    0x27b716c: je     27b717a
    0x27b716e: cmp    ebx,0xb52a667b
    0x27b7174: jne    27b778d
    0x27b717a: lea    rdi,[rsp+0x30]
    0x27b717f: xor    edx,edx
    0x27b7181: mov    ecx,0x2
    0x27b7186: mov    rsi,r15
    0x27b7189: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b718e: lea    rdx,[rip+0x75d829]        # 2f149be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xfe>
    0x27b7195: lea    rdi,[rsp+0x1a0]
    0x27b719d: lea    rsi,[rsp+0x30]
    0x27b71a2: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b71a7: lea    rdi,[rsp+0x1a0]
    0x27b71af: mov    esi,ebx
    0x27b71b1: call   1e5e2b0 <Lua::Table::Field const& Lua::Table::Field::operator=<unsigned int>(unsigned int)@plt>
    0x27b71b6: lea    rdi,[rsp+0x1a0]
    0x27b71be: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b71c3: mov    rdi,rbp
    0x27b71c6: call   1ed7850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::size() const@plt>
    0x27b71cb: lea    rdi,[rsp+0x58]
    0x27b71d0: xor    ecx,ecx
    0x27b71d2: mov    rsi,r15
    0x27b71d5: mov    edx,eax
    0x27b71d7: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b71dc: mov    rdi,rbp
    0x27b71df: call   1f6fea0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::begin() const@plt>
    0x27b71e4: mov    rbx,rax
    0x27b71e7: mov    rdi,rbp
    0x27b71ea: call   1fa0930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::end() const@plt>
    0x27b71ef: mov    QWORD PTR [rsp+0x20],rbx
    0x27b71f4: cmp    rbx,rax
    0x27b71f7: je     27b7713
    0x27b71fd: lea    rbx,[rsp+0x88]
    0x27b7205: lea    rbp,[rsp+0x98]
    0x27b720d: lea    r14,[rsp+0x78]
    0x27b7212: mov    QWORD PTR [rsp+0x50],rax
    0x27b7217: xor    edx,edx
    0x27b7219: mov    ecx,0x2
    0x27b721e: mov    rdi,rbx
    0x27b7221: mov    rsi,r15
    0x27b7224: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b7229: mov    rdi,rbp
    0x27b722c: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b7231: xor    ecx,ecx
    0x27b7233: mov    rdi,r14
    0x27b7236: mov    rsi,r15
    0x27b7239: mov    edx,eax
    0x27b723b: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b7240: mov    rdi,rbp
    0x27b7243: call   1f085f0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b7248: mov    rdi,rbp
    0x27b724b: mov    rbp,rax
    0x27b724e: call   1e8b360 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b7253: mov    r14,rax
    0x27b7256: cmp    rbp,r14
    0x27b7259: je     27b7633
    0x27b725f: sub    r14,rbp
    0x27b7262: mov    DWORD PTR [rsp+0x28],0x1
    0x27b726a: xor    r12d,r12d
    0x27b726d: mov    QWORD PTR [rsp+0x70],r13
    0x27b7272: mov    esi,DWORD PTR [rbp+r12*4+0x0]
    0x27b7277: mov    rdi,r13
    0x27b727a: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x27b727f: mov    r13,rax
    0x27b7282: test   r13,r13
    0x27b7285: je     27b7620
    0x27b728b: mov    rdi,r13
    0x27b728e: call   1f23510 <GameCore::Definition::Discussion::GetProposalTypeHash() const@plt>
    0x27b7293: mov    ebx,eax
    0x27b7295: mov    rax,QWORD PTR [rsp+0x20]
    0x27b729a: mov    rdi,QWORD PTR [rax]
    0x27b729d: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b72a2: cmp    ebx,eax
    0x27b72a4: jne    27b7620
    0x27b72aa: xor    edx,edx
    0x27b72ac: mov    ecx,0x9
    0x27b72b1: lea    rdi,[rsp+0x10]
    0x27b72b6: mov    rsi,r15
    0x27b72b9: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b72be: lea    rbx,[rsp+0x1b8]
    0x27b72c6: mov    rdi,r13
    0x27b72c9: call   1e6a450 <GameCore::Definition::Discussion::GetName() const@plt>
    0x27b72ce: mov    rdi,rbx
    0x27b72d1: mov    rsi,rax
    0x27b72d4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b72d9: mov    QWORD PTR [rsp+0x68],r14
    0x27b72de: mov    r14,r15
    0x27b72e1: mov    rdi,rbx
    0x27b72e4: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b72e9: mov    rbx,rax
    0x27b72ec: lea    r15,[rsp+0x4c0]
    0x27b72f4: mov    rdi,r15
    0x27b72f7: lea    rsi,[rsp+0x10]
    0x27b72fc: lea    rdx,[rip+0x7aebac]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27b7303: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7308: mov    rdi,r15
    0x27b730b: mov    rsi,rbx
    0x27b730e: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b7313: mov    QWORD PTR [rsp+0x48],rbp
    0x27b7318: mov    rdi,r15
    0x27b731b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7320: lea    rdi,[rsp+0x1b8]
    0x27b7328: call   1e2f960 <Localization::String::~String()@plt>
    0x27b732d: lea    rdi,[rsp+0xe8]
    0x27b7335: mov    rsi,r12
    0x27b7338: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b733d: mov    ebx,DWORD PTR [rax]
    0x27b733f: lea    rbp,[rsp+0x4a8]
    0x27b7347: mov    rdi,rbp
    0x27b734a: lea    rsi,[rsp+0x10]
    0x27b734f: lea    rdx,[rip+0x77d052]        # 2f343a8 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0xe8>
    0x27b7356: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b735b: mov    r15,r14
    0x27b735e: mov    rdi,rbp
    0x27b7361: mov    esi,ebx
    0x27b7363: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b7368: mov    rdi,rbp
    0x27b736b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7370: lea    rdi,[rsp+0x100]
    0x27b7378: mov    rsi,r12
    0x27b737b: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b7380: mov    ebx,DWORD PTR [rax]
    0x27b7382: lea    rdi,[rsp+0x358]
    0x27b738a: lea    rsi,[rsp+0x10]
    0x27b738f: lea    rdx,[rip+0x75d6b1]        # 2f14a47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x187>
    0x27b7396: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b739b: lea    rbp,[rsp+0x358]
    0x27b73a3: mov    rdi,rbp
    0x27b73a6: mov    esi,ebx
    0x27b73a8: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b73ad: mov    rdi,rbp
    0x27b73b0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b73b5: mov    rdi,r13
    0x27b73b8: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x27b73bd: mov    rbx,rax
    0x27b73c0: lea    rdi,[rsp+0x340]
    0x27b73c8: lea    rsi,[rsp+0x10]
    0x27b73cd: lea    rdx,[rip+0x7be250]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27b73d4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b73d9: lea    rbp,[rsp+0x340]
    0x27b73e1: mov    rdi,rbp
    0x27b73e4: mov    rsi,rbx
    0x27b73e7: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b73ec: mov    rdi,rbp
    0x27b73ef: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b73f4: mov    rdi,r13
    0x27b73f7: call   1e11ff0 <GameCore::Definition::Discussion::GetEmergencyTypeHash() const@plt>
    0x27b73fc: mov    ebx,eax
    0x27b73fe: lea    rdi,[rsp+0x328]
    0x27b7406: lea    rsi,[rsp+0x10]
    0x27b740b: lea    rdx,[rip+0x7558a6]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x27b7412: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7417: lea    rbp,[rsp+0x328]
    0x27b741f: mov    rdi,rbp
    0x27b7422: mov    esi,ebx
    0x27b7424: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b7429: mov    rdi,rbp
    0x27b742c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7431: mov    rdi,r13
    0x27b7434: call   1e6f620 <GameCore::Definition::Discussion::GetDescription() const@plt>
    0x27b7439: lea    rbx,[rsp+0x1b8]
    0x27b7441: mov    rdi,rbx
    0x27b7444: mov    rsi,rax
    0x27b7447: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b744c: mov    rdi,rbx
    0x27b744f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b7454: mov    rbx,rax
    0x27b7457: lea    rbp,[rsp+0x490]
    0x27b745f: mov    rdi,rbp
    0x27b7462: lea    rsi,[rsp+0x10]
    0x27b7467: lea    rdx,[rip+0x757656]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x27b746e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7473: mov    rdi,rbp
    0x27b7476: mov    rsi,rbx
    0x27b7479: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b747e: mov    rdi,rbp
    0x27b7481: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7486: lea    rdi,[rsp+0x1b8]
    0x27b748e: call   1e2f960 <Localization::String::~String()@plt>
    0x27b7493: lea    rdi,[rsp+0xb0]
    0x27b749b: mov    rsi,r12
    0x27b749e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b74a3: mov    ebx,DWORD PTR [rax]
    0x27b74a5: lea    rdi,[rsp+0x310]
    0x27b74ad: lea    rsi,[rsp+0x10]
    0x27b74b2: lea    rdx,[rip+0x75d595]        # 2f14a4e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x18e>
    0x27b74b9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b74be: lea    rbp,[rsp+0x310]
    0x27b74c6: mov    rdi,rbp
    0x27b74c9: mov    esi,ebx
    0x27b74cb: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b74d0: mov    rdi,rbp
    0x27b74d3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b74d8: xor    edx,edx
    0x27b74da: xor    ecx,ecx
    0x27b74dc: lea    r14,[rsp+0x1b8]
    0x27b74e4: mov    rdi,r14
    0x27b74e7: mov    rsi,r15
    0x27b74ea: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b74ef: lea    rbp,[rsp+0x300]
    0x27b74f7: mov    rdi,rbp
    0x27b74fa: mov    rsi,r14
    0x27b74fd: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7502: lea    rbx,[rsp+0x478]
    0x27b750a: mov    rdi,rbx
    0x27b750d: lea    rsi,[rsp+0x10]
    0x27b7512: lea    rdx,[rip+0x75d4bb]        # 2f149d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x114>
    0x27b7519: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b751e: mov    rdi,rbx
    0x27b7521: mov    rsi,rbp
    0x27b7524: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7529: mov    rdi,rbx
    0x27b752c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7531: mov    rdi,rbp
    0x27b7534: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7539: xor    edx,edx
    0x27b753b: xor    ecx,ecx
    0x27b753d: lea    r13,[rsp+0x2f0]
    0x27b7545: mov    rdi,r13
    0x27b7548: mov    rsi,r15
    0x27b754b: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b7550: lea    rbp,[rsp+0x2e0]
    0x27b7558: mov    rdi,rbp
    0x27b755b: mov    rsi,r13
    0x27b755e: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7563: lea    rbx,[rsp+0x460]
    0x27b756b: mov    rdi,rbx
    0x27b756e: lea    rsi,[rsp+0x10]
    0x27b7573: lea    rdx,[rip+0x75d46b]        # 2f149e5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x125>
    0x27b757a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b757f: mov    rdi,rbx
    0x27b7582: mov    rsi,rbp
    0x27b7585: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b758a: mov    rdi,rbx
    0x27b758d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7592: mov    rdi,rbp
    0x27b7595: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b759a: mov    rdi,r13
    0x27b759d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b75a2: mov    rdi,r14
    0x27b75a5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b75aa: lea    rdi,[rsp+0x148]
    0x27b75b2: lea    rsi,[rsp+0x10]
    0x27b75b7: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b75bc: mov    r14,QWORD PTR [rsp+0x68]
    0x27b75c1: lea    r13,[rsp+0x448]
    0x27b75c9: mov    rdi,r13
    0x27b75cc: lea    rsi,[rsp+0x78]
    0x27b75d1: mov    ebp,DWORD PTR [rsp+0x28]
    0x27b75d5: mov    edx,ebp
    0x27b75d7: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b75dc: mov    rdi,r13
    0x27b75df: lea    rbx,[rsp+0x148]
    0x27b75e7: mov    rsi,rbx
    0x27b75ea: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b75ef: mov    rdi,r13
    0x27b75f2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b75f7: mov    rdi,rbx
    0x27b75fa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b75ff: add    ebp,0x1
    0x27b7602: mov    DWORD PTR [rsp+0x28],ebp
    0x27b7606: lea    rdi,[rsp+0x10]
    0x27b760b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7610: mov    rbp,QWORD PTR [rsp+0x48]
    0x27b7615: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b7620: add    r12,0x1
    0x27b7624: add    r14,0xfffffffffffffffc
    0x27b7628: mov    r13,QWORD PTR [rsp+0x70]
    0x27b762d: jne    27b7272
    0x27b7633: lea    r12,[rsp+0x2d0]
    0x27b763b: mov    rdi,r12
    0x27b763e: lea    r14,[rsp+0x78]
    0x27b7643: mov    rsi,r14
    0x27b7646: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b764b: lea    rbx,[rsp+0x88]
    0x27b7653: lea    rbp,[rsp+0x430]
    0x27b765b: mov    rdi,rbp
    0x27b765e: mov    rsi,rbx
    0x27b7661: lea    rdx,[rip+0x75d3f8]        # 2f14a60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1a0>
    0x27b7668: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b766d: mov    rdi,rbp
    0x27b7670: mov    rsi,r12
    0x27b7673: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7678: mov    rdi,rbp
    0x27b767b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7680: mov    rdi,r12
    0x27b7683: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7688: lea    rdi,[rsp+0x138]
    0x27b7690: mov    rsi,rbx
    0x27b7693: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7698: mov    rax,QWORD PTR [rsp+0x20]
    0x27b769d: mov    rdi,QWORD PTR [rax]
    0x27b76a0: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b76a5: lea    rbp,[rsp+0x418]
    0x27b76ad: mov    rdi,rbp
    0x27b76b0: lea    rsi,[rsp+0x58]
    0x27b76b5: mov    edx,eax
    0x27b76b7: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b76bc: mov    rdi,rbp
    0x27b76bf: lea    r12,[rsp+0x138]
    0x27b76c7: mov    rsi,r12
    0x27b76ca: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b76cf: mov    rdi,rbp
    0x27b76d2: lea    rbp,[rsp+0x98]
    0x27b76da: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b76df: mov    rdi,r12
    0x27b76e2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b76e7: mov    rdi,r14
    0x27b76ea: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b76ef: mov    rdi,rbx
    0x27b76f2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b76f7: mov    rax,QWORD PTR [rsp+0x20]
    0x27b76fc: add    rax,0x8
    0x27b7700: mov    QWORD PTR [rsp+0x20],rax
    0x27b7705: mov    rcx,QWORD PTR [rsp+0x50]
    0x27b770a: cmp    rax,rcx
    0x27b770d: jne    27b7217
    0x27b7713: lea    rdi,[rsp+0xd8]
    0x27b771b: lea    rsi,[rsp+0x58]
    0x27b7720: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7725: lea    rdx,[rip+0x75d21e]        # 2f1494a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x8a>
    0x27b772c: lea    rdi,[rsp+0x188]
    0x27b7734: lea    rsi,[rsp+0x30]
    0x27b7739: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b773e: lea    rdi,[rsp+0x188]
    0x27b7746: lea    rsi,[rsp+0xd8]
    0x27b774e: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7753: lea    rdi,[rsp+0x188]
    0x27b775b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7760: lea    rdi,[rsp+0xd8]
    0x27b7768: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b776d: lea    rdi,[rsp+0x58]
    0x27b7772: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7777: lea    rdi,[rsp+0x30]
    0x27b777c: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b7781: jmp    27b7dba
    0x27b7786: xor    eax,eax
    0x27b7788: jmp    27b7dfd
    0x27b778d: lea    rdi,[rsp+0x30]
    0x27b7792: xor    edx,edx
    0x27b7794: mov    ecx,0x2
    0x27b7799: mov    rsi,r15
    0x27b779c: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b77a1: lea    rdx,[rip+0x75d216]        # 2f149be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xfe>
    0x27b77a8: lea    rdi,[rsp+0x170]
    0x27b77b0: lea    rsi,[rsp+0x30]
    0x27b77b5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b77ba: lea    rdi,[rsp+0x170]
    0x27b77c2: mov    esi,ebx
    0x27b77c4: call   1e5e2b0 <Lua::Table::Field const& Lua::Table::Field::operator=<unsigned int>(unsigned int)@plt>
    0x27b77c9: lea    rdi,[rsp+0x170]
    0x27b77d1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b77d6: mov    rdi,rbp
    0x27b77d9: call   1ed7850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::size() const@plt>
    0x27b77de: lea    rdi,[rsp+0x58]
    0x27b77e3: xor    ecx,ecx
    0x27b77e5: mov    rsi,r15
    0x27b77e8: mov    edx,eax
    0x27b77ea: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b77ef: mov    rdi,rbp
    0x27b77f2: call   1f6fea0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::begin() const@plt>
    0x27b77f7: mov    rbx,rax
    0x27b77fa: mov    rdi,rbp
    0x27b77fd: call   1fa0930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::end() const@plt>
    0x27b7802: mov    QWORD PTR [rsp+0x28],rbx
    0x27b7807: cmp    rbx,rax
    0x27b780a: je     27b7d4c
    0x27b7810: lea    rbx,[rsp+0x88]
    0x27b7818: lea    rbp,[rsp+0x98]
    0x27b7820: lea    r14,[rsp+0x78]
    0x27b7825: mov    QWORD PTR [rsp+0x68],rax
    0x27b782a: xor    edx,edx
    0x27b782c: mov    ecx,0x1
    0x27b7831: mov    rdi,rbx
    0x27b7834: mov    rsi,r15
    0x27b7837: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b783c: mov    rdi,rbp
    0x27b783f: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b7844: xor    ecx,ecx
    0x27b7846: mov    rdi,r14
    0x27b7849: mov    rsi,r15
    0x27b784c: mov    edx,eax
    0x27b784e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b7853: mov    rdi,rbp
    0x27b7856: call   1f085f0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b785b: mov    r12,rax
    0x27b785e: mov    rdi,rbp
    0x27b7861: call   1e8b360 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b7866: mov    rbx,rax
    0x27b7869: cmp    r12,rbx
    0x27b786c: je     27b7c6c
    0x27b7872: mov    DWORD PTR [rsp+0x44],0x1
    0x27b787a: mov    QWORD PTR [rsp+0x20],0xffffffffffffffff
    0x27b7883: movabs r14,0x100000000
    0x27b788d: mov    QWORD PTR [rsp+0x50],rbx
    0x27b7892: mov    esi,DWORD PTR [r12]
    0x27b7896: mov    rdi,r13
    0x27b7899: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x27b789e: mov    rbp,rax
    0x27b78a1: add    QWORD PTR [rsp+0x20],0x1
    0x27b78a7: test   rbp,rbp
    0x27b78aa: je     27b7c52
    0x27b78b0: mov    rdi,rbp
    0x27b78b3: call   1f23510 <GameCore::Definition::Discussion::GetProposalTypeHash() const@plt>
    0x27b78b8: mov    ebx,eax
    0x27b78ba: mov    rax,QWORD PTR [rsp+0x28]
    0x27b78bf: mov    rdi,QWORD PTR [rax]
    0x27b78c2: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b78c7: cmp    ebx,eax
    0x27b78c9: jne    27b7c4d
    0x27b78cf: xor    edx,edx
    0x27b78d1: mov    ecx,0x7
    0x27b78d6: lea    rdi,[rsp+0x10]
    0x27b78db: mov    rsi,r15
    0x27b78de: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b78e3: lea    rbx,[rsp+0x1b8]
    0x27b78eb: mov    rdi,rbp
    0x27b78ee: call   1e6a450 <GameCore::Definition::Discussion::GetName() const@plt>
    0x27b78f3: mov    rdi,rbx
    0x27b78f6: mov    rsi,rax
    0x27b78f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b78fe: mov    QWORD PTR [rsp+0x48],r14
    0x27b7903: mov    QWORD PTR [rsp+0x70],r13
    0x27b7908: mov    rdi,rbx
    0x27b790b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b7910: mov    r13,rax
    0x27b7913: lea    r14,[rsp+0x400]
    0x27b791b: mov    rdi,r14
    0x27b791e: lea    rsi,[rsp+0x10]
    0x27b7923: lea    rdx,[rip+0x7ae585]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27b792a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b792f: mov    rdi,r14
    0x27b7932: mov    rsi,r13
    0x27b7935: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b793a: mov    rdi,r14
    0x27b793d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7942: mov    rdi,rbx
    0x27b7945: call   1e2f960 <Localization::String::~String()@plt>
    0x27b794a: lea    rdi,[rsp+0xe8]
    0x27b7952: mov    rsi,QWORD PTR [rsp+0x20]
    0x27b7957: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b795c: mov    ebx,DWORD PTR [rax]
    0x27b795e: lea    rdi,[rsp+0x2b8]
    0x27b7966: lea    rsi,[rsp+0x10]
    0x27b796b: lea    rdx,[rip+0x77ca36]        # 2f343a8 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0xe8>
    0x27b7972: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7977: lea    r14,[rsp+0x2b8]
    0x27b797f: mov    rdi,r14
    0x27b7982: mov    esi,ebx
    0x27b7984: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b7989: mov    rdi,r14
    0x27b798c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7991: lea    rdi,[rsp+0x100]
    0x27b7999: mov    rsi,QWORD PTR [rsp+0x20]
    0x27b799e: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b79a3: mov    ebx,DWORD PTR [rax]
    0x27b79a5: lea    rdi,[rsp+0x2a0]
    0x27b79ad: lea    rsi,[rsp+0x10]
    0x27b79b2: lea    rdx,[rip+0x75d08e]        # 2f14a47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x187>
    0x27b79b9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b79be: lea    r14,[rsp+0x2a0]
    0x27b79c6: mov    rdi,r14
    0x27b79c9: mov    esi,ebx
    0x27b79cb: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b79d0: mov    rdi,r14
    0x27b79d3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b79d8: mov    rdi,rbp
    0x27b79db: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x27b79e0: mov    rbx,rax
    0x27b79e3: lea    rdi,[rsp+0x288]
    0x27b79eb: lea    rsi,[rsp+0x10]
    0x27b79f0: lea    rdx,[rip+0x7bdc2d]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27b79f7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b79fc: lea    r14,[rsp+0x288]
    0x27b7a04: mov    rdi,r14
    0x27b7a07: mov    rsi,rbx
    0x27b7a0a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b7a0f: mov    rdi,r14
    0x27b7a12: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7a17: mov    rdi,rbp
    0x27b7a1a: call   1e11ff0 <GameCore::Definition::Discussion::GetEmergencyTypeHash() const@plt>
    0x27b7a1f: mov    ebx,eax
    0x27b7a21: lea    rdi,[rsp+0x270]
    0x27b7a29: lea    rsi,[rsp+0x10]
    0x27b7a2e: lea    rdx,[rip+0x755283]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x27b7a35: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7a3a: lea    r14,[rsp+0x270]
    0x27b7a42: mov    rdi,r14
    0x27b7a45: mov    esi,ebx
    0x27b7a47: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b7a4c: mov    rdi,r14
    0x27b7a4f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7a54: mov    rdi,rbp
    0x27b7a57: call   1e6f620 <GameCore::Definition::Discussion::GetDescription() const@plt>
    0x27b7a5c: lea    rbx,[rsp+0x1b8]
    0x27b7a64: mov    rdi,rbx
    0x27b7a67: mov    rsi,rax
    0x27b7a6a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b7a6f: mov    rdi,rbx
    0x27b7a72: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b7a77: mov    rbx,rax
    0x27b7a7a: lea    rbp,[rsp+0x3e8]
    0x27b7a82: mov    rdi,rbp
    0x27b7a85: lea    rsi,[rsp+0x10]
    0x27b7a8a: lea    rdx,[rip+0x757033]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x27b7a91: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7a96: mov    rdi,rbp
    0x27b7a99: mov    rsi,rbx
    0x27b7a9c: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b7aa1: mov    rdi,rbp
    0x27b7aa4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7aa9: lea    rdi,[rsp+0x1b8]
    0x27b7ab1: call   1e2f960 <Localization::String::~String()@plt>
    0x27b7ab6: mov    rax,QWORD PTR [rsp+0x20]
    0x27b7abb: mov    rsi,rax
    0x27b7abe: shl    rsi,0x6
    0x27b7ac2: add    rsi,rax
    0x27b7ac5: lea    rdi,[rsp+0xb0]
    0x27b7acd: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b7ad2: mov    ebx,DWORD PTR [rax]
    0x27b7ad4: lea    rdi,[rsp+0x258]
    0x27b7adc: lea    rsi,[rsp+0x10]
    0x27b7ae1: lea    rdx,[rip+0x75cf59]        # 2f14a41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x181>
    0x27b7ae8: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7aed: lea    rbp,[rsp+0x258]
    0x27b7af5: mov    rdi,rbp
    0x27b7af8: mov    esi,ebx
    0x27b7afa: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b7aff: mov    rdi,rbp
    0x27b7b02: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7b07: mov    edx,0x40
    0x27b7b0c: xor    ecx,ecx
    0x27b7b0e: lea    rdi,[rsp+0x1b8]
    0x27b7b16: mov    rsi,r15
    0x27b7b19: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b7b1e: mov    r13,QWORD PTR [rsp+0x48]
    0x27b7b23: xor    ebp,ebp
    0x27b7b25: lea    r14,[rsp+0x3d0]
    0x27b7b2d: nop    DWORD PTR [rax]
    0x27b7b30: mov    rsi,r13
    0x27b7b33: sar    rsi,0x20
    0x27b7b37: lea    rdi,[rsp+0xb0]
    0x27b7b3f: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b7b44: mov    ebx,DWORD PTR [rax]
    0x27b7b46: mov    rdi,r14
    0x27b7b49: lea    rsi,[rsp+0x1b8]
    0x27b7b51: mov    edx,ebp
    0x27b7b53: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b7b58: mov    rdi,r14
    0x27b7b5b: mov    esi,ebx
    0x27b7b5d: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b7b62: add    rbp,0x1
    0x27b7b66: mov    rdi,r14
    0x27b7b69: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7b6e: movabs rax,0x100000000
    0x27b7b78: add    r13,rax
    0x27b7b7b: cmp    rbp,0x40
    0x27b7b7f: jb     27b7b30
    0x27b7b81: lea    rbp,[rsp+0x248]
    0x27b7b89: mov    rdi,rbp
    0x27b7b8c: lea    r14,[rsp+0x1b8]
    0x27b7b94: mov    rsi,r14
    0x27b7b97: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7b9c: lea    rbx,[rsp+0x3b8]
    0x27b7ba4: mov    rdi,rbx
    0x27b7ba7: lea    rsi,[rsp+0x10]
    0x27b7bac: lea    rdx,[rip+0x75cebd]        # 2f14a70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1b0>
    0x27b7bb3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7bb8: mov    rdi,rbx
    0x27b7bbb: mov    rsi,rbp
    0x27b7bbe: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7bc3: mov    rdi,rbx
    0x27b7bc6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7bcb: mov    rdi,rbp
    0x27b7bce: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7bd3: mov    rdi,r14
    0x27b7bd6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7bdb: lea    rdi,[rsp+0x128]
    0x27b7be3: lea    rsi,[rsp+0x10]
    0x27b7be8: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7bed: mov    r13,QWORD PTR [rsp+0x70]
    0x27b7bf2: lea    r14,[rsp+0x3a0]
    0x27b7bfa: mov    rdi,r14
    0x27b7bfd: lea    rsi,[rsp+0x78]
    0x27b7c02: mov    ebp,DWORD PTR [rsp+0x44]
    0x27b7c06: mov    edx,ebp
    0x27b7c08: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b7c0d: mov    rdi,r14
    0x27b7c10: lea    rbx,[rsp+0x128]
    0x27b7c18: mov    rsi,rbx
    0x27b7c1b: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7c20: mov    rdi,r14
    0x27b7c23: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7c28: mov    rdi,rbx
    0x27b7c2b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7c30: add    ebp,0x1
    0x27b7c33: mov    DWORD PTR [rsp+0x44],ebp
    0x27b7c37: lea    rdi,[rsp+0x10]
    0x27b7c3c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7c41: mov    rbx,QWORD PTR [rsp+0x50]
    0x27b7c46: mov    r14,QWORD PTR [rsp+0x48]
    0x27b7c4b: jmp    27b7c52
    0x27b7c4d: mov    rbx,QWORD PTR [rsp+0x50]
    0x27b7c52: add    r12,0x4
    0x27b7c56: movabs rax,0x4100000000
    0x27b7c60: add    r14,rax
    0x27b7c63: cmp    r12,rbx
    0x27b7c66: jne    27b7892
    0x27b7c6c: lea    r12,[rsp+0x238]
    0x27b7c74: mov    rdi,r12
    0x27b7c77: lea    r14,[rsp+0x78]
    0x27b7c7c: mov    rsi,r14
    0x27b7c7f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7c84: lea    rbx,[rsp+0x88]
    0x27b7c8c: lea    rbp,[rsp+0x388]
    0x27b7c94: mov    rdi,rbp
    0x27b7c97: mov    rsi,rbx
    0x27b7c9a: lea    rdx,[rip+0x75cdbf]        # 2f14a60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1a0>
    0x27b7ca1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7ca6: mov    rdi,rbp
    0x27b7ca9: mov    rsi,r12
    0x27b7cac: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7cb1: mov    rdi,rbp
    0x27b7cb4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7cb9: mov    rdi,r12
    0x27b7cbc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7cc1: lea    rdi,[rsp+0x118]
    0x27b7cc9: mov    rsi,rbx
    0x27b7ccc: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7cd1: mov    rax,QWORD PTR [rsp+0x28]
    0x27b7cd6: mov    rdi,QWORD PTR [rax]
    0x27b7cd9: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b7cde: lea    rbp,[rsp+0x370]
    0x27b7ce6: mov    rdi,rbp
    0x27b7ce9: lea    rsi,[rsp+0x58]
    0x27b7cee: mov    edx,eax
    0x27b7cf0: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b7cf5: mov    rdi,rbp
    0x27b7cf8: lea    r12,[rsp+0x118]
    0x27b7d00: mov    rsi,r12
    0x27b7d03: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7d08: mov    rdi,rbp
    0x27b7d0b: lea    rbp,[rsp+0x98]
    0x27b7d13: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7d18: mov    rdi,r12
    0x27b7d1b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7d20: mov    rdi,r14
    0x27b7d23: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7d28: mov    rdi,rbx
    0x27b7d2b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7d30: mov    rax,QWORD PTR [rsp+0x28]
    0x27b7d35: add    rax,0x8
    0x27b7d39: mov    QWORD PTR [rsp+0x28],rax
    0x27b7d3e: mov    rcx,QWORD PTR [rsp+0x68]
    0x27b7d43: cmp    rax,rcx
    0x27b7d46: jne    27b782a
    0x27b7d4c: lea    rdi,[rsp+0xc8]
    0x27b7d54: lea    rsi,[rsp+0x58]
    0x27b7d59: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b7d5e: lea    rdx,[rip+0x75cbe5]        # 2f1494a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x8a>
    0x27b7d65: lea    rdi,[rsp+0x158]
    0x27b7d6d: lea    rsi,[rsp+0x30]
    0x27b7d72: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7d77: lea    rdi,[rsp+0x158]
    0x27b7d7f: lea    rsi,[rsp+0xc8]
    0x27b7d87: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b7d8c: lea    rdi,[rsp+0x158]
    0x27b7d94: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7d99: lea    rdi,[rsp+0xc8]
    0x27b7da1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7da6: lea    rdi,[rsp+0x58]
    0x27b7dab: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7db0: lea    rdi,[rsp+0x30]
    0x27b7db5: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b7dba: lea    rdi,[rsp+0x30]
    0x27b7dbf: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7dc4: lea    rdi,[rsp+0xb0]
    0x27b7dcc: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b7dd1: lea    rdi,[rsp+0xe8]
    0x27b7dd9: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b7dde: lea    rdi,[rsp+0x100]
    0x27b7de6: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b7deb: lea    rdi,[rsp+0x98]
    0x27b7df3: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b7df8: mov    eax,0x1
    0x27b7dfd: add    rsp,0x4d8
    0x27b7e04: pop    rbx
    0x27b7e05: pop    r12
    0x27b7e07: pop    r13
    0x27b7e09: pop    r14
    0x27b7e0b: pop    r15
    0x27b7e0d: pop    rbp
    0x27b7e0e: ret
    0x27b7e0f: mov    rbx,rax
    0x27b7e12: lea    rdi,[rsp+0x158]
    0x27b7e1a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7e1f: lea    rdi,[rsp+0xc8]
    0x27b7e27: jmp    27b81d3
    0x27b7e2c: mov    rbx,rax
    0x27b7e2f: lea    rdi,[rsp+0xc8]
    0x27b7e37: jmp    27b81d3
    0x27b7e3c: mov    rbx,rax
    0x27b7e3f: jmp    27b81d8
    0x27b7e44: mov    rbx,rax
    0x27b7e47: lea    rdi,[rsp+0x188]
    0x27b7e4f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7e54: jmp    27b7e59
    0x27b7e56: mov    rbx,rax
    0x27b7e59: lea    rdi,[rsp+0xd8]
    0x27b7e61: jmp    27b81d3
    0x27b7e66: mov    rbx,rax
    0x27b7e69: jmp    27b81d8
    0x27b7e6e: mov    rbx,rax
    0x27b7e71: jmp    27b81e2
    0x27b7e76: mov    rbx,rax
    0x27b7e79: lea    rdi,[rsp+0x170]
    0x27b7e81: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7e86: jmp    27b81e2
    0x27b7e8b: jmp    27b7ec0
    0x27b7e8d: mov    rbx,rax
    0x27b7e90: jmp    27b81e2
    0x27b7e95: mov    rbx,rax
    0x27b7e98: jmp    27b81e2
    0x27b7e9d: mov    rbx,rax
    0x27b7ea0: lea    rdi,[rsp+0x1a0]
    0x27b7ea8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7ead: jmp    27b81e2
    0x27b7eb2: jmp    27b7ec0
    0x27b7eb4: mov    rbx,rax
    0x27b7eb7: jmp    27b81e2
    0x27b7ebc: jmp    27b7ec0
    0x27b7ebe: jmp    27b7ec0
    0x27b7ec0: mov    rbx,rax
    0x27b7ec3: jmp    27b81ec
    0x27b7ec8: mov    rbx,rax
    0x27b7ecb: jmp    27b81f9
    0x27b7ed0: mov    rbx,rax
    0x27b7ed3: jmp    27b8206
    0x27b7ed8: mov    rbx,rax
    0x27b7edb: jmp    27b8213
    0x27b7ee0: mov    rbx,rax
    0x27b7ee3: lea    rdi,[rsp+0x3a0]
    0x27b7eeb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7ef0: jmp    27b7ef5
    0x27b7ef2: mov    rbx,rax
    0x27b7ef5: lea    rdi,[rsp+0x128]
    0x27b7efd: jmp    27b81a8
    0x27b7f02: mov    rbx,rax
    0x27b7f05: lea    rdi,[rsp+0x3b8]
    0x27b7f0d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7f12: jmp    27b7f17
    0x27b7f14: mov    rbx,rax
    0x27b7f17: lea    rdi,[rsp+0x248]
    0x27b7f1f: jmp    27b806f
    0x27b7f24: jmp    27b819d
    0x27b7f29: jmp    27b81b4
    0x27b7f2e: mov    rbx,rax
    0x27b7f31: lea    rdi,[rsp+0x258]
    0x27b7f39: jmp    27b813f
    0x27b7f3e: mov    rbx,rax
    0x27b7f41: lea    rdi,[rsp+0x3e8]
    0x27b7f49: jmp    27b8151
    0x27b7f4e: mov    rbx,rax
    0x27b7f51: lea    rdi,[rsp+0x370]
    0x27b7f59: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7f5e: jmp    27b7f63
    0x27b7f60: mov    rbx,rax
    0x27b7f63: lea    rdi,[rsp+0x118]
    0x27b7f6b: jmp    27b81bc
    0x27b7f70: mov    rbx,rax
    0x27b7f73: lea    rdi,[rsp+0x270]
    0x27b7f7b: jmp    27b813f
    0x27b7f80: mov    rbx,rax
    0x27b7f83: lea    rdi,[rsp+0x388]
    0x27b7f8b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7f90: lea    rdi,[rsp+0x238]
    0x27b7f98: jmp    27b81bc
    0x27b7f9d: mov    rbx,rax
    0x27b7fa0: lea    rdi,[rsp+0x238]
    0x27b7fa8: jmp    27b81bc
    0x27b7fad: mov    rbx,rax
    0x27b7fb0: lea    rdi,[rsp+0x288]
    0x27b7fb8: jmp    27b813f
    0x27b7fbd: mov    rbx,rax
    0x27b7fc0: lea    rdi,[rsp+0x2a0]
    0x27b7fc8: jmp    27b813f
    0x27b7fcd: mov    rbx,rax
    0x27b7fd0: lea    rdi,[rsp+0x2b8]
    0x27b7fd8: jmp    27b813f
    0x27b7fdd: mov    rbx,rax
    0x27b7fe0: lea    rdi,[rsp+0x400]
    0x27b7fe8: jmp    27b8151
    0x27b7fed: mov    rbx,rax
    0x27b7ff0: lea    rdi,[rsp+0x448]
    0x27b7ff8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7ffd: jmp    27b8002
    0x27b7fff: mov    rbx,rax
    0x27b8002: lea    rdi,[rsp+0x148]
    0x27b800a: jmp    27b81a8
    0x27b800f: mov    rbx,rax
    0x27b8012: jmp    27b81c1
    0x27b8017: mov    rbx,rax
    0x27b801a: lea    rdi,[rsp+0x460]
    0x27b8022: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8027: jmp    27b802c
    0x27b8029: mov    rbx,rax
    0x27b802c: lea    rdi,[rsp+0x2e0]
    0x27b8034: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8039: jmp    27b803e
    0x27b803b: mov    rbx,rax
    0x27b803e: lea    rdi,[rsp+0x2f0]
    0x27b8046: jmp    27b806f
    0x27b8048: jmp    27b819d
    0x27b804d: jmp    27b8177
    0x27b8052: mov    rbx,rax
    0x27b8055: lea    rdi,[rsp+0x478]
    0x27b805d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8062: jmp    27b8067
    0x27b8064: mov    rbx,rax
    0x27b8067: lea    rdi,[rsp+0x300]
    0x27b806f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8074: jmp    27b81a0
    0x27b8079: jmp    27b81b4
    0x27b807e: jmp    27b819d
    0x27b8083: mov    rbx,rax
    0x27b8086: lea    rdi,[rsp+0x418]
    0x27b808e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8093: jmp    27b809d
    0x27b8095: jmp    27b81b4
    0x27b809a: mov    rbx,rax
    0x27b809d: lea    rdi,[rsp+0x138]
    0x27b80a5: jmp    27b81bc
    0x27b80aa: mov    rbx,rax
    0x27b80ad: lea    rdi,[rsp+0x310]
    0x27b80b5: jmp    27b813f
    0x27b80ba: mov    rbx,rax
    0x27b80bd: jmp    27b81c1
    0x27b80c2: mov    rbx,rax
    0x27b80c5: lea    rdi,[rsp+0x430]
    0x27b80cd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b80d2: lea    rdi,[rsp+0x2d0]
    0x27b80da: jmp    27b81bc
    0x27b80df: mov    rbx,rax
    0x27b80e2: lea    rdi,[rsp+0x490]
    0x27b80ea: jmp    27b8151
    0x27b80ec: mov    rbx,rax
    0x27b80ef: lea    rdi,[rsp+0x2d0]
    0x27b80f7: jmp    27b81bc
    0x27b80fc: mov    rbx,rax
    0x27b80ff: lea    rdi,[rsp+0x328]
    0x27b8107: jmp    27b813f
    0x27b8109: jmp    27b816b
    0x27b810b: mov    rbx,rax
    0x27b810e: lea    rdi,[rsp+0x340]
    0x27b8116: jmp    27b813f
    0x27b8118: mov    rbx,rax
    0x27b811b: jmp    27b81d8
    0x27b8120: jmp    27b8177
    0x27b8122: jmp    27b81b4
    0x27b8127: mov    rbx,rax
    0x27b812a: lea    rdi,[rsp+0x358]
    0x27b8132: jmp    27b813f
    0x27b8134: mov    rbx,rax
    0x27b8137: lea    rdi,[rsp+0x4a8]
    0x27b813f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8144: jmp    27b81b7
    0x27b8146: mov    rbx,rax
    0x27b8149: lea    rdi,[rsp+0x4c0]
    0x27b8151: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8156: jmp    27b817a
    0x27b8158: mov    rbx,rax
    0x27b815b: jmp    27b81c1
    0x27b815d: mov    rbx,rax
    0x27b8160: jmp    27b81c1
    0x27b8162: jmp    27b8177
    0x27b8164: jmp    27b81b4
    0x27b8166: mov    rbx,rax
    0x27b8169: jmp    27b81c1
    0x27b816b: mov    rbx,rax
    0x27b816e: jmp    27b81cb
    0x27b8170: mov    rbx,rax
    0x27b8173: jmp    27b81d8
    0x27b8175: jmp    27b81b4
    0x27b8177: mov    rbx,rax
    0x27b817a: lea    rdi,[rsp+0x1b8]
    0x27b8182: call   1e2f960 <Localization::String::~String()@plt>
    0x27b8187: jmp    27b81b7
    0x27b8189: jmp    27b81b4
    0x27b818b: mov    rbx,rax
    0x27b818e: lea    rdi,[rsp+0x3d0]
    0x27b8196: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b819b: jmp    27b81a0
    0x27b819d: mov    rbx,rax
    0x27b81a0: lea    rdi,[rsp+0x1b8]
    0x27b81a8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b81ad: jmp    27b81b7
    0x27b81af: mov    rbx,rax
    0x27b81b2: jmp    27b81c1
    0x27b81b4: mov    rbx,rax
    0x27b81b7: lea    rdi,[rsp+0x10]
    0x27b81bc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b81c1: lea    rdi,[rsp+0x78]
    0x27b81c6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b81cb: lea    rdi,[rsp+0x88]
    0x27b81d3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b81d8: lea    rdi,[rsp+0x58]
    0x27b81dd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b81e2: lea    rdi,[rsp+0x30]
    0x27b81e7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b81ec: lea    rdi,[rsp+0xb0]
    0x27b81f4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b81f9: lea    rdi,[rsp+0xe8]
    0x27b8201: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8206: lea    rdi,[rsp+0x100]
    0x27b820e: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8213: lea    rdi,[rsp+0x98]
    0x27b821b: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8220: mov    rdi,rbx
    0x27b8223: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b70b0";
}
// XP2 pending 0x27b8230
int32 GameCore::Cache::Lua::IWorldCongress::lGetEmergencies(lua_State * L) {
    /* XP2 assembly
    0x27b8230: push   rbp
    0x27b8231: push   r15
    0x27b8233: push   r14
    0x27b8235: push   r13
    0x27b8237: push   r12
    0x27b8239: push   rbx
    0x27b823a: sub    rsp,0x2f8
    0x27b8241: mov    rbp,rdi
    0x27b8244: mov    esi,0x1
    0x27b8249: mov    edx,0x1
    0x27b824e: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b8253: mov    rbx,rax
    0x27b8256: mov    esi,0x2
    0x27b825b: mov    rdi,rbp
    0x27b825e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b8263: mov    r14d,eax
    0x27b8266: test   rbx,rbx
    0x27b8269: je     27b88e9
    0x27b826f: lea    rdi,[rsp+0xb8]
    0x27b8277: call   1ec2210 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b827c: lea    rdi,[rsp+0x140]
    0x27b8284: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b8289: lea    rdi,[rsp+0xa0]
    0x27b8291: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b8296: lea    rdi,[rsp+0x88]
    0x27b829e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b82a3: mov    DWORD PTR [rsp],0x1
    0x27b82aa: lea    rsi,[rsp+0xb8]
    0x27b82b2: lea    rdx,[rsp+0x140]
    0x27b82ba: lea    rcx,[rsp+0xa0]
    0x27b82c2: lea    r9,[rsp+0x88]
    0x27b82ca: mov    rdi,rbx
    0x27b82cd: mov    r8d,r14d
    0x27b82d0: call   1e03700 <GameCore::Cache::Congress::Manager::GetDiscussions(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, bool) const@plt>
    0x27b82d5: mov    ebx,eax
    0x27b82d7: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x27b82dc: mov    r14,rax
    0x27b82df: call   1e91da0 <GameCore::Definitions::GetProposalTypeDefinitions()@plt>
    0x27b82e4: mov    r15,rax
    0x27b82e7: lea    rdi,[rsp+0x38]
    0x27b82ec: xor    edx,edx
    0x27b82ee: mov    ecx,0x2
    0x27b82f3: mov    rsi,rbp
    0x27b82f6: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b82fb: lea    rdx,[rip+0x75c6bc]        # 2f149be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0xfe>
    0x27b8302: lea    rdi,[rsp+0x128]
    0x27b830a: lea    rsi,[rsp+0x38]
    0x27b830f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8314: lea    rdi,[rsp+0x128]
    0x27b831c: mov    esi,ebx
    0x27b831e: call   1e5e2b0 <Lua::Table::Field const& Lua::Table::Field::operator=<unsigned int>(unsigned int)@plt>
    0x27b8323: lea    rdi,[rsp+0x128]
    0x27b832b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8330: cmp    ebx,0x2c2337c1
    0x27b8336: jne    27b889a
    0x27b833c: mov    rdi,r15
    0x27b833f: call   1ed7850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::size() const@plt>
    0x27b8344: lea    rdi,[rsp+0x58]
    0x27b8349: xor    ecx,ecx
    0x27b834b: mov    QWORD PTR [rsp+0x20],rbp
    0x27b8350: mov    rsi,rbp
    0x27b8353: mov    edx,eax
    0x27b8355: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b835a: mov    rdi,r15
    0x27b835d: call   1f6fea0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::begin() const@plt>
    0x27b8362: mov    rbx,rax
    0x27b8365: mov    rdi,r15
    0x27b8368: call   1fa0930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::end() const@plt>
    0x27b836d: mov    r12,rax
    0x27b8370: mov    QWORD PTR [rsp+0x18],rbx
    0x27b8375: cmp    rbx,r12
    0x27b8378: je     27b883f
    0x27b837e: lea    r15,[rsp+0x100]
    0x27b8386: lea    rbp,[rip+0x75c59d]        # 2f1492a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x6a>
    0x27b838d: mov    QWORD PTR [rsp+0x68],r12
    0x27b8392: xor    edx,edx
    0x27b8394: mov    ecx,0x2
    0x27b8399: mov    rdi,r15
    0x27b839c: mov    rsi,QWORD PTR [rsp+0x20]
    0x27b83a1: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b83a6: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x27b83ab: mov    rdi,rax
    0x27b83ae: call   1f0a8a0 <GameCore::Game::GlobalParameters::FAVOR_COST_FOR_EMERGENCY() const@plt>
    0x27b83b3: mov    ebx,eax
    0x27b83b5: lea    r13,[rsp+0x260]
    0x27b83bd: mov    rdi,r13
    0x27b83c0: mov    rsi,r15
    0x27b83c3: mov    rdx,rbp
    0x27b83c6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b83cb: mov    rdi,r13
    0x27b83ce: mov    esi,ebx
    0x27b83d0: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b83d5: mov    rdi,r13
    0x27b83d8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b83dd: lea    rbx,[rsp+0xb8]
    0x27b83e5: mov    rdi,rbx
    0x27b83e8: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b83ed: xor    ecx,ecx
    0x27b83ef: lea    rdi,[rsp+0x48]
    0x27b83f4: mov    rsi,QWORD PTR [rsp+0x20]
    0x27b83f9: mov    edx,eax
    0x27b83fb: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8400: mov    rdi,rbx
    0x27b8403: call   1f085f0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b8408: mov    rbp,rax
    0x27b840b: mov    rdi,rbx
    0x27b840e: call   1e8b360 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b8413: mov    r12,rax
    0x27b8416: cmp    rbp,r12
    0x27b8419: je     27b8753
    0x27b841f: sub    r12,rbp
    0x27b8422: mov    r15d,0x1
    0x27b8428: xor    r13d,r13d
    0x27b842b: mov    QWORD PTR [rsp+0x70],r14
    0x27b8430: mov    QWORD PTR [rsp+0x30],rbp
    0x27b8435: mov    esi,DWORD PTR [rbp+r13*4+0x0]
    0x27b843a: mov    rdi,r14
    0x27b843d: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x27b8442: mov    r14,rax
    0x27b8445: test   r14,r14
    0x27b8448: je     27b8740
    0x27b844e: mov    rdi,r14
    0x27b8451: call   1f23510 <GameCore::Definition::Discussion::GetProposalTypeHash() const@plt>
    0x27b8456: mov    ebx,eax
    0x27b8458: mov    rax,QWORD PTR [rsp+0x18]
    0x27b845d: mov    rdi,QWORD PTR [rax]
    0x27b8460: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b8465: cmp    ebx,eax
    0x27b8467: jne    27b8740
    0x27b846d: xor    edx,edx
    0x27b846f: mov    ecx,0x8
    0x27b8474: lea    rdi,[rsp+0x8]
    0x27b8479: mov    rsi,QWORD PTR [rsp+0x20]
    0x27b847e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8483: lea    rbx,[rsp+0x278]
    0x27b848b: mov    rdi,r14
    0x27b848e: call   1e6a450 <GameCore::Definition::Discussion::GetName() const@plt>
    0x27b8493: mov    rdi,rbx
    0x27b8496: mov    rsi,rax
    0x27b8499: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b849e: mov    DWORD PTR [rsp+0x2c],r15d
    0x27b84a3: mov    rdi,rbx
    0x27b84a6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b84ab: mov    rbx,rax
    0x27b84ae: lea    r15,[rsp+0x248]
    0x27b84b6: mov    rdi,r15
    0x27b84b9: lea    rsi,[rsp+0x8]
    0x27b84be: lea    rdx,[rip+0x7ad9ea]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27b84c5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b84ca: mov    rdi,r15
    0x27b84cd: mov    rsi,rbx
    0x27b84d0: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b84d5: mov    rdi,r15
    0x27b84d8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b84dd: lea    rdi,[rsp+0x278]
    0x27b84e5: call   1e2f960 <Localization::String::~String()@plt>
    0x27b84ea: lea    rdi,[rsp+0xa0]
    0x27b84f2: mov    rsi,r13
    0x27b84f5: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b84fa: mov    ebx,DWORD PTR [rax]
    0x27b84fc: lea    rbp,[rsp+0x230]
    0x27b8504: mov    rdi,rbp
    0x27b8507: lea    rsi,[rsp+0x8]
    0x27b850c: lea    rdx,[rip+0x77be95]        # 2f343a8 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0xe8>
    0x27b8513: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8518: lea    r15,[rsp+0x200]
    0x27b8520: mov    rdi,rbp
    0x27b8523: mov    esi,ebx
    0x27b8525: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b852a: mov    rdi,rbp
    0x27b852d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8532: mov    rdi,r14
    0x27b8535: call   1e6f620 <GameCore::Definition::Discussion::GetDescription() const@plt>
    0x27b853a: lea    rbx,[rsp+0x278]
    0x27b8542: mov    rdi,rbx
    0x27b8545: mov    rsi,rax
    0x27b8548: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b854d: mov    rdi,rbx
    0x27b8550: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b8555: mov    rbx,rax
    0x27b8558: lea    rbp,[rsp+0x218]
    0x27b8560: mov    rdi,rbp
    0x27b8563: lea    rsi,[rsp+0x8]
    0x27b8568: lea    rdx,[rip+0x756555]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x27b856f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8574: mov    rdi,rbp
    0x27b8577: mov    rsi,rbx
    0x27b857a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b857f: mov    rdi,rbp
    0x27b8582: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8587: lea    rdi,[rsp+0x278]
    0x27b858f: call   1e2f960 <Localization::String::~String()@plt>
    0x27b8594: mov    rax,QWORD PTR [rsp+0x30]
    0x27b8599: mov    ebx,DWORD PTR [rax+r13*4]
    0x27b859d: mov    rdi,r15
    0x27b85a0: lea    rsi,[rsp+0x8]
    0x27b85a5: lea    rdx,[rip+0x7a8c72]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x27b85ac: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b85b1: mov    rdi,r15
    0x27b85b4: mov    esi,ebx
    0x27b85b6: call   1e0f470 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::DiscussionTypes>(GameCore::DiscussionTypes)@plt>
    0x27b85bb: mov    rdi,r15
    0x27b85be: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b85c3: mov    rdi,r14
    0x27b85c6: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x27b85cb: mov    rbx,rax
    0x27b85ce: lea    rdi,[rsp+0x1a0]
    0x27b85d6: lea    rsi,[rsp+0x8]
    0x27b85db: lea    rdx,[rip+0x7bd042]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27b85e2: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b85e7: lea    rbp,[rsp+0x1a0]
    0x27b85ef: mov    rdi,rbp
    0x27b85f2: mov    rsi,rbx
    0x27b85f5: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b85fa: mov    rdi,rbp
    0x27b85fd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8602: mov    rdi,r14
    0x27b8605: call   1e11ff0 <GameCore::Definition::Discussion::GetEmergencyTypeHash() const@plt>
    0x27b860a: mov    ebx,eax
    0x27b860c: lea    rdi,[rsp+0x188]
    0x27b8614: lea    rsi,[rsp+0x8]
    0x27b8619: lea    rdx,[rip+0x754698]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x27b8620: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8625: lea    rbp,[rsp+0x188]
    0x27b862d: mov    rdi,rbp
    0x27b8630: mov    esi,ebx
    0x27b8632: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b8637: mov    rdi,rbp
    0x27b863a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b863f: lea    rdi,[rsp+0x88]
    0x27b8647: mov    rsi,r13
    0x27b864a: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b864f: mov    ebx,DWORD PTR [rax]
    0x27b8651: lea    rdi,[rsp+0x170]
    0x27b8659: lea    rsi,[rsp+0x8]
    0x27b865e: lea    rdx,[rip+0x7ca32a]        # 2f8298f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x8f>
    0x27b8665: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b866a: xor    esi,esi
    0x27b866c: cmp    ebx,0xffffffff
    0x27b866f: setne  sil
    0x27b8673: lea    rbx,[rsp+0x170]
    0x27b867b: mov    rdi,rbx
    0x27b867e: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x27b8683: mov    rdi,rbx
    0x27b8686: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b868b: lea    rdi,[rsp+0x88]
    0x27b8693: mov    rsi,r13
    0x27b8696: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b869b: mov    ebx,DWORD PTR [rax]
    0x27b869d: lea    rdi,[rsp+0x158]
    0x27b86a5: lea    rsi,[rsp+0x8]
    0x27b86aa: lea    rdx,[rip+0x75c3cb]        # 2f14a7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1bc>
    0x27b86b1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b86b6: lea    rbp,[rsp+0x158]
    0x27b86be: mov    rdi,rbp
    0x27b86c1: mov    esi,ebx
    0x27b86c3: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b86c8: mov    rdi,rbp
    0x27b86cb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b86d0: lea    rdi,[rsp+0xf0]
    0x27b86d8: lea    rsi,[rsp+0x8]
    0x27b86dd: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b86e2: lea    rbp,[rsp+0x1e8]
    0x27b86ea: mov    rdi,rbp
    0x27b86ed: lea    rsi,[rsp+0x48]
    0x27b86f2: mov    r15d,DWORD PTR [rsp+0x2c]
    0x27b86f7: mov    edx,r15d
    0x27b86fa: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b86ff: mov    rdi,rbp
    0x27b8702: lea    rbx,[rsp+0xf0]
    0x27b870a: mov    rsi,rbx
    0x27b870d: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b8712: mov    rdi,rbp
    0x27b8715: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b871a: mov    rdi,rbx
    0x27b871d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8722: add    r15d,0x1
    0x27b8726: lea    rdi,[rsp+0x8]
    0x27b872b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8730: mov    rbp,QWORD PTR [rsp+0x30]
    0x27b8735: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b8740: add    r13,0x1
    0x27b8744: add    r12,0xfffffffffffffffc
    0x27b8748: mov    r14,QWORD PTR [rsp+0x70]
    0x27b874d: jne    27b8435
    0x27b8753: lea    rdi,[rsp+0xe0]
    0x27b875b: lea    rsi,[rsp+0x48]
    0x27b8760: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b8765: mov    r12,QWORD PTR [rsp+0x68]
    0x27b876a: lea    r15,[rsp+0x100]
    0x27b8772: lea    r13,[rip+0x75c1b1]        # 2f1492a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x6a>
    0x27b8779: mov    rbp,r13
    0x27b877c: lea    r13,[rsp+0x1d0]
    0x27b8784: mov    rdi,r13
    0x27b8787: mov    rsi,r15
    0x27b878a: lea    rdx,[rip+0x75c2cf]        # 2f14a60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1a0>
    0x27b8791: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8796: mov    rdi,r13
    0x27b8799: lea    rbx,[rsp+0xe0]
    0x27b87a1: mov    rsi,rbx
    0x27b87a4: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b87a9: mov    rdi,r13
    0x27b87ac: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b87b1: mov    rdi,rbx
    0x27b87b4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b87b9: lea    rdi,[rsp+0xd0]
    0x27b87c1: mov    rsi,r15
    0x27b87c4: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b87c9: mov    r13,rbp
    0x27b87cc: mov    rax,QWORD PTR [rsp+0x18]
    0x27b87d1: mov    rdi,QWORD PTR [rax]
    0x27b87d4: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b87d9: lea    rbp,[rsp+0x1b8]
    0x27b87e1: mov    rdi,rbp
    0x27b87e4: lea    rsi,[rsp+0x58]
    0x27b87e9: mov    edx,eax
    0x27b87eb: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b87f0: mov    rdi,rbp
    0x27b87f3: lea    rbx,[rsp+0xd0]
    0x27b87fb: mov    rsi,rbx
    0x27b87fe: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b8803: mov    rdi,rbp
    0x27b8806: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b880b: mov    rdi,rbx
    0x27b880e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8813: lea    rdi,[rsp+0x48]
    0x27b8818: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b881d: mov    rdi,r15
    0x27b8820: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8825: mov    rax,QWORD PTR [rsp+0x18]
    0x27b882a: add    rax,0x8
    0x27b882e: mov    QWORD PTR [rsp+0x18],rax
    0x27b8833: cmp    rax,r12
    0x27b8836: mov    rbp,r13
    0x27b8839: jne    27b8392
    0x27b883f: lea    rdi,[rsp+0x78]
    0x27b8844: lea    rsi,[rsp+0x58]
    0x27b8849: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b884e: lea    rdx,[rip+0x75c0f5]        # 2f1494a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x8a>
    0x27b8855: lea    rdi,[rsp+0x110]
    0x27b885d: lea    rsi,[rsp+0x38]
    0x27b8862: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8867: lea    rdi,[rsp+0x110]
    0x27b886f: lea    rsi,[rsp+0x78]
    0x27b8874: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b8879: lea    rdi,[rsp+0x110]
    0x27b8881: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8886: lea    rdi,[rsp+0x78]
    0x27b888b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8890: lea    rdi,[rsp+0x58]
    0x27b8895: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b889a: lea    rdi,[rsp+0x38]
    0x27b889f: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b88a4: lea    rdi,[rsp+0x38]
    0x27b88a9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b88ae: lea    rdi,[rsp+0x88]
    0x27b88b6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b88bb: lea    rdi,[rsp+0xa0]
    0x27b88c3: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b88c8: lea    rdi,[rsp+0x140]
    0x27b88d0: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b88d5: lea    rdi,[rsp+0xb8]
    0x27b88dd: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b88e2: mov    eax,0x1
    0x27b88e7: jmp    27b88eb
    0x27b88e9: xor    eax,eax
    0x27b88eb: add    rsp,0x2f8
    0x27b88f2: pop    rbx
    0x27b88f3: pop    r12
    0x27b88f5: pop    r13
    0x27b88f7: pop    r14
    0x27b88f9: pop    r15
    0x27b88fb: pop    rbp
    0x27b88fc: ret
    0x27b88fd: mov    rbx,rax
    0x27b8900: lea    rdi,[rsp+0x110]
    0x27b8908: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b890d: jmp    27b8912
    0x27b890f: mov    rbx,rax
    0x27b8912: lea    rdi,[rsp+0x78]
    0x27b8917: jmp    27b8ac7
    0x27b891c: mov    rbx,rax
    0x27b891f: jmp    27b8acc
    0x27b8924: jmp    27b8973
    0x27b8926: mov    rbx,rax
    0x27b8929: lea    rdi,[rsp+0x128]
    0x27b8931: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8936: jmp    27b8ad6
    0x27b893b: mov    rbx,rax
    0x27b893e: jmp    27b8ae0
    0x27b8943: mov    rbx,rax
    0x27b8946: jmp    27b8ae0
    0x27b894b: mov    rbx,rax
    0x27b894e: jmp    27b8ae0
    0x27b8953: mov    rbx,rax
    0x27b8956: jmp    27b8ae0
    0x27b895b: mov    rbx,rax
    0x27b895e: jmp    27b8aed
    0x27b8963: mov    rbx,rax
    0x27b8966: jmp    27b8afa
    0x27b896b: mov    rbx,rax
    0x27b896e: jmp    27b8b07
    0x27b8973: mov    rbx,rax
    0x27b8976: jmp    27b8ad6
    0x27b897b: mov    rbx,rax
    0x27b897e: lea    rdi,[rsp+0x1e8]
    0x27b8986: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b898b: jmp    27b8990
    0x27b898d: mov    rbx,rax
    0x27b8990: lea    rdi,[rsp+0xf0]
    0x27b8998: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b899d: jmp    27b8aab
    0x27b89a2: mov    rbx,rax
    0x27b89a5: lea    rdi,[rsp+0x1b8]
    0x27b89ad: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b89b2: jmp    27b89b7
    0x27b89b4: mov    rbx,rax
    0x27b89b7: lea    rdi,[rsp+0xd0]
    0x27b89bf: jmp    27b8ab0
    0x27b89c4: mov    rbx,rax
    0x27b89c7: lea    rdi,[rsp+0x158]
    0x27b89cf: jmp    27b8a4a
    0x27b89d1: mov    rbx,rax
    0x27b89d4: lea    rdi,[rsp+0x1d0]
    0x27b89dc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b89e1: lea    rdi,[rsp+0xe0]
    0x27b89e9: jmp    27b8ab0
    0x27b89ee: mov    rbx,rax
    0x27b89f1: lea    rdi,[rsp+0x170]
    0x27b89f9: jmp    27b8a4a
    0x27b89fb: mov    rbx,rax
    0x27b89fe: lea    rdi,[rsp+0xe0]
    0x27b8a06: jmp    27b8ab0
    0x27b8a0b: mov    rbx,rax
    0x27b8a0e: lea    rdi,[rsp+0x188]
    0x27b8a16: jmp    27b8a4a
    0x27b8a18: mov    rbx,rax
    0x27b8a1b: lea    rdi,[rsp+0x1a0]
    0x27b8a23: jmp    27b8a4a
    0x27b8a25: mov    rbx,rax
    0x27b8a28: lea    rdi,[rsp+0x200]
    0x27b8a30: jmp    27b8a4a
    0x27b8a32: mov    rbx,rax
    0x27b8a35: lea    rdi,[rsp+0x218]
    0x27b8a3d: jmp    27b8a5c
    0x27b8a3f: mov    rbx,rax
    0x27b8a42: lea    rdi,[rsp+0x230]
    0x27b8a4a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8a4f: jmp    27b8aab
    0x27b8a51: mov    rbx,rax
    0x27b8a54: lea    rdi,[rsp+0x248]
    0x27b8a5c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8a61: jmp    27b8a92
    0x27b8a63: mov    rbx,rax
    0x27b8a66: jmp    27b8ab5
    0x27b8a68: mov    rbx,rax
    0x27b8a6b: jmp    27b8ab5
    0x27b8a6d: jmp    27b8a81
    0x27b8a6f: mov    rbx,rax
    0x27b8a72: lea    rdi,[rsp+0x260]
    0x27b8a7a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8a7f: jmp    27b8abf
    0x27b8a81: mov    rbx,rax
    0x27b8a84: jmp    27b8abf
    0x27b8a86: mov    rbx,rax
    0x27b8a89: jmp    27b8acc
    0x27b8a8b: jmp    27b8a8f
    0x27b8a8d: jmp    27b8aa8
    0x27b8a8f: mov    rbx,rax
    0x27b8a92: lea    rdi,[rsp+0x278]
    0x27b8a9a: call   1e2f960 <Localization::String::~String()@plt>
    0x27b8a9f: jmp    27b8aab
    0x27b8aa1: jmp    27b8aa8
    0x27b8aa3: mov    rbx,rax
    0x27b8aa6: jmp    27b8ab5
    0x27b8aa8: mov    rbx,rax
    0x27b8aab: lea    rdi,[rsp+0x8]
    0x27b8ab0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8ab5: lea    rdi,[rsp+0x48]
    0x27b8aba: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8abf: lea    rdi,[rsp+0x100]
    0x27b8ac7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8acc: lea    rdi,[rsp+0x58]
    0x27b8ad1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8ad6: lea    rdi,[rsp+0x38]
    0x27b8adb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b8ae0: lea    rdi,[rsp+0x88]
    0x27b8ae8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8aed: lea    rdi,[rsp+0xa0]
    0x27b8af5: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8afa: lea    rdi,[rsp+0x140]
    0x27b8b02: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8b07: lea    rdi,[rsp+0xb8]
    0x27b8b0f: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b8b14: mov    rdi,rbx
    0x27b8b17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b8230";
}
// XP2 pending 0x27b6e20
int32 GameCore::Cache::Lua::IWorldCongress::lGetVotesandFavorCost(lua_State * L) {
    /* XP2 assembly
    0x27b6e20: push   rbp
    0x27b6e21: push   r15
    0x27b6e23: push   r14
    0x27b6e25: push   r12
    0x27b6e27: push   rbx
    0x27b6e28: sub    rsp,0x60
    0x27b6e2c: mov    rbx,rdi
    0x27b6e2f: mov    esi,0x1
    0x27b6e34: mov    edx,0x1
    0x27b6e39: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b6e3e: mov    rbp,rax
    0x27b6e41: mov    esi,0x2
    0x27b6e46: mov    rdi,rbx
    0x27b6e49: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b6e4e: mov    r14d,eax
    0x27b6e51: test   rbp,rbp
    0x27b6e54: je     27b6f44
    0x27b6e5a: lea    r15,[rsp+0x18]
    0x27b6e5f: mov    rdi,r15
    0x27b6e62: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b6e67: mov    rdi,rbp
    0x27b6e6a: mov    esi,r14d
    0x27b6e6d: mov    rdx,r15
    0x27b6e70: call   1fa6b70 <GameCore::Cache::Congress::Manager::GetMaxVotesandFavorArray(GameCore::PlayerTypes, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27b6e75: mov    ebp,eax
    0x27b6e77: lea    rdi,[rsp+0x18]
    0x27b6e7c: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b6e81: lea    rdi,[rsp+0x8]
    0x27b6e86: mov    ecx,0x1
    0x27b6e8b: mov    rsi,rbx
    0x27b6e8e: mov    edx,eax
    0x27b6e90: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b6e95: lea    rdx,[rip+0x75dbf4]        # 2f14a90 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1d0>
    0x27b6e9c: lea    rdi,[rsp+0x30]
    0x27b6ea1: lea    rsi,[rsp+0x8]
    0x27b6ea6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b6eab: lea    rdi,[rsp+0x30]
    0x27b6eb0: mov    esi,ebp
    0x27b6eb2: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b6eb7: lea    rdi,[rsp+0x30]
    0x27b6ebc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6ec1: lea    rdi,[rsp+0x18]
    0x27b6ec6: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b6ecb: test   eax,eax
    0x27b6ecd: je     27b6f1f
    0x27b6ecf: xor    ebx,ebx
    0x27b6ed1: lea    r14,[rsp+0x18]
    0x27b6ed6: lea    r15,[rsp+0x48]
    0x27b6edb: lea    r12,[rsp+0x8]
    0x27b6ee0: mov    rdi,r14
    0x27b6ee3: mov    rsi,rbx
    0x27b6ee6: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b6eeb: mov    ebp,DWORD PTR [rax]
    0x27b6eed: mov    rdi,r15
    0x27b6ef0: mov    rsi,r12
    0x27b6ef3: mov    edx,ebx
    0x27b6ef5: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27b6efa: mov    rdi,r15
    0x27b6efd: mov    esi,ebp
    0x27b6eff: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b6f04: mov    rdi,r15
    0x27b6f07: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6f0c: add    rbx,0x1
    0x27b6f10: mov    rdi,r14
    0x27b6f13: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b6f18: mov    eax,eax
    0x27b6f1a: cmp    rbx,rax
    0x27b6f1d: jb     27b6ee0
    0x27b6f1f: lea    rdi,[rsp+0x8]
    0x27b6f24: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b6f29: lea    rdi,[rsp+0x8]
    0x27b6f2e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6f33: lea    rdi,[rsp+0x18]
    0x27b6f38: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6f3d: mov    eax,0x1
    0x27b6f42: jmp    27b6f46
    0x27b6f44: xor    eax,eax
    0x27b6f46: add    rsp,0x60
    0x27b6f4a: pop    rbx
    0x27b6f4b: pop    r12
    0x27b6f4d: pop    r14
    0x27b6f4f: pop    r15
    0x27b6f51: pop    rbp
    0x27b6f52: ret
    0x27b6f53: mov    rbx,rax
    0x27b6f56: lea    rdi,[rsp+0x30]
    0x27b6f5b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6f60: jmp    27b6f80
    0x27b6f62: mov    rbx,rax
    0x27b6f65: jmp    27b6f8a
    0x27b6f67: mov    rbx,rax
    0x27b6f6a: jmp    27b6f8a
    0x27b6f6c: jmp    27b6f7d
    0x27b6f6e: mov    rbx,rax
    0x27b6f71: lea    rdi,[rsp+0x48]
    0x27b6f76: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b6f7b: jmp    27b6f80
    0x27b6f7d: mov    rbx,rax
    0x27b6f80: lea    rdi,[rsp+0x8]
    0x27b6f85: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b6f8a: lea    rdi,[rsp+0x18]
    0x27b6f8f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b6f94: mov    rdi,rbx
    0x27b6f97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b6e20";
}
// XP2 pending 0x27b6fa0
int32 GameCore::Cache::Lua::IWorldCongress::lGetMeetingStatus(lua_State * L) {
    /* XP2 assembly
    0x27b6fa0: push   rbp
    0x27b6fa1: push   r15
    0x27b6fa3: push   r14
    0x27b6fa5: push   rbx
    0x27b6fa6: sub    rsp,0x48
    0x27b6faa: mov    rbx,rdi
    0x27b6fad: mov    esi,0x1
    0x27b6fb2: mov    edx,0x1
    0x27b6fb7: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b6fbc: mov    rbp,rax
    0x27b6fbf: test   rbp,rbp
    0x27b6fc2: je     27b706e
    0x27b6fc8: lea    r14,[rsp+0x10]
    0x27b6fcd: mov    rdi,r14
    0x27b6fd0: mov    rsi,rbp
    0x27b6fd3: call   1eca730 <GameCore::Cache::Congress::Manager::GetTurnPercentage() const@plt>
    0x27b6fd8: mov    rdi,rbp
    0x27b6fdb: call   1e6aba0 <GameCore::Cache::Congress::Manager::GetTurnsUntilMeeting() const@plt>
    0x27b6fe0: mov    r15d,eax
    0x27b6fe3: mov    rbp,rsp
    0x27b6fe6: mov    edx,0x2
    0x27b6feb: xor    ecx,ecx
    0x27b6fed: mov    rdi,rbp
    0x27b6ff0: mov    rsi,rbx
    0x27b6ff3: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b6ff8: mov    rdi,r14
    0x27b6ffb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x27b7000: mov    ebx,eax
    0x27b7002: lea    rdx,[rip+0x6e2be1]        # 2e99bea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x44ba>
    0x27b7009: lea    rdi,[rsp+0x30]
    0x27b700e: mov    rsi,rbp
    0x27b7011: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7016: lea    rdi,[rsp+0x30]
    0x27b701b: mov    esi,ebx
    0x27b701d: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b7022: lea    rdi,[rsp+0x30]
    0x27b7027: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b702c: lea    rdx,[rip+0x7531ca]        # 2f0a1fd <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xed>
    0x27b7033: lea    rdi,[rsp+0x18]
    0x27b7038: mov    rsi,rsp
    0x27b703b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b7040: lea    rdi,[rsp+0x18]
    0x27b7045: mov    esi,r15d
    0x27b7048: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b704d: lea    rdi,[rsp+0x18]
    0x27b7052: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7057: mov    rdi,rsp
    0x27b705a: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b705f: mov    rdi,rsp
    0x27b7062: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b7067: mov    eax,0x1
    0x27b706c: jmp    27b7070
    0x27b706e: xor    eax,eax
    0x27b7070: add    rsp,0x48
    0x27b7074: pop    rbx
    0x27b7075: pop    r14
    0x27b7077: pop    r15
    0x27b7079: pop    rbp
    0x27b707a: ret
    0x27b707b: mov    rbx,rax
    0x27b707e: lea    rdi,[rsp+0x18]
    0x27b7083: jmp    27b708d
    0x27b7085: mov    rbx,rax
    0x27b7088: lea    rdi,[rsp+0x30]
    0x27b708d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b7092: jmp    27b7097
    0x27b7094: mov    rbx,rax
    0x27b7097: mov    rdi,rsp
    0x27b709a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b709f: mov    rdi,rbx
    0x27b70a2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b6fa0";
}
// XP2 pending 0x27b8b20
int32 GameCore::Cache::Lua::IWorldCongress::lIsInSession(lua_State * L) {
    /* XP2 assembly
    0x27b8b20: push   rbp
    0x27b8b21: push   rbx
    0x27b8b22: push   rax
    0x27b8b23: mov    rbx,rdi
    0x27b8b26: mov    ebp,0x1
    0x27b8b2b: mov    esi,0x1
    0x27b8b30: mov    edx,0x1
    0x27b8b35: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b8b3a: test   rax,rax
    0x27b8b3d: je     27b8b54
    0x27b8b3f: mov    rdi,rax
    0x27b8b42: call   1f59060 <GameCore::Cache::Congress::Manager::IsInSession() const@plt>
    0x27b8b47: movzx  esi,al
    0x27b8b4a: mov    rdi,rbx
    0x27b8b4d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b8b52: jmp    27b8b56
    0x27b8b54: xor    ebp,ebp
    0x27b8b56: mov    eax,ebp
    0x27b8b58: add    rsp,0x8
    0x27b8b5c: pop    rbx
    0x27b8b5d: pop    rbp
    0x27b8b5e: ret
    */
    throw "TODO: reconstruct 0x27b8b20";
}
// XP2 pending 0x27b8b60
int32 GameCore::Cache::Lua::IWorldCongress::lGetReview(lua_State * L) {
    /* XP2 assembly
    0x27b8b60: push   rbp
    0x27b8b61: push   r15
    0x27b8b63: push   r14
    0x27b8b65: push   r13
    0x27b8b67: push   r12
    0x27b8b69: push   rbx
    0x27b8b6a: sub    rsp,0x518
    0x27b8b71: mov    r14,rdi
    0x27b8b74: mov    esi,0x1
    0x27b8b79: mov    edx,0x1
    0x27b8b7e: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b8b83: mov    rbp,rax
    0x27b8b86: mov    esi,0x2
    0x27b8b8b: mov    rdi,r14
    0x27b8b8e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b8b93: test   rbp,rbp
    0x27b8b96: je     27b9a0d
    0x27b8b9c: lea    rdi,[rsp+0xa0]
    0x27b8ba4: mov    edx,0x2
    0x27b8ba9: xor    ecx,ecx
    0x27b8bab: mov    rsi,r14
    0x27b8bae: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8bb3: lea    rdi,[rsp+0xd8]
    0x27b8bbb: call   1ec2210 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b8bc0: lea    rdi,[rsp+0x88]
    0x27b8bc8: call   1e2ec90 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b8bcd: lea    rdi,[rsp+0xb0]
    0x27b8bd5: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b8bda: lea    rdi,[rsp+0x40]
    0x27b8bdf: call   1e2ec90 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b8be4: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x27b8be9: mov    QWORD PTR [rsp+0x70],rax
    0x27b8bee: call   1e91da0 <GameCore::Definitions::GetProposalTypeDefinitions()@plt>
    0x27b8bf3: mov    rbx,rax
    0x27b8bf6: lea    rsi,[rsp+0xd8]
    0x27b8bfe: lea    rdx,[rsp+0x88]
    0x27b8c06: lea    rcx,[rsp+0xb0]
    0x27b8c0e: lea    r8,[rsp+0x40]
    0x27b8c13: mov    rdi,rbp
    0x27b8c16: call   1e4c420 <GameCore::Cache::Congress::Manager::GetReviewItems(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27b8c1b: mov    QWORD PTR [rsp+0x68],rbp
    0x27b8c20: mov    rdi,rbx
    0x27b8c23: call   1ed7850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::size() const@plt>
    0x27b8c28: lea    rdi,[rsp+0xc8]
    0x27b8c30: xor    edx,edx
    0x27b8c32: mov    rsi,r14
    0x27b8c35: mov    ecx,eax
    0x27b8c37: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8c3c: mov    rdi,rbx
    0x27b8c3f: call   1f6fea0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::begin() const@plt>
    0x27b8c44: mov    rbp,rax
    0x27b8c47: mov    rdi,rbx
    0x27b8c4a: call   1fa0930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::end() const@plt>
    0x27b8c4f: mov    QWORD PTR [rsp+0x20],rbp
    0x27b8c54: cmp    rbp,rax
    0x27b8c57: mov    r15,QWORD PTR [rsp+0x70]
    0x27b8c5c: mov    QWORD PTR [rsp+0x8],r14
    0x27b8c61: je     27b9258
    0x27b8c67: lea    r13,[rsp+0x58]
    0x27b8c6c: lea    rbp,[rsp+0x10]
    0x27b8c71: lea    r12,[rsp+0x410]
    0x27b8c79: mov    QWORD PTR [rsp+0xf0],rax
    0x27b8c81: xor    edx,edx
    0x27b8c83: xor    ecx,ecx
    0x27b8c85: mov    rdi,r13
    0x27b8c88: mov    rsi,r14
    0x27b8c8b: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8c90: xor    edx,edx
    0x27b8c92: mov    ecx,0x2
    0x27b8c97: mov    rdi,rbp
    0x27b8c9a: mov    rsi,r14
    0x27b8c9d: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8ca2: lea    rbp,[rsp+0xd8]
    0x27b8caa: mov    rdi,rbp
    0x27b8cad: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b8cb2: test   eax,eax
    0x27b8cb4: je     27b9180
    0x27b8cba: mov    DWORD PTR [rsp+0x3c],0x1
    0x27b8cc2: xor    r14d,r14d
    0x27b8cc5: mov    r13,r12
    0x27b8cc8: mov    rdi,rbp
    0x27b8ccb: mov    rsi,r14
    0x27b8cce: call   1e485a0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8cd3: mov    esi,DWORD PTR [rax]
    0x27b8cd5: mov    rdi,r15
    0x27b8cd8: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x27b8cdd: mov    r12,rax
    0x27b8ce0: test   r12,r12
    0x27b8ce3: je     27b9160
    0x27b8ce9: mov    rdi,r12
    0x27b8cec: call   1f23510 <GameCore::Definition::Discussion::GetProposalTypeHash() const@plt>
    0x27b8cf1: mov    ebx,eax
    0x27b8cf3: mov    rax,QWORD PTR [rsp+0x20]
    0x27b8cf8: mov    rdi,QWORD PTR [rax]
    0x27b8cfb: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b8d00: cmp    ebx,eax
    0x27b8d02: jne    27b9160
    0x27b8d08: lea    rdi,[rsp+0x88]
    0x27b8d10: mov    rsi,r14
    0x27b8d13: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8d18: mov    rdi,rax
    0x27b8d1b: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b8d20: test   eax,eax
    0x27b8d22: je     27b9160
    0x27b8d28: lea    rbp,[rip+0x7a84ef]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x27b8d2f: xor    edx,edx
    0x27b8d31: mov    ecx,0x7
    0x27b8d36: lea    r15,[rsp+0x28]
    0x27b8d3b: mov    rdi,r15
    0x27b8d3e: mov    rsi,QWORD PTR [rsp+0x8]
    0x27b8d43: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8d48: lea    rdi,[rsp+0xd8]
    0x27b8d50: mov    rsi,r14
    0x27b8d53: call   1e485a0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8d58: mov    ebx,DWORD PTR [rax]
    0x27b8d5a: lea    rdi,[rsp+0x500]
    0x27b8d62: mov    rsi,r15
    0x27b8d65: mov    rdx,rbp
    0x27b8d68: mov    rbp,rdi
    0x27b8d6b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8d70: mov    rdi,rbp
    0x27b8d73: mov    esi,ebx
    0x27b8d75: call   1e0f470 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::DiscussionTypes>(GameCore::DiscussionTypes)@plt>
    0x27b8d7a: mov    rdi,rbp
    0x27b8d7d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8d82: mov    rdi,r12
    0x27b8d85: call   1e6a450 <GameCore::Definition::Discussion::GetName() const@plt>
    0x27b8d8a: lea    rbp,[rsp+0x300]
    0x27b8d92: mov    rdi,rbp
    0x27b8d95: mov    rsi,rax
    0x27b8d98: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b8d9d: mov    rdi,rbp
    0x27b8da0: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b8da5: mov    rbx,rax
    0x27b8da8: lea    r15,[rsp+0x4e8]
    0x27b8db0: mov    rdi,r15
    0x27b8db3: lea    rsi,[rsp+0x28]
    0x27b8db8: lea    rdx,[rip+0x7ad0f0]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27b8dbf: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8dc4: mov    rdi,r15
    0x27b8dc7: mov    rsi,rbx
    0x27b8dca: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b8dcf: mov    rdi,r15
    0x27b8dd2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8dd7: mov    rdi,rbp
    0x27b8dda: call   1e2f960 <Localization::String::~String()@plt>
    0x27b8ddf: mov    rdi,r12
    0x27b8de2: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x27b8de7: mov    rbx,rax
    0x27b8dea: lea    rbp,[rsp+0x4d0]
    0x27b8df2: lea    r15,[rsp+0x4b8]
    0x27b8dfa: mov    rdi,rbp
    0x27b8dfd: lea    rsi,[rsp+0x28]
    0x27b8e02: lea    rdx,[rip+0x7bc81b]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x27b8e09: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8e0e: mov    rdi,rbp
    0x27b8e11: mov    rsi,rbx
    0x27b8e14: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b8e19: mov    rdi,rbp
    0x27b8e1c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8e21: mov    rdi,r12
    0x27b8e24: call   1e11ff0 <GameCore::Definition::Discussion::GetEmergencyTypeHash() const@plt>
    0x27b8e29: mov    ebx,eax
    0x27b8e2b: mov    rdi,r15
    0x27b8e2e: lea    rsi,[rsp+0x28]
    0x27b8e33: lea    rdx,[rip+0x753e7e]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x27b8e3a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8e3f: mov    rdi,r15
    0x27b8e42: mov    esi,ebx
    0x27b8e44: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b8e49: mov    rdi,r15
    0x27b8e4c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8e51: mov    rdi,r12
    0x27b8e54: call   1e6f620 <GameCore::Definition::Discussion::GetDescription() const@plt>
    0x27b8e59: lea    r15,[rsp+0x300]
    0x27b8e61: mov    rdi,r15
    0x27b8e64: mov    rsi,rax
    0x27b8e67: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27b8e6c: mov    rdi,r15
    0x27b8e6f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b8e74: mov    rbx,rax
    0x27b8e77: lea    r12,[rsp+0x28]
    0x27b8e7c: lea    rbp,[rsp+0x4a0]
    0x27b8e84: mov    rdi,rbp
    0x27b8e87: mov    rsi,r12
    0x27b8e8a: lea    rdx,[rip+0x755c33]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x27b8e91: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8e96: mov    rdi,rbp
    0x27b8e99: mov    rsi,rbx
    0x27b8e9c: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b8ea1: mov    rdi,rbp
    0x27b8ea4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8ea9: mov    rdi,r15
    0x27b8eac: call   1e2f960 <Localization::String::~String()@plt>
    0x27b8eb1: lea    rdi,[rsp+0x88]
    0x27b8eb9: mov    rsi,r14
    0x27b8ebc: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8ec1: lea    rdi,[rax+0x78]
    0x27b8ec5: xor    esi,esi
    0x27b8ec7: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8ecc: mov    ebx,DWORD PTR [rax]
    0x27b8ece: lea    rdi,[rsp+0x2e8]
    0x27b8ed6: mov    rsi,r12
    0x27b8ed9: lea    rdx,[rip+0x750b24]        # 2f09a04 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x1a4>
    0x27b8ee0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8ee5: lea    rbp,[rsp+0x2e8]
    0x27b8eed: mov    rdi,rbp
    0x27b8ef0: mov    esi,ebx
    0x27b8ef2: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b8ef7: mov    rdi,rbp
    0x27b8efa: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8eff: lea    rbx,[rsp+0x88]
    0x27b8f07: mov    rdi,rbx
    0x27b8f0a: mov    rsi,r14
    0x27b8f0d: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8f12: mov    rdi,rax
    0x27b8f15: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b8f1a: xor    edx,edx
    0x27b8f1c: lea    rbp,[rsp+0x300]
    0x27b8f24: mov    rdi,rbp
    0x27b8f27: mov    rsi,QWORD PTR [rsp+0x8]
    0x27b8f2c: mov    ecx,eax
    0x27b8f2e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8f33: mov    rdi,rbx
    0x27b8f36: mov    rsi,r14
    0x27b8f39: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8f3e: mov    rdi,rax
    0x27b8f41: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b8f46: test   eax,eax
    0x27b8f48: mov    r12,r13
    0x27b8f4b: mov    r15,QWORD PTR [rsp+0x70]
    0x27b8f50: je     27b9098
    0x27b8f56: xor    r13d,r13d
    0x27b8f59: mov    edx,0x2
    0x27b8f5e: xor    ecx,ecx
    0x27b8f60: lea    r15,[rsp+0x78]
    0x27b8f65: mov    rdi,r15
    0x27b8f68: mov    rsi,QWORD PTR [rsp+0x8]
    0x27b8f6d: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b8f72: lea    rdi,[rsp+0x88]
    0x27b8f7a: mov    rsi,r14
    0x27b8f7d: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8f82: mov    rdi,rax
    0x27b8f85: mov    rsi,r13
    0x27b8f88: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8f8d: mov    ebp,DWORD PTR [rax]
    0x27b8f8f: lea    rdi,[rsp+0x488]
    0x27b8f97: mov    rsi,r15
    0x27b8f9a: mov    rbx,rdi
    0x27b8f9d: lea    rdx,[rip+0x6eb159]        # 2ea40fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9cd>
    0x27b8fa4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8fa9: lea    r15,[rsp+0x470]
    0x27b8fb1: mov    rdi,rbx
    0x27b8fb4: mov    esi,ebp
    0x27b8fb6: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b8fbb: mov    rdi,rbx
    0x27b8fbe: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b8fc3: lea    rdi,[rsp+0x88]
    0x27b8fcb: mov    rsi,r14
    0x27b8fce: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8fd3: lea    rdi,[rax+0x90]
    0x27b8fda: mov    rsi,r13
    0x27b8fdd: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b8fe2: mov    ebp,DWORD PTR [rax]
    0x27b8fe4: mov    rdi,r15
    0x27b8fe7: lea    rsi,[rsp+0x78]
    0x27b8fec: lea    rdx,[rip+0x648b6b]        # 2e01b5e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x32e>
    0x27b8ff3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b8ff8: mov    rdi,r15
    0x27b8ffb: mov    esi,ebp
    0x27b8ffd: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b9002: mov    rdi,r15
    0x27b9005: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b900a: lea    rdi,[rsp+0x158]
    0x27b9012: lea    rsi,[rsp+0x78]
    0x27b9017: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b901c: lea    rbp,[rsp+0x458]
    0x27b9024: mov    rdi,rbp
    0x27b9027: lea    rsi,[rsp+0x300]
    0x27b902f: mov    edx,r13d
    0x27b9032: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27b9037: mov    rdi,rbp
    0x27b903a: lea    rbx,[rsp+0x158]
    0x27b9042: mov    rsi,rbx
    0x27b9045: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b904a: mov    rdi,rbp
    0x27b904d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9052: mov    rdi,rbx
    0x27b9055: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b905a: lea    rdi,[rsp+0x78]
    0x27b905f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9064: add    r13,0x1
    0x27b9068: lea    rdi,[rsp+0x88]
    0x27b9070: mov    rsi,r14
    0x27b9073: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9078: mov    rdi,rax
    0x27b907b: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b9080: mov    eax,eax
    0x27b9082: cmp    r13,rax
    0x27b9085: mov    r15,QWORD PTR [rsp+0x70]
    0x27b908a: lea    rbp,[rsp+0x300]
    0x27b9092: jb     27b8f59
    0x27b9098: lea    r13,[rsp+0x2d8]
    0x27b90a0: mov    rdi,r13
    0x27b90a3: mov    rsi,rbp
    0x27b90a6: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b90ab: lea    rbx,[rsp+0x440]
    0x27b90b3: mov    rdi,rbx
    0x27b90b6: lea    rsi,[rsp+0x28]
    0x27b90bb: lea    rdx,[rip+0x75b9ae]        # 2f14a70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1b0>
    0x27b90c2: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b90c7: mov    rdi,rbx
    0x27b90ca: mov    rsi,r13
    0x27b90cd: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b90d2: mov    rdi,rbx
    0x27b90d5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b90da: mov    rdi,r13
    0x27b90dd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b90e2: lea    rdi,[rsp+0x148]
    0x27b90ea: lea    rsi,[rsp+0x28]
    0x27b90ef: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b90f4: mov    r13,r15
    0x27b90f7: lea    r15,[rsp+0x428]
    0x27b90ff: mov    rdi,r15
    0x27b9102: lea    rsi,[rsp+0x58]
    0x27b9107: mov    edx,DWORD PTR [rsp+0x3c]
    0x27b910b: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b9110: mov    rdi,r15
    0x27b9113: lea    rbx,[rsp+0x148]
    0x27b911b: mov    rsi,rbx
    0x27b911e: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b9123: add    DWORD PTR [rsp+0x3c],0x1
    0x27b9128: mov    rdi,r15
    0x27b912b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9130: mov    rdi,rbx
    0x27b9133: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9138: mov    rdi,rbp
    0x27b913b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9140: lea    rdi,[rsp+0x28]
    0x27b9145: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b914a: mov    r15,r13
    0x27b914d: lea    rbp,[rsp+0xd8]
    0x27b9155: jmp    27b9163
    0x27b9157: nop    WORD PTR [rax+rax*1+0x0]
    0x27b9160: mov    r12,r13
    0x27b9163: add    r14,0x1
    0x27b9167: mov    rdi,rbp
    0x27b916a: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b916f: mov    eax,eax
    0x27b9171: cmp    r14,rax
    0x27b9174: jb     27b8cc5
    0x27b917a: nop    WORD PTR [rax+rax*1+0x0]
    0x27b9180: lea    r14,[rsp+0x2c8]
    0x27b9188: mov    rdi,r14
    0x27b918b: lea    r13,[rsp+0x58]
    0x27b9190: mov    rsi,r13
    0x27b9193: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b9198: lea    rbp,[rsp+0x10]
    0x27b919d: mov    rdi,r12
    0x27b91a0: mov    rsi,rbp
    0x27b91a3: lea    rdx,[rip+0x75b8b6]        # 2f14a60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1a0>
    0x27b91aa: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b91af: mov    rdi,r12
    0x27b91b2: mov    rsi,r14
    0x27b91b5: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b91ba: mov    rdi,r12
    0x27b91bd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b91c2: mov    rdi,r14
    0x27b91c5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b91ca: lea    rdi,[rsp+0x138]
    0x27b91d2: mov    rsi,rbp
    0x27b91d5: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b91da: mov    rax,QWORD PTR [rsp+0x20]
    0x27b91df: mov    rdi,QWORD PTR [rax]
    0x27b91e2: call   1f36730 <GameCore::Definition::ProposalType::GetProposalTypeHash() const@plt>
    0x27b91e7: lea    rbx,[rsp+0x3f8]
    0x27b91ef: mov    rdi,rbx
    0x27b91f2: lea    rsi,[rsp+0xc8]
    0x27b91fa: mov    edx,eax
    0x27b91fc: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b9201: mov    rdi,rbx
    0x27b9204: lea    r14,[rsp+0x138]
    0x27b920c: mov    rsi,r14
    0x27b920f: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b9214: mov    rdi,rbx
    0x27b9217: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b921c: mov    rdi,r14
    0x27b921f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9224: mov    rdi,rbp
    0x27b9227: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b922c: mov    rdi,r13
    0x27b922f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9234: mov    rcx,QWORD PTR [rsp+0x20]
    0x27b9239: add    rcx,0x8
    0x27b923d: mov    rax,QWORD PTR [rsp+0xf0]
    0x27b9245: mov    QWORD PTR [rsp+0x20],rcx
    0x27b924a: cmp    rcx,rax
    0x27b924d: mov    r14,QWORD PTR [rsp+0x8]
    0x27b9252: jne    27b8c81
    0x27b9258: lea    rdi,[rsp+0x108]
    0x27b9260: lea    rsi,[rsp+0xc8]
    0x27b9268: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b926d: lea    rdx,[rip+0x6805db]        # 2e3984f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3c2f>
    0x27b9274: lea    rdi,[rsp+0x180]
    0x27b927c: lea    rsi,[rsp+0xa0]
    0x27b9284: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9289: lea    rdi,[rsp+0x180]
    0x27b9291: lea    rsi,[rsp+0x108]
    0x27b9299: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b929e: lea    rdi,[rsp+0x180]
    0x27b92a6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b92ab: lea    rdi,[rsp+0x108]
    0x27b92b3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b92b8: lea    rdi,[rsp+0xb0]
    0x27b92c0: call   1e55a70 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b92c5: lea    rdi,[rsp+0x58]
    0x27b92ca: xor    edx,edx
    0x27b92cc: mov    rsi,r14
    0x27b92cf: mov    ecx,eax
    0x27b92d1: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b92d6: lea    rdi,[rsp+0xb0]
    0x27b92de: call   1e55a70 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b92e3: test   eax,eax
    0x27b92e5: je     27b9947
    0x27b92eb: xor    r14d,r14d
    0x27b92ee: lea    rbp,[rsp+0x40]
    0x27b92f3: lea    rbx,[rsp+0xb0]
    0x27b92fb: lea    r15,[rsp+0x300]
    0x27b9303: mov    rdi,rbp
    0x27b9306: mov    rsi,r14
    0x27b9309: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b930e: mov    rdi,rax
    0x27b9311: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b9316: test   eax,eax
    0x27b9318: je     27b9930
    0x27b931e: mov    rdi,rbx
    0x27b9321: mov    QWORD PTR [rsp+0x20],r14
    0x27b9326: mov    rsi,r14
    0x27b9329: call   1ec4040 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b932e: mov    r12d,DWORD PTR [rax]
    0x27b9331: xor    ecx,ecx
    0x27b9333: mov    rdi,r15
    0x27b9336: mov    rsi,QWORD PTR [rsp+0x68]
    0x27b933b: mov    edx,r12d
    0x27b933e: call   1e0dca0 <GameCore::Cache::Congress::Manager::GetResolutionSummary(GameCore::ResolutionTypes, bool) const@plt>
    0x27b9343: mov    rdi,r15
    0x27b9346: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b934b: cmp    eax,0x5
    0x27b934e: jne    27b9a23
    0x27b9354: xor    edx,edx
    0x27b9356: mov    ecx,0x8
    0x27b935b: lea    rbx,[rsp+0x10]
    0x27b9360: mov    rdi,rbx
    0x27b9363: mov    rsi,QWORD PTR [rsp+0x8]
    0x27b9368: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b936d: lea    rdi,[rsp+0x2b0]
    0x27b9375: mov    rsi,rbx
    0x27b9378: lea    rdx,[rip+0x7a7e9f]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x27b937f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9384: lea    rbx,[rsp+0x2b0]
    0x27b938c: mov    rdi,rbx
    0x27b938f: mov    esi,r12d
    0x27b9392: call   1f6ab90 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::ResolutionTypes>(GameCore::ResolutionTypes)@plt>
    0x27b9397: mov    rdi,rbx
    0x27b939a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b939f: mov    rdi,QWORD PTR [rsp+0x68]
    0x27b93a4: mov    esi,r12d
    0x27b93a7: call   1f7f700 <GameCore::Cache::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes) const@plt>
    0x27b93ac: mov    r14,rax
    0x27b93af: lea    rdi,[rsp+0x298]
    0x27b93b7: lea    rsi,[rsp+0x10]
    0x27b93bc: lea    rdx,[rip+0x75b636]        # 2f149f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x139>
    0x27b93c3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b93c8: lea    rbx,[rsp+0x298]
    0x27b93d0: mov    rdi,rbx
    0x27b93d3: mov    rsi,r14
    0x27b93d6: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b93db: mov    rdi,rbx
    0x27b93de: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b93e3: xor    esi,esi
    0x27b93e5: mov    rdi,r15
    0x27b93e8: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b93ed: mov    rdi,rax
    0x27b93f0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b93f5: mov    rbx,rax
    0x27b93f8: lea    rdi,[rsp+0x280]
    0x27b9400: lea    rsi,[rsp+0x10]
    0x27b9405: lea    rdx,[rip+0x75b5f8]        # 2f14a04 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x144>
    0x27b940c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9411: lea    rbp,[rsp+0x280]
    0x27b9419: mov    rdi,rbp
    0x27b941c: mov    rsi,rbx
    0x27b941f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b9424: mov    rdi,rbp
    0x27b9427: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b942c: mov    esi,0x1
    0x27b9431: mov    rdi,r15
    0x27b9434: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9439: mov    rdi,rax
    0x27b943c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b9441: mov    rbx,rax
    0x27b9444: lea    rdi,[rsp+0x268]
    0x27b944c: lea    rsi,[rsp+0x10]
    0x27b9451: lea    rdx,[rip+0x75b5b9]        # 2f14a11 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x151>
    0x27b9458: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b945d: lea    rbp,[rsp+0x268]
    0x27b9465: mov    rdi,rbp
    0x27b9468: mov    rsi,rbx
    0x27b946b: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b9470: mov    rdi,rbp
    0x27b9473: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9478: mov    esi,0x2
    0x27b947d: mov    rdi,r15
    0x27b9480: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9485: mov    rdi,rax
    0x27b9488: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b948d: mov    rbx,rax
    0x27b9490: lea    rdi,[rsp+0x250]
    0x27b9498: lea    rsi,[rsp+0x10]
    0x27b949d: lea    rdx,[rip+0x75b608]        # 2f14aac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1ec>
    0x27b94a4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b94a9: lea    rbp,[rsp+0x250]
    0x27b94b1: mov    rdi,rbp
    0x27b94b4: mov    rsi,rbx
    0x27b94b7: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b94bc: mov    rdi,rbp
    0x27b94bf: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b94c4: mov    esi,0x3
    0x27b94c9: mov    rdi,r15
    0x27b94cc: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b94d1: mov    rdi,rax
    0x27b94d4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b94d9: mov    rbx,rax
    0x27b94dc: lea    rdi,[rsp+0x238]
    0x27b94e4: lea    rsi,[rsp+0x10]
    0x27b94e9: lea    rdx,[rip+0x75b530]        # 2f14a20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x160>
    0x27b94f0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b94f5: lea    rbp,[rsp+0x238]
    0x27b94fd: mov    rdi,rbp
    0x27b9500: mov    rsi,rbx
    0x27b9503: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b9508: mov    rdi,rbp
    0x27b950b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9510: mov    esi,0x4
    0x27b9515: mov    rdi,r15
    0x27b9518: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b951d: mov    rdi,rax
    0x27b9520: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b9525: mov    rbx,rax
    0x27b9528: lea    rdi,[rsp+0x220]
    0x27b9530: lea    rsi,[rsp+0x10]
    0x27b9535: lea    rdx,[rip+0x75b4f2]        # 2f14a2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x16e>
    0x27b953c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9541: lea    rbp,[rsp+0x220]
    0x27b9549: mov    rdi,rbp
    0x27b954c: mov    rsi,rbx
    0x27b954f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b9554: mov    rdi,rbp
    0x27b9557: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b955c: mov    rdi,QWORD PTR [rsp+0x68]
    0x27b9561: mov    esi,r12d
    0x27b9564: call   1f8a9c0 <GameCore::Cache::Congress::Manager::GetResolutionWinningPlayer(GameCore::ResolutionTypes) const@plt>
    0x27b9569: mov    ebx,eax
    0x27b956b: lea    rdi,[rsp+0x208]
    0x27b9573: lea    rsi,[rsp+0x10]
    0x27b9578: lea    rdx,[rip+0x75b4bb]        # 2f14a3a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x17a>
    0x27b957f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9584: lea    rbp,[rsp+0x208]
    0x27b958c: mov    rdi,rbp
    0x27b958f: mov    esi,ebx
    0x27b9591: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b9596: mov    rdi,rbp
    0x27b9599: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b959e: lea    rbx,[rsp+0x40]
    0x27b95a3: mov    rdi,rbx
    0x27b95a6: mov    r14,QWORD PTR [rsp+0x20]
    0x27b95ab: mov    rsi,r14
    0x27b95ae: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b95b3: mov    rdi,rax
    0x27b95b6: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b95bb: xor    edx,edx
    0x27b95bd: lea    rdi,[rsp+0x28]
    0x27b95c2: mov    rsi,QWORD PTR [rsp+0x8]
    0x27b95c7: mov    ecx,eax
    0x27b95c9: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b95ce: mov    rdi,rbx
    0x27b95d1: mov    rsi,r14
    0x27b95d4: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b95d9: mov    rdi,rax
    0x27b95dc: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b95e1: test   eax,eax
    0x27b95e3: lea    rbp,[rsp+0x78]
    0x27b95e8: je     27b9866
    0x27b95ee: xor    r12d,r12d
    0x27b95f1: mov    edx,0x4
    0x27b95f6: xor    ecx,ecx
    0x27b95f8: mov    rdi,rbp
    0x27b95fb: mov    rsi,QWORD PTR [rsp+0x8]
    0x27b9600: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b9605: lea    rdi,[rsp+0x40]
    0x27b960a: mov    rsi,r14
    0x27b960d: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9612: mov    rdi,rax
    0x27b9615: mov    rsi,r12
    0x27b9618: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b961d: mov    ebx,DWORD PTR [rax]
    0x27b961f: lea    rdi,[rsp+0x1f0]
    0x27b9627: mov    r15,rbp
    0x27b962a: mov    rsi,rbp
    0x27b962d: lea    rdx,[rip+0x753c59]        # 2f0d28d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x43d>
    0x27b9634: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9639: lea    r13,[rsp+0x1f0]
    0x27b9641: mov    rdi,r13
    0x27b9644: mov    esi,ebx
    0x27b9646: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27b964b: mov    rdi,r13
    0x27b964e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9653: lea    rdi,[rsp+0x40]
    0x27b9658: mov    rsi,r14
    0x27b965b: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9660: lea    rdi,[rax+0x90]
    0x27b9667: mov    rsi,r12
    0x27b966a: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b966f: mov    ebx,DWORD PTR [rax]
    0x27b9671: lea    rbp,[rsp+0x3e0]
    0x27b9679: mov    rdi,rbp
    0x27b967c: mov    rsi,r15
    0x27b967f: lea    rdx,[rip+0x6484d8]        # 2e01b5e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x32e>
    0x27b9686: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b968b: lea    r13,[rsp+0x3c8]
    0x27b9693: mov    rdi,rbp
    0x27b9696: mov    esi,ebx
    0x27b9698: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b969d: mov    rdi,rbp
    0x27b96a0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b96a5: lea    rdi,[rsp+0x40]
    0x27b96aa: mov    rsi,r14
    0x27b96ad: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b96b2: lea    rdi,[rax+0x78]
    0x27b96b6: mov    rsi,r12
    0x27b96b9: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b96be: mov    ebx,DWORD PTR [rax]
    0x27b96c0: mov    rdi,r13
    0x27b96c3: mov    rsi,r15
    0x27b96c6: lea    rdx,[rip+0x75b3cc]        # 2f14a99 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1d9>
    0x27b96cd: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b96d2: mov    rdi,r13
    0x27b96d5: mov    esi,ebx
    0x27b96d7: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b96dc: mov    rdi,r13
    0x27b96df: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b96e4: lea    rdi,[rsp+0x40]
    0x27b96e9: mov    rsi,r14
    0x27b96ec: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b96f1: lea    rdi,[rax+0x30]
    0x27b96f5: mov    rsi,r12
    0x27b96f8: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b96fd: mov    rdi,rax
    0x27b9700: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b9705: mov    rbx,rax
    0x27b9708: lea    rdi,[rsp+0x1d8]
    0x27b9710: mov    rsi,r15
    0x27b9713: lea    rdx,[rip+0x75b38c]        # 2f14aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1e6>
    0x27b971a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b971f: lea    rbp,[rsp+0x1d8]
    0x27b9727: mov    rdi,rbp
    0x27b972a: mov    rsi,rbx
    0x27b972d: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b9732: mov    rdi,rbp
    0x27b9735: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b973a: lea    rdi,[rsp+0x40]
    0x27b973f: mov    rsi,r14
    0x27b9742: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9747: lea    rdi,[rax+0x48]
    0x27b974b: mov    rsi,r12
    0x27b974e: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9753: mov    rdi,rax
    0x27b9756: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b975b: mov    rbx,rax
    0x27b975e: lea    rdi,[rsp+0x1c0]
    0x27b9766: mov    rsi,r15
    0x27b9769: lea    rdx,[rip+0x75b348]        # 2f14ab8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1f8>
    0x27b9770: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9775: lea    rbp,[rsp+0x1c0]
    0x27b977d: mov    rdi,rbp
    0x27b9780: mov    rsi,rbx
    0x27b9783: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b9788: mov    rdi,rbp
    0x27b978b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9790: lea    rdi,[rsp+0x40]
    0x27b9795: mov    rsi,r14
    0x27b9798: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b979d: lea    rdi,[rax+0x18]
    0x27b97a1: mov    rsi,r12
    0x27b97a4: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b97a9: mov    rdi,rax
    0x27b97ac: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b97b1: mov    rbx,rax
    0x27b97b4: lea    rdi,[rsp+0x1a8]
    0x27b97bc: mov    rsi,r15
    0x27b97bf: lea    rdx,[rip+0x75b30a]        # 2f14ad0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x210>
    0x27b97c6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b97cb: lea    rbp,[rsp+0x1a8]
    0x27b97d3: mov    rdi,rbp
    0x27b97d6: mov    rsi,rbx
    0x27b97d9: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27b97de: mov    rdi,rbp
    0x27b97e1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b97e6: lea    rdi,[rsp+0x128]
    0x27b97ee: mov    rsi,r15
    0x27b97f1: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b97f6: lea    rbx,[rsp+0x3b0]
    0x27b97fe: mov    rdi,rbx
    0x27b9801: lea    rsi,[rsp+0x28]
    0x27b9806: mov    edx,r12d
    0x27b9809: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27b980e: mov    rdi,rbx
    0x27b9811: mov    rbp,rbx
    0x27b9814: lea    rbx,[rsp+0x128]
    0x27b981c: mov    rsi,rbx
    0x27b981f: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b9824: mov    rdi,rbp
    0x27b9827: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b982c: mov    rdi,rbx
    0x27b982f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9834: mov    rbp,r15
    0x27b9837: mov    rdi,rbp
    0x27b983a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b983f: add    r12,0x1
    0x27b9843: lea    rax,[rsp+0x40]
    0x27b9848: mov    rdi,rax
    0x27b984b: mov    rsi,r14
    0x27b984e: call   1f4bb40 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9853: mov    rdi,rax
    0x27b9856: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b985b: mov    eax,eax
    0x27b985d: cmp    r12,rax
    0x27b9860: jb     27b95f1
    0x27b9866: lea    r12,[rsp+0x198]
    0x27b986e: mov    rdi,r12
    0x27b9871: lea    rsi,[rsp+0x28]
    0x27b9876: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b987b: lea    rbx,[rsp+0xb0]
    0x27b9883: lea    r13,[rsp+0x398]
    0x27b988b: mov    rdi,r13
    0x27b988e: lea    rsi,[rsp+0x10]
    0x27b9893: lea    rdx,[rip+0x75b247]        # 2f14ae1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x221>
    0x27b989a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b989f: mov    rdi,r13
    0x27b98a2: mov    rsi,r12
    0x27b98a5: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b98aa: mov    rdi,r13
    0x27b98ad: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b98b2: mov    rdi,r12
    0x27b98b5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b98ba: lea    rdi,[rsp+0x118]
    0x27b98c2: lea    rsi,[rsp+0x10]
    0x27b98c7: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b98cc: lea    r13,[rsp+0x380]
    0x27b98d4: mov    rdi,r13
    0x27b98d7: lea    rsi,[rsp+0x58]
    0x27b98dc: mov    edx,r14d
    0x27b98df: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27b98e4: mov    rdi,r13
    0x27b98e7: lea    r12,[rsp+0x118]
    0x27b98ef: mov    rsi,r12
    0x27b98f2: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b98f7: mov    rdi,r13
    0x27b98fa: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b98ff: mov    rdi,r12
    0x27b9902: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9907: lea    rdi,[rsp+0x28]
    0x27b990c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9911: lea    rdi,[rsp+0x10]
    0x27b9916: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b991b: lea    r15,[rsp+0x300]
    0x27b9923: mov    rdi,r15
    0x27b9926: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b992b: lea    rbp,[rsp+0x40]
    0x27b9930: add    r14,0x1
    0x27b9934: mov    rdi,rbx
    0x27b9937: call   1e55a70 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b993c: mov    eax,eax
    0x27b993e: cmp    r14,rax
    0x27b9941: jb     27b9303
    0x27b9947: lea    rdi,[rsp+0xf8]
    0x27b994f: lea    rsi,[rsp+0x58]
    0x27b9954: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b9959: lea    rdx,[rip+0x686d1a]        # 2e4067a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xaa5a>
    0x27b9960: lea    rdi,[rsp+0x168]
    0x27b9968: lea    rsi,[rsp+0xa0]
    0x27b9970: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9975: lea    rdi,[rsp+0x168]
    0x27b997d: lea    rsi,[rsp+0xf8]
    0x27b9985: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b998a: lea    rdi,[rsp+0x168]
    0x27b9992: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9997: lea    rdi,[rsp+0xf8]
    0x27b999f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b99a4: mov    ebx,0x1
    0x27b99a9: lea    rdi,[rsp+0xa0]
    0x27b99b1: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b99b6: lea    rdi,[rsp+0x58]
    0x27b99bb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b99c0: lea    rdi,[rsp+0xc8]
    0x27b99c8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b99cd: lea    rdi,[rsp+0x40]
    0x27b99d2: call   1eb4400 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b99d7: lea    rdi,[rsp+0xb0]
    0x27b99df: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b99e4: lea    rdi,[rsp+0x88]
    0x27b99ec: call   1eb4400 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b99f1: lea    rdi,[rsp+0xd8]
    0x27b99f9: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b99fe: lea    rdi,[rsp+0xa0]
    0x27b9a06: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9a0b: jmp    27b9a0f
    0x27b9a0d: xor    ebx,ebx
    0x27b9a0f: mov    eax,ebx
    0x27b9a11: add    rsp,0x518
    0x27b9a18: pop    rbx
    0x27b9a19: pop    r12
    0x27b9a1b: pop    r13
    0x27b9a1d: pop    r14
    0x27b9a1f: pop    r15
    0x27b9a21: pop    rbp
    0x27b9a22: ret
    0x27b9a23: lea    rdi,[rsp+0x300]
    0x27b9a2b: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b9a30: xor    ebx,ebx
    0x27b9a32: jmp    27b99b6
    0x27b9a34: mov    rbx,rax
    0x27b9a37: lea    rdi,[rsp+0x168]
    0x27b9a3f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9a44: jmp    27b9a49
    0x27b9a46: mov    rbx,rax
    0x27b9a49: lea    rdi,[rsp+0xf8]
    0x27b9a51: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9a56: jmp    27b9e5b
    0x27b9a5b: jmp    27b9de4
    0x27b9a60: mov    rbx,rax
    0x27b9a63: jmp    27b9e65
    0x27b9a68: mov    rbx,rax
    0x27b9a6b: lea    rdi,[rsp+0x180]
    0x27b9a73: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9a78: lea    rdi,[rsp+0x108]
    0x27b9a80: jmp    27b9e60
    0x27b9a85: mov    rbx,rax
    0x27b9a88: lea    rdi,[rsp+0x108]
    0x27b9a90: jmp    27b9e60
    0x27b9a95: mov    rbx,rax
    0x27b9a98: jmp    27b9e65
    0x27b9a9d: mov    rbx,rax
    0x27b9aa0: jmp    27b9e72
    0x27b9aa5: mov    rbx,rax
    0x27b9aa8: jmp    27b9e72
    0x27b9aad: mov    rbx,rax
    0x27b9ab0: jmp    27b9e7c
    0x27b9ab5: mov    rbx,rax
    0x27b9ab8: jmp    27b9e89
    0x27b9abd: mov    rbx,rax
    0x27b9ac0: jmp    27b9e96
    0x27b9ac5: mov    rbx,rax
    0x27b9ac8: jmp    27b9ea3
    0x27b9acd: mov    rbx,rax
    0x27b9ad0: jmp    27b9e72
    0x27b9ad5: mov    rbx,rax
    0x27b9ad8: lea    rdi,[rsp+0x380]
    0x27b9ae0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9ae5: jmp    27b9aea
    0x27b9ae7: mov    rbx,rax
    0x27b9aea: lea    rdi,[rsp+0x118]
    0x27b9af2: jmp    27b9df6
    0x27b9af7: mov    rbx,rax
    0x27b9afa: lea    rdi,[rsp+0x398]
    0x27b9b02: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9b07: lea    rdi,[rsp+0x198]
    0x27b9b0f: jmp    27b9df6
    0x27b9b14: mov    rbx,rax
    0x27b9b17: lea    rdi,[rsp+0x198]
    0x27b9b1f: jmp    27b9df6
    0x27b9b24: mov    rbx,rax
    0x27b9b27: lea    rdi,[rsp+0x3b0]
    0x27b9b2f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9b34: jmp    27b9b41
    0x27b9b36: mov    rbx,rax
    0x27b9b39: jmp    27b9dfb
    0x27b9b3e: mov    rbx,rax
    0x27b9b41: lea    rdi,[rsp+0x128]
    0x27b9b49: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9b4e: jmp    27b9df1
    0x27b9b53: mov    rbx,rax
    0x27b9b56: lea    rdi,[rsp+0x428]
    0x27b9b5e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9b63: jmp    27b9b78
    0x27b9b65: mov    rbx,rax
    0x27b9b68: lea    rdi,[rsp+0x1a8]
    0x27b9b70: jmp    27b9c20
    0x27b9b75: mov    rbx,rax
    0x27b9b78: lea    rdi,[rsp+0x148]
    0x27b9b80: jmp    27b9e0f
    0x27b9b85: mov    rbx,rax
    0x27b9b88: lea    rdi,[rsp+0x440]
    0x27b9b90: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9b95: lea    rdi,[rsp+0x2d8]
    0x27b9b9d: jmp    27b9e0f
    0x27b9ba2: mov    rbx,rax
    0x27b9ba5: lea    rdi,[rsp+0x1c0]
    0x27b9bad: jmp    27b9c20
    0x27b9baf: mov    rbx,rax
    0x27b9bb2: lea    rdi,[rsp+0x2d8]
    0x27b9bba: jmp    27b9e0f
    0x27b9bbf: mov    rbx,rax
    0x27b9bc2: lea    rdi,[rsp+0x1d8]
    0x27b9bca: jmp    27b9c20
    0x27b9bcc: jmp    27b9e41
    0x27b9bd1: mov    rbx,rax
    0x27b9bd4: lea    rdi,[rsp+0x208]
    0x27b9bdc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9be1: jmp    27b9e44
    0x27b9be6: mov    rbx,rax
    0x27b9be9: lea    rdi,[rsp+0x3c8]
    0x27b9bf1: jmp    27b9c20
    0x27b9bf3: mov    rbx,rax
    0x27b9bf6: lea    rdi,[rsp+0x3e0]
    0x27b9bfe: jmp    27b9c20
    0x27b9c00: mov    rbx,rax
    0x27b9c03: lea    rdi,[rsp+0x220]
    0x27b9c0b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c10: jmp    27b9e44
    0x27b9c15: mov    rbx,rax
    0x27b9c18: lea    rdi,[rsp+0x1f0]
    0x27b9c20: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c25: jmp    27b9df1
    0x27b9c2a: mov    rbx,rax
    0x27b9c2d: lea    rdi,[rsp+0x238]
    0x27b9c35: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c3a: jmp    27b9e44
    0x27b9c3f: mov    rbx,rax
    0x27b9c42: jmp    27b9dfb
    0x27b9c47: mov    rbx,rax
    0x27b9c4a: lea    rdi,[rsp+0x250]
    0x27b9c52: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c57: jmp    27b9e44
    0x27b9c5c: mov    rbx,rax
    0x27b9c5f: lea    rdi,[rsp+0x268]
    0x27b9c67: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c6c: jmp    27b9e44
    0x27b9c71: mov    rbx,rax
    0x27b9c74: lea    rdi,[rsp+0x280]
    0x27b9c7c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c81: jmp    27b9e44
    0x27b9c86: mov    rbx,rax
    0x27b9c89: jmp    27b9e14
    0x27b9c8e: mov    rbx,rax
    0x27b9c91: lea    rdi,[rsp+0x298]
    0x27b9c99: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9c9e: jmp    27b9e44
    0x27b9ca3: mov    rbx,rax
    0x27b9ca6: lea    rdi,[rsp+0x2b0]
    0x27b9cae: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9cb3: jmp    27b9e44
    0x27b9cb8: mov    rbx,rax
    0x27b9cbb: jmp    27b9e4e
    0x27b9cc0: jmp    27b9e23
    0x27b9cc5: mov    rbx,rax
    0x27b9cc8: lea    rdi,[rsp+0x2e8]
    0x27b9cd0: jmp    27b9d6d
    0x27b9cd5: jmp    27b9de4
    0x27b9cda: mov    rbx,rax
    0x27b9cdd: lea    rdi,[rsp+0x4a0]
    0x27b9ce5: jmp    27b9d5b
    0x27b9ce7: mov    rbx,rax
    0x27b9cea: lea    rdi,[rsp+0x4b8]
    0x27b9cf2: jmp    27b9d6d
    0x27b9cf4: mov    rbx,rax
    0x27b9cf7: lea    rdi,[rsp+0x3f8]
    0x27b9cff: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9d04: jmp    27b9d09
    0x27b9d06: mov    rbx,rax
    0x27b9d09: lea    rdi,[rsp+0x138]
    0x27b9d11: jmp    27b9e2b
    0x27b9d16: mov    rbx,rax
    0x27b9d19: lea    rdi,[rsp+0x4d0]
    0x27b9d21: jmp    27b9d6d
    0x27b9d23: mov    rbx,rax
    0x27b9d26: lea    rdi,[rsp+0x410]
    0x27b9d2e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9d33: lea    rdi,[rsp+0x2c8]
    0x27b9d3b: jmp    27b9e2b
    0x27b9d40: mov    rbx,rax
    0x27b9d43: lea    rdi,[rsp+0x2c8]
    0x27b9d4b: jmp    27b9e2b
    0x27b9d50: mov    rbx,rax
    0x27b9d53: lea    rdi,[rsp+0x4e8]
    0x27b9d5b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9d60: jmp    27b9dd3
    0x27b9d62: mov    rbx,rax
    0x27b9d65: lea    rdi,[rsp+0x500]
    0x27b9d6d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9d72: jmp    27b9e26
    0x27b9d77: mov    rbx,rax
    0x27b9d7a: jmp    27b9e30
    0x27b9d7f: mov    rbx,rax
    0x27b9d82: lea    rdi,[rsp+0x458]
    0x27b9d8a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9d8f: jmp    27b9d94
    0x27b9d91: mov    rbx,rax
    0x27b9d94: lea    rdi,[rsp+0x158]
    0x27b9d9c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9da1: jmp    27b9e0a
    0x27b9da3: mov    rbx,rax
    0x27b9da6: lea    rdi,[rsp+0x470]
    0x27b9dae: jmp    27b9dbb
    0x27b9db0: mov    rbx,rax
    0x27b9db3: lea    rdi,[rsp+0x488]
    0x27b9dbb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9dc0: jmp    27b9e0a
    0x27b9dc2: jmp    27b9dd0
    0x27b9dc4: mov    rbx,rax
    0x27b9dc7: jmp    27b9e14
    0x27b9dc9: jmp    27b9e23
    0x27b9dcb: mov    rbx,rax
    0x27b9dce: jmp    27b9e30
    0x27b9dd0: mov    rbx,rax
    0x27b9dd3: lea    rdi,[rsp+0x300]
    0x27b9ddb: call   1e2f960 <Localization::String::~String()@plt>
    0x27b9de0: jmp    27b9e26
    0x27b9de2: jmp    27b9e23
    0x27b9de4: mov    rbx,rax
    0x27b9de7: jmp    27b9e5b
    0x27b9de9: mov    rbx,rax
    0x27b9dec: jmp    27b9e65
    0x27b9dee: mov    rbx,rax
    0x27b9df1: lea    rdi,[rsp+0x78]
    0x27b9df6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9dfb: lea    rdi,[rsp+0x28]
    0x27b9e00: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e05: jmp    27b9e44
    0x27b9e07: mov    rbx,rax
    0x27b9e0a: lea    rdi,[rsp+0x78]
    0x27b9e0f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e14: lea    rdi,[rsp+0x300]
    0x27b9e1c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e21: jmp    27b9e26
    0x27b9e23: mov    rbx,rax
    0x27b9e26: lea    rdi,[rsp+0x28]
    0x27b9e2b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e30: lea    rdi,[rsp+0x10]
    0x27b9e35: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e3a: jmp    27b9e5b
    0x27b9e3c: mov    rbx,rax
    0x27b9e3f: jmp    27b9e30
    0x27b9e41: mov    rbx,rax
    0x27b9e44: lea    rdi,[rsp+0x10]
    0x27b9e49: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e4e: lea    rdi,[rsp+0x300]
    0x27b9e56: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b9e5b: lea    rdi,[rsp+0x58]
    0x27b9e60: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e65: lea    rdi,[rsp+0xc8]
    0x27b9e6d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9e72: lea    rdi,[rsp+0x40]
    0x27b9e77: call   1eb4400 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b9e7c: lea    rdi,[rsp+0xb0]
    0x27b9e84: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b9e89: lea    rdi,[rsp+0x88]
    0x27b9e91: call   1eb4400 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b9e96: lea    rdi,[rsp+0xd8]
    0x27b9e9e: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b9ea3: lea    rdi,[rsp+0xa0]
    0x27b9eab: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b9eb0: mov    rdi,rbx
    0x27b9eb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b8b60";
}
// XP2 pending 0x27b9ec0
int32 GameCore::Cache::Lua::IWorldCongress::lGetTurnsUntilSpecialSessionAllowed(lua_State * L) {
    /* XP2 assembly
    0x27b9ec0: push   rbp
    0x27b9ec1: push   rbx
    0x27b9ec2: push   rax
    0x27b9ec3: mov    rbx,rdi
    0x27b9ec6: mov    ebp,0x1
    0x27b9ecb: mov    esi,0x1
    0x27b9ed0: mov    edx,0x1
    0x27b9ed5: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b9eda: test   rax,rax
    0x27b9edd: je     27b9ef3
    0x27b9edf: mov    rdi,rax
    0x27b9ee2: call   1f78060 <GameCore::Cache::Congress::Manager::GetTurnsUntilSpecialMeeting() const@plt>
    0x27b9ee7: mov    rdi,rbx
    0x27b9eea: mov    esi,eax
    0x27b9eec: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b9ef1: jmp    27b9ef5
    0x27b9ef3: xor    ebp,ebp
    0x27b9ef5: mov    eax,ebp
    0x27b9ef7: add    rsp,0x8
    0x27b9efb: pop    rbx
    0x27b9efc: pop    rbp
    0x27b9efd: ret
    */
    throw "TODO: reconstruct 0x27b9ec0";
}
// XP2 pending 0x27b9f00
int32 GameCore::Cache::Lua::IWorldCongress::lGetPreviousVotesOnResolution(lua_State * L) {
    /* XP2 assembly
    0x27b9f00: push   rbp
    0x27b9f01: push   r15
    0x27b9f03: push   r14
    0x27b9f05: push   r13
    0x27b9f07: push   r12
    0x27b9f09: push   rbx
    0x27b9f0a: sub    rsp,0x298
    0x27b9f11: mov    r14,rdi
    0x27b9f14: mov    esi,0x1
    0x27b9f19: mov    edx,0x1
    0x27b9f1e: call   1ec25f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27b9f23: mov    r12,rax
    0x27b9f26: mov    esi,0x2
    0x27b9f2b: mov    rdi,r14
    0x27b9f2e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b9f33: mov    r15d,eax
    0x27b9f36: xor    ebp,ebp
    0x27b9f38: test   r12,r12
    0x27b9f3b: je     27ba4e7
    0x27b9f41: lea    rbx,[rsp+0x1f0]
    0x27b9f49: mov    rdi,rbx
    0x27b9f4c: mov    rsi,r12
    0x27b9f4f: mov    edx,r15d
    0x27b9f52: call   1f021e0 <GameCore::Cache::Congress::Manager::GetSingleReviewItem(GameCore::ResolutionTypes) const@plt>
    0x27b9f57: mov    rdi,rbx
    0x27b9f5a: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b9f5f: test   eax,eax
    0x27b9f61: je     27ba4da
    0x27b9f67: lea    rdi,[rsp+0x18]
    0x27b9f6c: mov    ecx,0x1
    0x27b9f71: mov    rsi,r12
    0x27b9f74: mov    edx,r15d
    0x27b9f77: call   1e0dca0 <GameCore::Cache::Congress::Manager::GetResolutionSummary(GameCore::ResolutionTypes, bool) const@plt>
    0x27b9f7c: lea    rdi,[rsp+0x18]
    0x27b9f81: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b9f86: xor    ebp,ebp
    0x27b9f88: cmp    eax,0x5
    0x27b9f8b: jne    27ba4d0
    0x27b9f91: lea    rdi,[rsp+0x8]
    0x27b9f96: xor    edx,edx
    0x27b9f98: mov    ecx,0x9
    0x27b9f9d: mov    rsi,r14
    0x27b9fa0: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b9fa5: lea    rdx,[rip+0x7a7272]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x27b9fac: lea    rdi,[rsp+0x138]
    0x27b9fb4: lea    rsi,[rsp+0x8]
    0x27b9fb9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b9fbe: lea    rdi,[rsp+0x138]
    0x27b9fc6: mov    esi,r15d
    0x27b9fc9: call   1f6ab90 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::ResolutionTypes>(GameCore::ResolutionTypes)@plt>
    0x27b9fce: lea    rdi,[rsp+0x138]
    0x27b9fd6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b9fdb: lea    rdi,[rsp+0x18]
    0x27b9fe0: xor    esi,esi
    0x27b9fe2: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27b9fe7: mov    rdi,rax
    0x27b9fea: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b9fef: mov    rbp,rax
    0x27b9ff2: lea    rdx,[rip+0x75aa0b]        # 2f14a04 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x144>
    0x27b9ff9: lea    rdi,[rsp+0x120]
    0x27ba001: lea    rsi,[rsp+0x8]
    0x27ba006: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba00b: lea    rdi,[rsp+0x120]
    0x27ba013: mov    rsi,rbp
    0x27ba016: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba01b: lea    rdi,[rsp+0x120]
    0x27ba023: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba028: mov    rdi,r12
    0x27ba02b: mov    esi,r15d
    0x27ba02e: call   1f7f700 <GameCore::Cache::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes) const@plt>
    0x27ba033: mov    rbp,rax
    0x27ba036: lea    rdx,[rip+0x75a9bc]        # 2f149f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x139>
    0x27ba03d: lea    rdi,[rsp+0x108]
    0x27ba045: lea    rsi,[rsp+0x8]
    0x27ba04a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba04f: lea    rdi,[rsp+0x108]
    0x27ba057: mov    rsi,rbp
    0x27ba05a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba05f: lea    rdi,[rsp+0x108]
    0x27ba067: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba06c: lea    rdi,[rsp+0x18]
    0x27ba071: mov    esi,0x1
    0x27ba076: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ba07b: mov    rdi,rax
    0x27ba07e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba083: mov    rbp,rax
    0x27ba086: lea    rdx,[rip+0x75a984]        # 2f14a11 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x151>
    0x27ba08d: lea    rdi,[rsp+0xf0]
    0x27ba095: lea    rsi,[rsp+0x8]
    0x27ba09a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba09f: lea    rdi,[rsp+0xf0]
    0x27ba0a7: mov    rsi,rbp
    0x27ba0aa: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba0af: lea    rdi,[rsp+0xf0]
    0x27ba0b7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba0bc: lea    rdi,[rsp+0x18]
    0x27ba0c1: mov    esi,0x2
    0x27ba0c6: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ba0cb: mov    rdi,rax
    0x27ba0ce: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba0d3: mov    rbp,rax
    0x27ba0d6: lea    rdx,[rip+0x75a9cf]        # 2f14aac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1ec>
    0x27ba0dd: lea    rdi,[rsp+0xd8]
    0x27ba0e5: lea    rsi,[rsp+0x8]
    0x27ba0ea: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba0ef: lea    rdi,[rsp+0xd8]
    0x27ba0f7: mov    rsi,rbp
    0x27ba0fa: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba0ff: lea    rdi,[rsp+0xd8]
    0x27ba107: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba10c: lea    rdi,[rsp+0x18]
    0x27ba111: mov    esi,0x3
    0x27ba116: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ba11b: mov    rdi,rax
    0x27ba11e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba123: mov    rbp,rax
    0x27ba126: lea    rdx,[rip+0x75a8f3]        # 2f14a20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x160>
    0x27ba12d: lea    rdi,[rsp+0xc0]
    0x27ba135: lea    rsi,[rsp+0x8]
    0x27ba13a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba13f: lea    rdi,[rsp+0xc0]
    0x27ba147: mov    rsi,rbp
    0x27ba14a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba14f: lea    rdi,[rsp+0xc0]
    0x27ba157: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba15c: lea    rdi,[rsp+0x18]
    0x27ba161: mov    esi,0x4
    0x27ba166: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ba16b: mov    rdi,rax
    0x27ba16e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba173: mov    rbp,rax
    0x27ba176: lea    rdx,[rip+0x75a8b1]        # 2f14a2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x16e>
    0x27ba17d: lea    rdi,[rsp+0xa8]
    0x27ba185: lea    rsi,[rsp+0x8]
    0x27ba18a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba18f: lea    rdi,[rsp+0xa8]
    0x27ba197: mov    rsi,rbp
    0x27ba19a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba19f: lea    rdi,[rsp+0xa8]
    0x27ba1a7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba1ac: mov    rdi,r12
    0x27ba1af: mov    esi,r15d
    0x27ba1b2: call   1f8a9c0 <GameCore::Cache::Congress::Manager::GetResolutionWinningPlayer(GameCore::ResolutionTypes) const@plt>
    0x27ba1b7: mov    ebx,eax
    0x27ba1b9: lea    rdx,[rip+0x75a87a]        # 2f14a3a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x17a>
    0x27ba1c0: lea    rdi,[rsp+0x90]
    0x27ba1c8: lea    rsi,[rsp+0x8]
    0x27ba1cd: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba1d2: lea    rdi,[rsp+0x90]
    0x27ba1da: mov    esi,ebx
    0x27ba1dc: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27ba1e1: lea    rdi,[rsp+0x90]
    0x27ba1e9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba1ee: lea    rdi,[rsp+0x1f0]
    0x27ba1f6: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ba1fb: lea    rdi,[rsp+0x30]
    0x27ba200: xor    edx,edx
    0x27ba202: mov    rsi,r14
    0x27ba205: mov    ecx,eax
    0x27ba207: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27ba20c: lea    rdi,[rsp+0x1f0]
    0x27ba214: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ba219: test   eax,eax
    0x27ba21b: je     27ba465
    0x27ba221: xor    r13d,r13d
    0x27ba224: lea    rbx,[rsp+0x1c8]
    0x27ba22c: lea    rbp,[rsp+0x1f0]
    0x27ba234: lea    r15,[rsp+0x78]
    0x27ba239: mov    edx,0x6
    0x27ba23e: xor    ecx,ecx
    0x27ba240: mov    rdi,rbx
    0x27ba243: mov    rsi,r14
    0x27ba246: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27ba24b: mov    rdi,rbp
    0x27ba24e: mov    rsi,r13
    0x27ba251: call   1e59460 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ba256: mov    ebp,DWORD PTR [rax]
    0x27ba258: mov    rdi,r15
    0x27ba25b: mov    rsi,rbx
    0x27ba25e: lea    rdx,[rip+0x753028]        # 2f0d28d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x43d>
    0x27ba265: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba26a: mov    r12,rbx
    0x27ba26d: lea    rbx,[rsp+0x78]
    0x27ba272: mov    rdi,rbx
    0x27ba275: mov    esi,ebp
    0x27ba277: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x27ba27c: mov    rdi,rbx
    0x27ba27f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba284: lea    rdi,[rsp+0x280]
    0x27ba28c: mov    rsi,r13
    0x27ba28f: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ba294: mov    ebp,DWORD PTR [rax]
    0x27ba296: lea    rdi,[rsp+0x1b0]
    0x27ba29e: mov    rsi,r12
    0x27ba2a1: lea    rdx,[rip+0x6478b6]        # 2e01b5e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x32e>
    0x27ba2a8: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba2ad: lea    rbx,[rsp+0x1b0]
    0x27ba2b5: mov    rdi,rbx
    0x27ba2b8: mov    esi,ebp
    0x27ba2ba: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27ba2bf: mov    rdi,rbx
    0x27ba2c2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba2c7: lea    rdi,[rsp+0x268]
    0x27ba2cf: mov    rsi,r13
    0x27ba2d2: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ba2d7: mov    ebp,DWORD PTR [rax]
    0x27ba2d9: lea    rdi,[rsp+0x198]
    0x27ba2e1: mov    rsi,r12
    0x27ba2e4: lea    rdx,[rip+0x75a7ae]        # 2f14a99 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1d9>
    0x27ba2eb: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba2f0: lea    rbx,[rsp+0x198]
    0x27ba2f8: mov    rdi,rbx
    0x27ba2fb: mov    esi,ebp
    0x27ba2fd: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27ba302: mov    rdi,rbx
    0x27ba305: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba30a: lea    rdi,[rsp+0x220]
    0x27ba312: mov    rsi,r13
    0x27ba315: call   1f6fe70 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ba31a: mov    rdi,rax
    0x27ba31d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba322: mov    r15,rax
    0x27ba325: lea    rdi,[rsp+0x180]
    0x27ba32d: mov    rsi,r12
    0x27ba330: lea    rdx,[rip+0x75a76f]        # 2f14aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1e6>
    0x27ba337: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba33c: lea    rbx,[rsp+0x180]
    0x27ba344: mov    rdi,rbx
    0x27ba347: mov    rsi,r15
    0x27ba34a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba34f: mov    rdi,rbx
    0x27ba352: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba357: lea    rdi,[rsp+0x238]
    0x27ba35f: mov    rsi,r13
    0x27ba362: call   1f6fe70 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ba367: mov    rdi,rax
    0x27ba36a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba36f: mov    rbp,rax
    0x27ba372: lea    rdi,[rsp+0x168]
    0x27ba37a: mov    rsi,r12
    0x27ba37d: lea    rdx,[rip+0x75a734]        # 2f14ab8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x1f8>
    0x27ba384: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba389: lea    rbx,[rsp+0x168]
    0x27ba391: mov    rdi,rbx
    0x27ba394: mov    rsi,rbp
    0x27ba397: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba39c: mov    rdi,rbx
    0x27ba39f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba3a4: lea    rdi,[rsp+0x208]
    0x27ba3ac: mov    rsi,r13
    0x27ba3af: call   1f6fe70 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ba3b4: mov    rdi,rax
    0x27ba3b7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27ba3bc: mov    rbp,rax
    0x27ba3bf: lea    rdi,[rsp+0x150]
    0x27ba3c7: mov    rsi,r12
    0x27ba3ca: lea    rdx,[rip+0x75a6ff]        # 2f14ad0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x210>
    0x27ba3d1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba3d6: lea    rbx,[rsp+0x150]
    0x27ba3de: mov    rdi,rbx
    0x27ba3e1: mov    rsi,rbp
    0x27ba3e4: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27ba3e9: mov    rdi,rbx
    0x27ba3ec: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba3f1: lea    rdi,[rsp+0x50]
    0x27ba3f6: mov    rsi,r12
    0x27ba3f9: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27ba3fe: lea    rbp,[rsp+0x1d8]
    0x27ba406: mov    rdi,rbp
    0x27ba409: lea    rsi,[rsp+0x30]
    0x27ba40e: mov    edx,r13d
    0x27ba411: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27ba416: mov    rdi,rbp
    0x27ba419: lea    rbx,[rsp+0x50]
    0x27ba41e: mov    rsi,rbx
    0x27ba421: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27ba426: mov    rdi,rbp
    0x27ba429: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba42e: mov    rdi,rbx
    0x27ba431: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba436: mov    rdi,r12
    0x27ba439: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba43e: add    r13,0x1
    0x27ba442: lea    rbp,[rsp+0x1f0]
    0x27ba44a: mov    rdi,rbp
    0x27ba44d: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ba452: mov    eax,eax
    0x27ba454: cmp    r13,rax
    0x27ba457: mov    rbx,r12
    0x27ba45a: lea    r15,[rsp+0x78]
    0x27ba45f: jb     27ba239
    0x27ba465: lea    rdi,[rsp+0x40]
    0x27ba46a: lea    rsi,[rsp+0x30]
    0x27ba46f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27ba474: lea    rdx,[rip+0x75a666]        # 2f14ae1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>+0x221>
    0x27ba47b: lea    rdi,[rsp+0x60]
    0x27ba480: lea    rsi,[rsp+0x8]
    0x27ba485: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27ba48a: lea    rdi,[rsp+0x60]
    0x27ba48f: lea    rsi,[rsp+0x40]
    0x27ba494: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27ba499: lea    rdi,[rsp+0x60]
    0x27ba49e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba4a3: lea    rdi,[rsp+0x40]
    0x27ba4a8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba4ad: lea    rdi,[rsp+0x8]
    0x27ba4b2: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27ba4b7: lea    rdi,[rsp+0x30]
    0x27ba4bc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba4c1: lea    rdi,[rsp+0x8]
    0x27ba4c6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba4cb: mov    ebp,0x1
    0x27ba4d0: lea    rdi,[rsp+0x18]
    0x27ba4d5: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba4da: lea    rdi,[rsp+0x1f0]
    0x27ba4e2: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x27ba4e7: mov    eax,ebp
    0x27ba4e9: add    rsp,0x298
    0x27ba4f0: pop    rbx
    0x27ba4f1: pop    r12
    0x27ba4f3: pop    r13
    0x27ba4f5: pop    r14
    0x27ba4f7: pop    r15
    0x27ba4f9: pop    rbp
    0x27ba4fa: ret
    0x27ba4fb: mov    rbx,rax
    0x27ba4fe: lea    rdi,[rsp+0x60]
    0x27ba503: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba508: jmp    27ba50d
    0x27ba50a: mov    rbx,rax
    0x27ba50d: lea    rdi,[rsp+0x40]
    0x27ba512: jmp    27ba668
    0x27ba517: mov    rbx,rax
    0x27ba51a: jmp    27ba66d
    0x27ba51f: mov    rbx,rax
    0x27ba522: jmp    27ba677
    0x27ba527: mov    rbx,rax
    0x27ba52a: lea    rdi,[rsp+0x90]
    0x27ba532: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba537: jmp    27ba677
    0x27ba53c: mov    rbx,rax
    0x27ba53f: lea    rdi,[rsp+0xa8]
    0x27ba547: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba54c: jmp    27ba677
    0x27ba551: mov    rbx,rax
    0x27ba554: lea    rdi,[rsp+0xc0]
    0x27ba55c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba561: jmp    27ba677
    0x27ba566: mov    rbx,rax
    0x27ba569: lea    rdi,[rsp+0xd8]
    0x27ba571: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba576: jmp    27ba677
    0x27ba57b: mov    rbx,rax
    0x27ba57e: lea    rdi,[rsp+0xf0]
    0x27ba586: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba58b: jmp    27ba677
    0x27ba590: mov    rbx,rax
    0x27ba593: lea    rdi,[rsp+0x108]
    0x27ba59b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba5a0: jmp    27ba677
    0x27ba5a5: mov    rbx,rax
    0x27ba5a8: lea    rdi,[rsp+0x120]
    0x27ba5b0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba5b5: jmp    27ba677
    0x27ba5ba: mov    rbx,rax
    0x27ba5bd: lea    rdi,[rsp+0x138]
    0x27ba5c5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba5ca: jmp    27ba677
    0x27ba5cf: mov    rbx,rax
    0x27ba5d2: jmp    27ba681
    0x27ba5d7: mov    rbx,rax
    0x27ba5da: jmp    27ba68b
    0x27ba5df: mov    rbx,rax
    0x27ba5e2: jmp    27ba677
    0x27ba5e7: mov    rbx,rax
    0x27ba5ea: lea    rdi,[rsp+0x1d8]
    0x27ba5f2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba5f7: jmp    27ba5fc
    0x27ba5f9: mov    rbx,rax
    0x27ba5fc: lea    rdi,[rsp+0x50]
    0x27ba601: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba606: jmp    27ba660
    0x27ba608: mov    rbx,rax
    0x27ba60b: lea    rdi,[rsp+0x150]
    0x27ba613: jmp    27ba651
    0x27ba615: mov    rbx,rax
    0x27ba618: lea    rdi,[rsp+0x168]
    0x27ba620: jmp    27ba651
    0x27ba622: mov    rbx,rax
    0x27ba625: lea    rdi,[rsp+0x180]
    0x27ba62d: jmp    27ba651
    0x27ba62f: mov    rbx,rax
    0x27ba632: lea    rdi,[rsp+0x198]
    0x27ba63a: jmp    27ba651
    0x27ba63c: mov    rbx,rax
    0x27ba63f: lea    rdi,[rsp+0x1b0]
    0x27ba647: jmp    27ba651
    0x27ba649: mov    rbx,rax
    0x27ba64c: lea    rdi,[rsp+0x78]
    0x27ba651: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27ba656: jmp    27ba660
    0x27ba658: mov    rbx,rax
    0x27ba65b: jmp    27ba66d
    0x27ba65d: mov    rbx,rax
    0x27ba660: lea    rdi,[rsp+0x1c8]
    0x27ba668: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba66d: lea    rdi,[rsp+0x30]
    0x27ba672: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba677: lea    rdi,[rsp+0x8]
    0x27ba67c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27ba681: lea    rdi,[rsp+0x18]
    0x27ba686: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba68b: lea    rdi,[rsp+0x1f0]
    0x27ba693: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x27ba698: mov    rdi,rbx
    0x27ba69b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b9f00";
}
#endif // XP2 scaffold
