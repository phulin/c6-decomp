
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IEmergencyManager
// XP2 pending 0x27824d0
void GameCore::Cache::Lua::IEmergencyManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27824d0: push   rbp
    0x27824d1: push   rbx
    0x27824d2: push   rax
    0x27824d3: mov    ebp,esi
    0x27824d5: mov    rbx,rdi
    0x27824d8: mov    rsi,QWORD PTR [rip+0x139c771]        # 3b1ec50 <GameCore::Cache::Lua::IEmergencyManager::lGetEmergencyInfoTable(lua_State*)+0x139c6f0>
    0x27824df: lea    rcx,[rip+0x78a5fa]        # 2f0cae0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x50>
    0x27824e6: xor    edx,edx
    0x27824e8: xor    r8d,r8d
    0x27824eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27824f0: lea    rdx,[rip+0x78a5ea]        # 2f0cae1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x51>
    0x27824f7: mov    rdi,rbx
    0x27824fa: mov    esi,ebp
    0x27824fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2782501: mov    rsi,QWORD PTR [rip+0x139cd90]        # 3b1f298 <GameCore::Cache::Lua::IEmergencyManager::lGetNextBlockingEmergency(lua_State*)+0x139b208>
    0x2782508: lea    rcx,[rip+0x78a5e8]        # 2f0caf7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x67>
    0x278250f: xor    edx,edx
    0x2782511: xor    r8d,r8d
    0x2782514: mov    rdi,rbx
    0x2782517: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278251c: lea    rdx,[rip+0x78a5d5]        # 2f0caf8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x68>
    0x2782523: mov    rdi,rbx
    0x2782526: mov    esi,ebp
    0x2782528: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278252d: mov    rsi,QWORD PTR [rip+0x1398964]        # 3b1ae98 <GameCore::Cache::Lua::IEmergencyManager::lGetSingleEmergency(lua_State*)+0x1396cf8>
    0x2782534: lea    rcx,[rip+0x78a5d6]        # 2f0cb11 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x81>
    0x278253b: xor    edx,edx
    0x278253d: xor    r8d,r8d
    0x2782540: mov    rdi,rbx
    0x2782543: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2782548: lea    rdx,[rip+0x78a5c3]        # 2f0cb12 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x82>
    0x278254f: mov    rdi,rbx
    0x2782552: mov    esi,ebp
    0x2782554: add    rsp,0x8
    0x2782558: pop    rbx
    0x2782559: pop    rbp
    0x278255a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27824d0";
}
// XP2 pending 0x2785d50
void GameCore::Cache::Lua::IEmergencyManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2785d50: jmp    1f42e80 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2785d50";
}
// XP2 pending 0x27861e0
const char * GameCore::Cache::Lua::IEmergencyManager::GetTypeName() {
    /* XP2 assembly
    0x27861e0: lea    rax,[rip+0x786adf]        # 2f0ccc6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x236>
    0x27861e7: ret
    */
    throw "TODO: reconstruct 0x27861e0";
}
// XP2 pending 0x2782560
int32 GameCore::Cache::Lua::IEmergencyManager::lGetEmergencyInfoTable(lua_State * L) {
    /* XP2 assembly
    0x2782560: push   rbp
    0x2782561: push   r15
    0x2782563: push   r14
    0x2782565: push   r13
    0x2782567: push   r12
    0x2782569: push   rbx
    0x278256a: sub    rsp,0x8d8
    0x2782571: mov    r13,rdi
    0x2782574: mov    esi,0x1
    0x2782579: mov    edx,0x1
    0x278257e: call   1f736a0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2782583: mov    rbx,rax
    0x2782586: mov    esi,0x2
    0x278258b: mov    rdi,r13
    0x278258e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2782593: mov    r14d,eax
    0x2782596: test   rbx,rbx
    0x2782599: je     27825e5
    0x278259b: mov    rdi,rbx
    0x278259e: call   1eb4f00 <GameCore::Cache::Emergency::Manager::GetCacheValues() const@plt>
    0x27825a3: mov    r12,rax
    0x27825a6: mov    rdi,r12
    0x27825a9: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27825ae: lea    rdi,[rsp+0x48]
    0x27825b3: xor    ecx,ecx
    0x27825b5: mov    QWORD PTR [rsp+0x40],rcx
    0x27825ba: xor    ecx,ecx
    0x27825bc: mov    rsi,r13
    0x27825bf: mov    edx,eax
    0x27825c1: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27825c6: mov    rdi,r12
    0x27825c9: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27825ce: test   eax,eax
    0x27825d0: je     278395a
    0x27825d6: lea    rbx,[rsp+0x3e0]
    0x27825de: xor    ebp,ebp
    0x27825e0: jmp    27838c0
    0x27825e5: xor    eax,eax
    0x27825e7: jmp    2783973
    0x27825ec: nop    DWORD PTR [rax+0x0]
    0x27825f0: xor    edx,edx
    0x27825f2: mov    ecx,0x1c
    0x27825f7: mov    rdi,r15
    0x27825fa: mov    rsi,r13
    0x27825fd: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782602: mov    QWORD PTR [rsp+0x60],rbp
    0x2782607: lea    rdi,[rsp+0x168]
    0x278260f: mov    rsi,r15
    0x2782612: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782617: lea    rbx,[rsp+0x840]
    0x278261f: mov    rdi,rbx
    0x2782622: lea    rsi,[rsp+0x48]
    0x2782627: mov    rdx,QWORD PTR [rsp+0x40]
    0x278262c: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782631: mov    QWORD PTR [rsp+0x8],r13
    0x2782636: mov    rdi,rbx
    0x2782639: mov    r13,rbx
    0x278263c: lea    rbx,[rsp+0x168]
    0x2782644: mov    rsi,rbx
    0x2782647: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278264c: mov    rdi,r13
    0x278264f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782654: mov    rdi,rbx
    0x2782657: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278265c: mov    ebx,DWORD PTR [rsp+0x3e0]
    0x2782663: lea    rdi,[rsp+0x3c8]
    0x278266b: mov    rsi,r15
    0x278266e: lea    rdx,[rip+0x78a4b0]        # 2f0cb25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x95>
    0x2782675: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278267a: lea    r13,[rsp+0x368]
    0x2782682: lea    rbp,[rsp+0x3c8]
    0x278268a: mov    rdi,rbp
    0x278268d: mov    esi,ebx
    0x278268f: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2782694: mov    rdi,rbp
    0x2782697: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278269c: mov    ebx,DWORD PTR [rsp+0x3e4]
    0x27826a3: lea    rdi,[rsp+0x3b0]
    0x27826ab: mov    rsi,r15
    0x27826ae: lea    rdx,[rip+0x78a603]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x27826b5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27826ba: lea    rbp,[rsp+0x3b0]
    0x27826c2: mov    rdi,rbp
    0x27826c5: mov    esi,ebx
    0x27826c7: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27826cc: mov    rdi,rbp
    0x27826cf: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27826d4: lea    rdi,[rsp+0x4a0]
    0x27826dc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27826e1: mov    rbx,rax
    0x27826e4: lea    rdi,[rsp+0x398]
    0x27826ec: mov    rsi,r15
    0x27826ef: lea    rdx,[rip+0x791952]        # 2f14048 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xf8>
    0x27826f6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27826fb: lea    rbp,[rsp+0x398]
    0x2782703: mov    rdi,rbp
    0x2782706: mov    rsi,rbx
    0x2782709: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278270e: mov    rdi,rbp
    0x2782711: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782716: cmp    DWORD PTR [rsp+0x3e0],0xffffffff
    0x278271e: je     2782764
    0x2782720: lea    rdi,[rsp+0x4a0]
    0x2782728: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278272d: mov    rbx,rax
    0x2782730: lea    rdi,[rsp+0x380]
    0x2782738: mov    rsi,r15
    0x278273b: lea    rdx,[rip+0x78a419]        # 2f0cb5b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xcb>
    0x2782742: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782747: lea    rbp,[rsp+0x380]
    0x278274f: mov    rdi,rbp
    0x2782752: mov    rsi,rbx
    0x2782755: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278275a: mov    rdi,rbp
    0x278275d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782762: jmp    27827c3
    0x2782764: lea    rbp,[rsp+0x858]
    0x278276c: mov    rdi,rbp
    0x278276f: lea    rsi,[rip+0x78a3b8]        # 2f0cb2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x9e>
    0x2782776: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278277b: mov    rdi,rbp
    0x278277e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2782783: mov    rbx,rax
    0x2782786: lea    r13,[rsp+0x828]
    0x278278e: mov    rdi,r13
    0x2782791: mov    rsi,r15
    0x2782794: lea    rdx,[rip+0x78a3c0]        # 2f0cb5b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xcb>
    0x278279b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27827a0: mov    rdi,r13
    0x27827a3: mov    rsi,rbx
    0x27827a6: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27827ab: mov    rdi,r13
    0x27827ae: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27827b3: mov    rdi,rbp
    0x27827b6: call   1e2f960 <Localization::String::~String()@plt>
    0x27827bb: lea    r13,[rsp+0x368]
    0x27827c3: lea    rdi,[rsp+0x4b8]
    0x27827cb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27827d0: mov    rbx,rax
    0x27827d3: mov    rdi,r13
    0x27827d6: mov    rsi,r15
    0x27827d9: lea    rdx,[rip+0x78a38e]        # 2f0cb6e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xde>
    0x27827e0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27827e5: mov    rdi,r13
    0x27827e8: mov    rsi,rbx
    0x27827eb: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27827f0: mov    rdi,r13
    0x27827f3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27827f8: lea    rdi,[rsp+0x4c0]
    0x2782800: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782805: mov    rbx,rax
    0x2782808: lea    rdi,[rsp+0x350]
    0x2782810: mov    rsi,r15
    0x2782813: lea    rdx,[rip+0x78a34f]        # 2f0cb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xd9>
    0x278281a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278281f: lea    rbp,[rsp+0x350]
    0x2782827: mov    rdi,rbp
    0x278282a: mov    rsi,rbx
    0x278282d: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782832: mov    rdi,rbp
    0x2782835: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278283a: lea    rdi,[rsp+0x4a8]
    0x2782842: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782847: mov    rbx,rax
    0x278284a: lea    rdi,[rsp+0x338]
    0x2782852: mov    rsi,r15
    0x2782855: lea    rdx,[rip+0x78a322]        # 2f0cb7e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xee>
    0x278285c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782861: lea    rbp,[rsp+0x338]
    0x2782869: mov    rdi,rbp
    0x278286c: mov    rsi,rbx
    0x278286f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782874: mov    rdi,rbp
    0x2782877: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278287c: lea    rdi,[rsp+0x4b0]
    0x2782884: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782889: mov    rbx,rax
    0x278288c: lea    rdi,[rsp+0x320]
    0x2782894: mov    rsi,r15
    0x2782897: lea    rdx,[rip+0x78a2eb]        # 2f0cb89 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xf9>
    0x278289e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27828a3: lea    rbp,[rsp+0x320]
    0x27828ab: mov    rdi,rbp
    0x27828ae: mov    rsi,rbx
    0x27828b1: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27828b6: mov    rdi,rbp
    0x27828b9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27828be: mov    bl,BYTE PTR [rsp+0x560]
    0x27828c5: lea    rdi,[rsp+0x308]
    0x27828cd: mov    rsi,r15
    0x27828d0: lea    rdx,[rip+0x78a2c7]        # 2f0cb9e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x10e>
    0x27828d7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27828dc: movzx  esi,bl
    0x27828df: lea    rbx,[rsp+0x308]
    0x27828e7: mov    rdi,rbx
    0x27828ea: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x27828ef: mov    rdi,rbx
    0x27828f2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27828f7: lea    rdi,[rsp+0x4c8]
    0x27828ff: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782904: mov    rbx,rax
    0x2782907: lea    rdi,[rsp+0x2f0]
    0x278290f: mov    rsi,r15
    0x2782912: lea    rdx,[rip+0x78a299]        # 2f0cbb2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x122>
    0x2782919: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278291e: lea    rbp,[rsp+0x2f0]
    0x2782926: mov    rdi,rbp
    0x2782929: mov    rsi,rbx
    0x278292c: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782931: mov    rdi,rbp
    0x2782934: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782939: lea    rdi,[rsp+0x4d0]
    0x2782941: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782946: mov    rbx,rax
    0x2782949: lea    rdi,[rsp+0x2d8]
    0x2782951: mov    rsi,r15
    0x2782954: lea    rdx,[rip+0x78a252]        # 2f0cbad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x11d>
    0x278295b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782960: lea    rbp,[rsp+0x2d8]
    0x2782968: mov    rdi,rbp
    0x278296b: mov    rsi,rbx
    0x278296e: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782973: mov    rdi,rbp
    0x2782976: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278297b: lea    rdi,[rsp+0x4d8]
    0x2782983: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782988: mov    rbx,rax
    0x278298b: lea    rdi,[rsp+0x2c0]
    0x2782993: mov    rsi,r15
    0x2782996: lea    rdx,[rip+0x78a20a]        # 2f0cba7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x117>
    0x278299d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27829a2: lea    rbp,[rsp+0x2c0]
    0x27829aa: mov    rdi,rbp
    0x27829ad: mov    rsi,rbx
    0x27829b0: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27829b5: mov    rdi,rbp
    0x27829b8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27829bd: lea    rdi,[rsp+0x498]
    0x27829c5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27829ca: mov    rbx,rax
    0x27829cd: lea    rdi,[rsp+0x2a8]
    0x27829d5: mov    rsi,r15
    0x27829d8: lea    rdx,[rip+0x78a1e3]        # 2f0cbc2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x132>
    0x27829df: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27829e4: lea    rbp,[rsp+0x2a8]
    0x27829ec: mov    rdi,rbp
    0x27829ef: mov    rsi,rbx
    0x27829f2: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27829f7: mov    rdi,rbp
    0x27829fa: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27829ff: lea    rdi,[rsp+0x478]
    0x2782a07: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782a0c: mov    rbx,rax
    0x2782a0f: lea    rdi,[rsp+0x290]
    0x2782a17: mov    rsi,r15
    0x2782a1a: lea    rdx,[rip+0x78a1ac]        # 2f0cbcd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x13d>
    0x2782a21: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782a26: lea    rbp,[rsp+0x290]
    0x2782a2e: mov    rdi,rbp
    0x2782a31: mov    rsi,rbx
    0x2782a34: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782a39: mov    rdi,rbp
    0x2782a3c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782a41: lea    rdi,[rsp+0x4e0]
    0x2782a49: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782a4e: mov    rbx,rax
    0x2782a51: lea    rdi,[rsp+0x278]
    0x2782a59: mov    rsi,r15
    0x2782a5c: lea    rdx,[rip+0x78a177]        # 2f0cbda <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x14a>
    0x2782a63: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782a68: lea    rbp,[rsp+0x278]
    0x2782a70: mov    rdi,rbp
    0x2782a73: mov    rsi,rbx
    0x2782a76: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782a7b: mov    rdi,rbp
    0x2782a7e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782a83: lea    rbx,[rsp+0x400]
    0x2782a8b: mov    rdi,rbx
    0x2782a8e: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782a93: xor    ecx,ecx
    0x2782a95: lea    rbp,[rsp+0x858]
    0x2782a9d: mov    rdi,rbp
    0x2782aa0: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782aa5: mov    edx,eax
    0x2782aa7: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782aac: mov    rdi,rbx
    0x2782aaf: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782ab4: test   eax,eax
    0x2782ab6: lea    r13,[rsp+0x810]
    0x2782abe: je     2782b22
    0x2782ac0: xor    r15d,r15d
    0x2782ac3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2782ad0: mov    rdi,rbx
    0x2782ad3: mov    rsi,r15
    0x2782ad6: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2782adb: mov    rdi,rax
    0x2782ade: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782ae3: mov    rbx,rax
    0x2782ae6: mov    rdi,r13
    0x2782ae9: mov    rsi,rbp
    0x2782aec: mov    edx,r15d
    0x2782aef: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782af4: mov    rdi,r13
    0x2782af7: mov    rsi,rbx
    0x2782afa: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782aff: mov    rdi,r13
    0x2782b02: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782b07: add    r15,0x1
    0x2782b0b: lea    rbx,[rsp+0x400]
    0x2782b13: mov    rdi,rbx
    0x2782b16: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782b1b: mov    eax,eax
    0x2782b1d: cmp    r15,rax
    0x2782b20: jb     2782ad0
    0x2782b22: lea    r15,[rsp+0x268]
    0x2782b2a: mov    rdi,r15
    0x2782b2d: mov    rsi,rbp
    0x2782b30: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782b35: lea    rbx,[rsp+0x7f8]
    0x2782b3d: mov    rdi,rbx
    0x2782b40: lea    rsi,[rsp+0x10]
    0x2782b45: lea    rdx,[rip+0x78a09d]        # 2f0cbe9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x159>
    0x2782b4c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782b51: mov    rdi,rbx
    0x2782b54: mov    rsi,r15
    0x2782b57: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2782b5c: mov    rdi,rbx
    0x2782b5f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782b64: mov    rdi,r15
    0x2782b67: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2782b6c: lea    rbx,[rsp+0x418]
    0x2782b74: mov    rdi,rbx
    0x2782b77: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782b7c: xor    ecx,ecx
    0x2782b7e: lea    r13,[rsp+0x158]
    0x2782b86: mov    rdi,r13
    0x2782b89: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782b8e: mov    edx,eax
    0x2782b90: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782b95: mov    QWORD PTR [rsp+0x58],r12
    0x2782b9a: mov    rdi,rbx
    0x2782b9d: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782ba2: test   eax,eax
    0x2782ba4: mov    rbp,rbx
    0x2782ba7: lea    r15,[rsp+0x7e0]
    0x2782baf: je     2782c11
    0x2782bb1: xor    ebx,ebx
    0x2782bb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2782bc0: mov    rdi,rbp
    0x2782bc3: mov    rsi,rbx
    0x2782bc6: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2782bcb: mov    rdi,rax
    0x2782bce: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782bd3: mov    rbp,rax
    0x2782bd6: mov    rdi,r15
    0x2782bd9: mov    rsi,r13
    0x2782bdc: mov    edx,ebx
    0x2782bde: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782be3: mov    rdi,r15
    0x2782be6: mov    rsi,rbp
    0x2782be9: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782bee: mov    rdi,r15
    0x2782bf1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782bf6: add    rbx,0x1
    0x2782bfa: lea    rbp,[rsp+0x418]
    0x2782c02: mov    rdi,rbp
    0x2782c05: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782c0a: mov    eax,eax
    0x2782c0c: cmp    rbx,rax
    0x2782c0f: jb     2782bc0
    0x2782c11: lea    rdi,[rsp+0x148]
    0x2782c19: mov    rsi,r13
    0x2782c1c: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782c21: lea    rbp,[rsp+0x7c8]
    0x2782c29: mov    rdi,rbp
    0x2782c2c: lea    rsi,[rsp+0x10]
    0x2782c31: lea    rdx,[rip+0x789fc8]        # 2f0cc00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x170>
    0x2782c38: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782c3d: mov    rdi,rbp
    0x2782c40: lea    rbx,[rsp+0x148]
    0x2782c48: mov    rsi,rbx
    0x2782c4b: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2782c50: mov    rdi,rbp
    0x2782c53: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782c58: mov    rdi,rbx
    0x2782c5b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2782c60: lea    rbp,[rsp+0x430]
    0x2782c68: mov    rdi,rbp
    0x2782c6b: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782c70: xor    ecx,ecx
    0x2782c72: lea    r12,[rsp+0x138]
    0x2782c7a: mov    rdi,r12
    0x2782c7d: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782c82: mov    edx,eax
    0x2782c84: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782c89: mov    rdi,rbp
    0x2782c8c: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782c91: test   eax,eax
    0x2782c93: lea    r13,[rsp+0x258]
    0x2782c9b: lea    r15,[rsp+0x7b0]
    0x2782ca3: je     2782cf8
    0x2782ca5: xor    ebx,ebx
    0x2782ca7: mov    rdi,rbp
    0x2782caa: mov    rsi,rbx
    0x2782cad: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2782cb2: mov    rdi,rax
    0x2782cb5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782cba: mov    rbp,rax
    0x2782cbd: mov    rdi,r15
    0x2782cc0: mov    rsi,r12
    0x2782cc3: mov    edx,ebx
    0x2782cc5: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782cca: mov    rdi,r15
    0x2782ccd: mov    rsi,rbp
    0x2782cd0: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782cd5: mov    rdi,r15
    0x2782cd8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782cdd: add    rbx,0x1
    0x2782ce1: lea    rbp,[rsp+0x430]
    0x2782ce9: mov    rdi,rbp
    0x2782cec: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782cf1: mov    eax,eax
    0x2782cf3: cmp    rbx,rax
    0x2782cf6: jb     2782ca7
    0x2782cf8: mov    rdi,r13
    0x2782cfb: mov    rsi,r12
    0x2782cfe: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782d03: lea    rbx,[rsp+0x798]
    0x2782d0b: mov    rdi,rbx
    0x2782d0e: lea    rsi,[rsp+0x10]
    0x2782d13: lea    rdx,[rip+0x789efb]        # 2f0cc15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x185>
    0x2782d1a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782d1f: mov    rdi,rbx
    0x2782d22: mov    rsi,r13
    0x2782d25: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2782d2a: mov    rdi,rbx
    0x2782d2d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782d32: mov    rdi,r13
    0x2782d35: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2782d3a: lea    rbp,[rsp+0x448]
    0x2782d42: mov    rdi,rbp
    0x2782d45: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782d4a: xor    ecx,ecx
    0x2782d4c: lea    r12,[rsp+0x128]
    0x2782d54: mov    rdi,r12
    0x2782d57: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782d5c: mov    edx,eax
    0x2782d5e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782d63: mov    rdi,rbp
    0x2782d66: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782d6b: test   eax,eax
    0x2782d6d: lea    r13,[rsp+0x248]
    0x2782d75: lea    r15,[rsp+0x780]
    0x2782d7d: je     2782dd2
    0x2782d7f: xor    ebx,ebx
    0x2782d81: mov    rdi,rbp
    0x2782d84: mov    rsi,rbx
    0x2782d87: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2782d8c: mov    rdi,rax
    0x2782d8f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782d94: mov    rbp,rax
    0x2782d97: mov    rdi,r15
    0x2782d9a: mov    rsi,r12
    0x2782d9d: mov    edx,ebx
    0x2782d9f: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782da4: mov    rdi,r15
    0x2782da7: mov    rsi,rbp
    0x2782daa: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782daf: mov    rdi,r15
    0x2782db2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782db7: add    rbx,0x1
    0x2782dbb: lea    rbp,[rsp+0x448]
    0x2782dc3: mov    rdi,rbp
    0x2782dc6: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782dcb: mov    eax,eax
    0x2782dcd: cmp    rbx,rax
    0x2782dd0: jb     2782d81
    0x2782dd2: mov    rdi,r13
    0x2782dd5: mov    rsi,r12
    0x2782dd8: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782ddd: lea    rbx,[rsp+0x768]
    0x2782de5: mov    rdi,rbx
    0x2782de8: lea    rsi,[rsp+0x10]
    0x2782ded: lea    rdx,[rip+0x789e39]        # 2f0cc2d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x19d>
    0x2782df4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782df9: mov    rdi,rbx
    0x2782dfc: mov    rsi,r13
    0x2782dff: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2782e04: mov    rdi,rbx
    0x2782e07: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782e0c: mov    rdi,r13
    0x2782e0f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2782e14: lea    rbp,[rsp+0x460]
    0x2782e1c: mov    rdi,rbp
    0x2782e1f: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782e24: xor    ecx,ecx
    0x2782e26: lea    r12,[rsp+0x118]
    0x2782e2e: mov    rdi,r12
    0x2782e31: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782e36: mov    edx,eax
    0x2782e38: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782e3d: mov    rdi,rbp
    0x2782e40: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782e45: test   eax,eax
    0x2782e47: lea    r13,[rsp+0x238]
    0x2782e4f: lea    r15,[rsp+0x750]
    0x2782e57: je     2782eac
    0x2782e59: xor    ebx,ebx
    0x2782e5b: mov    rdi,rbp
    0x2782e5e: mov    rsi,rbx
    0x2782e61: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2782e66: mov    rdi,rax
    0x2782e69: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782e6e: mov    rbp,rax
    0x2782e71: mov    rdi,r15
    0x2782e74: mov    rsi,r12
    0x2782e77: mov    edx,ebx
    0x2782e79: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782e7e: mov    rdi,r15
    0x2782e81: mov    rsi,rbp
    0x2782e84: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782e89: mov    rdi,r15
    0x2782e8c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782e91: add    rbx,0x1
    0x2782e95: lea    rbp,[rsp+0x460]
    0x2782e9d: mov    rdi,rbp
    0x2782ea0: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782ea5: mov    eax,eax
    0x2782ea7: cmp    rbx,rax
    0x2782eaa: jb     2782e5b
    0x2782eac: mov    rdi,r13
    0x2782eaf: mov    rsi,r12
    0x2782eb2: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782eb7: lea    rbx,[rsp+0x738]
    0x2782ebf: mov    rdi,rbx
    0x2782ec2: lea    rsi,[rsp+0x10]
    0x2782ec7: lea    rdx,[rip+0x789d76]        # 2f0cc44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1b4>
    0x2782ece: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782ed3: lea    rbp,[rsp+0x480]
    0x2782edb: mov    rdi,rbx
    0x2782ede: mov    rsi,r13
    0x2782ee1: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2782ee6: mov    rdi,rbx
    0x2782ee9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782eee: mov    rdi,r13
    0x2782ef1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2782ef6: mov    rdi,rbp
    0x2782ef9: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782efe: xor    ecx,ecx
    0x2782f00: lea    r12,[rsp+0x108]
    0x2782f08: mov    rdi,r12
    0x2782f0b: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782f10: mov    edx,eax
    0x2782f12: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782f17: mov    rdi,rbp
    0x2782f1a: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782f1f: test   eax,eax
    0x2782f21: lea    r13,[rsp+0x228]
    0x2782f29: lea    r15,[rsp+0x720]
    0x2782f31: je     2782f86
    0x2782f33: xor    ebx,ebx
    0x2782f35: mov    rdi,rbp
    0x2782f38: mov    rsi,rbx
    0x2782f3b: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2782f40: mov    rdi,rax
    0x2782f43: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2782f48: mov    rbp,rax
    0x2782f4b: mov    rdi,r15
    0x2782f4e: mov    rsi,r12
    0x2782f51: mov    edx,ebx
    0x2782f53: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2782f58: mov    rdi,r15
    0x2782f5b: mov    rsi,rbp
    0x2782f5e: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2782f63: mov    rdi,r15
    0x2782f66: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782f6b: add    rbx,0x1
    0x2782f6f: lea    rbp,[rsp+0x480]
    0x2782f77: mov    rdi,rbp
    0x2782f7a: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782f7f: mov    eax,eax
    0x2782f81: cmp    rbx,rax
    0x2782f84: jb     2782f35
    0x2782f86: mov    rdi,r13
    0x2782f89: mov    rsi,r12
    0x2782f8c: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2782f91: lea    rbx,[rsp+0x708]
    0x2782f99: mov    rdi,rbx
    0x2782f9c: lea    rsi,[rsp+0x10]
    0x2782fa1: lea    rdx,[rip+0x789cae]        # 2f0cc56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1c6>
    0x2782fa8: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2782fad: lea    rbp,[rsp+0x500]
    0x2782fb5: mov    rdi,rbx
    0x2782fb8: mov    rsi,r13
    0x2782fbb: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2782fc0: mov    rdi,rbx
    0x2782fc3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2782fc8: mov    rdi,r13
    0x2782fcb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2782fd0: mov    rdi,rbp
    0x2782fd3: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782fd8: xor    ecx,ecx
    0x2782fda: lea    r12,[rsp+0xf8]
    0x2782fe2: mov    rdi,r12
    0x2782fe5: mov    rsi,QWORD PTR [rsp+0x8]
    0x2782fea: mov    edx,eax
    0x2782fec: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2782ff1: mov    rdi,rbp
    0x2782ff4: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2782ff9: test   eax,eax
    0x2782ffb: lea    r13,[rsp+0x218]
    0x2783003: lea    r15,[rsp+0x6f0]
    0x278300b: je     2783056
    0x278300d: xor    ebx,ebx
    0x278300f: mov    rdi,rbp
    0x2783012: mov    rsi,rbx
    0x2783015: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x278301a: mov    ebp,DWORD PTR [rax]
    0x278301c: mov    rdi,r15
    0x278301f: mov    rsi,r12
    0x2783022: mov    edx,ebx
    0x2783024: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2783029: mov    rdi,r15
    0x278302c: mov    esi,ebp
    0x278302e: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2783033: mov    rdi,r15
    0x2783036: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278303b: add    rbx,0x1
    0x278303f: lea    rbp,[rsp+0x500]
    0x2783047: mov    rdi,rbp
    0x278304a: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278304f: mov    eax,eax
    0x2783051: cmp    rbx,rax
    0x2783054: jb     278300f
    0x2783056: mov    rdi,r13
    0x2783059: mov    rsi,r12
    0x278305c: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2783061: lea    rbx,[rsp+0x6d8]
    0x2783069: mov    rdi,rbx
    0x278306c: lea    rsi,[rsp+0x10]
    0x2783071: lea    rdx,[rip+0x789be8]        # 2f0cc60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1d0>
    0x2783078: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278307d: lea    r15,[rsp+0x568]
    0x2783085: mov    rdi,rbx
    0x2783088: mov    rsi,r13
    0x278308b: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2783090: mov    rdi,rbx
    0x2783093: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783098: mov    rdi,r13
    0x278309b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27830a0: mov    rdi,r15
    0x27830a3: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27830a8: mov    ebx,eax
    0x27830aa: lea    rdi,[rsp+0x518]
    0x27830b2: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27830b7: cmp    ebx,eax
    0x27830b9: jne    278326c
    0x27830bf: mov    rdi,r15
    0x27830c2: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27830c7: xor    ecx,ecx
    0x27830c9: lea    r13,[rsp+0x20]
    0x27830ce: mov    rdi,r13
    0x27830d1: mov    rsi,QWORD PTR [rsp+0x8]
    0x27830d6: mov    edx,eax
    0x27830d8: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27830dd: mov    rdi,r15
    0x27830e0: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27830e5: test   eax,eax
    0x27830e7: je     278320d
    0x27830ed: xor    r12d,r12d
    0x27830f0: xor    edx,edx
    0x27830f2: mov    ecx,0x2
    0x27830f7: lea    r13,[rsp+0x30]
    0x27830fc: mov    rdi,r13
    0x27830ff: mov    rsi,QWORD PTR [rsp+0x8]
    0x2783104: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2783109: lea    rdi,[rsp+0x518]
    0x2783111: mov    rsi,r12
    0x2783114: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2783119: mov    rdi,rax
    0x278311c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2783121: mov    rbx,rax
    0x2783124: lea    rdi,[rsp+0x6c0]
    0x278312c: mov    rsi,r13
    0x278312f: mov    rbp,rdi
    0x2783132: lea    rdx,[rip+0x7e2d76]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2783139: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278313e: lea    r13,[rip+0x7194c0]        # 2e9c605 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed5>
    0x2783145: mov    rdi,rbp
    0x2783148: mov    rsi,rbx
    0x278314b: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2783150: mov    rdi,rbp
    0x2783153: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783158: mov    rdi,r15
    0x278315b: mov    rsi,r12
    0x278315e: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2783163: movzx  ebx,BYTE PTR [rax]
    0x2783166: lea    rdi,[rsp+0x200]
    0x278316e: lea    rsi,[rsp+0x30]
    0x2783173: mov    rdx,r13
    0x2783176: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278317b: movzx  esi,bl
    0x278317e: lea    rbx,[rsp+0x200]
    0x2783186: mov    rdi,rbx
    0x2783189: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x278318e: mov    rdi,rbx
    0x2783191: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783196: lea    rdi,[rsp+0xe8]
    0x278319e: lea    rsi,[rsp+0x30]
    0x27831a3: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27831a8: lea    rbp,[rsp+0x6a8]
    0x27831b0: mov    rdi,rbp
    0x27831b3: lea    r13,[rsp+0x20]
    0x27831b8: mov    rsi,r13
    0x27831bb: mov    edx,r12d
    0x27831be: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27831c3: mov    rdi,rbp
    0x27831c6: lea    rbx,[rsp+0xe8]
    0x27831ce: mov    rsi,rbx
    0x27831d1: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27831d6: mov    rdi,rbp
    0x27831d9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27831de: mov    rdi,rbx
    0x27831e1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27831e6: lea    rdi,[rsp+0x30]
    0x27831eb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27831f0: mov    rbx,r12
    0x27831f3: add    rbx,0x1
    0x27831f7: mov    rdi,r15
    0x27831fa: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27831ff: mov    eax,eax
    0x2783201: mov    r12,rbx
    0x2783204: cmp    rbx,rax
    0x2783207: jb     27830f0
    0x278320d: lea    rbp,[rsp+0x1f0]
    0x2783215: mov    rdi,rbp
    0x2783218: mov    rsi,r13
    0x278321b: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2783220: mov    r12,r13
    0x2783223: lea    rbx,[rsp+0x690]
    0x278322b: mov    rdi,rbx
    0x278322e: lea    rsi,[rsp+0x10]
    0x2783233: lea    rdx,[rip+0x789a36]        # 2f0cc70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1e0>
    0x278323a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278323f: mov    rdi,rbx
    0x2783242: mov    rsi,rbp
    0x2783245: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278324a: mov    rdi,rbx
    0x278324d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783252: mov    rdi,rbp
    0x2783255: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278325a: mov    rdi,r12
    0x278325d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783262: lea    r13,[rsp+0xa8]
    0x278326a: jmp    27832e7
    0x278326c: xor    edx,edx
    0x278326e: xor    ecx,ecx
    0x2783270: lea    rbp,[rsp+0x20]
    0x2783275: mov    rdi,rbp
    0x2783278: mov    rsi,QWORD PTR [rsp+0x8]
    0x278327d: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2783282: lea    rbx,[rip+0x7899e7]        # 2f0cc70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1e0>
    0x2783289: lea    rdi,[rsp+0xd8]
    0x2783291: mov    r12,rbp
    0x2783294: mov    rsi,rbp
    0x2783297: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278329c: lea    rbp,[rsp+0x678]
    0x27832a4: mov    rdi,rbp
    0x27832a7: lea    rsi,[rsp+0x10]
    0x27832ac: mov    rdx,rbx
    0x27832af: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27832b4: lea    r13,[rsp+0xa8]
    0x27832bc: mov    rdi,rbp
    0x27832bf: lea    rbx,[rsp+0xd8]
    0x27832c7: mov    rsi,rbx
    0x27832ca: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27832cf: mov    rdi,rbp
    0x27832d2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27832d7: mov    rdi,rbx
    0x27832da: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27832df: mov    rdi,r12
    0x27832e2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27832e7: mov    rbp,r15
    0x27832ea: mov    rdi,rbp
    0x27832ed: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27832f2: mov    ebx,eax
    0x27832f4: lea    rdi,[rsp+0x530]
    0x27832fc: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783301: cmp    ebx,eax
    0x2783303: jne    27834bb
    0x2783309: mov    rdi,rbp
    0x278330c: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783311: xor    ecx,ecx
    0x2783313: mov    rdi,r12
    0x2783316: mov    rsi,QWORD PTR [rsp+0x8]
    0x278331b: mov    edx,eax
    0x278331d: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2783322: lea    r15,[rsp+0x30]
    0x2783327: mov    r13,rbp
    0x278332a: mov    rdi,rbp
    0x278332d: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783332: test   eax,eax
    0x2783334: je     278344e
    0x278333a: xor    r12d,r12d
    0x278333d: xor    edx,edx
    0x278333f: mov    ecx,0x2
    0x2783344: mov    rdi,r15
    0x2783347: mov    rsi,QWORD PTR [rsp+0x8]
    0x278334c: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2783351: lea    rdi,[rsp+0x530]
    0x2783359: mov    rsi,r12
    0x278335c: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2783361: mov    rdi,rax
    0x2783364: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2783369: mov    rbx,rax
    0x278336c: lea    rdi,[rsp+0x1d8]
    0x2783374: mov    rsi,r15
    0x2783377: lea    rdx,[rip+0x7e2b31]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x278337e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2783383: lea    rbp,[rsp+0x1d8]
    0x278338b: mov    rdi,rbp
    0x278338e: mov    rsi,rbx
    0x2783391: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2783396: mov    rdi,rbp
    0x2783399: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278339e: mov    rdi,r13
    0x27833a1: mov    rsi,r12
    0x27833a4: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27833a9: movzx  ebx,BYTE PTR [rax]
    0x27833ac: lea    rdi,[rsp+0x1c0]
    0x27833b4: mov    rsi,r15
    0x27833b7: lea    rdx,[rip+0x719247]        # 2e9c605 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed5>
    0x27833be: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27833c3: movzx  esi,bl
    0x27833c6: lea    rbx,[rsp+0x1c0]
    0x27833ce: mov    rdi,rbx
    0x27833d1: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x27833d6: mov    rdi,rbx
    0x27833d9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27833de: lea    rdi,[rsp+0xc8]
    0x27833e6: mov    rsi,r15
    0x27833e9: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27833ee: lea    rbp,[rsp+0x660]
    0x27833f6: mov    rdi,rbp
    0x27833f9: lea    rsi,[rsp+0x20]
    0x27833fe: mov    edx,r12d
    0x2783401: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2783406: mov    rdi,rbp
    0x2783409: lea    rbx,[rsp+0xc8]
    0x2783411: mov    rsi,rbx
    0x2783414: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2783419: mov    rdi,rbp
    0x278341c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783421: mov    rdi,rbx
    0x2783424: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783429: mov    rdi,r15
    0x278342c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783431: mov    rbx,r12
    0x2783434: add    rbx,0x1
    0x2783438: mov    rdi,r13
    0x278343b: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783440: mov    eax,eax
    0x2783442: mov    r12,rbx
    0x2783445: cmp    rbx,rax
    0x2783448: jb     278333d
    0x278344e: lea    rdi,[rsp+0xb8]
    0x2783456: lea    rsi,[rsp+0x20]
    0x278345b: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2783460: lea    rbp,[rsp+0x648]
    0x2783468: mov    rdi,rbp
    0x278346b: lea    rsi,[rsp+0x10]
    0x2783470: lea    rdx,[rip+0x7897f3]        # 2f0cc6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1da>
    0x2783477: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278347c: mov    rdi,rbp
    0x278347f: lea    rbx,[rsp+0xb8]
    0x2783487: mov    rsi,rbx
    0x278348a: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278348f: mov    rdi,rbp
    0x2783492: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783497: mov    rdi,rbx
    0x278349a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278349f: lea    r12,[rsp+0x20]
    0x27834a4: mov    rdi,r12
    0x27834a7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27834ac: lea    rbp,[rsp+0x4e8]
    0x27834b4: lea    r15,[rsp+0x30]
    0x27834b9: jmp    2783523
    0x27834bb: xor    edx,edx
    0x27834bd: xor    ecx,ecx
    0x27834bf: mov    rdi,r12
    0x27834c2: mov    rsi,QWORD PTR [rsp+0x8]
    0x27834c7: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27834cc: lea    r15,[rsp+0x30]
    0x27834d1: mov    rdi,r13
    0x27834d4: mov    rsi,r12
    0x27834d7: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27834dc: lea    rbp,[rsp+0x4e8]
    0x27834e4: lea    rbx,[rsp+0x630]
    0x27834ec: mov    rdi,rbx
    0x27834ef: lea    rsi,[rsp+0x10]
    0x27834f4: lea    rdx,[rip+0x78976f]        # 2f0cc6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1da>
    0x27834fb: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2783500: mov    rdi,rbx
    0x2783503: mov    rsi,r13
    0x2783506: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278350b: mov    rdi,rbx
    0x278350e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783513: mov    rdi,r13
    0x2783516: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278351b: mov    rdi,r12
    0x278351e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783523: mov    rdi,rbp
    0x2783526: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278352b: xor    ecx,ecx
    0x278352d: mov    rdi,r12
    0x2783530: mov    rsi,QWORD PTR [rsp+0x8]
    0x2783535: mov    edx,eax
    0x2783537: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278353c: mov    rdi,rbp
    0x278353f: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783544: test   eax,eax
    0x2783546: lea    r13,[rsp+0x618]
    0x278354e: je     27835a3
    0x2783550: xor    ebx,ebx
    0x2783552: mov    rdi,rbp
    0x2783555: mov    rsi,rbx
    0x2783558: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x278355d: mov    rdi,rax
    0x2783560: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2783565: mov    rbp,rax
    0x2783568: mov    rdi,r13
    0x278356b: mov    rsi,r12
    0x278356e: mov    edx,ebx
    0x2783570: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2783575: mov    rdi,r13
    0x2783578: mov    rsi,rbp
    0x278357b: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2783580: mov    rdi,r13
    0x2783583: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783588: add    rbx,0x1
    0x278358c: lea    rbp,[rsp+0x4e8]
    0x2783594: mov    rdi,rbp
    0x2783597: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278359c: mov    eax,eax
    0x278359e: cmp    rbx,rax
    0x27835a1: jb     2783552
    0x27835a3: lea    rdi,[rsp+0x98]
    0x27835ab: mov    rsi,r12
    0x27835ae: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27835b3: lea    r12,[rsp+0x600]
    0x27835bb: mov    rdi,r12
    0x27835be: lea    rsi,[rsp+0x10]
    0x27835c3: lea    rdx,[rip+0x7896b1]        # 2f0cc7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1eb>
    0x27835ca: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27835cf: lea    rbp,[rsp+0x580]
    0x27835d7: mov    rdi,r12
    0x27835da: lea    rbx,[rsp+0x98]
    0x27835e2: mov    rsi,rbx
    0x27835e5: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27835ea: mov    rdi,r12
    0x27835ed: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27835f2: mov    rdi,rbx
    0x27835f5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27835fa: mov    rdi,rbp
    0x27835fd: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783602: xor    ecx,ecx
    0x2783604: mov    rdi,r15
    0x2783607: mov    rsi,QWORD PTR [rsp+0x8]
    0x278360c: mov    edx,eax
    0x278360e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2783613: mov    rdi,rbp
    0x2783616: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278361b: test   eax,eax
    0x278361d: lea    r12,[rsp+0x5e8]
    0x2783625: je     2783670
    0x2783627: xor    ebx,ebx
    0x2783629: mov    rdi,rbp
    0x278362c: mov    rsi,rbx
    0x278362f: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2783634: mov    ebp,DWORD PTR [rax]
    0x2783636: mov    rdi,r12
    0x2783639: mov    rsi,r15
    0x278363c: mov    edx,ebx
    0x278363e: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2783643: mov    rdi,r12
    0x2783646: mov    esi,ebp
    0x2783648: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278364d: mov    rdi,r12
    0x2783650: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783655: add    rbx,0x1
    0x2783659: lea    rbp,[rsp+0x580]
    0x2783661: mov    rdi,rbp
    0x2783664: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783669: mov    eax,eax
    0x278366b: cmp    rbx,rax
    0x278366e: jb     2783629
    0x2783670: lea    rdi,[rsp+0x88]
    0x2783678: mov    rsi,r15
    0x278367b: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2783680: lea    rbp,[rsp+0x5d0]
    0x2783688: mov    rdi,rbp
    0x278368b: lea    rsi,[rsp+0x10]
    0x2783690: lea    rdx,[rip+0x7895f6]        # 2f0cc8d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1fd>
    0x2783697: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278369c: mov    rdi,rbp
    0x278369f: lea    rbx,[rsp+0x88]
    0x27836a7: mov    rsi,rbx
    0x27836aa: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27836af: mov    rdi,rbp
    0x27836b2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27836b7: mov    rdi,rbx
    0x27836ba: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27836bf: lea    rdi,[rsp+0x500]
    0x27836c7: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27836cc: xor    ecx,ecx
    0x27836ce: lea    r12,[rsp+0x78]
    0x27836d3: mov    rdi,r12
    0x27836d6: mov    rsi,QWORD PTR [rsp+0x8]
    0x27836db: mov    edx,eax
    0x27836dd: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27836e2: lea    rbp,[rsp+0x598]
    0x27836ea: mov    rdi,rbp
    0x27836ed: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27836f2: test   eax,eax
    0x27836f4: lea    r13,[rsp+0x5b8]
    0x27836fc: je     2783747
    0x27836fe: xor    ebx,ebx
    0x2783700: mov    rdi,rbp
    0x2783703: mov    rsi,rbx
    0x2783706: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x278370b: mov    ebp,DWORD PTR [rax]
    0x278370d: mov    rdi,r13
    0x2783710: mov    rsi,r12
    0x2783713: mov    edx,ebx
    0x2783715: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x278371a: mov    rdi,r13
    0x278371d: mov    esi,ebp
    0x278371f: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2783724: mov    rdi,r13
    0x2783727: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278372c: add    rbx,0x1
    0x2783730: lea    rbp,[rsp+0x598]
    0x2783738: mov    rdi,rbp
    0x278373b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2783740: mov    eax,eax
    0x2783742: cmp    rbx,rax
    0x2783745: jb     2783700
    0x2783747: lea    rdi,[rsp+0x68]
    0x278374c: mov    rsi,r12
    0x278374f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2783754: lea    rdi,[rsp+0x190]
    0x278375c: lea    rsi,[rsp+0x10]
    0x2783761: lea    rdx,[rip+0x789532]        # 2f0cc9a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x20a>
    0x2783768: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278376d: lea    rdi,[rsp+0x190]
    0x2783775: lea    rsi,[rsp+0x68]
    0x278377a: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278377f: lea    rdi,[rsp+0x190]
    0x2783787: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278378c: lea    rdi,[rsp+0x68]
    0x2783791: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783796: mov    bl,BYTE PTR [rsp+0x5b0]
    0x278379d: lea    rbp,[rsp+0x1a8]
    0x27837a5: mov    rdi,rbp
    0x27837a8: lea    rsi,[rsp+0x10]
    0x27837ad: lea    rdx,[rip+0x7894f2]        # 2f0cca6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x216>
    0x27837b4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27837b9: movzx  esi,bl
    0x27837bc: mov    rdi,rbp
    0x27837bf: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x27837c4: lea    rdi,[rsp+0x1a8]
    0x27837cc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27837d1: mov    ebx,DWORD PTR [rsp+0x5b4]
    0x27837d8: lea    rdi,[rsp+0x178]
    0x27837e0: lea    rsi,[rsp+0x10]
    0x27837e5: lea    rdx,[rip+0x786a11]        # 2f0a1fd <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xed>
    0x27837ec: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27837f1: lea    rdi,[rsp+0x178]
    0x27837f9: mov    esi,ebx
    0x27837fb: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2783800: mov    rax,QWORD PTR [rsp+0x40]
    0x2783805: add    eax,0x1
    0x2783808: mov    QWORD PTR [rsp+0x40],rax
    0x278380d: lea    rdi,[rsp+0x178]
    0x2783815: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278381a: lea    rdi,[rsp+0x78]
    0x278381f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783824: lea    rdi,[rsp+0x30]
    0x2783829: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278382e: lea    rdi,[rsp+0x20]
    0x2783833: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783838: lea    rdi,[rsp+0xf8]
    0x2783840: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783845: lea    rdi,[rsp+0x108]
    0x278384d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783852: lea    rdi,[rsp+0x118]
    0x278385a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278385f: lea    rdi,[rsp+0x128]
    0x2783867: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278386c: lea    rdi,[rsp+0x138]
    0x2783874: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783879: lea    rdi,[rsp+0x158]
    0x2783881: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783886: lea    rdi,[rsp+0x858]
    0x278388e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783893: lea    rdi,[rsp+0x10]
    0x2783898: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278389d: mov    r12,QWORD PTR [rsp+0x58]
    0x27838a2: lea    rbx,[rsp+0x3e0]
    0x27838aa: mov    r13,QWORD PTR [rsp+0x8]
    0x27838af: mov    rbp,QWORD PTR [rsp+0x60]
    0x27838b4: jmp    278393b
    0x27838b9: nop    DWORD PTR [rax+0x0]
    0x27838c0: mov    rdi,r12
    0x27838c3: mov    rsi,rbp
    0x27838c6: call   1efe5f0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27838cb: mov    rdi,rbx
    0x27838ce: mov    rsi,rax
    0x27838d1: call   1f68610 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::EmergencyInfoCache(GameCore::Cache::Emergency::Manager::EmergencyInfoCache const&)@plt>
    0x27838d6: lea    r15,[rsp+0x548]
    0x27838de: mov    rdi,r15
    0x27838e1: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27838e6: mov    rbx,rax
    0x27838e9: mov    rdi,r15
    0x27838ec: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27838f1: mov    rcx,rax
    0x27838f4: cmp    rbx,rcx
    0x27838f7: je     2783933
    0x27838f9: add    rbx,0x4
    0x27838fd: xor    eax,eax
    0x27838ff: lea    r15,[rsp+0x10]
    0x2783904: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2783910: lea    rsi,[rbx+0x4]
    0x2783914: cmp    DWORD PTR [rbx-0x4],r14d
    0x2783918: mov    dl,0x1
    0x278391a: je     278391e
    0x278391c: mov    edx,eax
    0x278391e: je     278392a
    0x2783920: cmp    rcx,rbx
    0x2783923: mov    rbx,rsi
    0x2783926: mov    eax,edx
    0x2783928: jne    2783910
    0x278392a: test   dl,0x1
    0x278392d: jne    27825f0
    0x2783933: lea    rbx,[rsp+0x3e0]
    0x278393b: mov    rdi,rbx
    0x278393e: call   1e16f60 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache()@plt>
    0x2783943: add    rbp,0x1
    0x2783947: mov    rdi,r12
    0x278394a: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278394f: mov    eax,eax
    0x2783951: cmp    rbp,rax
    0x2783954: jb     27838c0
    0x278395a: lea    rdi,[rsp+0x48]
    0x278395f: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2783964: lea    rdi,[rsp+0x48]
    0x2783969: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278396e: mov    eax,0x1
    0x2783973: add    rsp,0x8d8
    0x278397a: pop    rbx
    0x278397b: pop    r12
    0x278397d: pop    r13
    0x278397f: pop    r14
    0x2783981: pop    r15
    0x2783983: pop    rbp
    0x2783984: ret
    0x2783985: jmp    278405b
    0x278398a: mov    rbx,rax
    0x278398d: lea    rdi,[rsp+0x178]
    0x2783995: jmp    2783b66
    0x278399a: mov    rbx,rax
    0x278399d: lea    rdi,[rsp+0x1a8]
    0x27839a5: jmp    2783b66
    0x27839aa: mov    rbx,rax
    0x27839ad: lea    rdi,[rsp+0x190]
    0x27839b5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27839ba: jmp    27839bf
    0x27839bc: mov    rbx,rax
    0x27839bf: lea    rdi,[rsp+0x68]
    0x27839c4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27839c9: jmp    2783b85
    0x27839ce: jmp    2783c92
    0x27839d3: mov    rbx,rax
    0x27839d6: lea    rdi,[rsp+0x5d0]
    0x27839de: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27839e3: lea    rdi,[rsp+0x88]
    0x27839eb: jmp    2783bc6
    0x27839f0: mov    rbx,rax
    0x27839f3: lea    rdi,[rsp+0x88]
    0x27839fb: jmp    2783bc6
    0x2783a00: jmp    2783c92
    0x2783a05: mov    rbx,rax
    0x2783a08: lea    rdi,[rsp+0x648]
    0x2783a10: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783a15: lea    rdi,[rsp+0xb8]
    0x2783a1d: jmp    2783c9a
    0x2783a22: mov    rbx,rax
    0x2783a25: lea    rdi,[rsp+0xb8]
    0x2783a2d: jmp    2783c9a
    0x2783a32: mov    rbx,rax
    0x2783a35: jmp    2783c9f
    0x2783a3a: jmp    2783b82
    0x2783a3f: mov    rbx,rax
    0x2783a42: lea    rdi,[rsp+0x690]
    0x2783a4a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783a4f: lea    rdi,[rsp+0x1f0]
    0x2783a57: jmp    2783c9a
    0x2783a5c: mov    rbx,rax
    0x2783a5f: jmp    2783c9f
    0x2783a64: mov    rbx,rax
    0x2783a67: lea    rdi,[rsp+0x1f0]
    0x2783a6f: jmp    2783c9a
    0x2783a74: mov    rbx,rax
    0x2783a77: lea    rdi,[rsp+0x600]
    0x2783a7f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783a84: lea    rdi,[rsp+0x98]
    0x2783a8c: jmp    2783c9a
    0x2783a91: mov    rbx,rax
    0x2783a94: jmp    2783c9f
    0x2783a99: mov    rbx,rax
    0x2783a9c: lea    rdi,[rsp+0x98]
    0x2783aa4: jmp    2783c9a
    0x2783aa9: mov    rbx,rax
    0x2783aac: jmp    2783c9f
    0x2783ab1: mov    rbx,rax
    0x2783ab4: lea    rdi,[rsp+0x630]
    0x2783abc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783ac1: lea    rdi,[rsp+0xa8]
    0x2783ac9: jmp    2783c9a
    0x2783ace: mov    rbx,rax
    0x2783ad1: lea    rdi,[rsp+0xa8]
    0x2783ad9: jmp    2783c9a
    0x2783ade: mov    rbx,rax
    0x2783ae1: jmp    2783c9f
    0x2783ae6: jmp    2783d2e
    0x2783aeb: jmp    2783d2e
    0x2783af0: jmp    2783d2e
    0x2783af5: mov    rbx,rax
    0x2783af8: lea    rdi,[rsp+0x678]
    0x2783b00: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783b05: lea    rdi,[rsp+0xd8]
    0x2783b0d: jmp    2783c9a
    0x2783b12: mov    rbx,rax
    0x2783b15: lea    rdi,[rsp+0xd8]
    0x2783b1d: jmp    2783c9a
    0x2783b22: mov    rbx,rax
    0x2783b25: jmp    2783c9f
    0x2783b2a: jmp    2783d2e
    0x2783b2f: jmp    2783d2e
    0x2783b34: mov    rbx,rax
    0x2783b37: lea    rdi,[rsp+0x660]
    0x2783b3f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783b44: lea    rdi,[rsp+0xc8]
    0x2783b4c: jmp    2783bc6
    0x2783b4e: mov    rbx,rax
    0x2783b51: lea    rdi,[rsp+0xc8]
    0x2783b59: jmp    2783bc6
    0x2783b5b: mov    rbx,rax
    0x2783b5e: lea    rdi,[rsp+0x5b8]
    0x2783b66: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783b6b: jmp    2783b85
    0x2783b6d: mov    rbx,rax
    0x2783b70: lea    rdi,[rsp+0x1c0]
    0x2783b78: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783b7d: jmp    2783c95
    0x2783b82: mov    rbx,rax
    0x2783b85: lea    rdi,[rsp+0x78]
    0x2783b8a: jmp    2783bc6
    0x2783b8c: mov    rbx,rax
    0x2783b8f: lea    rdi,[rsp+0x1d8]
    0x2783b97: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783b9c: jmp    2783c95
    0x2783ba1: mov    rbx,rax
    0x2783ba4: jmp    2783c9f
    0x2783ba9: mov    rbx,rax
    0x2783bac: lea    rdi,[rsp+0x6a8]
    0x2783bb4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783bb9: jmp    2783bbe
    0x2783bbb: mov    rbx,rax
    0x2783bbe: lea    rdi,[rsp+0xe8]
    0x2783bc6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783bcb: jmp    2783c95
    0x2783bd0: mov    rbx,rax
    0x2783bd3: lea    rdi,[rsp+0x6d8]
    0x2783bdb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783be0: lea    rdi,[rsp+0x218]
    0x2783be8: jmp    2783ca4
    0x2783bed: mov    rbx,rax
    0x2783bf0: lea    rdi,[rsp+0x218]
    0x2783bf8: jmp    2783ca4
    0x2783bfd: mov    rbx,rax
    0x2783c00: lea    rdi,[rsp+0x200]
    0x2783c08: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783c0d: jmp    2783c95
    0x2783c12: jmp    2783d2e
    0x2783c17: mov    rbx,rax
    0x2783c1a: lea    rdi,[rsp+0x6c0]
    0x2783c22: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783c27: jmp    2783c95
    0x2783c29: mov    rbx,rax
    0x2783c2c: jmp    2783c9f
    0x2783c2e: mov    rbx,rax
    0x2783c31: lea    rdi,[rsp+0x5e8]
    0x2783c39: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783c3e: jmp    2783c95
    0x2783c40: jmp    2783c92
    0x2783c42: jmp    2783d89
    0x2783c47: mov    rbx,rax
    0x2783c4a: lea    rdi,[rsp+0x708]
    0x2783c52: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783c57: lea    rdi,[rsp+0x228]
    0x2783c5f: jmp    2783d39
    0x2783c64: mov    rbx,rax
    0x2783c67: lea    rdi,[rsp+0x228]
    0x2783c6f: jmp    2783d39
    0x2783c74: jmp    2783c92
    0x2783c76: jmp    2783d89
    0x2783c7b: mov    rbx,rax
    0x2783c7e: lea    rdi,[rsp+0x618]
    0x2783c86: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783c8b: jmp    2783c9f
    0x2783c8d: mov    rbx,rax
    0x2783c90: jmp    2783c9f
    0x2783c92: mov    rbx,rax
    0x2783c95: lea    rdi,[rsp+0x30]
    0x2783c9a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783c9f: lea    rdi,[rsp+0x20]
    0x2783ca4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783ca9: jmp    2783d31
    0x2783cae: jmp    2783de4
    0x2783cb3: mov    rbx,rax
    0x2783cb6: lea    rdi,[rsp+0x738]
    0x2783cbe: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783cc3: lea    rdi,[rsp+0x238]
    0x2783ccb: jmp    2783d94
    0x2783cd0: mov    rbx,rax
    0x2783cd3: lea    rdi,[rsp+0x238]
    0x2783cdb: jmp    2783d94
    0x2783ce0: jmp    2783de4
    0x2783ce5: jmp    2783e59
    0x2783cea: mov    rbx,rax
    0x2783ced: lea    rdi,[rsp+0x768]
    0x2783cf5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783cfa: lea    rdi,[rsp+0x248]
    0x2783d02: jmp    2783def
    0x2783d07: mov    rbx,rax
    0x2783d0a: lea    rdi,[rsp+0x248]
    0x2783d12: jmp    2783def
    0x2783d17: jmp    2783e59
    0x2783d1c: mov    rbx,rax
    0x2783d1f: lea    rdi,[rsp+0x6f0]
    0x2783d27: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783d2c: jmp    2783d31
    0x2783d2e: mov    rbx,rax
    0x2783d31: lea    rdi,[rsp+0xf8]
    0x2783d39: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783d3e: jmp    2783d8c
    0x2783d40: jmp    2783f6c
    0x2783d45: mov    rbx,rax
    0x2783d48: lea    rdi,[rsp+0x798]
    0x2783d50: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783d55: lea    rdi,[rsp+0x258]
    0x2783d5d: jmp    2783e64
    0x2783d62: mov    rbx,rax
    0x2783d65: lea    rdi,[rsp+0x258]
    0x2783d6d: jmp    2783e64
    0x2783d72: jmp    2783f6c
    0x2783d77: mov    rbx,rax
    0x2783d7a: lea    rdi,[rsp+0x720]
    0x2783d82: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783d87: jmp    2783d8c
    0x2783d89: mov    rbx,rax
    0x2783d8c: lea    rdi,[rsp+0x108]
    0x2783d94: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783d99: jmp    2783de7
    0x2783d9b: jmp    2784025
    0x2783da0: mov    rbx,rax
    0x2783da3: lea    rdi,[rsp+0x7c8]
    0x2783dab: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783db0: lea    rdi,[rsp+0x148]
    0x2783db8: jmp    2783f77
    0x2783dbd: mov    rbx,rax
    0x2783dc0: lea    rdi,[rsp+0x148]
    0x2783dc8: jmp    2783f77
    0x2783dcd: jmp    2784025
    0x2783dd2: mov    rbx,rax
    0x2783dd5: lea    rdi,[rsp+0x750]
    0x2783ddd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783de2: jmp    2783de7
    0x2783de4: mov    rbx,rax
    0x2783de7: lea    rdi,[rsp+0x118]
    0x2783def: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783df4: jmp    2783e5c
    0x2783df6: jmp    2784049
    0x2783dfb: mov    rbx,rax
    0x2783dfe: lea    rdi,[rsp+0x7f8]
    0x2783e06: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783e0b: lea    rdi,[rsp+0x268]
    0x2783e13: jmp    2784030
    0x2783e18: mov    rbx,rax
    0x2783e1b: lea    rdi,[rsp+0x268]
    0x2783e23: jmp    2784030
    0x2783e28: jmp    2784049
    0x2783e2d: mov    rbx,rax
    0x2783e30: lea    rdi,[rsp+0x828]
    0x2783e38: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783e3d: jmp    2783f1e
    0x2783e42: jmp    2784060
    0x2783e47: mov    rbx,rax
    0x2783e4a: lea    rdi,[rsp+0x780]
    0x2783e52: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783e57: jmp    2783e5c
    0x2783e59: mov    rbx,rax
    0x2783e5c: lea    rdi,[rsp+0x128]
    0x2783e64: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783e69: jmp    2783f6f
    0x2783e6e: jmp    2784060
    0x2783e73: mov    rbx,rax
    0x2783e76: lea    rdi,[rsp+0x278]
    0x2783e7e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783e83: jmp    2784063
    0x2783e88: mov    rbx,rax
    0x2783e8b: lea    rdi,[rsp+0x290]
    0x2783e93: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783e98: jmp    2784063
    0x2783e9d: mov    rbx,rax
    0x2783ea0: lea    rdi,[rsp+0x2a8]
    0x2783ea8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783ead: jmp    2784063
    0x2783eb2: mov    rbx,rax
    0x2783eb5: lea    rdi,[rsp+0x2c0]
    0x2783ebd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783ec2: jmp    2784063
    0x2783ec7: mov    rbx,rax
    0x2783eca: lea    rdi,[rsp+0x380]
    0x2783ed2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783ed7: jmp    2784063
    0x2783edc: mov    rbx,rax
    0x2783edf: lea    rdi,[rsp+0x2d8]
    0x2783ee7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783eec: jmp    2784063
    0x2783ef1: mov    rbx,rax
    0x2783ef4: lea    rdi,[rsp+0x2f0]
    0x2783efc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783f01: jmp    2784063
    0x2783f06: mov    rbx,rax
    0x2783f09: lea    rdi,[rsp+0x308]
    0x2783f11: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783f16: jmp    2784063
    0x2783f1b: mov    rbx,rax
    0x2783f1e: lea    rdi,[rsp+0x858]
    0x2783f26: call   1e2f960 <Localization::String::~String()@plt>
    0x2783f2b: jmp    2784063
    0x2783f30: mov    rbx,rax
    0x2783f33: lea    rdi,[rsp+0x320]
    0x2783f3b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783f40: jmp    2784063
    0x2783f45: mov    rbx,rax
    0x2783f48: lea    rdi,[rsp+0x7b0]
    0x2783f50: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783f55: jmp    2783f6f
    0x2783f57: mov    rbx,rax
    0x2783f5a: lea    rdi,[rsp+0x338]
    0x2783f62: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783f67: jmp    2784063
    0x2783f6c: mov    rbx,rax
    0x2783f6f: lea    rdi,[rsp+0x138]
    0x2783f77: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2783f7c: jmp    2784028
    0x2783f81: mov    rbx,rax
    0x2783f84: lea    rdi,[rsp+0x350]
    0x2783f8c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783f91: jmp    2784063
    0x2783f96: mov    rbx,rax
    0x2783f99: lea    rdi,[rsp+0x368]
    0x2783fa1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783fa6: jmp    2784063
    0x2783fab: mov    rbx,rax
    0x2783fae: lea    rdi,[rsp+0x398]
    0x2783fb6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783fbb: jmp    2784063
    0x2783fc0: mov    rbx,rax
    0x2783fc3: lea    rdi,[rsp+0x3b0]
    0x2783fcb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783fd0: jmp    2784063
    0x2783fd5: mov    rbx,rax
    0x2783fd8: lea    rdi,[rsp+0x3c8]
    0x2783fe0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783fe5: jmp    2784063
    0x2783fe7: mov    rbx,rax
    0x2783fea: lea    rdi,[rsp+0x840]
    0x2783ff2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2783ff7: lea    rdi,[rsp+0x168]
    0x2783fff: jmp    2784054
    0x2784001: mov    rbx,rax
    0x2784004: lea    rdi,[rsp+0x168]
    0x278400c: jmp    2784054
    0x278400e: mov    rbx,rax
    0x2784011: jmp    278406d
    0x2784013: mov    rbx,rax
    0x2784016: lea    rdi,[rsp+0x7e0]
    0x278401e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784023: jmp    2784028
    0x2784025: mov    rbx,rax
    0x2784028: lea    rdi,[rsp+0x158]
    0x2784030: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784035: jmp    278404c
    0x2784037: mov    rbx,rax
    0x278403a: lea    rdi,[rsp+0x810]
    0x2784042: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784047: jmp    278404c
    0x2784049: mov    rbx,rax
    0x278404c: lea    rdi,[rsp+0x858]
    0x2784054: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784059: jmp    2784063
    0x278405b: mov    rbx,rax
    0x278405e: jmp    278407a
    0x2784060: mov    rbx,rax
    0x2784063: lea    rdi,[rsp+0x10]
    0x2784068: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278406d: lea    rdi,[rsp+0x3e0]
    0x2784075: call   1e16f60 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache()@plt>
    0x278407a: lea    rdi,[rsp+0x48]
    0x278407f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784084: mov    rdi,rbx
    0x2784087: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2782560";
}
// XP2 pending 0x2784090
int32 GameCore::Cache::Lua::IEmergencyManager::lGetNextBlockingEmergency(lua_State * L) {
    /* XP2 assembly
    0x2784090: push   rbp
    0x2784091: push   rbx
    0x2784092: sub    rsp,0x48
    0x2784096: mov    rbx,rdi
    0x2784099: mov    esi,0x1
    0x278409e: mov    edx,0x1
    0x27840a3: call   1f736a0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27840a8: mov    esi,0x2
    0x27840ad: mov    rdi,rbx
    0x27840b0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27840b5: mov    ebp,eax
    0x27840b7: lea    rdi,[rsp+0x8]
    0x27840bc: mov    edx,0x2
    0x27840c1: xor    ecx,ecx
    0x27840c3: mov    rsi,rbx
    0x27840c6: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27840cb: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x27840d0: lea    rdx,[rsp+0x4]
    0x27840d5: mov    rcx,rsp
    0x27840d8: mov    rdi,rax
    0x27840db: mov    esi,ebp
    0x27840dd: call   1f08a20 <GameCore::Emergency::Manager::GetNextEmergencyThatNeedsPlayerAttention(GameCore::PlayerTypes, GameCore::PlayerTypes&, GameCore::EmergencyTypes&) const@plt>
    0x27840e2: xor    ebx,ebx
    0x27840e4: test   al,al
    0x27840e6: je     2784156
    0x27840e8: mov    ebx,DWORD PTR [rsp+0x4]
    0x27840ec: lea    rdx,[rip+0x788bbc]        # 2f0ccaf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x21f>
    0x27840f3: lea    rdi,[rsp+0x30]
    0x27840f8: lea    rsi,[rsp+0x8]
    0x27840fd: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784102: lea    rdi,[rsp+0x30]
    0x2784107: mov    esi,ebx
    0x2784109: call   1f95f40 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::PlayerTypes>(GameCore::PlayerTypes)@plt>
    0x278410e: lea    rdi,[rsp+0x30]
    0x2784113: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784118: mov    ebx,DWORD PTR [rsp]
    0x278411b: lea    rdx,[rip+0x788b95]        # 2f0ccb7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x227>
    0x2784122: lea    rdi,[rsp+0x18]
    0x2784127: lea    rsi,[rsp+0x8]
    0x278412c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784131: lea    rdi,[rsp+0x18]
    0x2784136: mov    esi,ebx
    0x2784138: call   1f6f8b0 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::EmergencyTypes>(GameCore::EmergencyTypes)@plt>
    0x278413d: lea    rdi,[rsp+0x18]
    0x2784142: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784147: mov    ebx,0x1
    0x278414c: lea    rdi,[rsp+0x8]
    0x2784151: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2784156: lea    rdi,[rsp+0x8]
    0x278415b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784160: mov    eax,ebx
    0x2784162: add    rsp,0x48
    0x2784166: pop    rbx
    0x2784167: pop    rbp
    0x2784168: ret
    0x2784169: mov    rbx,rax
    0x278416c: lea    rdi,[rsp+0x18]
    0x2784171: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784176: jmp    278418a
    0x2784178: mov    rbx,rax
    0x278417b: lea    rdi,[rsp+0x30]
    0x2784180: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784185: jmp    278418a
    0x2784187: mov    rbx,rax
    0x278418a: lea    rdi,[rsp+0x8]
    0x278418f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784194: mov    rdi,rbx
    0x2784197: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2784090";
}
// XP2 pending 0x27841a0
int32 GameCore::Cache::Lua::IEmergencyManager::lGetSingleEmergency(lua_State * L) {
    /* XP2 assembly
    0x27841a0: push   rbp
    0x27841a1: push   r15
    0x27841a3: push   r14
    0x27841a5: push   r13
    0x27841a7: push   r12
    0x27841a9: push   rbx
    0x27841aa: sub    rsp,0x898
    0x27841b1: mov    rbp,rdi
    0x27841b4: mov    esi,0x1
    0x27841b9: mov    edx,0x1
    0x27841be: call   1f736a0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27841c3: mov    r14,rax
    0x27841c6: mov    esi,0x2
    0x27841cb: mov    rdi,rbp
    0x27841ce: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27841d3: mov    r15d,eax
    0x27841d6: mov    esi,0x3
    0x27841db: mov    rdi,rbp
    0x27841de: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27841e3: mov    ebx,eax
    0x27841e5: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x27841ea: mov    rdi,rax
    0x27841ed: mov    esi,ebx
    0x27841ef: call   1ec78b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::Find(unsigned int) const@plt>
    0x27841f4: xor    r12d,r12d
    0x27841f7: test   r14,r14
    0x27841fa: je     2784371
    0x2784200: mov    QWORD PTR [rsp+0x48],rax
    0x2784205: test   rax,rax
    0x2784208: je     2784371
    0x278420e: mov    QWORD PTR [rsp+0x28],rbp
    0x2784213: mov    rdi,r14
    0x2784216: call   1eb4f00 <GameCore::Cache::Emergency::Manager::GetCacheValues() const@plt>
    0x278421b: mov    r13,rax
    0x278421e: mov    rdi,r13
    0x2784221: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784226: mov    r14d,eax
    0x2784229: lea    rdi,[r13+0x18]
    0x278422d: mov    QWORD PTR [rsp+0x40],rdi
    0x2784232: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784237: add    eax,r14d
    0x278423a: je     2784371
    0x2784240: xor    r12d,r12d
    0x2784243: mov    r14,QWORD PTR [rsp+0x48]
    0x2784248: mov    rbp,QWORD PTR [rsp+0x40]
    0x278424d: nop    DWORD PTR [rax]
    0x2784250: lea    rdi,[rsp+0x4f0]
    0x2784258: call   1ed3f30 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::EmergencyInfoCache()@plt>
    0x278425d: mov    rdi,r13
    0x2784260: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784265: mov    eax,eax
    0x2784267: cmp    r12,rax
    0x278426a: jae    2784290
    0x278426c: mov    rdi,r13
    0x278426f: mov    rsi,r12
    0x2784272: call   1efe5f0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2784277: lea    rdi,[rsp+0x4f0]
    0x278427f: mov    rsi,rax
    0x2784282: call   1f58a50 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::operator=(GameCore::Cache::Emergency::Manager::EmergencyInfoCache const&)@plt>
    0x2784287: jmp    27842b5
    0x2784289: nop    DWORD PTR [rax+0x0]
    0x2784290: mov    rdi,r13
    0x2784293: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784298: mov    esi,r12d
    0x278429b: sub    esi,eax
    0x278429d: mov    rdi,rbp
    0x27842a0: call   1efe5f0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27842a5: lea    rdi,[rsp+0x4f0]
    0x27842ad: mov    rsi,rax
    0x27842b0: call   1f58a50 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::operator=(GameCore::Cache::Emergency::Manager::EmergencyInfoCache const&)@plt>
    0x27842b5: mov    ebx,DWORD PTR [rsp+0x4f4]
    0x27842bc: mov    rdi,r14
    0x27842bf: call   1e90320 <GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const@plt>
    0x27842c4: cmp    ebx,eax
    0x27842c6: jne    2784340
    0x27842c8: cmp    DWORD PTR [rsp+0x4f0],r15d
    0x27842d0: jne    2784340
    0x27842d2: lea    rbx,[rsp+0x658]
    0x27842da: mov    rdi,rbx
    0x27842dd: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27842e2: mov    r14,rax
    0x27842e5: mov    rdi,rbx
    0x27842e8: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27842ed: cmp    r14,rax
    0x27842f0: je     278431f
    0x27842f2: add    r14,0x4
    0x27842f6: xor    ecx,ecx
    0x27842f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2784300: lea    rsi,[r14+0x4]
    0x2784304: cmp    DWORD PTR [r14-0x4],r15d
    0x2784308: mov    dl,0x1
    0x278430a: je     278430e
    0x278430c: mov    edx,ecx
    0x278430e: je     278431a
    0x2784310: cmp    rax,r14
    0x2784313: mov    r14,rsi
    0x2784316: mov    ecx,edx
    0x2784318: jne    2784300
    0x278431a: test   dl,0x1
    0x278431d: jne    2784386
    0x278431f: lea    rdi,[rsp+0x4f0]
    0x2784327: call   1e16f60 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache()@plt>
    0x278432c: mov    r14,QWORD PTR [rsp+0x48]
    0x2784331: mov    rbp,QWORD PTR [rsp+0x40]
    0x2784336: jmp    278434d
    0x2784338: nop    DWORD PTR [rax+rax*1+0x0]
    0x2784340: lea    rdi,[rsp+0x4f0]
    0x2784348: call   1e16f60 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache()@plt>
    0x278434d: add    r12,0x1
    0x2784351: mov    rdi,r13
    0x2784354: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784359: mov    ebx,eax
    0x278435b: mov    rdi,rbp
    0x278435e: call   1f577c0 <Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784363: add    eax,ebx
    0x2784365: cmp    r12,rax
    0x2784368: jb     2784250
    0x278436e: xor    r12d,r12d
    0x2784371: mov    eax,r12d
    0x2784374: add    rsp,0x898
    0x278437b: pop    rbx
    0x278437c: pop    r12
    0x278437e: pop    r13
    0x2784380: pop    r14
    0x2784382: pop    r15
    0x2784384: pop    rbp
    0x2784385: ret
    0x2784386: lea    rdi,[rsp+0x8]
    0x278438b: xor    edx,edx
    0x278438d: mov    ecx,0x1c
    0x2784392: mov    r13,QWORD PTR [rsp+0x28]
    0x2784397: mov    rsi,r13
    0x278439a: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278439f: mov    ebx,DWORD PTR [rsp+0x4f0]
    0x27843a6: lea    rdx,[rip+0x788778]        # 2f0cb25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x95>
    0x27843ad: lea    rdi,[rsp+0x488]
    0x27843b5: lea    rsi,[rsp+0x8]
    0x27843ba: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27843bf: lea    rdi,[rsp+0x488]
    0x27843c7: mov    esi,ebx
    0x27843c9: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27843ce: lea    rdi,[rsp+0x488]
    0x27843d6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27843db: mov    ebx,DWORD PTR [rsp+0x4f4]
    0x27843e2: lea    rdx,[rip+0x7888cf]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x27843e9: lea    rdi,[rsp+0x470]
    0x27843f1: lea    rsi,[rsp+0x8]
    0x27843f6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27843fb: lea    rdi,[rsp+0x470]
    0x2784403: mov    esi,ebx
    0x2784405: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278440a: lea    rdi,[rsp+0x470]
    0x2784412: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784417: lea    rbx,[rsp+0x5b0]
    0x278441f: mov    rdi,rbx
    0x2784422: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784427: mov    rbp,rax
    0x278442a: lea    rdx,[rip+0x78fc17]        # 2f14048 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xf8>
    0x2784431: lea    rdi,[rsp+0x458]
    0x2784439: lea    rsi,[rsp+0x8]
    0x278443e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784443: lea    rdi,[rsp+0x458]
    0x278444b: mov    rsi,rbp
    0x278444e: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784453: lea    rdi,[rsp+0x458]
    0x278445b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784460: cmp    DWORD PTR [rsp+0x4f0],0xffffffff
    0x2784468: je     27844ad
    0x278446a: mov    rdi,rbx
    0x278446d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784472: mov    rbx,rax
    0x2784475: lea    rdx,[rip+0x7886df]        # 2f0cb5b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xcb>
    0x278447c: lea    rdi,[rsp+0x428]
    0x2784484: lea    rsi,[rsp+0x8]
    0x2784489: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278448e: lea    rdi,[rsp+0x428]
    0x2784496: mov    rsi,rbx
    0x2784499: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278449e: lea    rdi,[rsp+0x428]
    0x27844a6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27844ab: jmp    2784514
    0x27844ad: lea    rsi,[rip+0x78867a]        # 2f0cb2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x9e>
    0x27844b4: lea    rdi,[rsp+0x818]
    0x27844bc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27844c1: lea    rdi,[rsp+0x818]
    0x27844c9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27844ce: mov    rbx,rax
    0x27844d1: lea    rdx,[rip+0x788683]        # 2f0cb5b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xcb>
    0x27844d8: lea    rdi,[rsp+0x440]
    0x27844e0: lea    rsi,[rsp+0x8]
    0x27844e5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27844ea: lea    rdi,[rsp+0x440]
    0x27844f2: mov    rsi,rbx
    0x27844f5: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27844fa: lea    rdi,[rsp+0x440]
    0x2784502: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784507: lea    rdi,[rsp+0x818]
    0x278450f: call   1e2f960 <Localization::String::~String()@plt>
    0x2784514: lea    rdi,[rsp+0x5c8]
    0x278451c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784521: mov    rbx,rax
    0x2784524: lea    rdx,[rip+0x788643]        # 2f0cb6e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xde>
    0x278452b: lea    rdi,[rsp+0x410]
    0x2784533: lea    rsi,[rsp+0x8]
    0x2784538: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278453d: lea    rdi,[rsp+0x410]
    0x2784545: mov    rsi,rbx
    0x2784548: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278454d: lea    rdi,[rsp+0x410]
    0x2784555: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278455a: lea    rdi,[rsp+0x5d0]
    0x2784562: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784567: mov    rbx,rax
    0x278456a: lea    rdx,[rip+0x7885f8]        # 2f0cb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xd9>
    0x2784571: lea    rdi,[rsp+0x3f8]
    0x2784579: lea    rsi,[rsp+0x8]
    0x278457e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784583: lea    rdi,[rsp+0x3f8]
    0x278458b: mov    rsi,rbx
    0x278458e: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784593: lea    rdi,[rsp+0x3f8]
    0x278459b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27845a0: lea    rdi,[rsp+0x5b8]
    0x27845a8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27845ad: mov    rbx,rax
    0x27845b0: lea    rdx,[rip+0x7885c7]        # 2f0cb7e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xee>
    0x27845b7: lea    rdi,[rsp+0x3e0]
    0x27845bf: lea    rsi,[rsp+0x8]
    0x27845c4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27845c9: lea    rdi,[rsp+0x3e0]
    0x27845d1: mov    rsi,rbx
    0x27845d4: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27845d9: lea    rdi,[rsp+0x3e0]
    0x27845e1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27845e6: lea    rdi,[rsp+0x5c0]
    0x27845ee: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27845f3: mov    rbx,rax
    0x27845f6: lea    rdx,[rip+0x78858c]        # 2f0cb89 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xf9>
    0x27845fd: lea    rdi,[rsp+0x3c8]
    0x2784605: lea    rsi,[rsp+0x8]
    0x278460a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278460f: lea    rdi,[rsp+0x3c8]
    0x2784617: mov    rsi,rbx
    0x278461a: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278461f: lea    rdi,[rsp+0x3c8]
    0x2784627: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278462c: mov    bl,BYTE PTR [rsp+0x670]
    0x2784633: lea    rdx,[rip+0x788564]        # 2f0cb9e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x10e>
    0x278463a: lea    rdi,[rsp+0x3b0]
    0x2784642: lea    rsi,[rsp+0x8]
    0x2784647: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278464c: movzx  esi,bl
    0x278464f: lea    rdi,[rsp+0x3b0]
    0x2784657: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x278465c: lea    rdi,[rsp+0x3b0]
    0x2784664: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784669: lea    rdi,[rsp+0x5d8]
    0x2784671: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784676: mov    rbx,rax
    0x2784679: lea    rdx,[rip+0x788532]        # 2f0cbb2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x122>
    0x2784680: lea    rdi,[rsp+0x398]
    0x2784688: lea    rsi,[rsp+0x8]
    0x278468d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784692: lea    rdi,[rsp+0x398]
    0x278469a: mov    rsi,rbx
    0x278469d: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27846a2: lea    rdi,[rsp+0x398]
    0x27846aa: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27846af: lea    rdi,[rsp+0x5e0]
    0x27846b7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27846bc: mov    rbx,rax
    0x27846bf: lea    rdx,[rip+0x7884e7]        # 2f0cbad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x11d>
    0x27846c6: lea    rdi,[rsp+0x380]
    0x27846ce: lea    rsi,[rsp+0x8]
    0x27846d3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27846d8: lea    rdi,[rsp+0x380]
    0x27846e0: mov    rsi,rbx
    0x27846e3: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27846e8: lea    rdi,[rsp+0x380]
    0x27846f0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27846f5: lea    rdi,[rsp+0x5e8]
    0x27846fd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784702: mov    rbx,rax
    0x2784705: lea    rdx,[rip+0x78849b]        # 2f0cba7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x117>
    0x278470c: lea    rdi,[rsp+0x368]
    0x2784714: lea    rsi,[rsp+0x8]
    0x2784719: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278471e: lea    rdi,[rsp+0x368]
    0x2784726: mov    rsi,rbx
    0x2784729: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278472e: lea    rdi,[rsp+0x368]
    0x2784736: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278473b: lea    rdi,[rsp+0x5a8]
    0x2784743: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784748: mov    rbx,rax
    0x278474b: lea    rdx,[rip+0x788470]        # 2f0cbc2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x132>
    0x2784752: lea    rdi,[rsp+0x350]
    0x278475a: lea    rsi,[rsp+0x8]
    0x278475f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784764: lea    rdi,[rsp+0x350]
    0x278476c: mov    rsi,rbx
    0x278476f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784774: lea    rdi,[rsp+0x350]
    0x278477c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784781: lea    rdi,[rsp+0x588]
    0x2784789: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278478e: mov    rbx,rax
    0x2784791: lea    rdx,[rip+0x788435]        # 2f0cbcd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x13d>
    0x2784798: lea    rdi,[rsp+0x338]
    0x27847a0: lea    rsi,[rsp+0x8]
    0x27847a5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27847aa: lea    rdi,[rsp+0x338]
    0x27847b2: mov    rsi,rbx
    0x27847b5: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x27847ba: lea    rdi,[rsp+0x338]
    0x27847c2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27847c7: lea    rdi,[rsp+0x5f0]
    0x27847cf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27847d4: mov    rbx,rax
    0x27847d7: lea    rdx,[rip+0x7883fc]        # 2f0cbda <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x14a>
    0x27847de: lea    rdi,[rsp+0x320]
    0x27847e6: lea    rsi,[rsp+0x8]
    0x27847eb: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27847f0: lea    rdi,[rsp+0x320]
    0x27847f8: mov    rsi,rbx
    0x27847fb: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784800: lea    rdi,[rsp+0x320]
    0x2784808: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278480d: lea    r14,[rsp+0x510]
    0x2784815: mov    rdi,r14
    0x2784818: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278481d: lea    rdi,[rsp+0x818]
    0x2784825: xor    ecx,ecx
    0x2784827: mov    rsi,r13
    0x278482a: mov    edx,eax
    0x278482c: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784831: mov    rdi,r14
    0x2784834: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784839: test   eax,eax
    0x278483b: je     2784898
    0x278483d: xor    ebp,ebp
    0x278483f: lea    r12,[rsp+0x800]
    0x2784847: lea    r15,[rsp+0x818]
    0x278484f: mov    rdi,r14
    0x2784852: mov    rsi,rbp
    0x2784855: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x278485a: mov    rdi,rax
    0x278485d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784862: mov    rbx,rax
    0x2784865: mov    rdi,r12
    0x2784868: mov    rsi,r15
    0x278486b: mov    edx,ebp
    0x278486d: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784872: mov    rdi,r12
    0x2784875: mov    rsi,rbx
    0x2784878: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278487d: mov    rdi,r12
    0x2784880: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784885: add    rbp,0x1
    0x2784889: mov    rdi,r14
    0x278488c: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784891: mov    eax,eax
    0x2784893: cmp    rbp,rax
    0x2784896: jb     278484f
    0x2784898: lea    rdi,[rsp+0x190]
    0x27848a0: lea    rsi,[rsp+0x818]
    0x27848a8: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27848ad: lea    rdx,[rip+0x788335]        # 2f0cbe9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x159>
    0x27848b4: lea    rdi,[rsp+0x308]
    0x27848bc: lea    rsi,[rsp+0x8]
    0x27848c1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27848c6: lea    rdi,[rsp+0x308]
    0x27848ce: lea    rsi,[rsp+0x190]
    0x27848d6: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27848db: lea    rdi,[rsp+0x308]
    0x27848e3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27848e8: lea    rdi,[rsp+0x190]
    0x27848f0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27848f5: lea    r14,[rsp+0x528]
    0x27848fd: mov    rdi,r14
    0x2784900: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784905: lea    rdi,[rsp+0xb0]
    0x278490d: xor    ecx,ecx
    0x278490f: mov    rsi,r13
    0x2784912: mov    edx,eax
    0x2784914: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784919: mov    rdi,r14
    0x278491c: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784921: test   eax,eax
    0x2784923: je     2784980
    0x2784925: xor    ebp,ebp
    0x2784927: lea    r12,[rsp+0x7e8]
    0x278492f: lea    r15,[rsp+0xb0]
    0x2784937: mov    rdi,r14
    0x278493a: mov    rsi,rbp
    0x278493d: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784942: mov    rdi,rax
    0x2784945: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278494a: mov    rbx,rax
    0x278494d: mov    rdi,r12
    0x2784950: mov    rsi,r15
    0x2784953: mov    edx,ebp
    0x2784955: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x278495a: mov    rdi,r12
    0x278495d: mov    rsi,rbx
    0x2784960: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784965: mov    rdi,r12
    0x2784968: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278496d: add    rbp,0x1
    0x2784971: mov    rdi,r14
    0x2784974: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784979: mov    eax,eax
    0x278497b: cmp    rbp,rax
    0x278497e: jb     2784937
    0x2784980: lea    rdi,[rsp+0x180]
    0x2784988: lea    rsi,[rsp+0xb0]
    0x2784990: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784995: lea    rdx,[rip+0x788264]        # 2f0cc00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x170>
    0x278499c: lea    rdi,[rsp+0x2f0]
    0x27849a4: lea    rsi,[rsp+0x8]
    0x27849a9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27849ae: lea    rdi,[rsp+0x2f0]
    0x27849b6: lea    rsi,[rsp+0x180]
    0x27849be: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27849c3: lea    rdi,[rsp+0x2f0]
    0x27849cb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27849d0: lea    rdi,[rsp+0x180]
    0x27849d8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27849dd: lea    r14,[rsp+0x540]
    0x27849e5: mov    rdi,r14
    0x27849e8: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27849ed: lea    rdi,[rsp+0xa0]
    0x27849f5: xor    ecx,ecx
    0x27849f7: mov    rsi,r13
    0x27849fa: mov    edx,eax
    0x27849fc: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784a01: mov    rdi,r14
    0x2784a04: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784a09: test   eax,eax
    0x2784a0b: je     2784a68
    0x2784a0d: xor    ebp,ebp
    0x2784a0f: lea    r12,[rsp+0x7d0]
    0x2784a17: lea    r15,[rsp+0xa0]
    0x2784a1f: mov    rdi,r14
    0x2784a22: mov    rsi,rbp
    0x2784a25: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784a2a: mov    rdi,rax
    0x2784a2d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784a32: mov    rbx,rax
    0x2784a35: mov    rdi,r12
    0x2784a38: mov    rsi,r15
    0x2784a3b: mov    edx,ebp
    0x2784a3d: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784a42: mov    rdi,r12
    0x2784a45: mov    rsi,rbx
    0x2784a48: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784a4d: mov    rdi,r12
    0x2784a50: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784a55: add    rbp,0x1
    0x2784a59: mov    rdi,r14
    0x2784a5c: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784a61: mov    eax,eax
    0x2784a63: cmp    rbp,rax
    0x2784a66: jb     2784a1f
    0x2784a68: lea    rdi,[rsp+0x170]
    0x2784a70: lea    rsi,[rsp+0xa0]
    0x2784a78: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784a7d: lea    rdx,[rip+0x788191]        # 2f0cc15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x185>
    0x2784a84: lea    rdi,[rsp+0x2d8]
    0x2784a8c: lea    rsi,[rsp+0x8]
    0x2784a91: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784a96: lea    rdi,[rsp+0x2d8]
    0x2784a9e: lea    rsi,[rsp+0x170]
    0x2784aa6: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784aab: lea    rdi,[rsp+0x2d8]
    0x2784ab3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784ab8: lea    rdi,[rsp+0x170]
    0x2784ac0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784ac5: lea    r14,[rsp+0x558]
    0x2784acd: mov    rdi,r14
    0x2784ad0: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784ad5: lea    rdi,[rsp+0x90]
    0x2784add: xor    ecx,ecx
    0x2784adf: mov    rsi,r13
    0x2784ae2: mov    edx,eax
    0x2784ae4: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784ae9: mov    rdi,r14
    0x2784aec: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784af1: test   eax,eax
    0x2784af3: je     2784b50
    0x2784af5: xor    ebp,ebp
    0x2784af7: lea    r12,[rsp+0x7b8]
    0x2784aff: lea    r15,[rsp+0x90]
    0x2784b07: mov    rdi,r14
    0x2784b0a: mov    rsi,rbp
    0x2784b0d: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784b12: mov    rdi,rax
    0x2784b15: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784b1a: mov    rbx,rax
    0x2784b1d: mov    rdi,r12
    0x2784b20: mov    rsi,r15
    0x2784b23: mov    edx,ebp
    0x2784b25: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784b2a: mov    rdi,r12
    0x2784b2d: mov    rsi,rbx
    0x2784b30: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784b35: mov    rdi,r12
    0x2784b38: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784b3d: add    rbp,0x1
    0x2784b41: mov    rdi,r14
    0x2784b44: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784b49: mov    eax,eax
    0x2784b4b: cmp    rbp,rax
    0x2784b4e: jb     2784b07
    0x2784b50: lea    rdi,[rsp+0x160]
    0x2784b58: lea    rsi,[rsp+0x90]
    0x2784b60: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784b65: lea    rdx,[rip+0x7880c1]        # 2f0cc2d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x19d>
    0x2784b6c: lea    rdi,[rsp+0x2c0]
    0x2784b74: lea    rsi,[rsp+0x8]
    0x2784b79: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784b7e: lea    rdi,[rsp+0x2c0]
    0x2784b86: lea    rsi,[rsp+0x160]
    0x2784b8e: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784b93: lea    rdi,[rsp+0x2c0]
    0x2784b9b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784ba0: lea    rdi,[rsp+0x160]
    0x2784ba8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784bad: lea    r14,[rsp+0x570]
    0x2784bb5: mov    rdi,r14
    0x2784bb8: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784bbd: lea    rdi,[rsp+0x80]
    0x2784bc5: xor    ecx,ecx
    0x2784bc7: mov    rsi,r13
    0x2784bca: mov    edx,eax
    0x2784bcc: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784bd1: mov    rdi,r14
    0x2784bd4: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784bd9: test   eax,eax
    0x2784bdb: je     2784c38
    0x2784bdd: xor    ebp,ebp
    0x2784bdf: lea    r12,[rsp+0x7a0]
    0x2784be7: lea    r15,[rsp+0x80]
    0x2784bef: mov    rdi,r14
    0x2784bf2: mov    rsi,rbp
    0x2784bf5: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784bfa: mov    rdi,rax
    0x2784bfd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784c02: mov    rbx,rax
    0x2784c05: mov    rdi,r12
    0x2784c08: mov    rsi,r15
    0x2784c0b: mov    edx,ebp
    0x2784c0d: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784c12: mov    rdi,r12
    0x2784c15: mov    rsi,rbx
    0x2784c18: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784c1d: mov    rdi,r12
    0x2784c20: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784c25: add    rbp,0x1
    0x2784c29: mov    rdi,r14
    0x2784c2c: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784c31: mov    eax,eax
    0x2784c33: cmp    rbp,rax
    0x2784c36: jb     2784bef
    0x2784c38: lea    rdi,[rsp+0x150]
    0x2784c40: lea    rsi,[rsp+0x80]
    0x2784c48: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784c4d: lea    rdx,[rip+0x787ff0]        # 2f0cc44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1b4>
    0x2784c54: lea    rdi,[rsp+0x2a8]
    0x2784c5c: lea    rsi,[rsp+0x8]
    0x2784c61: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784c66: lea    rdi,[rsp+0x2a8]
    0x2784c6e: lea    rsi,[rsp+0x150]
    0x2784c76: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784c7b: lea    rdi,[rsp+0x2a8]
    0x2784c83: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784c88: lea    rdi,[rsp+0x150]
    0x2784c90: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784c95: lea    r14,[rsp+0x590]
    0x2784c9d: mov    rdi,r14
    0x2784ca0: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784ca5: lea    rdi,[rsp+0x70]
    0x2784caa: xor    ecx,ecx
    0x2784cac: mov    rsi,r13
    0x2784caf: mov    edx,eax
    0x2784cb1: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784cb6: mov    rdi,r14
    0x2784cb9: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784cbe: test   eax,eax
    0x2784cc0: je     2784d1a
    0x2784cc2: xor    ebp,ebp
    0x2784cc4: lea    r12,[rsp+0x788]
    0x2784ccc: lea    r15,[rsp+0x70]
    0x2784cd1: mov    rdi,r14
    0x2784cd4: mov    rsi,rbp
    0x2784cd7: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784cdc: mov    rdi,rax
    0x2784cdf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784ce4: mov    rbx,rax
    0x2784ce7: mov    rdi,r12
    0x2784cea: mov    rsi,r15
    0x2784ced: mov    edx,ebp
    0x2784cef: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784cf4: mov    rdi,r12
    0x2784cf7: mov    rsi,rbx
    0x2784cfa: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784cff: mov    rdi,r12
    0x2784d02: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784d07: add    rbp,0x1
    0x2784d0b: mov    rdi,r14
    0x2784d0e: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784d13: mov    eax,eax
    0x2784d15: cmp    rbp,rax
    0x2784d18: jb     2784cd1
    0x2784d1a: lea    rdi,[rsp+0x140]
    0x2784d22: lea    rsi,[rsp+0x70]
    0x2784d27: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784d2c: lea    rdx,[rip+0x787f23]        # 2f0cc56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1c6>
    0x2784d33: lea    rdi,[rsp+0x290]
    0x2784d3b: lea    rsi,[rsp+0x8]
    0x2784d40: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784d45: lea    rdi,[rsp+0x290]
    0x2784d4d: lea    rsi,[rsp+0x140]
    0x2784d55: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784d5a: lea    rdi,[rsp+0x290]
    0x2784d62: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784d67: lea    rdi,[rsp+0x140]
    0x2784d6f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784d74: lea    r14,[rsp+0x610]
    0x2784d7c: mov    rdi,r14
    0x2784d7f: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784d84: lea    rdi,[rsp+0x60]
    0x2784d89: xor    ecx,ecx
    0x2784d8b: mov    rsi,r13
    0x2784d8e: mov    edx,eax
    0x2784d90: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784d95: mov    rdi,r14
    0x2784d98: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784d9d: test   eax,eax
    0x2784d9f: je     2784def
    0x2784da1: xor    ebx,ebx
    0x2784da3: lea    r12,[rsp+0x770]
    0x2784dab: lea    r15,[rsp+0x60]
    0x2784db0: mov    rdi,r14
    0x2784db3: mov    rsi,rbx
    0x2784db6: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784dbb: mov    ebp,DWORD PTR [rax]
    0x2784dbd: mov    rdi,r12
    0x2784dc0: mov    rsi,r15
    0x2784dc3: mov    edx,ebx
    0x2784dc5: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784dca: mov    rdi,r12
    0x2784dcd: mov    esi,ebp
    0x2784dcf: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2784dd4: mov    rdi,r12
    0x2784dd7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784ddc: add    rbx,0x1
    0x2784de0: mov    rdi,r14
    0x2784de3: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784de8: mov    eax,eax
    0x2784dea: cmp    rbx,rax
    0x2784ded: jb     2784db0
    0x2784def: lea    rdi,[rsp+0x130]
    0x2784df7: lea    rsi,[rsp+0x60]
    0x2784dfc: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784e01: lea    rdx,[rip+0x787e58]        # 2f0cc60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1d0>
    0x2784e08: lea    rdi,[rsp+0x278]
    0x2784e10: lea    rsi,[rsp+0x8]
    0x2784e15: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784e1a: lea    rdi,[rsp+0x278]
    0x2784e22: lea    rsi,[rsp+0x130]
    0x2784e2a: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784e2f: lea    rdi,[rsp+0x278]
    0x2784e37: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784e3c: lea    rdi,[rsp+0x130]
    0x2784e44: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784e49: lea    rbp,[rsp+0x678]
    0x2784e51: mov    rdi,rbp
    0x2784e54: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784e59: mov    ebx,eax
    0x2784e5b: lea    rdi,[rsp+0x628]
    0x2784e63: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784e68: cmp    ebx,eax
    0x2784e6a: jne    2785022
    0x2784e70: mov    rdi,rbp
    0x2784e73: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784e78: lea    rdi,[rsp+0x18]
    0x2784e7d: xor    ecx,ecx
    0x2784e7f: mov    rsi,r13
    0x2784e82: mov    edx,eax
    0x2784e84: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784e89: mov    rdi,rbp
    0x2784e8c: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784e91: test   eax,eax
    0x2784e93: je     2784faf
    0x2784e99: xor    r14d,r14d
    0x2784e9c: lea    r12,[rsp+0x30]
    0x2784ea1: lea    r13,[rsp+0x4c8]
    0x2784ea9: lea    rbp,[rsp+0x740]
    0x2784eb1: xor    edx,edx
    0x2784eb3: mov    ecx,0x2
    0x2784eb8: mov    rdi,r12
    0x2784ebb: mov    rsi,QWORD PTR [rsp+0x28]
    0x2784ec0: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2784ec5: lea    rdi,[rsp+0x628]
    0x2784ecd: mov    rsi,r14
    0x2784ed0: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784ed5: mov    rdi,rax
    0x2784ed8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2784edd: mov    r15,rax
    0x2784ee0: lea    rbx,[rsp+0x758]
    0x2784ee8: mov    rdi,rbx
    0x2784eeb: mov    rsi,r12
    0x2784eee: lea    rdx,[rip+0x7e0fba]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2784ef5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784efa: mov    rdi,rbx
    0x2784efd: mov    rsi,r15
    0x2784f00: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2784f05: mov    rdi,rbx
    0x2784f08: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784f0d: lea    rdi,[rsp+0x678]
    0x2784f15: mov    rsi,r14
    0x2784f18: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2784f1d: movzx  ebx,BYTE PTR [rax]
    0x2784f20: lea    rdi,[rsp+0x4d8]
    0x2784f28: mov    rsi,r12
    0x2784f2b: lea    rdx,[rip+0x7176d3]        # 2e9c605 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed5>
    0x2784f32: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784f37: movzx  esi,bl
    0x2784f3a: lea    rbx,[rsp+0x4d8]
    0x2784f42: mov    rdi,rbx
    0x2784f45: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x2784f4a: mov    rdi,rbx
    0x2784f4d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784f52: mov    rdi,r13
    0x2784f55: mov    rsi,r12
    0x2784f58: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784f5d: mov    rdi,rbp
    0x2784f60: lea    rsi,[rsp+0x18]
    0x2784f65: mov    edx,r14d
    0x2784f68: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2784f6d: mov    rdi,rbp
    0x2784f70: mov    rsi,r13
    0x2784f73: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784f78: lea    rbx,[rsp+0x678]
    0x2784f80: mov    rdi,rbp
    0x2784f83: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784f88: mov    rdi,r13
    0x2784f8b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784f90: mov    rdi,r12
    0x2784f93: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2784f98: add    r14,0x1
    0x2784f9c: mov    rdi,rbx
    0x2784f9f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2784fa4: mov    eax,eax
    0x2784fa6: cmp    r14,rax
    0x2784fa9: jb     2784eb1
    0x2784faf: lea    rdi,[rsp+0x120]
    0x2784fb7: lea    rsi,[rsp+0x18]
    0x2784fbc: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2784fc1: lea    rdx,[rip+0x787ca8]        # 2f0cc70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1e0>
    0x2784fc8: lea    rdi,[rsp+0x260]
    0x2784fd0: lea    rsi,[rsp+0x8]
    0x2784fd5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2784fda: lea    rdi,[rsp+0x260]
    0x2784fe2: lea    rsi,[rsp+0x120]
    0x2784fea: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2784fef: lea    rdi,[rsp+0x260]
    0x2784ff7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2784ffc: lea    rdi,[rsp+0x120]
    0x2785004: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785009: lea    rdi,[rsp+0x18]
    0x278500e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785013: mov    r13,QWORD PTR [rsp+0x28]
    0x2785018: lea    rbp,[rsp+0x678]
    0x2785020: jmp    2785097
    0x2785022: lea    rdi,[rsp+0x18]
    0x2785027: xor    edx,edx
    0x2785029: xor    ecx,ecx
    0x278502b: mov    rsi,r13
    0x278502e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2785033: lea    rdi,[rsp+0x110]
    0x278503b: lea    rsi,[rsp+0x18]
    0x2785040: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2785045: lea    rdx,[rip+0x787c24]        # 2f0cc70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1e0>
    0x278504c: lea    rdi,[rsp+0x248]
    0x2785054: lea    rsi,[rsp+0x8]
    0x2785059: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278505e: lea    rdi,[rsp+0x248]
    0x2785066: lea    rsi,[rsp+0x110]
    0x278506e: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2785073: lea    rdi,[rsp+0x248]
    0x278507b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785080: lea    rdi,[rsp+0x110]
    0x2785088: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278508d: lea    rdi,[rsp+0x18]
    0x2785092: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785097: mov    rdi,rbp
    0x278509a: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278509f: mov    ebx,eax
    0x27850a1: lea    rdi,[rsp+0x640]
    0x27850a9: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27850ae: cmp    ebx,eax
    0x27850b0: jne    278524c
    0x27850b6: mov    rdi,rbp
    0x27850b9: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27850be: lea    rdi,[rsp+0x18]
    0x27850c3: xor    ecx,ecx
    0x27850c5: mov    rsi,r13
    0x27850c8: mov    edx,eax
    0x27850ca: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27850cf: mov    rdi,rbp
    0x27850d2: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27850d7: test   eax,eax
    0x27850d9: je     27851f5
    0x27850df: xor    r13d,r13d
    0x27850e2: lea    r12,[rsp+0x30]
    0x27850e7: lea    r14,[rsp+0x4a0]
    0x27850ef: lea    rbp,[rsp+0x710]
    0x27850f7: xor    edx,edx
    0x27850f9: mov    ecx,0x2
    0x27850fe: mov    rdi,r12
    0x2785101: mov    rsi,QWORD PTR [rsp+0x28]
    0x2785106: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278510b: lea    rdi,[rsp+0x640]
    0x2785113: mov    rsi,r13
    0x2785116: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x278511b: mov    rdi,rax
    0x278511e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2785123: mov    r15,rax
    0x2785126: lea    rbx,[rsp+0x728]
    0x278512e: mov    rdi,rbx
    0x2785131: mov    rsi,r12
    0x2785134: lea    rdx,[rip+0x7e0d74]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x278513b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2785140: mov    rdi,rbx
    0x2785143: mov    rsi,r15
    0x2785146: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x278514b: mov    rdi,rbx
    0x278514e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785153: lea    rdi,[rsp+0x678]
    0x278515b: mov    rsi,r13
    0x278515e: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2785163: movzx  ebx,BYTE PTR [rax]
    0x2785166: lea    rdi,[rsp+0x4b0]
    0x278516e: mov    rsi,r12
    0x2785171: lea    rdx,[rip+0x71748d]        # 2e9c605 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed5>
    0x2785178: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278517d: movzx  esi,bl
    0x2785180: lea    rbx,[rsp+0x4b0]
    0x2785188: mov    rdi,rbx
    0x278518b: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x2785190: mov    rdi,rbx
    0x2785193: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785198: mov    rdi,r14
    0x278519b: mov    rsi,r12
    0x278519e: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27851a3: mov    rdi,rbp
    0x27851a6: lea    rsi,[rsp+0x18]
    0x27851ab: mov    edx,r13d
    0x27851ae: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27851b3: mov    rdi,rbp
    0x27851b6: mov    rsi,r14
    0x27851b9: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27851be: lea    rbx,[rsp+0x678]
    0x27851c6: mov    rdi,rbp
    0x27851c9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27851ce: mov    rdi,r14
    0x27851d1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27851d6: mov    rdi,r12
    0x27851d9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27851de: add    r13,0x1
    0x27851e2: mov    rdi,rbx
    0x27851e5: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27851ea: mov    eax,eax
    0x27851ec: cmp    r13,rax
    0x27851ef: jb     27850f7
    0x27851f5: lea    rdi,[rsp+0x100]
    0x27851fd: lea    rsi,[rsp+0x18]
    0x2785202: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2785207: lea    rdx,[rip+0x787a5c]        # 2f0cc6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1da>
    0x278520e: lea    rdi,[rsp+0x230]
    0x2785216: lea    rsi,[rsp+0x8]
    0x278521b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2785220: lea    rdi,[rsp+0x230]
    0x2785228: lea    rsi,[rsp+0x100]
    0x2785230: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2785235: lea    rdi,[rsp+0x230]
    0x278523d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785242: lea    rdi,[rsp+0x100]
    0x278524a: jmp    27852b2
    0x278524c: lea    rdi,[rsp+0x18]
    0x2785251: xor    edx,edx
    0x2785253: xor    ecx,ecx
    0x2785255: mov    rsi,r13
    0x2785258: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278525d: lea    rdi,[rsp+0xf0]
    0x2785265: lea    rsi,[rsp+0x18]
    0x278526a: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278526f: lea    rdx,[rip+0x7879f4]        # 2f0cc6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1da>
    0x2785276: lea    rdi,[rsp+0x218]
    0x278527e: lea    rsi,[rsp+0x8]
    0x2785283: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2785288: lea    rdi,[rsp+0x218]
    0x2785290: lea    rsi,[rsp+0xf0]
    0x2785298: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278529d: lea    rdi,[rsp+0x218]
    0x27852a5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27852aa: lea    rdi,[rsp+0xf0]
    0x27852b2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27852b7: lea    rdi,[rsp+0x18]
    0x27852bc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27852c1: mov    rbx,QWORD PTR [rsp+0x28]
    0x27852c6: lea    r15,[rsp+0x5f8]
    0x27852ce: mov    rdi,r15
    0x27852d1: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27852d6: lea    rdi,[rsp+0x18]
    0x27852db: xor    ecx,ecx
    0x27852dd: mov    rsi,rbx
    0x27852e0: mov    edx,eax
    0x27852e2: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27852e7: mov    rdi,r15
    0x27852ea: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27852ef: test   eax,eax
    0x27852f1: je     278534b
    0x27852f3: xor    ebp,ebp
    0x27852f5: lea    r13,[rsp+0x6f8]
    0x27852fd: lea    r12,[rsp+0x18]
    0x2785302: mov    rdi,r15
    0x2785305: mov    rsi,rbp
    0x2785308: call   1e09380 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x278530d: mov    rdi,rax
    0x2785310: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2785315: mov    rbx,rax
    0x2785318: mov    rdi,r13
    0x278531b: mov    rsi,r12
    0x278531e: mov    edx,ebp
    0x2785320: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2785325: mov    rdi,r13
    0x2785328: mov    rsi,rbx
    0x278532b: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2785330: mov    rdi,r13
    0x2785333: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785338: add    rbp,0x1
    0x278533c: mov    rdi,r15
    0x278533f: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2785344: mov    eax,eax
    0x2785346: cmp    rbp,rax
    0x2785349: jb     2785302
    0x278534b: lea    rdi,[rsp+0xe0]
    0x2785353: lea    rsi,[rsp+0x18]
    0x2785358: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278535d: lea    rdx,[rip+0x787917]        # 2f0cc7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1eb>
    0x2785364: lea    rdi,[rsp+0x200]
    0x278536c: lea    rsi,[rsp+0x8]
    0x2785371: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2785376: lea    rdi,[rsp+0x200]
    0x278537e: lea    rsi,[rsp+0xe0]
    0x2785386: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278538b: lea    rdi,[rsp+0x200]
    0x2785393: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785398: lea    rdi,[rsp+0xe0]
    0x27853a0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27853a5: lea    r15,[rsp+0x690]
    0x27853ad: mov    rdi,r15
    0x27853b0: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27853b5: lea    rdi,[rsp+0x30]
    0x27853ba: xor    ecx,ecx
    0x27853bc: mov    rsi,QWORD PTR [rsp+0x28]
    0x27853c1: mov    edx,eax
    0x27853c3: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27853c8: mov    rdi,r15
    0x27853cb: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27853d0: test   eax,eax
    0x27853d2: je     2785422
    0x27853d4: xor    ebp,ebp
    0x27853d6: lea    r13,[rsp+0x6e0]
    0x27853de: lea    r12,[rsp+0x30]
    0x27853e3: mov    rdi,r15
    0x27853e6: mov    rsi,rbp
    0x27853e9: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27853ee: mov    ebx,DWORD PTR [rax]
    0x27853f0: mov    rdi,r13
    0x27853f3: mov    rsi,r12
    0x27853f6: mov    edx,ebp
    0x27853f8: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27853fd: mov    rdi,r13
    0x2785400: mov    esi,ebx
    0x2785402: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2785407: mov    rdi,r13
    0x278540a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278540f: add    rbp,0x1
    0x2785413: mov    rdi,r15
    0x2785416: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x278541b: mov    eax,eax
    0x278541d: cmp    rbp,rax
    0x2785420: jb     27853e3
    0x2785422: lea    rdi,[rsp+0xd0]
    0x278542a: lea    rsi,[rsp+0x30]
    0x278542f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2785434: lea    rdx,[rip+0x787852]        # 2f0cc8d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x1fd>
    0x278543b: lea    rdi,[rsp+0x1e8]
    0x2785443: lea    rsi,[rsp+0x8]
    0x2785448: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278544d: lea    rdi,[rsp+0x1e8]
    0x2785455: lea    rsi,[rsp+0xd0]
    0x278545d: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2785462: lea    rdi,[rsp+0x1e8]
    0x278546a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278546f: lea    rdi,[rsp+0xd0]
    0x2785477: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278547c: lea    rdi,[rsp+0x610]
    0x2785484: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2785489: lea    rdi,[rsp+0x50]
    0x278548e: xor    ecx,ecx
    0x2785490: mov    rsi,QWORD PTR [rsp+0x28]
    0x2785495: mov    edx,eax
    0x2785497: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x278549c: lea    r14,[rsp+0x6a8]
    0x27854a4: mov    rdi,r14
    0x27854a7: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27854ac: test   eax,eax
    0x27854ae: je     27854fe
    0x27854b0: xor    ebp,ebp
    0x27854b2: lea    r12,[rsp+0x6c8]
    0x27854ba: lea    r15,[rsp+0x50]
    0x27854bf: mov    rdi,r14
    0x27854c2: mov    rsi,rbp
    0x27854c5: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27854ca: mov    ebx,DWORD PTR [rax]
    0x27854cc: mov    rdi,r12
    0x27854cf: mov    rsi,r15
    0x27854d2: mov    edx,ebp
    0x27854d4: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x27854d9: mov    rdi,r12
    0x27854dc: mov    esi,ebx
    0x27854de: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27854e3: mov    rdi,r12
    0x27854e6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27854eb: add    rbp,0x1
    0x27854ef: mov    rdi,r14
    0x27854f2: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27854f7: mov    eax,eax
    0x27854f9: cmp    rbp,rax
    0x27854fc: jb     27854bf
    0x27854fe: lea    rdi,[rsp+0xc0]
    0x2785506: lea    rsi,[rsp+0x50]
    0x278550b: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2785510: lea    rdx,[rip+0x787783]        # 2f0cc9a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x20a>
    0x2785517: lea    rdi,[rsp+0x1d0]
    0x278551f: lea    rsi,[rsp+0x8]
    0x2785524: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2785529: lea    rdi,[rsp+0x1d0]
    0x2785531: lea    rsi,[rsp+0xc0]
    0x2785539: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x278553e: lea    rdi,[rsp+0x1d0]
    0x2785546: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278554b: lea    rdi,[rsp+0xc0]
    0x2785553: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785558: mov    bl,BYTE PTR [rsp+0x6c0]
    0x278555f: lea    rdx,[rip+0x787740]        # 2f0cca6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x216>
    0x2785566: lea    rdi,[rsp+0x1b8]
    0x278556e: lea    rsi,[rsp+0x8]
    0x2785573: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2785578: movzx  esi,bl
    0x278557b: lea    rdi,[rsp+0x1b8]
    0x2785583: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x2785588: lea    rdi,[rsp+0x1b8]
    0x2785590: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785595: mov    ebx,DWORD PTR [rsp+0x6c4]
    0x278559c: lea    rdx,[rip+0x784c5a]        # 2f0a1fd <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0xed>
    0x27855a3: lea    rdi,[rsp+0x1a0]
    0x27855ab: lea    rsi,[rsp+0x8]
    0x27855b0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27855b5: lea    rdi,[rsp+0x1a0]
    0x27855bd: mov    esi,ebx
    0x27855bf: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27855c4: lea    rdi,[rsp+0x1a0]
    0x27855cc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27855d1: lea    rdi,[rsp+0x8]
    0x27855d6: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27855db: lea    rdi,[rsp+0x50]
    0x27855e0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27855e5: lea    rdi,[rsp+0x30]
    0x27855ea: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27855ef: lea    rdi,[rsp+0x18]
    0x27855f4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27855f9: lea    rdi,[rsp+0x60]
    0x27855fe: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785603: lea    rdi,[rsp+0x70]
    0x2785608: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278560d: lea    rdi,[rsp+0x80]
    0x2785615: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278561a: lea    rdi,[rsp+0x90]
    0x2785622: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785627: lea    rdi,[rsp+0xa0]
    0x278562f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785634: lea    rdi,[rsp+0xb0]
    0x278563c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785641: lea    rdi,[rsp+0x818]
    0x2785649: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278564e: lea    rdi,[rsp+0x8]
    0x2785653: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785658: lea    rdi,[rsp+0x4f0]
    0x2785660: call   1e16f60 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache()@plt>
    0x2785665: mov    r12d,0x1
    0x278566b: jmp    2784371
    0x2785670: mov    rbx,rax
    0x2785673: lea    rdi,[rsp+0x1a0]
    0x278567b: jmp    2785bbb
    0x2785680: mov    rbx,rax
    0x2785683: lea    rdi,[rsp+0x1b8]
    0x278568b: jmp    2785bbb
    0x2785690: mov    rbx,rax
    0x2785693: lea    rdi,[rsp+0x1d0]
    0x278569b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27856a0: jmp    27856a5
    0x27856a2: mov    rbx,rax
    0x27856a5: lea    rdi,[rsp+0xc0]
    0x27856ad: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27856b2: jmp    2785bc5
    0x27856b7: mov    rbx,rax
    0x27856ba: lea    rdi,[rsp+0x230]
    0x27856c2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27856c7: lea    rdi,[rsp+0x100]
    0x27856cf: jmp    2785c06
    0x27856d4: mov    rbx,rax
    0x27856d7: lea    rdi,[rsp+0x100]
    0x27856df: jmp    2785c06
    0x27856e4: mov    rbx,rax
    0x27856e7: jmp    2785c0b
    0x27856ec: jmp    2785bfe
    0x27856f1: mov    rbx,rax
    0x27856f4: lea    rdi,[rsp+0x1e8]
    0x27856fc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785701: lea    rdi,[rsp+0xd0]
    0x2785709: jmp    2785bca
    0x278570e: mov    rbx,rax
    0x2785711: lea    rdi,[rsp+0xd0]
    0x2785719: jmp    2785bca
    0x278571e: jmp    2785bfe
    0x2785723: mov    rbx,rax
    0x2785726: lea    rdi,[rsp+0x260]
    0x278572e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785733: lea    rdi,[rsp+0x120]
    0x278573b: jmp    2785c06
    0x2785740: mov    rbx,rax
    0x2785743: lea    rdi,[rsp+0x120]
    0x278574b: jmp    2785c06
    0x2785750: mov    rbx,rax
    0x2785753: jmp    2785c0b
    0x2785758: mov    rbx,rax
    0x278575b: jmp    2785c0b
    0x2785760: mov    rbx,rax
    0x2785763: lea    rdi,[rsp+0x200]
    0x278576b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785770: lea    rdi,[rsp+0xe0]
    0x2785778: jmp    2785c06
    0x278577d: mov    rbx,rax
    0x2785780: lea    rdi,[rsp+0xe0]
    0x2785788: jmp    2785c06
    0x278578d: mov    rbx,rax
    0x2785790: jmp    2785c0b
    0x2785795: mov    rbx,rax
    0x2785798: lea    rdi,[rsp+0x218]
    0x27857a0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27857a5: lea    rdi,[rsp+0xf0]
    0x27857ad: jmp    2785c06
    0x27857b2: mov    rbx,rax
    0x27857b5: lea    rdi,[rsp+0xf0]
    0x27857bd: jmp    2785c06
    0x27857c2: mov    rbx,rax
    0x27857c5: jmp    2785c0b
    0x27857ca: jmp    2785c40
    0x27857cf: jmp    2785c40
    0x27857d4: jmp    2785bc2
    0x27857d9: mov    rbx,rax
    0x27857dc: lea    rdi,[rsp+0x248]
    0x27857e4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27857e9: lea    rdi,[rsp+0x110]
    0x27857f1: jmp    2785c06
    0x27857f6: mov    rbx,rax
    0x27857f9: lea    rdi,[rsp+0x110]
    0x2785801: jmp    2785c06
    0x2785806: mov    rbx,rax
    0x2785809: jmp    2785c0b
    0x278580e: jmp    2785c40
    0x2785813: jmp    2785c40
    0x2785818: jmp    2785c40
    0x278581d: mov    rbx,rax
    0x2785820: lea    rdi,[rsp+0x278]
    0x2785828: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278582d: lea    rdi,[rsp+0x130]
    0x2785835: jmp    2785c10
    0x278583a: mov    rbx,rax
    0x278583d: lea    rdi,[rsp+0x130]
    0x2785845: jmp    2785c10
    0x278584a: jmp    2785c40
    0x278584f: jmp    2785c61
    0x2785854: mov    rbx,rax
    0x2785857: lea    rdi,[rsp+0x290]
    0x278585f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785864: lea    rdi,[rsp+0x140]
    0x278586c: jmp    2785c48
    0x2785871: mov    rbx,rax
    0x2785874: lea    rdi,[rsp+0x140]
    0x278587c: jmp    2785c48
    0x2785881: jmp    2785c61
    0x2785886: jmp    2785c82
    0x278588b: mov    rbx,rax
    0x278588e: lea    rdi,[rsp+0x2a8]
    0x2785896: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278589b: lea    rdi,[rsp+0x150]
    0x27858a3: jmp    2785c69
    0x27858a8: mov    rbx,rax
    0x27858ab: lea    rdi,[rsp+0x150]
    0x27858b3: jmp    2785c69
    0x27858b8: jmp    2785c82
    0x27858bd: jmp    2785ca6
    0x27858c2: mov    rbx,rax
    0x27858c5: lea    rdi,[rsp+0x2c0]
    0x27858cd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27858d2: lea    rdi,[rsp+0x160]
    0x27858da: jmp    2785c8d
    0x27858df: mov    rbx,rax
    0x27858e2: lea    rdi,[rsp+0x160]
    0x27858ea: jmp    2785c8d
    0x27858ef: jmp    2785ca6
    0x27858f4: jmp    2785cca
    0x27858f9: mov    rbx,rax
    0x27858fc: lea    rdi,[rsp+0x2d8]
    0x2785904: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785909: lea    rdi,[rsp+0x170]
    0x2785911: jmp    2785cb1
    0x2785916: mov    rbx,rax
    0x2785919: lea    rdi,[rsp+0x170]
    0x2785921: jmp    2785cb1
    0x2785926: jmp    2785cca
    0x278592b: jmp    2785cee
    0x2785930: mov    rbx,rax
    0x2785933: lea    rdi,[rsp+0x2f0]
    0x278593b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785940: lea    rdi,[rsp+0x180]
    0x2785948: jmp    2785cd5
    0x278594d: mov    rbx,rax
    0x2785950: lea    rdi,[rsp+0x180]
    0x2785958: jmp    2785cd5
    0x278595d: jmp    2785cee
    0x2785962: mov    rbx,rax
    0x2785965: lea    rdi,[rsp+0x440]
    0x278596d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785972: jmp    27859cb
    0x2785974: mov    rbx,rax
    0x2785977: jmp    2785d22
    0x278597c: jmp    2785d12
    0x2785981: mov    rbx,rax
    0x2785984: lea    rdi,[rsp+0x308]
    0x278598c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785991: lea    rdi,[rsp+0x190]
    0x2785999: jmp    2785cf9
    0x278599e: mov    rbx,rax
    0x27859a1: lea    rdi,[rsp+0x190]
    0x27859a9: jmp    2785cf9
    0x27859ae: jmp    2785d12
    0x27859b3: mov    rbx,rax
    0x27859b6: lea    rdi,[rsp+0x428]
    0x27859be: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27859c3: jmp    2785d22
    0x27859c8: mov    rbx,rax
    0x27859cb: lea    rdi,[rsp+0x818]
    0x27859d3: call   1e2f960 <Localization::String::~String()@plt>
    0x27859d8: jmp    2785d22
    0x27859dd: mov    rbx,rax
    0x27859e0: jmp    2785d22
    0x27859e5: mov    rbx,rax
    0x27859e8: lea    rdi,[rsp+0x320]
    0x27859f0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27859f5: jmp    2785d22
    0x27859fa: mov    rbx,rax
    0x27859fd: lea    rdi,[rsp+0x338]
    0x2785a05: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a0a: jmp    2785d22
    0x2785a0f: mov    rbx,rax
    0x2785a12: lea    rdi,[rsp+0x350]
    0x2785a1a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a1f: jmp    2785d22
    0x2785a24: mov    rbx,rax
    0x2785a27: lea    rdi,[rsp+0x368]
    0x2785a2f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a34: jmp    2785d22
    0x2785a39: mov    rbx,rax
    0x2785a3c: lea    rdi,[rsp+0x380]
    0x2785a44: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a49: jmp    2785d22
    0x2785a4e: mov    rbx,rax
    0x2785a51: lea    rdi,[rsp+0x398]
    0x2785a59: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a5e: jmp    2785d22
    0x2785a63: mov    rbx,rax
    0x2785a66: lea    rdi,[rsp+0x3b0]
    0x2785a6e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a73: jmp    2785d22
    0x2785a78: mov    rbx,rax
    0x2785a7b: lea    rdi,[rsp+0x3c8]
    0x2785a83: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a88: jmp    2785d22
    0x2785a8d: mov    rbx,rax
    0x2785a90: lea    rdi,[rsp+0x3e0]
    0x2785a98: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785a9d: jmp    2785d22
    0x2785aa2: mov    rbx,rax
    0x2785aa5: lea    rdi,[rsp+0x3f8]
    0x2785aad: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785ab2: jmp    2785d22
    0x2785ab7: mov    rbx,rax
    0x2785aba: lea    rdi,[rsp+0x410]
    0x2785ac2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785ac7: jmp    2785d22
    0x2785acc: mov    rbx,rax
    0x2785acf: lea    rdi,[rsp+0x458]
    0x2785ad7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785adc: jmp    2785d22
    0x2785ae1: mov    rbx,rax
    0x2785ae4: lea    rdi,[rsp+0x470]
    0x2785aec: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785af1: jmp    2785d22
    0x2785af6: mov    rbx,rax
    0x2785af9: lea    rdi,[rsp+0x488]
    0x2785b01: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785b06: jmp    2785d22
    0x2785b0b: jmp    2785d2e
    0x2785b10: mov    rbx,rax
    0x2785b13: jmp    2785d22
    0x2785b18: mov    rbx,rax
    0x2785b1b: lea    rdi,[rsp+0x710]
    0x2785b23: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785b28: lea    rdi,[rsp+0x4a0]
    0x2785b30: jmp    2785bca
    0x2785b35: mov    rbx,rax
    0x2785b38: lea    rdi,[rsp+0x4a0]
    0x2785b40: jmp    2785bca
    0x2785b45: mov    rbx,rax
    0x2785b48: lea    rdi,[rsp+0x4b0]
    0x2785b50: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785b55: jmp    2785c01
    0x2785b5a: mov    rbx,rax
    0x2785b5d: lea    rdi,[rsp+0x728]
    0x2785b65: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785b6a: jmp    2785c01
    0x2785b6f: mov    rbx,rax
    0x2785b72: jmp    2785c0b
    0x2785b77: mov    rbx,rax
    0x2785b7a: lea    rdi,[rsp+0x740]
    0x2785b82: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785b87: lea    rdi,[rsp+0x4c8]
    0x2785b8f: jmp    2785bca
    0x2785b91: mov    rbx,rax
    0x2785b94: lea    rdi,[rsp+0x4c8]
    0x2785b9c: jmp    2785bca
    0x2785b9e: mov    rbx,rax
    0x2785ba1: lea    rdi,[rsp+0x4d8]
    0x2785ba9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785bae: jmp    2785c01
    0x2785bb0: mov    rbx,rax
    0x2785bb3: lea    rdi,[rsp+0x6c8]
    0x2785bbb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785bc0: jmp    2785bc5
    0x2785bc2: mov    rbx,rax
    0x2785bc5: lea    rdi,[rsp+0x50]
    0x2785bca: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785bcf: jmp    2785c01
    0x2785bd1: mov    rbx,rax
    0x2785bd4: lea    rdi,[rsp+0x758]
    0x2785bdc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785be1: jmp    2785c01
    0x2785be3: mov    rbx,rax
    0x2785be6: jmp    2785c0b
    0x2785be8: mov    rbx,rax
    0x2785beb: lea    rdi,[rsp+0x6e0]
    0x2785bf3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785bf8: jmp    2785c01
    0x2785bfa: jmp    2785bfe
    0x2785bfc: jmp    2785bfe
    0x2785bfe: mov    rbx,rax
    0x2785c01: lea    rdi,[rsp+0x30]
    0x2785c06: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785c0b: lea    rdi,[rsp+0x18]
    0x2785c10: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785c15: jmp    2785c43
    0x2785c17: mov    rbx,rax
    0x2785c1a: lea    rdi,[rsp+0x6f8]
    0x2785c22: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785c27: jmp    2785c0b
    0x2785c29: mov    rbx,rax
    0x2785c2c: jmp    2785c0b
    0x2785c2e: mov    rbx,rax
    0x2785c31: lea    rdi,[rsp+0x770]
    0x2785c39: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785c3e: jmp    2785c43
    0x2785c40: mov    rbx,rax
    0x2785c43: lea    rdi,[rsp+0x60]
    0x2785c48: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785c4d: jmp    2785c64
    0x2785c4f: mov    rbx,rax
    0x2785c52: lea    rdi,[rsp+0x788]
    0x2785c5a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785c5f: jmp    2785c64
    0x2785c61: mov    rbx,rax
    0x2785c64: lea    rdi,[rsp+0x70]
    0x2785c69: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785c6e: jmp    2785c85
    0x2785c70: mov    rbx,rax
    0x2785c73: lea    rdi,[rsp+0x7a0]
    0x2785c7b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785c80: jmp    2785c85
    0x2785c82: mov    rbx,rax
    0x2785c85: lea    rdi,[rsp+0x80]
    0x2785c8d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785c92: jmp    2785ca9
    0x2785c94: mov    rbx,rax
    0x2785c97: lea    rdi,[rsp+0x7b8]
    0x2785c9f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785ca4: jmp    2785ca9
    0x2785ca6: mov    rbx,rax
    0x2785ca9: lea    rdi,[rsp+0x90]
    0x2785cb1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785cb6: jmp    2785ccd
    0x2785cb8: mov    rbx,rax
    0x2785cbb: lea    rdi,[rsp+0x7d0]
    0x2785cc3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785cc8: jmp    2785ccd
    0x2785cca: mov    rbx,rax
    0x2785ccd: lea    rdi,[rsp+0xa0]
    0x2785cd5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785cda: jmp    2785cf1
    0x2785cdc: mov    rbx,rax
    0x2785cdf: lea    rdi,[rsp+0x7e8]
    0x2785ce7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785cec: jmp    2785cf1
    0x2785cee: mov    rbx,rax
    0x2785cf1: lea    rdi,[rsp+0xb0]
    0x2785cf9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785cfe: jmp    2785d15
    0x2785d00: mov    rbx,rax
    0x2785d03: lea    rdi,[rsp+0x800]
    0x2785d0b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2785d10: jmp    2785d15
    0x2785d12: mov    rbx,rax
    0x2785d15: lea    rdi,[rsp+0x818]
    0x2785d1d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785d22: lea    rdi,[rsp+0x8]
    0x2785d27: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2785d2c: jmp    2785d31
    0x2785d2e: mov    rbx,rax
    0x2785d31: lea    rdi,[rsp+0x4f0]
    0x2785d39: call   1e16f60 <GameCore::Cache::Emergency::Manager::EmergencyInfoCache::~EmergencyInfoCache()@plt>
    0x2785d3e: mov    rdi,rbx
    0x2785d41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27841a0";
}
#endif // XP2 scaffold
