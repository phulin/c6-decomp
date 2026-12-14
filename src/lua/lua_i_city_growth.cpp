
#if 0 // XP2 scaffold
// GameCore::Lua::ICityGrowth
// XP2 pending 0x2ca52b0
void GameCore::Lua::ICityGrowth::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca52b0: push   rbp
    0x2ca52b1: push   rbx
    0x2ca52b2: push   rax
    0x2ca52b3: mov    ebp,esi
    0x2ca52b5: mov    rbx,rdi
    0x2ca52b8: mov    rsi,QWORD PTR [rip+0xe6a161]        # 3b0f420 <GameCore::Lua::ICityGrowth::lGetTurnsUntilGrowth(lua_State*)+0xe69f00>
    0x2ca52bf: lea    rcx,[rip+0x26632a]        # 2f0b5f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xa0>
    0x2ca52c6: xor    edx,edx
    0x2ca52c8: xor    r8d,r8d
    0x2ca52cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca52d0: lea    rdx,[rip+0x26631a]        # 2f0b5f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xa1>
    0x2ca52d7: mov    rdi,rbx
    0x2ca52da: mov    esi,ebp
    0x2ca52dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca52e1: mov    rsi,QWORD PTR [rip+0xe74d70]        # 3b1a058 <GameCore::Lua::ICityGrowth::lGetFoodSurplus(lua_State*)+0xe74b28>
    0x2ca52e8: lea    rcx,[rip+0x26632f]        # 2f0b61e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xce>
    0x2ca52ef: xor    edx,edx
    0x2ca52f1: xor    r8d,r8d
    0x2ca52f4: mov    rdi,rbx
    0x2ca52f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca52fc: lea    rdx,[rip+0x26631c]        # 2f0b61f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0xcf>
    0x2ca5303: mov    rdi,rbx
    0x2ca5306: mov    esi,ebp
    0x2ca5308: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca530d: mov    rsi,QWORD PTR [rip+0xe783fc]        # 3b1d710 <GameCore::Lua::ICityGrowth::lGetHousing(lua_State*)+0xe781d0>
    0x2ca5314: lea    rcx,[rip+0x266398]        # 2f0b6b3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x163>
    0x2ca531b: xor    edx,edx
    0x2ca531d: xor    r8d,r8d
    0x2ca5320: mov    rdi,rbx
    0x2ca5323: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5328: lea    rdx,[rip+0x266385]        # 2f0b6b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x164>
    0x2ca532f: mov    rdi,rbx
    0x2ca5332: mov    esi,ebp
    0x2ca5334: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5339: mov    rsi,QWORD PTR [rip+0xe65530]        # 3b0a870 <GameCore::Lua::ICityGrowth::lGetHousingFromWater(lua_State*)+0xe65320>
    0x2ca5340: lea    rcx,[rip+0x266378]        # 2f0b6bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x16f>
    0x2ca5347: xor    edx,edx
    0x2ca5349: xor    r8d,r8d
    0x2ca534c: mov    rdi,rbx
    0x2ca534f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5354: lea    rdx,[rip+0x266365]        # 2f0b6c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x170>
    0x2ca535b: mov    rdi,rbx
    0x2ca535e: mov    esi,ebp
    0x2ca5360: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5365: mov    rsi,QWORD PTR [rip+0xe73ce4]        # 3b19050 <GameCore::Lua::ICityGrowth::lGetHousingFromBuildings(lua_State*)+0xe73af0>
    0x2ca536c: lea    rcx,[rip+0x266361]        # 2f0b6d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x184>
    0x2ca5373: xor    edx,edx
    0x2ca5375: xor    r8d,r8d
    0x2ca5378: mov    rdi,rbx
    0x2ca537b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5380: lea    rdx,[rip+0x26634e]        # 2f0b6d5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x185>
    0x2ca5387: mov    rdi,rbx
    0x2ca538a: mov    esi,ebp
    0x2ca538c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5391: mov    rsi,QWORD PTR [rip+0xe70a60]        # 3b15df8 <GameCore::Lua::ICityGrowth::lGetHousingFromImprovements(lua_State*)+0xe70888>
    0x2ca5398: lea    rcx,[rip+0x26634e]        # 2f0b6ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x19d>
    0x2ca539f: xor    edx,edx
    0x2ca53a1: xor    r8d,r8d
    0x2ca53a4: mov    rdi,rbx
    0x2ca53a7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca53ac: lea    rdx,[rip+0x26633b]        # 2f0b6ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x19e>
    0x2ca53b3: mov    rdi,rbx
    0x2ca53b6: mov    esi,ebp
    0x2ca53b8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca53bd: mov    rsi,QWORD PTR [rip+0xe791c4]        # 3b1e588 <GameCore::Lua::ICityGrowth::lGetHousingFromDistricts(lua_State*)+0xe79008>
    0x2ca53c4: lea    rcx,[rip+0x26633e]        # 2f0b709 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1b9>
    0x2ca53cb: xor    edx,edx
    0x2ca53cd: xor    r8d,r8d
    0x2ca53d0: mov    rdi,rbx
    0x2ca53d3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca53d8: lea    rdx,[rip+0x26632b]        # 2f0b70a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1ba>
    0x2ca53df: mov    rdi,rbx
    0x2ca53e2: mov    esi,ebp
    0x2ca53e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca53e9: mov    rsi,QWORD PTR [rip+0xe63410]        # 3b08800 <GameCore::Lua::ICityGrowth::lGetHousingFromCivics(lua_State*)+0xe63270>
    0x2ca53f0: lea    rcx,[rip+0x26632b]        # 2f0b722 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1d2>
    0x2ca53f7: xor    edx,edx
    0x2ca53f9: xor    r8d,r8d
    0x2ca53fc: mov    rdi,rbx
    0x2ca53ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5404: lea    rdx,[rip+0x266318]        # 2f0b723 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x1d3>
    0x2ca540b: mov    rdi,rbx
    0x2ca540e: mov    esi,ebp
    0x2ca5410: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5415: mov    rsi,QWORD PTR [rip+0xe7adcc]        # 3b201e8 <GameCore::Lua::ICityGrowth::lGetAmenities(lua_State*)+0xe7ac48>
    0x2ca541c: lea    rcx,[rip+0x266396]        # 2f0b7b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x269>
    0x2ca5423: xor    edx,edx
    0x2ca5425: xor    r8d,r8d
    0x2ca5428: mov    rdi,rbx
    0x2ca542b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5430: lea    rdx,[rip+0x266383]        # 2f0b7ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x26a>
    0x2ca5437: mov    rdi,rbx
    0x2ca543a: mov    esi,ebp
    0x2ca543c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5441: mov    rsi,QWORD PTR [rip+0xe636d0]        # 3b08b18 <GameCore::Lua::ICityGrowth::lGetAmenitiesFromLuxuries(lua_State*)+0xe63568>
    0x2ca5448: lea    rcx,[rip+0x266378]        # 2f0b7c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x277>
    0x2ca544f: xor    edx,edx
    0x2ca5451: xor    r8d,r8d
    0x2ca5454: mov    rdi,rbx
    0x2ca5457: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca545c: lea    rdx,[rip+0x266365]        # 2f0b7c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x278>
    0x2ca5463: mov    rdi,rbx
    0x2ca5466: mov    esi,ebp
    0x2ca5468: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca546d: mov    rsi,QWORD PTR [rip+0xe727fc]        # 3b17c70 <GameCore::Lua::ICityGrowth::lGetAmenitiesFromEntertainment(lua_State*)+0xe726b0>
    0x2ca5474: lea    rcx,[rip+0x266366]        # 2f0b7e1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x291>
    0x2ca547b: xor    edx,edx
    0x2ca547d: xor    r8d,r8d
    0x2ca5480: mov    rdi,rbx
    0x2ca5483: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5488: lea    rdx,[rip+0x266353]        # 2f0b7e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x292>
    0x2ca548f: mov    rdi,rbx
    0x2ca5492: mov    esi,ebp
    0x2ca5494: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca5499: mov    rsi,QWORD PTR [rip+0xe6cca8]        # 3b12148 <GameCore::Lua::ICityGrowth::lGetAmenitiesFromCivics(lua_State*)+0xe6cb78>
    0x2ca54a0: lea    rcx,[rip+0x266359]        # 2f0b800 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2b0>
    0x2ca54a7: xor    edx,edx
    0x2ca54a9: xor    r8d,r8d
    0x2ca54ac: mov    rdi,rbx
    0x2ca54af: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca54b4: lea    rdx,[rip+0x266346]        # 2f0b801 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x2b1>
    0x2ca54bb: mov    rdi,rbx
    0x2ca54be: mov    esi,ebp
    0x2ca54c0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca54c5: mov    rsi,QWORD PTR [rip+0xe60e6c]        # 3b06338 <GameCore::Lua::ICityGrowth::lGetHappiness(lua_State*)+0xe60d58>
    0x2ca54cc: lea    rcx,[rip+0x266487]        # 2f0b95a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x40a>
    0x2ca54d3: xor    edx,edx
    0x2ca54d5: xor    r8d,r8d
    0x2ca54d8: mov    rdi,rbx
    0x2ca54db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca54e0: lea    rdx,[rip+0x266474]        # 2f0b95b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x40b>
    0x2ca54e7: mov    rdi,rbx
    0x2ca54ea: mov    esi,ebp
    0x2ca54ec: add    rsp,0x8
    0x2ca54f0: pop    rbx
    0x2ca54f1: pop    rbp
    0x2ca54f2: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca52b0";
}
// XP2 pending 0x2ca5500
void GameCore::Lua::ICityGrowth::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca5500: jmp    1f400f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca5500";
}
// XP2 pending 0x2ca5510
const char * GameCore::Lua::ICityGrowth::GetTypeName() {
    /* XP2 assembly
    0x2ca5510: lea    rax,[rip+0x264ae6]        # 2f09ffd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2ed>
    0x2ca5517: ret
    */
    throw "TODO: reconstruct 0x2ca5510";
}
// XP2 pending 0x2ca5520
int32 GameCore::Lua::ICityGrowth::lGetTurnsUntilGrowth(lua_State * L) {
    /* XP2 assembly
    0x2ca5520: mov    rsi,QWORD PTR [rip+0xe74591]        # 3b19ab8 <GameCore::City::Growth::GetTurnsUntilGrowth() const+0x128ee28>
    0x2ca5527: xor    edx,edx
    0x2ca5529: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5520";
}
// XP2 pending 0x2ca5530
int32 GameCore::Lua::ICityGrowth::lGetFoodSurplus(lua_State * L) {
    /* XP2 assembly
    0x2ca5530: mov    rsi,QWORD PTR [rip+0xe7c921]        # 3b21e58 <GameCore::City::Growth::GetFoodSurplus() const+0x12976c8>
    0x2ca5537: xor    edx,edx
    0x2ca5539: jmp    1f9f1f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5530";
}
// XP2 pending 0x2ca5540
int32 GameCore::Lua::ICityGrowth::lGetHousing(lua_State * L) {
    /* XP2 assembly
    0x2ca5540: mov    rsi,QWORD PTR [rip+0xe744e9]        # 3b19a30 <GameCore::City::Growth::GetHousing() const+0x128eac0>
    0x2ca5547: xor    edx,edx
    0x2ca5549: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5540";
}
// XP2 pending 0x2ca5550
int32 GameCore::Lua::ICityGrowth::lGetHousingFromWater(lua_State * L) {
    /* XP2 assembly
    0x2ca5550: mov    rsi,QWORD PTR [rip+0xe6e449]        # 3b139a0 <GameCore::City::Growth::GetHousingFromWater() const+0x1288750>
    0x2ca5557: xor    edx,edx
    0x2ca5559: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5550";
}
// XP2 pending 0x2ca5560
int32 GameCore::Lua::ICityGrowth::lGetHousingFromBuildings(lua_State * L) {
    /* XP2 assembly
    0x2ca5560: mov    rsi,QWORD PTR [rip+0xe6dc49]        # 3b131b0 <GameCore::City::Growth::GetHousingFromBuildings() const+0x1287e70>
    0x2ca5567: xor    edx,edx
    0x2ca5569: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5560";
}
// XP2 pending 0x2ca5570
int32 GameCore::Lua::ICityGrowth::lGetHousingFromImprovements(lua_State * L) {
    /* XP2 assembly
    0x2ca5570: mov    rsi,QWORD PTR [rip+0xe63571]        # 3b08ae8 <GameCore::City::Growth::GetHousingFromImprovements() const+0x127d6f8>
    0x2ca5577: xor    edx,edx
    0x2ca5579: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5570";
}
// XP2 pending 0x2ca5580
int32 GameCore::Lua::ICityGrowth::lGetHousingFromDistricts(lua_State * L) {
    /* XP2 assembly
    0x2ca5580: mov    rsi,QWORD PTR [rip+0xe72f59]        # 3b184e0 <GameCore::City::Growth::GetHousingFromDistricts() const+0x128cf80>
    0x2ca5587: xor    edx,edx
    0x2ca5589: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5580";
}
// XP2 pending 0x2ca5590
int32 GameCore::Lua::ICityGrowth::lGetHousingFromCivics(lua_State * L) {
    /* XP2 assembly
    0x2ca5590: mov    rsi,QWORD PTR [rip+0xe72729]        # 3b17cc0 <GameCore::City::Growth::GetHousingFromCivics() const+0x13fdab0>
    0x2ca5597: xor    edx,edx
    0x2ca5599: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca5590";
}
// XP2 pending 0x2ca55a0
int32 GameCore::Lua::ICityGrowth::lGetAmenities(lua_State * L) {
    /* XP2 assembly
    0x2ca55a0: mov    rsi,QWORD PTR [rip+0xe60789]        # 3b05d30 <GameCore::City::Growth::GetAmenities() const+0x127b1c0>
    0x2ca55a7: xor    edx,edx
    0x2ca55a9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca55a0";
}
// XP2 pending 0x2ca55b0
int32 GameCore::Lua::ICityGrowth::lGetAmenitiesFromLuxuries(lua_State * L) {
    /* XP2 assembly
    0x2ca55b0: mov    rsi,QWORD PTR [rip+0xe6f709]        # 3b14cc0 <GameCore::City::Growth::GetAmenitiesFromLuxuries() const+0x1289470>
    0x2ca55b7: xor    edx,edx
    0x2ca55b9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca55b0";
}
// XP2 pending 0x2ca55c0
int32 GameCore::Lua::ICityGrowth::lGetAmenitiesFromEntertainment(lua_State * L) {
    /* XP2 assembly
    0x2ca55c0: mov    rsi,QWORD PTR [rip+0xe737f9]        # 3b18dc0 <GameCore::City::Growth::GetAmenitiesFromEntertainment() const+0x128d3e0>
    0x2ca55c7: xor    edx,edx
    0x2ca55c9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca55c0";
}
// XP2 pending 0x2ca55d0
int32 GameCore::Lua::ICityGrowth::lGetAmenitiesFromCivics(lua_State * L) {
    /* XP2 assembly
    0x2ca55d0: mov    rsi,QWORD PTR [rip+0xe667b9]        # 3b0bd90 <GameCore::City::Growth::GetAmenitiesFromCivics() const+0x13f1b20>
    0x2ca55d7: xor    edx,edx
    0x2ca55d9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca55d0";
}
// XP2 pending 0x2ca55e0
int32 GameCore::Lua::ICityGrowth::lGetHappiness(lua_State * L) {
    /* XP2 assembly
    0x2ca55e0: mov    rsi,QWORD PTR [rip+0xe73161]        # 3b18748 <GameCore::City::Growth::GetHappiness() const+0x128d758>
    0x2ca55e7: xor    edx,edx
    0x2ca55e9: jmp    1f00380 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<GameCore::HappinessTypes>(lua_State*, GameCore::HappinessTypes (GameCore::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca55e0";
}
#endif // XP2 scaffold
