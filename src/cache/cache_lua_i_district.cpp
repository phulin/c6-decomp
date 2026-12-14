
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IDistrict
// XP2 pending 0x2781d50
GameCore::Cache::Lua::IDistrict::IDistrict() {
    /* XP2 assembly
    0x2781d50: mov    rax,QWORD PTR [rip+0x1397ba9]        # 3b19900 <vtable for GameCore::Cache::Lua::IDistrict+0x631c0>
    0x2781d57: add    rax,0x10
    0x2781d5b: mov    QWORD PTR [rdi],rax
    0x2781d5e: ret
    */
    throw "TODO: reconstruct 0x2781d50";
}
// XP2 pending 0x27815a0
void GameCore::Cache::Lua::IDistrict::Register(lua_State * L) {
    /* XP2 assembly
    0x27815a0: push   r14
    0x27815a2: push   rbx
    0x27815a3: push   rax
    0x27815a4: mov    r14,QWORD PTR [rip+0x138a9cd]        # 3b0bf78 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::ms_pkInitializer-0xf6a98>
    0x27815ab: cmp    QWORD PTR [r14],0x0
    0x27815af: je     27815b9
    0x27815b1: add    rsp,0x8
    0x27815b5: pop    rbx
    0x27815b6: pop    r14
    0x27815b8: ret
    0x27815b9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27815be: lea    rdx,[rip+0x78b2e4]        # 2f0c8a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x59>
    0x27815c5: mov    edi,0x8
    0x27815ca: mov    ecx,0x20
    0x27815cf: mov    r8d,0x33
    0x27815d5: xor    r9d,r9d
    0x27815d8: mov    esi,eax
    0x27815da: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27815df: mov    rbx,rax
    0x27815e2: mov    QWORD PTR [rbx],0x0
    0x27815e9: mov    rdi,rbx
    0x27815ec: call   1faf320 <GameCore::Cache::Lua::IDistrict::IDistrict()@plt>
    0x27815f1: mov    rdi,QWORD PTR [r14]
    0x27815f4: mov    QWORD PTR [r14],rbx
    0x27815f7: test   rdi,rdi
    0x27815fa: je     27815b1
    0x27815fc: add    rsp,0x8
    0x2781600: pop    rbx
    0x2781601: pop    r14
    0x2781603: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27815a0";
}
// XP2 pending 0x2781620
void GameCore::Cache::Lua::IDistrict::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2781620: push   rbp
    0x2781621: push   rbx
    0x2781622: push   rax
    0x2781623: mov    ebp,edx
    0x2781625: mov    rbx,rsi
    0x2781628: mov    rsi,QWORD PTR [rip+0x13899c9]        # 3b0aff8 <GameCore::Cache::Lua::IDistrict::lGetX(lua_State*)+0x1389288>
    0x278162f: lea    rcx,[rip+0x78877b]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2781636: xor    edx,edx
    0x2781638: xor    r8d,r8d
    0x278163b: mov    rdi,rbx
    0x278163e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781643: lea    rdx,[rip+0x788768]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x278164a: mov    rdi,rbx
    0x278164d: mov    esi,ebp
    0x278164f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781654: mov    rsi,QWORD PTR [rip+0x139bb75]        # 3b1d1d0 <GameCore::Cache::Lua::IDistrict::lGetY(lua_State*)+0x139b450>
    0x278165b: lea    rcx,[rip+0x788755]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2781662: xor    edx,edx
    0x2781664: xor    r8d,r8d
    0x2781667: mov    rdi,rbx
    0x278166a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278166f: lea    rdx,[rip+0x788742]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x2781676: mov    rdi,rbx
    0x2781679: mov    esi,ebp
    0x278167b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781680: mov    rsi,QWORD PTR [rip+0x139b201]        # 3b1c888 <GameCore::Cache::Lua::IDistrict::lGetLocation(lua_State*)+0x139ae08>
    0x2781687: lea    rcx,[rip+0x78872f]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x278168e: xor    edx,edx
    0x2781690: xor    r8d,r8d
    0x2781693: mov    rdi,rbx
    0x2781696: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278169b: lea    rdx,[rip+0x78871c]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x27816a2: mov    rdi,rbx
    0x27816a5: mov    esi,ebp
    0x27816a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27816ac: mov    rsi,QWORD PTR [rip+0x13931a5]        # 3b14858 <GameCore::Cache::Lua::IDistrict::lGetID(lua_State*)+0x1392ac8>
    0x27816b3: lea    rcx,[rip+0x788710]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x27816ba: xor    edx,edx
    0x27816bc: xor    r8d,r8d
    0x27816bf: mov    rdi,rbx
    0x27816c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27816c7: lea    rdx,[rip+0x7886fd]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x27816ce: mov    rdi,rbx
    0x27816d1: mov    esi,ebp
    0x27816d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27816d8: mov    rsi,QWORD PTR [rip+0x1385791]        # 3b06e70 <GameCore::Cache::Lua::IDistrict::lIsComplete(lua_State*)+0x13850d0>
    0x27816df: lea    rcx,[rip+0x789c0d]        # 2f0b2f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x133>
    0x27816e6: xor    edx,edx
    0x27816e8: xor    r8d,r8d
    0x27816eb: mov    rdi,rbx
    0x27816ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27816f3: lea    rdx,[rip+0x7af639]        # 2f30d33 <Serialization::CurrentVersion+0x22b>
    0x27816fa: mov    rdi,rbx
    0x27816fd: mov    esi,ebp
    0x27816ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781704: mov    rsi,QWORD PTR [rip+0x13a0085]        # 3b21790 <GameCore::Cache::Lua::IDistrict::lIsPillaged(lua_State*)+0x139f9e0>
    0x278170b: lea    rcx,[rip+0x788e24]        # 2f0a536 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd6>
    0x2781712: xor    edx,edx
    0x2781714: xor    r8d,r8d
    0x2781717: mov    rdi,rbx
    0x278171a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278171f: lea    rdx,[rip+0x788e11]        # 2f0a537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd7>
    0x2781726: mov    rdi,rbx
    0x2781729: mov    esi,ebp
    0x278172b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781730: mov    rsi,QWORD PTR [rip+0x138f409]        # 3b10b40 <GameCore::Cache::Lua::IDistrict::lGetOwner(lua_State*)+0x138ed80>
    0x2781737: lea    rcx,[rip+0x7886a2]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x278173e: xor    edx,edx
    0x2781740: xor    r8d,r8d
    0x2781743: mov    rdi,rbx
    0x2781746: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278174b: lea    rdx,[rip+0x78868f]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2781752: mov    rdi,rbx
    0x2781755: mov    esi,ebp
    0x2781757: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278175c: mov    rsi,QWORD PTR [rip+0x138804d]        # 3b097b0 <GameCore::Cache::Lua::IDistrict::lGetCity(lua_State*)+0x1387cf0>
    0x2781763: lea    rcx,[rip+0x788a29]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x278176a: xor    edx,edx
    0x278176c: xor    r8d,r8d
    0x278176f: mov    rdi,rbx
    0x2781772: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781777: lea    rdx,[rip+0x788a16]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x278177e: mov    rdi,rbx
    0x2781781: mov    esi,ebp
    0x2781783: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781788: mov    rsi,QWORD PTR [rip+0x1390fb1]        # 3b12740 <GameCore::Cache::Lua::IDistrict::lGetType(lua_State*)+0x1390970>
    0x278178f: lea    rcx,[rip+0x78b169]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x2781796: xor    edx,edx
    0x2781798: xor    r8d,r8d
    0x278179b: mov    rdi,rbx
    0x278179e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27817a3: lea    rdx,[rip+0x78b156]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x27817aa: mov    rdi,rbx
    0x27817ad: mov    esi,ebp
    0x27817af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27817b4: mov    rsi,QWORD PTR [rip+0x139bab5]        # 3b1d270 <GameCore::Cache::Lua::IDistrict::lGetDamage(lua_State*)+0x139b490>
    0x27817bb: lea    rcx,[rip+0x78b146]        # 2f0c908 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb8>
    0x27817c2: xor    edx,edx
    0x27817c4: xor    r8d,r8d
    0x27817c7: mov    rdi,rbx
    0x27817ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27817cf: lea    rdx,[rip+0x78b133]        # 2f0c909 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb9>
    0x27817d6: mov    rdi,rbx
    0x27817d9: mov    esi,ebp
    0x27817db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27817e0: mov    rsi,QWORD PTR [rip+0x13927c9]        # 3b13fb0 <GameCore::Cache::Lua::IDistrict::lGetMaxDamage(lua_State*)+0x13921c0>
    0x27817e7: lea    rcx,[rip+0x78b125]        # 2f0c913 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc3>
    0x27817ee: xor    edx,edx
    0x27817f0: xor    r8d,r8d
    0x27817f3: mov    rdi,rbx
    0x27817f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27817fb: lea    rdx,[rip+0x78b112]        # 2f0c914 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc4>
    0x2781802: mov    rdi,rbx
    0x2781805: mov    esi,ebp
    0x2781807: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278180c: mov    rsi,QWORD PTR [rip+0x1394495]        # 3b15ca8 <GameCore::Cache::Lua::IDistrict::lGetBaseDefenseStrength(lua_State*)+0x1393ea8>
    0x2781813: lea    rcx,[rip+0x78b107]        # 2f0c921 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xd1>
    0x278181a: xor    edx,edx
    0x278181c: xor    r8d,r8d
    0x278181f: mov    rdi,rbx
    0x2781822: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781827: lea    rdx,[rip+0x78b0f4]        # 2f0c922 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xd2>
    0x278182e: mov    rdi,rbx
    0x2781831: mov    esi,ebp
    0x2781833: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781838: mov    rsi,QWORD PTR [rip+0x138d2e9]        # 3b0eb28 <GameCore::Cache::Lua::IDistrict::lGetDefenseStrength(lua_State*)+0x138cd18>
    0x278183f: lea    rcx,[rip+0x78b0f3]        # 2f0c939 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xe9>
    0x2781846: xor    edx,edx
    0x2781848: xor    r8d,r8d
    0x278184b: mov    rdi,rbx
    0x278184e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781853: lea    rdx,[rip+0x78b0e0]        # 2f0c93a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xea>
    0x278185a: mov    rdi,rbx
    0x278185d: mov    esi,ebp
    0x278185f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781864: mov    rsi,QWORD PTR [rip+0x13907d5]        # 3b12040 <GameCore::Cache::Lua::IDistrict::lGetAttackStrength(lua_State*)+0x1390220>
    0x278186b: lea    rcx,[rip+0x78b0db]        # 2f0c94d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xfd>
    0x2781872: xor    edx,edx
    0x2781874: xor    r8d,r8d
    0x2781877: mov    rdi,rbx
    0x278187a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278187f: lea    rdx,[rip+0x78b0c8]        # 2f0c94e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xfe>
    0x2781886: mov    rdi,rbx
    0x2781889: mov    esi,ebp
    0x278188b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781890: mov    rsi,QWORD PTR [rip+0x139fc21]        # 3b214b8 <GameCore::Cache::Lua::IDistrict::lCanAttack(lua_State*)+0x139f688>
    0x2781897: lea    rcx,[rip+0x78b0c2]        # 2f0c960 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x110>
    0x278189e: xor    edx,edx
    0x27818a0: xor    r8d,r8d
    0x27818a3: mov    rdi,rbx
    0x27818a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27818ab: lea    rdx,[rip+0x7b32a4]        # 2f34b56 <GameCore::INVALID_ID+0x3e>
    0x27818b2: mov    rdi,rbx
    0x27818b5: mov    esi,ebp
    0x27818b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27818bc: mov    rsi,QWORD PTR [rip+0x138bba5]        # 3b0d468 <GameCore::Cache::Lua::IDistrict::lGetYield(lua_State*)+0x138b628>
    0x27818c3: lea    rcx,[rip+0x788658]        # 2f09f22 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x212>
    0x27818ca: xor    edx,edx
    0x27818cc: xor    r8d,r8d
    0x27818cf: mov    rdi,rbx
    0x27818d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27818d7: lea    rdx,[rip+0x788645]        # 2f09f23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x213>
    0x27818de: mov    rdi,rbx
    0x27818e1: mov    esi,ebp
    0x27818e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27818e8: mov    rsi,QWORD PTR [rip+0x1396729]        # 3b18018 <GameCore::Cache::Lua::IDistrict::lGetAdjacencyYield(lua_State*)+0x13961c8>
    0x27818ef: lea    rcx,[rip+0x78b075]        # 2f0c96b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x11b>
    0x27818f6: xor    edx,edx
    0x27818f8: xor    r8d,r8d
    0x27818fb: mov    rdi,rbx
    0x27818fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781903: lea    rdx,[rip+0x78b062]        # 2f0c96c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x11c>
    0x278190a: mov    rdi,rbx
    0x278190d: mov    esi,ebp
    0x278190f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781914: mov    rsi,QWORD PTR [rip+0x13848e5]        # 3b06200 <GameCore::Cache::Lua::IDistrict::lGetComponentID(lua_State*)+0x13846e0>
    0x278191b: lea    rcx,[rip+0x78866c]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x2781922: xor    edx,edx
    0x2781924: xor    r8d,r8d
    0x2781927: mov    rdi,rbx
    0x278192a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278192f: lea    rdx,[rip+0x788659]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2781936: mov    rdi,rbx
    0x2781939: mov    esi,ebp
    0x278193b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781940: mov    rsi,QWORD PTR [rip+0x1389f51]        # 3b0b898 <GameCore::Cache::Lua::IDistrict::lGetAirUnitCount(lua_State*)+0x1389a38>
    0x2781947: lea    rcx,[rip+0x78b030]        # 2f0c97e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x12e>
    0x278194e: xor    edx,edx
    0x2781950: xor    r8d,r8d
    0x2781953: mov    rdi,rbx
    0x2781956: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278195b: lea    rdx,[rip+0x78b01d]        # 2f0c97f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x12f>
    0x2781962: mov    rdi,rbx
    0x2781965: mov    esi,ebp
    0x2781967: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278196c: mov    rsi,QWORD PTR [rip+0x13916dd]        # 3b13050 <GameCore::Cache::Lua::IDistrict::lGetAirUnits(lua_State*)+0x13914f0>
    0x2781973: lea    rcx,[rip+0x78b015]        # 2f0c98f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x13f>
    0x278197a: xor    edx,edx
    0x278197c: xor    r8d,r8d
    0x278197f: mov    rdi,rbx
    0x2781982: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781987: lea    rdx,[rip+0x78b002]        # 2f0c990 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x140>
    0x278198e: mov    rdi,rbx
    0x2781991: mov    esi,ebp
    0x2781993: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781998: mov    rsi,QWORD PTR [rip+0x1399619]        # 3b1afb8 <GameCore::Cache::Lua::IDistrict::lGetAirSlots(lua_State*)+0x1399148>
    0x278199f: lea    rcx,[rip+0x78aff6]        # 2f0c99c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x14c>
    0x27819a6: xor    edx,edx
    0x27819a8: xor    r8d,r8d
    0x27819ab: mov    rdi,rbx
    0x27819ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27819b3: lea    rdx,[rip+0x78afe3]        # 2f0c99d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x14d>
    0x27819ba: mov    rdi,rbx
    0x27819bd: mov    esi,ebp
    0x27819bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27819c4: mov    rsi,QWORD PTR [rip+0x1387fad]        # 3b09978 <GameCore::Cache::Lua::IDistrict::lGetReligionHealRate(lua_State*)+0x1387c68>
    0x27819cb: lea    rcx,[rip+0x78afd7]        # 2f0c9a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x159>
    0x27819d2: xor    edx,edx
    0x27819d4: xor    r8d,r8d
    0x27819d7: mov    rdi,rbx
    0x27819da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27819df: lea    rdx,[rip+0x78afc4]        # 2f0c9aa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x15a>
    0x27819e6: mov    rdi,rbx
    0x27819e9: mov    esi,ebp
    0x27819eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27819f0: mov    rsi,QWORD PTR [rip+0x1388761]        # 3b0a158 <GameCore::Cache::Lua::IDistrict::lGetExtraRegionalRange(lua_State*)+0x13882d8>
    0x27819f7: lea    rcx,[rip+0x78afc0]        # 2f0c9be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x16e>
    0x27819fe: xor    edx,edx
    0x2781a00: xor    r8d,r8d
    0x2781a03: mov    rdi,rbx
    0x2781a06: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781a0b: lea    rdx,[rip+0x78afad]        # 2f0c9bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x16f>
    0x2781a12: mov    rdi,rbx
    0x2781a15: mov    esi,ebp
    0x2781a17: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781a1c: mov    rsi,QWORD PTR [rip+0x1394e6d]        # 3b16890 <GameCore::Cache::Lua::IDistrict::lGetExtraRegionalEntertainment(lua_State*)+0x1394a00>
    0x2781a23: lea    rcx,[rip+0x78afab]        # 2f0c9d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x185>
    0x2781a2a: xor    edx,edx
    0x2781a2c: xor    r8d,r8d
    0x2781a2f: mov    rdi,rbx
    0x2781a32: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781a37: lea    rdx,[rip+0x78af98]        # 2f0c9d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x186>
    0x2781a3e: mov    rdi,rbx
    0x2781a41: mov    esi,ebp
    0x2781a43: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2781a48: mov    rsi,QWORD PTR [rip+0x1386b89]        # 3b085d8 <GameCore::Cache::Lua::IDistrict::lIsUnderSiege(lua_State*)+0x1386738>
    0x2781a4f: lea    rcx,[rip+0x78af9e]        # 2f0c9f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x1a4>
    0x2781a56: xor    edx,edx
    0x2781a58: xor    r8d,r8d
    0x2781a5b: mov    rdi,rbx
    0x2781a5e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2781a63: lea    rdx,[rip+0x78af8b]        # 2f0c9f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x1a5>
    0x2781a6a: mov    rdi,rbx
    0x2781a6d: mov    esi,ebp
    0x2781a6f: add    rsp,0x8
    0x2781a73: pop    rbx
    0x2781a74: pop    rbp
    0x2781a75: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2781620";
}
// XP2 pending 0x2781610
void GameCore::Cache::Lua::IDistrict::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2781610: jmp    1e5c500 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2781610";
}
// XP2 pending 0x277abd0
const char * GameCore::Cache::Lua::IDistrict::GetTypeName() {
    /* XP2 assembly
    0x277abd0: lea    rax,[rip+0x790749]        # 2f0b320 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x160>
    0x277abd7: ret
    */
    throw "TODO: reconstruct 0x277abd0";
}
// XP2 pending 0x2781d70
int32 GameCore::Cache::Lua::IDistrict::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2781d70: mov    rsi,QWORD PTR [rip+0x138c431]        # 3b0e1a8 <GameCore::Cache::District::Instance::GetX() const+0x138c1b8>
    0x2781d77: xor    edx,edx
    0x2781d79: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781d70";
}
// XP2 pending 0x2781d80
int32 GameCore::Cache::Lua::IDistrict::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2781d80: mov    rsi,QWORD PTR [rip+0x139b761]        # 3b1d4e8 <GameCore::Cache::District::Instance::GetY() const+0x139b4e8>
    0x2781d87: xor    edx,edx
    0x2781d89: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781d80";
}
// XP2 pending 0x2781a80
int32 GameCore::Cache::Lua::IDistrict::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2781a80: push   r14
    0x2781a82: push   rbx
    0x2781a83: push   rax
    0x2781a84: mov    rbx,rdi
    0x2781a87: mov    esi,0x1
    0x2781a8c: mov    edx,0x1
    0x2781a91: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781a96: mov    r14,rsp
    0x2781a99: mov    rdi,r14
    0x2781a9c: mov    rsi,rax
    0x2781a9f: call   1eadfa0 <GameCore::Cache::District::Instance::GetLocation() const@plt>
    0x2781aa4: mov    rdi,rbx
    0x2781aa7: mov    rsi,r14
    0x2781aaa: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2781aaf: mov    eax,0x1
    0x2781ab4: add    rsp,0x8
    0x2781ab8: pop    rbx
    0x2781ab9: pop    r14
    0x2781abb: ret
    */
    throw "TODO: reconstruct 0x2781a80";
}
// XP2 pending 0x2781d90
int32 GameCore::Cache::Lua::IDistrict::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2781d90: mov    rsi,QWORD PTR [rip+0x1387971]        # 3b09708 <GameCore::Cache::District::Instance::GetID() const+0x13ee3a8>
    0x2781d97: xor    edx,edx
    0x2781d99: jmp    1f45220 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781d90";
}
// XP2 pending 0x2781dc0
int32 GameCore::Cache::Lua::IDistrict::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2781dc0: mov    rsi,QWORD PTR [rip+0x138a659]        # 3b0c420 <GameCore::Cache::District::Instance::GetOwner() const+0x13e4110>
    0x2781dc7: xor    edx,edx
    0x2781dc9: jmp    1f49e10 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781dc0";
}
// XP2 pending 0x2781da0
int32 GameCore::Cache::Lua::IDistrict::lIsComplete(lua_State * L) {
    /* XP2 assembly
    0x2781da0: mov    rsi,QWORD PTR [rip+0x1384569]        # 3b06310 <GameCore::Cache::District::Instance::IsComplete() const+0x13f0640>
    0x2781da7: xor    edx,edx
    0x2781da9: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781da0";
}
// XP2 pending 0x2781db0
int32 GameCore::Cache::Lua::IDistrict::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2781db0: mov    rsi,QWORD PTR [rip+0x1398e91]        # 3b1ac48 <GameCore::Cache::District::Instance::IsPillaged() const+0x1404f68>
    0x2781db7: xor    edx,edx
    0x2781db9: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781db0";
}
// XP2 pending 0x2781ac0
int32 GameCore::Cache::Lua::IDistrict::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2781ac0: push   rbp
    0x2781ac1: push   r14
    0x2781ac3: push   rbx
    0x2781ac4: sub    rsp,0x10
    0x2781ac8: mov    rbx,rdi
    0x2781acb: mov    ebp,0x1
    0x2781ad0: mov    esi,0x1
    0x2781ad5: mov    edx,0x1
    0x2781ada: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781adf: test   rax,rax
    0x2781ae2: je     2781b09
    0x2781ae4: lea    r14,[rsp+0x8]
    0x2781ae9: mov    rdi,r14
    0x2781aec: mov    rsi,rax
    0x2781aef: call   1e789a0 <GameCore::Cache::District::Instance::GetCityID() const@plt>
    0x2781af4: mov    rdi,r14
    0x2781af7: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2781afc: mov    rdi,rbx
    0x2781aff: mov    rsi,rax
    0x2781b02: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2781b07: jmp    2781b0b
    0x2781b09: xor    ebp,ebp
    0x2781b0b: mov    eax,ebp
    0x2781b0d: add    rsp,0x10
    0x2781b11: pop    rbx
    0x2781b12: pop    r14
    0x2781b14: pop    rbp
    0x2781b15: ret
    */
    throw "TODO: reconstruct 0x2781ac0";
}
// XP2 pending 0x2781b20
int32 GameCore::Cache::Lua::IDistrict::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2781b20: push   r14
    0x2781b22: push   rbx
    0x2781b23: push   rax
    0x2781b24: mov    rbx,rdi
    0x2781b27: mov    esi,0x1
    0x2781b2c: mov    edx,0x1
    0x2781b31: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781b36: mov    r14,rsp
    0x2781b39: mov    rdi,r14
    0x2781b3c: mov    rsi,rax
    0x2781b3f: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2781b44: mov    rdi,rbx
    0x2781b47: mov    rsi,r14
    0x2781b4a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2781b4f: mov    eax,0x1
    0x2781b54: add    rsp,0x8
    0x2781b58: pop    rbx
    0x2781b59: pop    r14
    0x2781b5b: ret
    */
    throw "TODO: reconstruct 0x2781b20";
}
// XP2 pending 0x2781dd0
int32 GameCore::Cache::Lua::IDistrict::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2781dd0: mov    rsi,QWORD PTR [rip+0x1385fa1]        # 3b07d78 <GameCore::Cache::District::Instance::GetType() const+0x13f20b8>
    0x2781dd7: xor    edx,edx
    0x2781dd9: jmp    1f83290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<GameCore::DistrictTypes>(lua_State*, GameCore::DistrictTypes (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781dd0";
}
// XP2 pending 0x2781de0
int32 GameCore::Cache::Lua::IDistrict::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x2781de0: mov    rsi,QWORD PTR [rip+0x13909d1]        # 3b127b8 <GameCore::Cache::District::Instance::GetDamage(GameCore::DefenseTypes) const+0x13ea498>
    0x2781de7: xor    edx,edx
    0x2781de9: jmp    1f1dc40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::Cache::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2781de0";
}
// XP2 pending 0x2781df0
int32 GameCore::Cache::Lua::IDistrict::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x2781df0: mov    rsi,QWORD PTR [rip+0x13961a9]        # 3b17fa0 <GameCore::Cache::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const+0x13efc60>
    0x2781df7: xor    edx,edx
    0x2781df9: jmp    1f1dc40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::Cache::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2781df0";
}
// XP2 pending 0x2781e00
int32 GameCore::Cache::Lua::IDistrict::lGetBaseDefenseStrength(lua_State * L) {
    /* XP2 assembly
    0x2781e00: mov    rsi,QWORD PTR [rip+0x139bd41]        # 3b1db48 <GameCore::Cache::District::Instance::GetBaseDefenseStrength() const+0x13f57c8>
    0x2781e07: xor    edx,edx
    0x2781e09: jmp    1f6aae0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e00";
}
// XP2 pending 0x2781e10
int32 GameCore::Cache::Lua::IDistrict::lGetDefenseStrength(lua_State * L) {
    /* XP2 assembly
    0x2781e10: mov    rsi,QWORD PTR [rip+0x1386521]        # 3b08338 <GameCore::Cache::District::Instance::GetDefenseStrength() const+0x13dff68>
    0x2781e17: xor    edx,edx
    0x2781e19: jmp    1f6aae0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e10";
}
// XP2 pending 0x2781e20
int32 GameCore::Cache::Lua::IDistrict::lGetAttackStrength(lua_State * L) {
    /* XP2 assembly
    0x2781e20: mov    rsi,QWORD PTR [rip+0x13997f9]        # 3b1b620 <GameCore::Cache::District::Instance::GetAttackStrength() const+0x13f3200>
    0x2781e27: xor    edx,edx
    0x2781e29: jmp    1f6aae0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e20";
}
// XP2 pending 0x2781e30
int32 GameCore::Cache::Lua::IDistrict::lCanAttack(lua_State * L) {
    /* XP2 assembly
    0x2781e30: mov    rsi,QWORD PTR [rip+0x139aea9]        # 3b1cce0 <GameCore::Cache::District::Instance::CanAttack() const+0x13f4870>
    0x2781e37: xor    edx,edx
    0x2781e39: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e30";
}
// XP2 pending 0x2781e40
int32 GameCore::Cache::Lua::IDistrict::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2781e40: mov    rsi,QWORD PTR [rip+0x1392ad9]        # 3b14920 <GameCore::Cache::District::Instance::GetYield(GameCore::YieldTypes) const+0x13ec470>
    0x2781e47: xor    edx,edx
    0x2781e49: jmp    1f55750 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2781e40";
}
// XP2 pending 0x2781e50
int32 GameCore::Cache::Lua::IDistrict::lGetAdjacencyYield(lua_State * L) {
    /* XP2 assembly
    0x2781e50: mov    rsi,QWORD PTR [rip+0x1389c49]        # 3b0baa0 <GameCore::Cache::District::Instance::GetAdjacencyYield(GameCore::YieldTypes) const+0x13e3590>
    0x2781e57: xor    edx,edx
    0x2781e59: jmp    1f55750 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::District::Instance::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2781e50";
}
// XP2 pending 0x2781e60
int32 GameCore::Cache::Lua::IDistrict::lGetAirUnitCount(lua_State * L) {
    /* XP2 assembly
    0x2781e60: mov    rsi,QWORD PTR [rip+0x139bb41]        # 3b1d9a8 <GameCore::Cache::District::Instance::GetAirUnitCount() const+0x13f5398>
    0x2781e67: xor    edx,edx
    0x2781e69: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e60";
}
// XP2 pending 0x2781b60
int32 GameCore::Cache::Lua::IDistrict::lGetAirUnits(lua_State * L) {
    /* XP2 assembly
    0x2781b60: push   rbp
    0x2781b61: push   r15
    0x2781b63: push   r14
    0x2781b65: push   r13
    0x2781b67: push   r12
    0x2781b69: push   rbx
    0x2781b6a: sub    rsp,0x38
    0x2781b6e: mov    r14,rdi
    0x2781b71: lea    rdi,[rsp+0x20]
    0x2781b76: call   1f33080 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2781b7b: mov    rdi,rsp
    0x2781b7e: call   1e7a1d0 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2781b83: mov    esi,0x1
    0x2781b88: mov    edx,0x1
    0x2781b8d: mov    rdi,r14
    0x2781b90: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781b95: test   rax,rax
    0x2781b98: je     2781c3e
    0x2781b9e: lea    rsi,[rsp+0x20]
    0x2781ba3: mov    rdi,rax
    0x2781ba6: call   1f0aeb0 <GameCore::Cache::District::Instance::GetAirUnits(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2781bab: lea    rbp,[rsp+0x20]
    0x2781bb0: mov    rdi,rbp
    0x2781bb3: call   1f8e450 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2781bb8: mov    rbx,rax
    0x2781bbb: mov    rdi,rbp
    0x2781bbe: call   1fa8980 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781bc3: cmp    rbx,rax
    0x2781bc6: je     2781c3e
    0x2781bc8: mov    r15,rsp
    0x2781bcb: lea    r12,[rsp+0x18]
    0x2781bd0: lea    r13,[rsp+0x20]
    0x2781bd5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2781be0: mov    rdi,rbx
    0x2781be3: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2781be8: test   al,al
    0x2781bea: je     2781c2d
    0x2781bec: mov    rdi,rbx
    0x2781bef: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2781bf4: mov    edi,eax
    0x2781bf6: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2781bfb: mov    rdi,rax
    0x2781bfe: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2781c03: mov    rbp,rax
    0x2781c06: mov    rdi,rbx
    0x2781c09: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2781c0e: mov    rdi,rbp
    0x2781c11: mov    esi,eax
    0x2781c13: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2781c18: test   rax,rax
    0x2781c1b: je     2781c2d
    0x2781c1d: mov    QWORD PTR [rsp+0x18],rax
    0x2781c22: mov    rdi,r15
    0x2781c25: mov    rsi,r12
    0x2781c28: call   1f51920 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Cache::Unit::Instance const*&&)@plt>
    0x2781c2d: add    rbx,0x8
    0x2781c31: mov    rdi,r13
    0x2781c34: call   1fa8980 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781c39: cmp    rbx,rax
    0x2781c3c: jne    2781be0
    0x2781c3e: mov    rdi,rsp
    0x2781c41: call   1ee22e0 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2781c46: xor    esi,esi
    0x2781c48: test   eax,eax
    0x2781c4a: setne  sil
    0x2781c4e: mov    rdi,r14
    0x2781c51: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2781c56: mov    rdi,rsp
    0x2781c59: call   1ee22e0 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2781c5e: xor    edx,edx
    0x2781c60: mov    rdi,r14
    0x2781c63: mov    esi,eax
    0x2781c65: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2781c6a: mov    rbp,rsp
    0x2781c6d: mov    rdi,rbp
    0x2781c70: call   1e52870 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2781c75: mov    rbx,rax
    0x2781c78: mov    rdi,rbp
    0x2781c7b: call   1e3b430 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781c80: cmp    rbx,rax
    0x2781c83: je     2781cbe
    0x2781c85: mov    ebp,0x1
    0x2781c8a: mov    r15,rsp
    0x2781c8d: nop    DWORD PTR [rax]
    0x2781c90: mov    rsi,QWORD PTR [rbx]
    0x2781c93: mov    rdi,r14
    0x2781c96: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x2781c9b: mov    esi,0xfffffffe
    0x2781ca0: mov    rdi,r14
    0x2781ca3: mov    edx,ebp
    0x2781ca5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2781caa: add    ebp,0x1
    0x2781cad: add    rbx,0x8
    0x2781cb1: mov    rdi,r15
    0x2781cb4: call   1e3b430 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2781cb9: cmp    rbx,rax
    0x2781cbc: jne    2781c90
    0x2781cbe: mov    rdi,rsp
    0x2781cc1: call   1e0a780 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781cc6: lea    rdi,[rsp+0x20]
    0x2781ccb: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781cd0: mov    eax,0x2
    0x2781cd5: add    rsp,0x38
    0x2781cd9: pop    rbx
    0x2781cda: pop    r12
    0x2781cdc: pop    r13
    0x2781cde: pop    r14
    0x2781ce0: pop    r15
    0x2781ce2: pop    rbp
    0x2781ce3: ret
    0x2781ce4: mov    rbx,rax
    0x2781ce7: jmp    2781cfc
    0x2781ce9: jmp    2781cf1
    0x2781ceb: jmp    2781cf1
    0x2781ced: jmp    2781cf1
    0x2781cef: jmp    2781cf1
    0x2781cf1: mov    rbx,rax
    0x2781cf4: mov    rdi,rsp
    0x2781cf7: call   1e0a780 <Types::Vector<GameCore::Cache::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781cfc: lea    rdi,[rsp+0x20]
    0x2781d01: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2781d06: mov    rdi,rbx
    0x2781d09: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2781b60";
}
// XP2 pending 0x2781e70
int32 GameCore::Cache::Lua::IDistrict::lGetAirSlots(lua_State * L) {
    /* XP2 assembly
    0x2781e70: mov    rsi,QWORD PTR [rip+0x13971b1]        # 3b19028 <GameCore::Cache::District::Instance::GetAirSlots() const+0x13f0918>
    0x2781e77: xor    edx,edx
    0x2781e79: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e70";
}
// XP2 pending 0x2781d10
int32 GameCore::Cache::Lua::IDistrict::lGetReligionHealRate(lua_State * L) {
    /* XP2 assembly
    0x2781d10: push   rbx
    0x2781d11: mov    rbx,rdi
    0x2781d14: mov    esi,0x1
    0x2781d19: mov    edx,0x1
    0x2781d1e: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781d23: mov    rcx,QWORD PTR [rip+0x138dd4e]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2781d2a: mov    esi,DWORD PTR [rcx]
    0x2781d2c: mov    rdi,rax
    0x2781d2f: call   1e8ead0 <GameCore::Cache::District::Instance::GetYieldIncludingBuildings(GameCore::YieldTypes) const@plt>
    0x2781d34: mov    rdi,rbx
    0x2781d37: mov    esi,eax
    0x2781d39: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2781d3e: mov    eax,0x1
    0x2781d43: pop    rbx
    0x2781d44: ret
    */
    throw "TODO: reconstruct 0x2781d10";
}
// XP2 pending 0x2781e80
int32 GameCore::Cache::Lua::IDistrict::lGetExtraRegionalRange(lua_State * L) {
    /* XP2 assembly
    0x2781e80: mov    rsi,QWORD PTR [rip+0x1385d91]        # 3b07c18 <GameCore::Cache::District::Instance::GetExtraRegionalRange() const+0x1389038>
    0x2781e87: xor    edx,edx
    0x2781e89: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e80";
}
// XP2 pending 0x2781e90
int32 GameCore::Cache::Lua::IDistrict::lGetExtraRegionalEntertainment(lua_State * L) {
    /* XP2 assembly
    0x2781e90: mov    rsi,QWORD PTR [rip+0x139f881]        # 3b21718 <GameCore::Cache::District::Instance::GetExtraRegionalEntertainment() const+0x139f448>
    0x2781e97: xor    edx,edx
    0x2781e99: jmp    1f95600 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781e90";
}
// XP2 pending 0x2781ea0
int32 GameCore::Cache::Lua::IDistrict::lIsUnderSiege(lua_State * L) {
    /* XP2 assembly
    0x2781ea0: mov    rsi,QWORD PTR [rip+0x13971f1]        # 3b19098 <GameCore::Cache::District::Instance::IsUnderSiege() const+0x1396db8>
    0x2781ea7: xor    edx,edx
    0x2781ea9: jmp    1f11200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2781ea0";
}
#endif // XP2 scaffold
