
#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderConfigurationManager
// XP2 pending 0x2d403a0
void GameCore::Lua::IWorldBuilderConfigurationManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2d403a0: push   rbp
    0x2d403a1: push   rbx
    0x2d403a2: push   rax
    0x2d403a3: mov    ebp,esi
    0x2d403a5: mov    rbx,rdi
    0x2d403a8: mov    rsi,QWORD PTR [rip+0xdca2a9]        # 3b0a658 <GameCore::Lua::IWorldBuilderConfigurationManager::lGetMapValues(lua_State*)+0xdca228>
    0x2d403af: lea    rcx,[rip+0x24770c]        # 2f87ac2 <GameSummaryRepository_CurrentVersion+0x452>
    0x2d403b6: xor    edx,edx
    0x2d403b8: xor    r8d,r8d
    0x2d403bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d403c0: lea    rdx,[rip+0x2476fc]        # 2f87ac3 <GameSummaryRepository_CurrentVersion+0x453>
    0x2d403c7: mov    rdi,rbx
    0x2d403ca: mov    esi,ebp
    0x2d403cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d403d1: mov    rsi,QWORD PTR [rip+0xdd82b0]        # 3b18688 <GameCore::Lua::IWorldBuilderConfigurationManager::lGetMapValue(lua_State*)+0xdd7f68>
    0x2d403d8: lea    rcx,[rip+0x2476f1]        # 2f87ad0 <GameSummaryRepository_CurrentVersion+0x460>
    0x2d403df: xor    edx,edx
    0x2d403e1: xor    r8d,r8d
    0x2d403e4: mov    rdi,rbx
    0x2d403e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d403ec: lea    rdx,[rip+0x2476de]        # 2f87ad1 <GameSummaryRepository_CurrentVersion+0x461>
    0x2d403f3: mov    rdi,rbx
    0x2d403f6: mov    esi,ebp
    0x2d403f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d403fd: mov    rsi,QWORD PTR [rip+0xddcadc]        # 3b1cee0 <GameCore::Lua::IWorldBuilderConfigurationManager::lSetMapValue(lua_State*)+0xddc700>
    0x2d40404: lea    rcx,[rip+0x2476d2]        # 2f87add <GameSummaryRepository_CurrentVersion+0x46d>
    0x2d4040b: xor    edx,edx
    0x2d4040d: xor    r8d,r8d
    0x2d40410: mov    rdi,rbx
    0x2d40413: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d40418: lea    rdx,[rip+0x2476bf]        # 2f87ade <GameSummaryRepository_CurrentVersion+0x46e>
    0x2d4041f: mov    rdi,rbx
    0x2d40422: mov    esi,ebp
    0x2d40424: add    rsp,0x8
    0x2d40428: pop    rbx
    0x2d40429: pop    rbp
    0x2d4042a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d403a0";
}
// XP2 pending 0x2d408d0
void GameCore::Lua::IWorldBuilderConfigurationManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d408d0: jmp    1e5c840 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d408d0";
}
// XP2 pending 0x2d40a60
const char * GameCore::Lua::IWorldBuilderConfigurationManager::GetTypeName() {
    /* XP2 assembly
    0x2d40a60: lea    rax,[rip+0x247095]        # 2f87afc <GameSummaryRepository_CurrentVersion+0x48c>
    0x2d40a67: ret
    */
    throw "TODO: reconstruct 0x2d40a60";
}
// XP2 pending 0x2d40430
int32 GameCore::Lua::IWorldBuilderConfigurationManager::lGetMapValues(lua_State * L) {
    /* XP2 assembly
    0x2d40430: push   r15
    0x2d40432: push   r14
    0x2d40434: push   rbx
    0x2d40435: sub    rsp,0x1c0
    0x2d4043c: mov    rbx,rdi
    0x2d4043f: mov    esi,0x1
    0x2d40444: mov    edx,0x1
    0x2d40449: call   1e64f40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d4044e: xor    esi,esi
    0x2d40450: mov    edx,0x2
    0x2d40455: mov    rdi,rbx
    0x2d40458: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d4045d: lea    rdi,[rsp+0x8]
    0x2d40462: mov    edx,0xffffffff
    0x2d40467: mov    rsi,rbx
    0x2d4046a: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2d4046f: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d40474: mov    r15,rax
    0x2d40477: mov    rdi,r15
    0x2d4047a: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2d4047f: mov    r14,rax
    0x2d40482: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d40487: mov    rdi,rax
    0x2d4048a: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2d4048f: mov    ebx,eax
    0x2d40491: lea    rdx,[rip+0x22a514]        # 2f6a9ac <Serialization::CurrentVersion+0xbc>
    0x2d40498: lea    rdi,[rsp+0x98]
    0x2d404a0: lea    rsi,[rsp+0x8]
    0x2d404a5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2d404aa: lea    rdi,[rsp+0x98]
    0x2d404b2: mov    esi,ebx
    0x2d404b4: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2d404b9: lea    rdi,[rsp+0x98]
    0x2d404c1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d404c6: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d404cb: mov    rdi,rax
    0x2d404ce: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2d404d3: mov    ebx,eax
    0x2d404d5: lea    rdx,[rip+0x22a4de]        # 2f6a9ba <Serialization::CurrentVersion+0xca>
    0x2d404dc: lea    rdi,[rsp+0x80]
    0x2d404e4: lea    rsi,[rsp+0x8]
    0x2d404e9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2d404ee: lea    rdi,[rsp+0x80]
    0x2d404f6: mov    esi,ebx
    0x2d404f8: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2d404fd: lea    rdi,[rsp+0x80]
    0x2d40505: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d4050a: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d4050f: mov    rdi,rax
    0x2d40512: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2d40517: mov    ebx,eax
    0x2d40519: lea    rdx,[rip+0x1cf53f]        # 2f0fa5f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x11f>
    0x2d40520: lea    rdi,[rsp+0x68]
    0x2d40525: lea    rsi,[rsp+0x8]
    0x2d4052a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2d4052f: movzx  esi,bl
    0x2d40532: lea    rdi,[rsp+0x68]
    0x2d40537: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x2d4053c: lea    rdi,[rsp+0x68]
    0x2d40541: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d40546: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d4054b: mov    rdi,rax
    0x2d4054e: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2d40553: mov    ebx,eax
    0x2d40555: lea    rdx,[rip+0x1cf50b]        # 2f0fa67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x127>
    0x2d4055c: lea    rdi,[rsp+0x50]
    0x2d40561: lea    rsi,[rsp+0x8]
    0x2d40566: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2d4056b: movzx  esi,bl
    0x2d4056e: lea    rdi,[rsp+0x50]
    0x2d40573: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x2d40578: lea    rdi,[rsp+0x50]
    0x2d4057d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d40582: lea    rdi,[rsp+0xb0]
    0x2d4058a: call   1f85fd0 <String::Buffer<260u, (String::Encoding)0>::Buffer()@plt>
    0x2d4058f: lea    rdi,[rsp+0x18]
    0x2d40594: lea    rsi,[rsp+0xb0]
    0x2d4059c: call   1f0b3c0 <String::Buffer<260u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d405a1: lea    rdi,[rsp+0x18]
    0x2d405a6: call   1f0bc10 <String::Buffer<260u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d405ab: mov    rbx,rax
    0x2d405ae: lea    rdi,[rsp+0xb0]
    0x2d405b6: call   1e34f80 <String::Buffer<260u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d405bb: mov    rdi,r14
    0x2d405be: mov    rsi,rbx
    0x2d405c1: mov    edx,eax
    0x2d405c3: call   1f4d3c0 <GameCore::Configuration::Map::Instance::GetScript(char*, unsigned int) const@plt>
    0x2d405c8: mov    ebx,eax
    0x2d405ca: lea    rdi,[rsp+0x18]
    0x2d405cf: call   1f4c570 <String::Buffer<260u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d405d4: test   bl,bl
    0x2d405d6: je     2d40615
    0x2d405d8: lea    rdi,[rsp+0xb0]
    0x2d405e0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d405e5: mov    rbx,rax
    0x2d405e8: lea    rdx,[rip+0x2474fb]        # 2f87aea <GameSummaryRepository_CurrentVersion+0x47a>
    0x2d405ef: lea    rdi,[rsp+0x38]
    0x2d405f4: lea    rsi,[rsp+0x8]
    0x2d405f9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2d405fe: lea    rdi,[rsp+0x38]
    0x2d40603: mov    rsi,rbx
    0x2d40606: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2d4060b: lea    rdi,[rsp+0x38]
    0x2d40610: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d40615: mov    rdi,r15
    0x2d40618: call   1f18aa0 <GameCore::Configuration::Game::Instance::GetRuleSet() const@plt>
    0x2d4061d: test   rax,rax
    0x2d40620: je     2d4065a
    0x2d40622: mov    rdi,r15
    0x2d40625: call   1f18aa0 <GameCore::Configuration::Game::Instance::GetRuleSet() const@plt>
    0x2d4062a: mov    rbx,rax
    0x2d4062d: lea    rdx,[rip+0x2474c0]        # 2f87af4 <GameSummaryRepository_CurrentVersion+0x484>
    0x2d40634: lea    rdi,[rsp+0x20]
    0x2d40639: lea    rsi,[rsp+0x8]
    0x2d4063e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2d40643: lea    rdi,[rsp+0x20]
    0x2d40648: mov    rsi,rbx
    0x2d4064b: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2d40650: lea    rdi,[rsp+0x20]
    0x2d40655: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d4065a: lea    rdi,[rsp+0xb0]
    0x2d40662: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d40667: lea    rdi,[rsp+0x8]
    0x2d4066c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2d40671: mov    eax,0x1
    0x2d40676: add    rsp,0x1c0
    0x2d4067d: pop    rbx
    0x2d4067e: pop    r14
    0x2d40680: pop    r15
    0x2d40682: ret
    0x2d40683: mov    rbx,rax
    0x2d40686: lea    rdi,[rsp+0x38]
    0x2d4068b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d40690: jmp    2d406f7
    0x2d40692: mov    rbx,rax
    0x2d40695: lea    rdi,[rsp+0x20]
    0x2d4069a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d4069f: jmp    2d406f7
    0x2d406a1: mov    rbx,rax
    0x2d406a4: lea    rdi,[rsp+0x18]
    0x2d406a9: call   1f4c570 <String::Buffer<260u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d406ae: jmp    2d406f7
    0x2d406b0: jmp    2d40706
    0x2d406b2: mov    rbx,rax
    0x2d406b5: lea    rdi,[rsp+0x50]
    0x2d406ba: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d406bf: jmp    2d40709
    0x2d406c1: mov    rbx,rax
    0x2d406c4: lea    rdi,[rsp+0x68]
    0x2d406c9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d406ce: jmp    2d40709
    0x2d406d0: mov    rbx,rax
    0x2d406d3: lea    rdi,[rsp+0x80]
    0x2d406db: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d406e0: jmp    2d40709
    0x2d406e2: mov    rbx,rax
    0x2d406e5: lea    rdi,[rsp+0x98]
    0x2d406ed: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2d406f2: jmp    2d40709
    0x2d406f4: mov    rbx,rax
    0x2d406f7: lea    rdi,[rsp+0xb0]
    0x2d406ff: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d40704: jmp    2d40709
    0x2d40706: mov    rbx,rax
    0x2d40709: lea    rdi,[rsp+0x8]
    0x2d4070e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2d40713: mov    rdi,rbx
    0x2d40716: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d40430";
}
// XP2 pending 0x2d40720
int32 GameCore::Lua::IWorldBuilderConfigurationManager::lGetMapValue(lua_State * L) {
    /* XP2 assembly
    0x2d40720: push   rbp
    0x2d40721: push   r15
    0x2d40723: push   r14
    0x2d40725: push   rbx
    0x2d40726: push   rax
    0x2d40727: mov    rbx,rdi
    0x2d4072a: mov    esi,0x1
    0x2d4072f: mov    edx,0x1
    0x2d40734: call   1e64f40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d40739: mov    esi,0x1
    0x2d4073e: mov    rdi,rbx
    0x2d40741: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d40746: mov    ebp,eax
    0x2d40748: mov    rdi,rbx
    0x2d4074b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d40750: cmp    eax,0x2
    0x2d40753: jl     2d4078a
    0x2d40755: mov    esi,0x2
    0x2d4075a: mov    rdi,rbx
    0x2d4075d: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d40762: test   eax,eax
    0x2d40764: je     2d4078a
    0x2d40766: call   1e86260 <GameCore::WorldBuilder::Configuration::Manager::GetInstance()@plt>
    0x2d4076b: mov    r14,rax
    0x2d4076e: mov    esi,0x4
    0x2d40773: mov    rdi,rbx
    0x2d40776: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d4077b: mov    rdi,r14
    0x2d4077e: mov    esi,ebp
    0x2d40780: mov    rdx,rax
    0x2d40783: call   1f4b070 <GameCore::WorldBuilder::Configuration::Manager::GetMapValue(unsigned int, char const*)@plt>
    0x2d40788: jmp    2d40799
    0x2d4078a: call   1e86260 <GameCore::WorldBuilder::Configuration::Manager::GetInstance()@plt>
    0x2d4078f: mov    rdi,rax
    0x2d40792: mov    esi,ebp
    0x2d40794: call   1f9ce70 <GameCore::WorldBuilder::Configuration::Manager::GetMapValue(unsigned int)@plt>
    0x2d40799: mov    r14,rax
    0x2d4079c: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d407a1: mov    rbp,rax
    0x2d407a4: mov    rax,QWORD PTR [rbp+0x0]
    0x2d407a8: mov    r15,QWORD PTR [rax+0xa0]
    0x2d407af: mov    rdi,r14
    0x2d407b2: call   1f342d0 <GameCore::WorldBuilder::ValueEntry::GetValue() const@plt>
    0x2d407b7: mov    rdi,rbp
    0x2d407ba: mov    rsi,rbx
    0x2d407bd: mov    rdx,rax
    0x2d407c0: call   r15
    0x2d407c3: mov    eax,0x1
    0x2d407c8: add    rsp,0x8
    0x2d407cc: pop    rbx
    0x2d407cd: pop    r14
    0x2d407cf: pop    r15
    0x2d407d1: pop    rbp
    0x2d407d2: ret
    */
    throw "TODO: reconstruct 0x2d40720";
}
// XP2 pending 0x2d407e0
int32 GameCore::Lua::IWorldBuilderConfigurationManager::lSetMapValue(lua_State * L) {
    /* XP2 assembly
    0x2d407e0: push   rbp
    0x2d407e1: push   rbx
    0x2d407e2: sub    rsp,0x48
    0x2d407e6: mov    rbx,rdi
    0x2d407e9: mov    esi,0x1
    0x2d407ee: mov    edx,0x1
    0x2d407f3: call   1e64f40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d407f8: mov    esi,0x2
    0x2d407fd: mov    rdi,rbx
    0x2d40800: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d40805: mov    ebp,eax
    0x2d40807: mov    rdi,rbx
    0x2d4080a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4080f: cmp    eax,0x3
    0x2d40812: jl     2d4089f
    0x2d40818: lea    rdi,[rsp+0x20]
    0x2d4081d: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d40822: mov    esi,0x3
    0x2d40827: mov    rdi,rbx
    0x2d4082a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4082f: test   eax,eax
    0x2d40831: je     2d40867
    0x2d40833: mov    esi,0x3
    0x2d40838: mov    rdi,rbx
    0x2d4083b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d40840: lea    rdi,[rsp+0x8]
    0x2d40845: mov    esi,eax
    0x2d40847: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2d4084c: lea    rdi,[rsp+0x20]
    0x2d40851: lea    rsi,[rsp+0x8]
    0x2d40856: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d4085b: lea    rdi,[rsp+0x8]
    0x2d40860: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d40865: jmp    2d40881
    0x2d40867: mov    esi,0x3
    0x2d4086c: mov    rdi,rbx
    0x2d4086f: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d40874: lea    rdi,[rsp+0x20]
    0x2d40879: mov    rsi,rax
    0x2d4087c: call   1fa4a80 <GameCore::WorldBuilder::ValueEntry::SetValue(char const*)@plt>
    0x2d40881: call   1e86260 <GameCore::WorldBuilder::Configuration::Manager::GetInstance()@plt>
    0x2d40886: lea    rdx,[rsp+0x20]
    0x2d4088b: mov    rdi,rax
    0x2d4088e: mov    esi,ebp
    0x2d40890: call   1e17550 <GameCore::WorldBuilder::Configuration::Manager::SetMapValue(unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d40895: lea    rdi,[rsp+0x20]
    0x2d4089a: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d4089f: xor    eax,eax
    0x2d408a1: add    rsp,0x48
    0x2d408a5: pop    rbx
    0x2d408a6: pop    rbp
    0x2d408a7: ret
    0x2d408a8: mov    rbx,rax
    0x2d408ab: lea    rdi,[rsp+0x8]
    0x2d408b0: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d408b5: jmp    2d408bc
    0x2d408b7: jmp    2d408b9
    0x2d408b9: mov    rbx,rax
    0x2d408bc: lea    rdi,[rsp+0x20]
    0x2d408c1: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d408c6: mov    rdi,rbx
    0x2d408c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d407e0";
}
#endif // XP2 scaffold
