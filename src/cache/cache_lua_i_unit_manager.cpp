
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitManager
// XP2 pending 0x27b3a00
GameCore::Cache::Lua::IUnitManager::IUnitManager() {
    /* XP2 assembly
    0x27b3a00: mov    rax,QWORD PTR [rip+0x135ad61]        # 3b0e768 <vtable for GameCore::Cache::Lua::IUnitManager+0x56cd8>
    0x27b3a07: add    rax,0x10
    0x27b3a0b: mov    QWORD PTR [rdi],rax
    0x27b3a0e: ret
    */
    throw "TODO: reconstruct 0x27b3a00";
}
// XP2 pending 0x27b1210
void GameCore::Cache::Lua::IUnitManager::Register(lua_State * L) {
    /* XP2 assembly
    0x27b1210: push   r15
    0x27b1212: push   r14
    0x27b1214: push   rbx
    0x27b1215: mov    r14,rdi
    0x27b1218: mov    r15,QWORD PTR [rip+0x13606a1]        # 3b118c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::ms_pkInitializer-0xf14a0>
    0x27b121f: cmp    QWORD PTR [r15],0x0
    0x27b1223: jne    27b126d
    0x27b1225: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27b122a: lea    rdx,[rip+0x762f73]        # 2f141a4 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x24>
    0x27b1231: mov    edi,0x8
    0x27b1236: mov    ecx,0x2c
    0x27b123b: mov    r8d,0x33
    0x27b1241: xor    r9d,r9d
    0x27b1244: mov    esi,eax
    0x27b1246: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27b124b: mov    rbx,rax
    0x27b124e: mov    QWORD PTR [rbx],0x0
    0x27b1255: mov    rdi,rbx
    0x27b1258: call   1e9e060 <GameCore::Cache::Lua::IUnitManager::IUnitManager()@plt>
    0x27b125d: mov    rdi,QWORD PTR [r15]
    0x27b1260: mov    QWORD PTR [r15],rbx
    0x27b1263: test   rdi,rdi
    0x27b1266: je     27b126d
    0x27b1268: call   1e79f60 <operator delete(void*)@plt>
    0x27b126d: mov    rdi,r14
    0x27b1270: pop    rbx
    0x27b1271: pop    r14
    0x27b1273: pop    r15
    0x27b1275: jmp    1f9ee10 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27b1210";
}
// XP2 pending 0x27b41b0
const char * GameCore::Cache::Lua::IUnitManager::GetInstanceName() {
    /* XP2 assembly
    0x27b41b0: lea    rax,[rip+0x7d3a49]        # 2f87c00 <GameSummaryRepository_CurrentVersion+0x590>
    0x27b41b7: ret
    */
    throw "TODO: reconstruct 0x27b41b0";
}
// XP2 pending 0x27b1280
GameCore::Cache::Unit::Manager * GameCore::Cache::Lua::IUnitManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27b1280: xor    eax,eax
    0x27b1282: ret
    */
    throw "TODO: reconstruct 0x27b1280";
}
// XP2 pending 0x27b1290
void GameCore::Cache::Lua::IUnitManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27b1290: push   rbx
    0x27b1291: mov    rbx,rsi
    0x27b1294: mov    rsi,QWORD PTR [rip+0x1355425]        # 3b066c0 <GameCore::Cache::Lua::IUnitManager::lCanStartOperation(lua_State*)+0x1355190>
    0x27b129b: lea    rdx,[rip+0x75a824]        # 2f0bac6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xa6>
    0x27b12a2: mov    rdi,rbx
    0x27b12a5: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b12aa: mov    rsi,QWORD PTR [rip+0x135561f]        # 3b068d0 <GameCore::Cache::Lua::IUnitManager::lGetOperationTargets(lua_State*)+0x1355140>
    0x27b12b1: lea    rdx,[rip+0x75a831]        # 2f0bae9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xc9>
    0x27b12b8: mov    rdi,rbx
    0x27b12bb: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b12c0: mov    rsi,QWORD PTR [rip+0x136b141]        # 3b1c408 <GameCore::Cache::Lua::IUnitManager::lRequestOperation(lua_State*)+0x136ab28>
    0x27b12c7: lea    rdx,[rip+0x75a80a]        # 2f0bad8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xb8>
    0x27b12ce: mov    rdi,rbx
    0x27b12d1: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b12d6: mov    rsi,QWORD PTR [rip+0x1366913]        # 3b17bf0 <GameCore::Cache::Lua::IUnitManager::lCanStartCommand(lua_State*)+0x1366270>
    0x27b12dd: lea    rdx,[rip+0x75a819]        # 2f0bafd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xdd>
    0x27b12e4: mov    rdi,rbx
    0x27b12e7: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b12ec: mov    rsi,QWORD PTR [rip+0x1368c85]        # 3b19f78 <GameCore::Cache::Lua::IUnitManager::lGetCommandResults(lua_State*)+0x1368428>
    0x27b12f3: lea    rdx,[rip+0x762f03]        # 2f141fd <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x7d>
    0x27b12fa: mov    rdi,rbx
    0x27b12fd: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1302: mov    rsi,QWORD PTR [rip+0x1363547]        # 3b14850 <GameCore::Cache::Lua::IUnitManager::lGetCommandTargets(lua_State*)+0x1362b30>
    0x27b1309: lea    rdx,[rip+0x75a80c]        # 2f0bb1c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xfc>
    0x27b1310: mov    rdi,rbx
    0x27b1313: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1318: mov    rsi,QWORD PTR [rip+0x1360741]        # 3b11a60 <GameCore::Cache::Lua::IUnitManager::lGetCommandHelpText(lua_State*)+0x135fc20>
    0x27b131f: lea    rdx,[rip+0x762ee9]        # 2f1420f <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x8f>
    0x27b1326: mov    rdi,rbx
    0x27b1329: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b132e: mov    rsi,QWORD PTR [rip+0x13625b3]        # 3b138e8 <GameCore::Cache::Lua::IUnitManager::lRequestCommand(lua_State*)+0x1361a08>
    0x27b1335: lea    rdx,[rip+0x75a7d1]        # 2f0bb0d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>+0xed>
    0x27b133c: mov    rdi,rbx
    0x27b133f: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1344: mov    rsi,QWORD PTR [rip+0x1362fd5]        # 3b14320 <GameCore::Cache::Lua::IUnitManager::lRequestCommandImmediate(lua_State*)+0x1362390>
    0x27b134b: lea    rdx,[rip+0x762ed0]        # 2f14222 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0xa2>
    0x27b1352: mov    rdi,rbx
    0x27b1355: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b135a: mov    rsi,QWORD PTR [rip+0x13603af]        # 3b11710 <GameCore::Cache::Lua::IUnitManager::lGetAbilitySummaries(lua_State*)+0x135f6d0>
    0x27b1361: lea    rdx,[rip+0x762ed2]        # 2f1423a <typeinfo name for GameCore::Cache::Lua::IUnitManager+0xba>
    0x27b1368: mov    rdi,rbx
    0x27b136b: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1370: mov    rsi,QWORD PTR [rip+0x1366901]        # 3b17c78 <GameCore::Cache::Lua::IUnitManager::lGetTypeName(lua_State*)+0x1365b38>
    0x27b1377: lea    rdx,[rip+0x75b2d9]        # 2f0c657 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x67>
    0x27b137e: mov    rdi,rbx
    0x27b1381: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1386: mov    rsi,QWORD PTR [rip+0x13683b3]        # 3b19740 <GameCore::Cache::Lua::IUnitManager::lGetUnit(lua_State*)+0x1367580>
    0x27b138d: lea    rdx,[rip+0x762919]        # 2f13cad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xad>
    0x27b1394: mov    rdi,rbx
    0x27b1397: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b139c: mov    rsi,QWORD PTR [rip+0x1359525]        # 3b0a8c8 <GameCore::Cache::Lua::IUnitManager::lGetActivityType(lua_State*)+0x1358658>
    0x27b13a3: lea    rdx,[rip+0x762ea4]        # 2f1424e <typeinfo name for GameCore::Cache::Lua::IUnitManager+0xce>
    0x27b13aa: mov    rdi,rbx
    0x27b13ad: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b13b2: mov    rsi,QWORD PTR [rip+0x136e0b7]        # 3b1f470 <GameCore::Cache::Lua::IUnitManager::lGetUnitMaintenance(lua_State*)+0x136d1c0>
    0x27b13b9: lea    rdx,[rip+0x761448]        # 2f12808 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x128>
    0x27b13c0: mov    rdi,rbx
    0x27b13c3: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b13c8: mov    rsi,QWORD PTR [rip+0x135efc9]        # 3b10398 <GameCore::Cache::Lua::IUnitManager::lGetUnitCorpsMaintenance(lua_State*)+0x135e098>
    0x27b13cf: lea    rdx,[rip+0x762e88]        # 2f1425e <typeinfo name for GameCore::Cache::Lua::IUnitManager+0xde>
    0x27b13d6: mov    rdi,rbx
    0x27b13d9: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b13de: mov    rsi,QWORD PTR [rip+0x135fd33]        # 3b11118 <GameCore::Cache::Lua::IUnitManager::lGetUnitArmyMaintenance(lua_State*)+0x135ed78>
    0x27b13e5: lea    rdx,[rip+0x762e8a]        # 2f14276 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0xf6>
    0x27b13ec: mov    rdi,rbx
    0x27b13ef: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b13f4: mov    rsi,QWORD PTR [rip+0x1356ee5]        # 3b082e0 <GameCore::Cache::Lua::IUnitManager::lGetQueuedDestination(lua_State*)+0x1355ea0>
    0x27b13fb: lea    rdx,[rip+0x762e8b]        # 2f1428d <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x10d>
    0x27b1402: mov    rdi,rbx
    0x27b1405: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b140a: mov    rsi,QWORD PTR [rip+0x136a23f]        # 3b1b650 <GameCore::Cache::Lua::IUnitManager::lGetMoveToPath(lua_State*)+0x13691b0>
    0x27b1411: lea    rdx,[rip+0x762e8a]        # 2f142a2 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x122>
    0x27b1418: mov    rdi,rbx
    0x27b141b: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1420: mov    rsi,QWORD PTR [rip+0x1356151]        # 3b07578 <GameCore::Cache::Lua::IUnitManager::lGetMoveToPathEx(lua_State*)+0x1354ea8>
    0x27b1427: lea    rdx,[rip+0x762e82]        # 2f142b0 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x130>
    0x27b142e: mov    rdi,rbx
    0x27b1431: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1436: mov    rsi,QWORD PTR [rip+0x13705b3]        # 3b219f0 <GameCore::Cache::Lua::IUnitManager::lGetReachableZonesOfControl(lua_State*)+0x136ec00>
    0x27b143d: lea    rdx,[rip+0x762e7c]        # 2f142c0 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x140>
    0x27b1444: mov    rdi,rbx
    0x27b1447: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b144c: mov    rsi,QWORD PTR [rip+0x13580fd]        # 3b09550 <GameCore::Cache::Lua::IUnitManager::lGetReachableMovement(lua_State*)+0x1356630>
    0x27b1453: lea    rdx,[rip+0x762e81]        # 2f142db <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x15b>
    0x27b145a: mov    rdi,rbx
    0x27b145d: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1462: mov    rsi,QWORD PTR [rip+0x13572cf]        # 3b08738 <GameCore::Cache::Lua::IUnitManager::lGetReachableTargets(lua_State*)+0x13556d8>
    0x27b1469: lea    rdx,[rip+0x762e80]        # 2f142f0 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x170>
    0x27b1470: mov    rdi,rbx
    0x27b1473: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1478: mov    rsi,QWORD PTR [rip+0x1356ef1]        # 3b08370 <GameCore::Cache::Lua::IUnitManager::lGetResultProbability(lua_State*)+0x1355050>
    0x27b147f: lea    rdx,[rip+0x762e7e]        # 2f14304 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x184>
    0x27b1486: mov    rdi,rbx
    0x27b1489: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b148e: mov    rsi,QWORD PTR [rip+0x136173b]        # 3b12bd0 <GameCore::Cache::Lua::IUnitManager::lGetTimeToComplete(lua_State*)+0x135f6e0>
    0x27b1495: lea    rdx,[rip+0x762e7d]        # 2f14319 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x199>
    0x27b149c: mov    rdi,rbx
    0x27b149f: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b14a4: mov    rsi,QWORD PTR [rip+0x1363f25]        # 3b153d0 <GameCore::Cache::Lua::IUnitManager::lGetOperationConfirmationText(lua_State*)+0x1361e80>
    0x27b14ab: lea    rdx,[rip+0x762e79]        # 2f1432b <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x1ab>
    0x27b14b2: mov    rdi,rbx
    0x27b14b5: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b14ba: mov    rsi,QWORD PTR [rip+0x1356bcf]        # 3b08090 <GameCore::Cache::Lua::IUnitManager::lGetOperationDetailText(lua_State*)+0x1354ab0>
    0x27b14c1: lea    rdx,[rip+0x762e80]        # 2f14348 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x1c8>
    0x27b14c8: mov    rdi,rbx
    0x27b14cb: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b14d0: mov    rsi,QWORD PTR [rip+0x1362389]        # 3b13860 <GameCore::Cache::Lua::IUnitManager::lGetTravelTime(lua_State*)+0x13601b0>
    0x27b14d7: lea    rdx,[rip+0x762e81]        # 2f1435f <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x1df>
    0x27b14de: mov    rdi,rbx
    0x27b14e1: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b14e6: mov    rsi,QWORD PTR [rip+0x136cc0b]        # 3b1e0f8 <GameCore::Cache::Lua::IUnitManager::lGetEstablishInCityTime(lua_State*)+0x136a9e8>
    0x27b14ed: lea    rdx,[rip+0x762e79]        # 2f1436d <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x1ed>
    0x27b14f4: mov    rdi,rbx
    0x27b14f7: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b14fc: mov    rsi,QWORD PTR [rip+0x135fb8d]        # 3b11090 <GameCore::Cache::Lua::IUnitManager::lIsUnit(lua_State*)+0x135d920>
    0x27b1503: lea    rdx,[rip+0x7cf69d]        # 2f80ba7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3e7>
    0x27b150a: mov    rdi,rbx
    0x27b150d: call   1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b1512: mov    rsi,QWORD PTR [rip+0x135bcbf]        # 3b0d1d8 <GameCore::Cache::Lua::IUnitManager::lGetUnitTypeBaseLifespan(lua_State*)+0x1359a28>
    0x27b1519: lea    rdx,[rip+0x762e64]        # 2f14384 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x204>
    0x27b1520: mov    rdi,rbx
    0x27b1523: pop    rbx
    0x27b1524: jmp    1f62470 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b1290";
}
// XP2 pending 0x27b1530
int32 GameCore::Cache::Lua::IUnitManager::lCanStartOperation(lua_State * L) {
    /* XP2 assembly
    0x27b1530: push   rbp
    0x27b1531: push   r15
    0x27b1533: push   r14
    0x27b1535: push   r13
    0x27b1537: push   r12
    0x27b1539: push   rbx
    0x27b153a: sub    rsp,0xb8
    0x27b1541: mov    rbx,rdi
    0x27b1544: mov    ebp,0x1
    0x27b1549: mov    esi,0x1
    0x27b154e: mov    edx,0x1
    0x27b1553: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b1558: mov    r13,rax
    0x27b155b: test   r13,r13
    0x27b155e: je     27b15b5
    0x27b1560: mov    rdi,rbx
    0x27b1563: call   27b37e0 <GameCore::Cache::Lua::GetOperationType(lua_State*, int)>
    0x27b1568: mov    r14d,eax
    0x27b156b: lea    rdi,[rsp+0x60]
    0x27b1570: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1575: mov    rdi,rbx
    0x27b1578: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b157d: mov    ebp,eax
    0x27b157f: cmp    ebp,0x3
    0x27b1582: jl     27b15c1
    0x27b1584: mov    esi,0x3
    0x27b1589: mov    rdi,rbx
    0x27b158c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b1591: test   eax,eax
    0x27b1593: jle    27b161e
    0x27b1599: mov    esi,0x3
    0x27b159e: mov    edx,0x1
    0x27b15a3: mov    rdi,rbx
    0x27b15a6: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b15ab: mov    r15,rax
    0x27b15ae: cmp    ebp,0x4
    0x27b15b1: jl     27b15c4
    0x27b15b3: jmp    27b1626
    0x27b15b5: xor    esi,esi
    0x27b15b7: mov    rdi,rbx
    0x27b15ba: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b15bf: jmp    27b160a
    0x27b15c1: xor    r15d,r15d
    0x27b15c4: xor    r12d,r12d
    0x27b15c7: lea    rdi,[rsp+0x8]
    0x27b15cc: mov    rsi,r13
    0x27b15cf: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b15d4: movzx  r8d,r12b
    0x27b15d8: lea    rdi,[rsp+0x8]
    0x27b15dd: lea    rcx,[rsp+0x60]
    0x27b15e2: xor    r9d,r9d
    0x27b15e5: mov    esi,r14d
    0x27b15e8: mov    rdx,r15
    0x27b15eb: call   1f16e90 <GameCore::Cache::Unit::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::Unit::Operations::Types::TypeHash, GameCore::Cache::Map::Plot::Instance const*, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b15f0: movzx  esi,al
    0x27b15f3: mov    rdi,rbx
    0x27b15f6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b15fb: mov    ebp,0x1
    0x27b1600: lea    rdi,[rsp+0x60]
    0x27b1605: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b160a: mov    eax,ebp
    0x27b160c: add    rsp,0xb8
    0x27b1613: pop    rbx
    0x27b1614: pop    r12
    0x27b1616: pop    r13
    0x27b1618: pop    r14
    0x27b161a: pop    r15
    0x27b161c: pop    rbp
    0x27b161d: ret
    0x27b161e: xor    r15d,r15d
    0x27b1621: cmp    ebp,0x4
    0x27b1624: jl     27b15c4
    0x27b1626: mov    esi,0x4
    0x27b162b: mov    rdi,rbx
    0x27b162e: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27b1633: test   eax,eax
    0x27b1635: je     27b1652
    0x27b1637: mov    esi,0x4
    0x27b163c: mov    rdi,rbx
    0x27b163f: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27b1644: mov    r12d,eax
    0x27b1647: cmp    ebp,0x5
    0x27b164a: jl     27b15c7
    0x27b1650: jmp    27b1681
    0x27b1652: mov    esi,0x4
    0x27b1657: mov    rdi,rbx
    0x27b165a: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27b165f: test   eax,eax
    0x27b1661: je     27b1675
    0x27b1663: lea    rdx,[rsp+0x60]
    0x27b1668: mov    esi,0x4
    0x27b166d: mov    rdi,rbx
    0x27b1670: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1675: xor    r12d,r12d
    0x27b1678: cmp    ebp,0x5
    0x27b167b: jl     27b15c7
    0x27b1681: mov    esi,0x5
    0x27b1686: mov    rdi,rbx
    0x27b1689: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27b168e: test   eax,eax
    0x27b1690: je     27b16ab
    0x27b1692: mov    esi,0x5
    0x27b1697: mov    rdi,rbx
    0x27b169a: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27b169f: movzx  ebp,al
    0x27b16a2: test   ebp,ebp
    0x27b16a4: jne    27b16d7
    0x27b16a6: jmp    27b15c7
    0x27b16ab: mov    esi,0x5
    0x27b16b0: mov    rdi,rbx
    0x27b16b3: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27b16b8: test   eax,eax
    0x27b16ba: je     27b15c7
    0x27b16c0: mov    esi,0x5
    0x27b16c5: mov    rdi,rbx
    0x27b16c8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b16cd: mov    ebp,eax
    0x27b16cf: test   ebp,ebp
    0x27b16d1: je     27b15c7
    0x27b16d7: lea    rdi,[rsp+0x8]
    0x27b16dc: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b16e1: cmp    ebp,0x1
    0x27b16e4: je     27b16f7
    0x27b16e6: lea    rdi,[rsp+0x8]
    0x27b16eb: mov    esi,0x3ba54863
    0x27b16f0: mov    edx,ebp
    0x27b16f2: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x27b16f7: mov    rdi,rsp
    0x27b16fa: mov    rsi,r13
    0x27b16fd: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1702: movzx  r8d,r12b
    0x27b1706: mov    rdi,rsp
    0x27b1709: lea    rcx,[rsp+0x60]
    0x27b170e: lea    r9,[rsp+0x8]
    0x27b1713: mov    esi,r14d
    0x27b1716: mov    rdx,r15
    0x27b1719: call   1f16e90 <GameCore::Cache::Unit::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::Unit::Operations::Types::TypeHash, GameCore::Cache::Map::Plot::Instance const*, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b171e: movzx  esi,al
    0x27b1721: mov    rdi,rbx
    0x27b1724: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1729: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27b172e: mov    rbp,QWORD PTR [rax]
    0x27b1731: lea    rdx,[rsp+0x8]
    0x27b1736: xor    ecx,ecx
    0x27b1738: mov    rdi,rax
    0x27b173b: mov    rsi,rbx
    0x27b173e: call   QWORD PTR [rbp+0xb0]
    0x27b1744: lea    rdi,[rsp+0x8]
    0x27b1749: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b174e: mov    ebp,0x2
    0x27b1753: jmp    27b1600
    0x27b1758: jmp    27b176d
    0x27b175a: jmp    27b175c
    0x27b175c: mov    rbx,rax
    0x27b175f: lea    rdi,[rsp+0x8]
    0x27b1764: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1769: jmp    27b1770
    0x27b176b: jmp    27b176d
    0x27b176d: mov    rbx,rax
    0x27b1770: lea    rdi,[rsp+0x60]
    0x27b1775: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b177a: mov    rdi,rbx
    0x27b177d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1530";
}
// XP2 pending 0x27b18e0
int32 GameCore::Cache::Lua::IUnitManager::lRequestOperation(lua_State * L) {
    /* XP2 assembly
    0x27b18e0: push   rbp
    0x27b18e1: push   r14
    0x27b18e3: push   rbx
    0x27b18e4: sub    rsp,0x60
    0x27b18e8: mov    rbp,rdi
    0x27b18eb: mov    esi,0x1
    0x27b18f0: mov    edx,0x1
    0x27b18f5: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b18fa: mov    rbx,rax
    0x27b18fd: test   rbx,rbx
    0x27b1900: je     27b195b
    0x27b1902: mov    rdi,rbp
    0x27b1905: call   27b37e0 <GameCore::Cache::Lua::GetOperationType(lua_State*, int)>
    0x27b190a: mov    r14d,eax
    0x27b190d: lea    rdi,[rsp+0x8]
    0x27b1912: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1917: mov    rdi,rbp
    0x27b191a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b191f: cmp    eax,0x3
    0x27b1922: jl     27b1936
    0x27b1924: lea    rdx,[rsp+0x8]
    0x27b1929: mov    esi,0x3
    0x27b192e: mov    rdi,rbp
    0x27b1931: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1936: mov    rdi,rsp
    0x27b1939: mov    rsi,rbx
    0x27b193c: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1941: mov    rdi,rsp
    0x27b1944: lea    rdx,[rsp+0x8]
    0x27b1949: mov    esi,r14d
    0x27b194c: call   1fb22d0 <GameCore::Cache::Unit::Manager::RequestOperation(GameCore::Player::ComponentID const&, GameCore::Unit::Operations::Types::TypeHash, Data::TypedVariantMap const&)@plt>
    0x27b1951: lea    rdi,[rsp+0x8]
    0x27b1956: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b195b: xor    eax,eax
    0x27b195d: add    rsp,0x60
    0x27b1961: pop    rbx
    0x27b1962: pop    r14
    0x27b1964: pop    rbp
    0x27b1965: ret
    0x27b1966: jmp    27b1968
    0x27b1968: mov    rbx,rax
    0x27b196b: lea    rdi,[rsp+0x8]
    0x27b1970: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1975: mov    rdi,rbx
    0x27b1978: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b18e0";
}
// XP2 pending 0x27b1790
int32 GameCore::Cache::Lua::IUnitManager::lGetOperationTargets(lua_State * L) {
    /* XP2 assembly
    0x27b1790: push   rbp
    0x27b1791: push   r15
    0x27b1793: push   r14
    0x27b1795: push   r13
    0x27b1797: push   r12
    0x27b1799: push   rbx
    0x27b179a: sub    rsp,0xb8
    0x27b17a1: mov    r12,rdi
    0x27b17a4: mov    esi,0x1
    0x27b17a9: mov    edx,0x1
    0x27b17ae: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b17b3: mov    r13,rax
    0x27b17b6: test   r13,r13
    0x27b17b9: je     27b188f
    0x27b17bf: mov    rdi,r12
    0x27b17c2: call   27b37e0 <GameCore::Cache::Lua::GetOperationType(lua_State*, int)>
    0x27b17c7: mov    r14d,eax
    0x27b17ca: lea    rdi,[rsp+0x60]
    0x27b17cf: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b17d4: mov    rdi,r12
    0x27b17d7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b17dc: cmp    eax,0x3
    0x27b17df: jl     27b1804
    0x27b17e1: mov    esi,0x3
    0x27b17e6: mov    rdi,r12
    0x27b17e9: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27b17ee: test   eax,eax
    0x27b17f0: je     27b1804
    0x27b17f2: lea    rdx,[rsp+0x60]
    0x27b17f7: mov    esi,0x3
    0x27b17fc: mov    rdi,r12
    0x27b17ff: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1804: lea    rdi,[rsp+0x8]
    0x27b1809: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b180e: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b1813: mov    rbx,rax
    0x27b1816: mov    rax,QWORD PTR [rbx]
    0x27b1819: mov    rbp,QWORD PTR [rax+0x78]
    0x27b181d: mov    rdi,rsp
    0x27b1820: mov    rsi,r13
    0x27b1823: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27b1828: mov    rsi,rsp
    0x27b182b: mov    rdi,rbx
    0x27b182e: call   rbp
    0x27b1830: mov    r15,rax
    0x27b1833: mov    rdi,rsp
    0x27b1836: mov    rsi,r13
    0x27b1839: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b183e: mov    rdi,rsp
    0x27b1841: lea    rcx,[rsp+0x60]
    0x27b1846: lea    r9,[rsp+0x8]
    0x27b184b: xor    r8d,r8d
    0x27b184e: mov    esi,r14d
    0x27b1851: mov    rdx,r15
    0x27b1854: call   1f16e90 <GameCore::Cache::Unit::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::Unit::Operations::Types::TypeHash, GameCore::Cache::Map::Plot::Instance const*, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b1859: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27b185e: mov    rbp,QWORD PTR [rax]
    0x27b1861: lea    rdx,[rsp+0x8]
    0x27b1866: xor    ecx,ecx
    0x27b1868: mov    rdi,rax
    0x27b186b: mov    rsi,r12
    0x27b186e: call   QWORD PTR [rbp+0xa8]
    0x27b1874: lea    rdi,[rsp+0x8]
    0x27b1879: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b187e: lea    rdi,[rsp+0x60]
    0x27b1883: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1888: mov    eax,0x1
    0x27b188d: jmp    27b1891
    0x27b188f: xor    eax,eax
    0x27b1891: add    rsp,0xb8
    0x27b1898: pop    rbx
    0x27b1899: pop    r12
    0x27b189b: pop    r13
    0x27b189d: pop    r14
    0x27b189f: pop    r15
    0x27b18a1: pop    rbp
    0x27b18a2: ret
    0x27b18a3: jmp    27b18b3
    0x27b18a5: jmp    27b18b3
    0x27b18a7: mov    rbx,rax
    0x27b18aa: jmp    27b18c0
    0x27b18ac: mov    rbx,rax
    0x27b18af: jmp    27b18c0
    0x27b18b1: jmp    27b18b3
    0x27b18b3: mov    rbx,rax
    0x27b18b6: lea    rdi,[rsp+0x8]
    0x27b18bb: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b18c0: lea    rdi,[rsp+0x60]
    0x27b18c5: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b18ca: mov    rdi,rbx
    0x27b18cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1790";
}
// XP2 pending 0x27b1980
int32 GameCore::Cache::Lua::IUnitManager::lCanStartCommand(lua_State * L) {
    /* XP2 assembly
    0x27b1980: push   rbp
    0x27b1981: push   r15
    0x27b1983: push   r14
    0x27b1985: push   r12
    0x27b1987: push   rbx
    0x27b1988: sub    rsp,0xc0
    0x27b198f: mov    rbx,rdi
    0x27b1992: mov    ebp,0x1
    0x27b1997: mov    esi,0x1
    0x27b199c: mov    edx,0x1
    0x27b19a1: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b19a6: mov    r12,rax
    0x27b19a9: test   r12,r12
    0x27b19ac: je     27b1a02
    0x27b19ae: mov    esi,0x2
    0x27b19b3: mov    rdi,rbx
    0x27b19b6: call   27b3830 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x27b19bb: mov    r14d,eax
    0x27b19be: lea    rdi,[rsp+0x68]
    0x27b19c3: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b19c8: mov    rdi,rbx
    0x27b19cb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b19d0: mov    ebp,eax
    0x27b19d2: cmp    ebp,0x3
    0x27b19d5: jl     27b1a0e
    0x27b19d7: mov    esi,0x3
    0x27b19dc: mov    rdi,rbx
    0x27b19df: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27b19e4: test   eax,eax
    0x27b19e6: je     27b1a63
    0x27b19e8: mov    esi,0x3
    0x27b19ed: mov    rdi,rbx
    0x27b19f0: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27b19f5: mov    r15d,eax
    0x27b19f8: cmp    ebp,0x4
    0x27b19fb: jl     27b1a11
    0x27b19fd: jmp    27b1a8e
    0x27b1a02: xor    esi,esi
    0x27b1a04: mov    rdi,rbx
    0x27b1a07: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1a0c: jmp    27b1a51
    0x27b1a0e: xor    r15d,r15d
    0x27b1a11: lea    rdi,[rsp+0x10]
    0x27b1a16: mov    rsi,r12
    0x27b1a19: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1a1e: movzx  ecx,r15b
    0x27b1a22: lea    rdi,[rsp+0x10]
    0x27b1a27: lea    rdx,[rsp+0x68]
    0x27b1a2c: xor    r8d,r8d
    0x27b1a2f: mov    esi,r14d
    0x27b1a32: call   1eec100 <GameCore::Cache::Unit::Manager::CanStartCommand(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b1a37: movzx  esi,al
    0x27b1a3a: mov    rdi,rbx
    0x27b1a3d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1a42: mov    ebp,0x1
    0x27b1a47: lea    rdi,[rsp+0x68]
    0x27b1a4c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1a51: mov    eax,ebp
    0x27b1a53: add    rsp,0xc0
    0x27b1a5a: pop    rbx
    0x27b1a5b: pop    r12
    0x27b1a5d: pop    r14
    0x27b1a5f: pop    r15
    0x27b1a61: pop    rbp
    0x27b1a62: ret
    0x27b1a63: mov    esi,0x3
    0x27b1a68: mov    rdi,rbx
    0x27b1a6b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27b1a70: test   eax,eax
    0x27b1a72: je     27b1a86
    0x27b1a74: lea    rdx,[rsp+0x68]
    0x27b1a79: mov    esi,0x3
    0x27b1a7e: mov    rdi,rbx
    0x27b1a81: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1a86: xor    r15d,r15d
    0x27b1a89: cmp    ebp,0x4
    0x27b1a8c: jl     27b1a11
    0x27b1a8e: mov    esi,0x4
    0x27b1a93: mov    rdi,rbx
    0x27b1a96: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27b1a9b: test   eax,eax
    0x27b1a9d: je     27b1a11
    0x27b1aa3: mov    esi,0x4
    0x27b1aa8: mov    rdi,rbx
    0x27b1aab: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27b1ab0: test   al,al
    0x27b1ab2: je     27b1a11
    0x27b1ab8: lea    rdi,[rsp+0x10]
    0x27b1abd: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1ac2: lea    rdi,[rsp+0x8]
    0x27b1ac7: mov    rsi,r12
    0x27b1aca: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1acf: movzx  ecx,r15b
    0x27b1ad3: lea    rdi,[rsp+0x8]
    0x27b1ad8: lea    rdx,[rsp+0x68]
    0x27b1add: lea    r8,[rsp+0x10]
    0x27b1ae2: mov    esi,r14d
    0x27b1ae5: call   1eec100 <GameCore::Cache::Unit::Manager::CanStartCommand(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b1aea: movzx  esi,al
    0x27b1aed: mov    rdi,rbx
    0x27b1af0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1af5: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27b1afa: mov    rbp,QWORD PTR [rax]
    0x27b1afd: lea    rdx,[rsp+0x10]
    0x27b1b02: xor    ecx,ecx
    0x27b1b04: mov    rdi,rax
    0x27b1b07: mov    rsi,rbx
    0x27b1b0a: call   QWORD PTR [rbp+0xb0]
    0x27b1b10: lea    rdi,[rsp+0x10]
    0x27b1b15: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1b1a: mov    ebp,0x2
    0x27b1b1f: jmp    27b1a47
    0x27b1b24: jmp    27b1b28
    0x27b1b26: jmp    27b1b39
    0x27b1b28: mov    rbx,rax
    0x27b1b2b: lea    rdi,[rsp+0x10]
    0x27b1b30: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1b35: jmp    27b1b3c
    0x27b1b37: jmp    27b1b39
    0x27b1b39: mov    rbx,rax
    0x27b1b3c: lea    rdi,[rsp+0x68]
    0x27b1b41: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1b46: mov    rdi,rbx
    0x27b1b49: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1980";
}
// XP2 pending 0x27b1b50
int32 GameCore::Cache::Lua::IUnitManager::lGetCommandResults(lua_State * L) {
    /* XP2 assembly
    0x27b1b50: push   rbp
    0x27b1b51: push   r15
    0x27b1b53: push   r14
    0x27b1b55: push   r12
    0x27b1b57: push   rbx
    0x27b1b58: sub    rsp,0xc0
    0x27b1b5f: mov    rbx,rdi
    0x27b1b62: mov    ebp,0x1
    0x27b1b67: mov    esi,0x1
    0x27b1b6c: mov    edx,0x1
    0x27b1b71: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b1b76: mov    r12,rax
    0x27b1b79: test   r12,r12
    0x27b1b7c: je     27b1bd2
    0x27b1b7e: mov    esi,0x2
    0x27b1b83: mov    rdi,rbx
    0x27b1b86: call   27b3830 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x27b1b8b: mov    r14d,eax
    0x27b1b8e: lea    rdi,[rsp+0x68]
    0x27b1b93: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1b98: mov    rdi,rbx
    0x27b1b9b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b1ba0: mov    ebp,eax
    0x27b1ba2: cmp    ebp,0x3
    0x27b1ba5: jl     27b1bde
    0x27b1ba7: mov    esi,0x3
    0x27b1bac: mov    rdi,rbx
    0x27b1baf: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27b1bb4: test   eax,eax
    0x27b1bb6: je     27b1c33
    0x27b1bb8: mov    esi,0x3
    0x27b1bbd: mov    rdi,rbx
    0x27b1bc0: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27b1bc5: mov    r15d,eax
    0x27b1bc8: cmp    ebp,0x4
    0x27b1bcb: jl     27b1be1
    0x27b1bcd: jmp    27b1c5e
    0x27b1bd2: xor    esi,esi
    0x27b1bd4: mov    rdi,rbx
    0x27b1bd7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1bdc: jmp    27b1c21
    0x27b1bde: xor    r15d,r15d
    0x27b1be1: lea    rdi,[rsp+0x10]
    0x27b1be6: mov    rsi,r12
    0x27b1be9: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1bee: movzx  ecx,r15b
    0x27b1bf2: lea    rdi,[rsp+0x10]
    0x27b1bf7: lea    rdx,[rsp+0x68]
    0x27b1bfc: xor    r8d,r8d
    0x27b1bff: mov    esi,r14d
    0x27b1c02: call   1f4d0c0 <GameCore::Cache::Unit::Manager::GetCommandResults(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b1c07: movzx  esi,al
    0x27b1c0a: mov    rdi,rbx
    0x27b1c0d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1c12: mov    ebp,0x1
    0x27b1c17: lea    rdi,[rsp+0x68]
    0x27b1c1c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1c21: mov    eax,ebp
    0x27b1c23: add    rsp,0xc0
    0x27b1c2a: pop    rbx
    0x27b1c2b: pop    r12
    0x27b1c2d: pop    r14
    0x27b1c2f: pop    r15
    0x27b1c31: pop    rbp
    0x27b1c32: ret
    0x27b1c33: mov    esi,0x3
    0x27b1c38: mov    rdi,rbx
    0x27b1c3b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27b1c40: test   eax,eax
    0x27b1c42: je     27b1c56
    0x27b1c44: lea    rdx,[rsp+0x68]
    0x27b1c49: mov    esi,0x3
    0x27b1c4e: mov    rdi,rbx
    0x27b1c51: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1c56: xor    r15d,r15d
    0x27b1c59: cmp    ebp,0x4
    0x27b1c5c: jl     27b1be1
    0x27b1c5e: mov    esi,0x4
    0x27b1c63: mov    rdi,rbx
    0x27b1c66: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27b1c6b: test   eax,eax
    0x27b1c6d: je     27b1be1
    0x27b1c73: mov    esi,0x4
    0x27b1c78: mov    rdi,rbx
    0x27b1c7b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27b1c80: test   al,al
    0x27b1c82: je     27b1be1
    0x27b1c88: lea    rdi,[rsp+0x10]
    0x27b1c8d: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1c92: lea    rdi,[rsp+0x8]
    0x27b1c97: mov    rsi,r12
    0x27b1c9a: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1c9f: movzx  ecx,r15b
    0x27b1ca3: lea    rdi,[rsp+0x8]
    0x27b1ca8: lea    rdx,[rsp+0x68]
    0x27b1cad: lea    r8,[rsp+0x10]
    0x27b1cb2: mov    esi,r14d
    0x27b1cb5: call   1f4d0c0 <GameCore::Cache::Unit::Manager::GetCommandResults(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b1cba: movzx  esi,al
    0x27b1cbd: mov    rdi,rbx
    0x27b1cc0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b1cc5: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27b1cca: mov    rbp,QWORD PTR [rax]
    0x27b1ccd: lea    rdx,[rsp+0x10]
    0x27b1cd2: xor    ecx,ecx
    0x27b1cd4: mov    rdi,rax
    0x27b1cd7: mov    rsi,rbx
    0x27b1cda: call   QWORD PTR [rbp+0xb0]
    0x27b1ce0: lea    rdi,[rsp+0x10]
    0x27b1ce5: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1cea: mov    ebp,0x2
    0x27b1cef: jmp    27b1c17
    0x27b1cf4: jmp    27b1cf8
    0x27b1cf6: jmp    27b1d09
    0x27b1cf8: mov    rbx,rax
    0x27b1cfb: lea    rdi,[rsp+0x10]
    0x27b1d00: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1d05: jmp    27b1d0c
    0x27b1d07: jmp    27b1d09
    0x27b1d09: mov    rbx,rax
    0x27b1d0c: lea    rdi,[rsp+0x68]
    0x27b1d11: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1d16: mov    rdi,rbx
    0x27b1d19: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1b50";
}
// XP2 pending 0x27b1ee0
int32 GameCore::Cache::Lua::IUnitManager::lRequestCommand(lua_State * L) {
    /* XP2 assembly
    0x27b1ee0: push   rbp
    0x27b1ee1: push   r14
    0x27b1ee3: push   rbx
    0x27b1ee4: sub    rsp,0x60
    0x27b1ee8: mov    rbp,rdi
    0x27b1eeb: mov    esi,0x1
    0x27b1ef0: mov    edx,0x1
    0x27b1ef5: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b1efa: mov    rbx,rax
    0x27b1efd: test   rbx,rbx
    0x27b1f00: je     27b1f60
    0x27b1f02: mov    esi,0x2
    0x27b1f07: mov    rdi,rbp
    0x27b1f0a: call   27b3830 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x27b1f0f: mov    r14d,eax
    0x27b1f12: lea    rdi,[rsp+0x8]
    0x27b1f17: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1f1c: mov    rdi,rbp
    0x27b1f1f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b1f24: cmp    eax,0x3
    0x27b1f27: jl     27b1f3b
    0x27b1f29: lea    rdx,[rsp+0x8]
    0x27b1f2e: mov    esi,0x3
    0x27b1f33: mov    rdi,rbp
    0x27b1f36: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1f3b: mov    rdi,rsp
    0x27b1f3e: mov    rsi,rbx
    0x27b1f41: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1f46: mov    rdi,rsp
    0x27b1f49: lea    rdx,[rsp+0x8]
    0x27b1f4e: mov    esi,r14d
    0x27b1f51: call   1f2f870 <GameCore::Cache::Unit::Manager::RequestCommand(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&)@plt>
    0x27b1f56: lea    rdi,[rsp+0x8]
    0x27b1f5b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1f60: xor    eax,eax
    0x27b1f62: add    rsp,0x60
    0x27b1f66: pop    rbx
    0x27b1f67: pop    r14
    0x27b1f69: pop    rbp
    0x27b1f6a: ret
    0x27b1f6b: jmp    27b1f6d
    0x27b1f6d: mov    rbx,rax
    0x27b1f70: lea    rdi,[rsp+0x8]
    0x27b1f75: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1f7a: mov    rdi,rbx
    0x27b1f7d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1ee0";
}
// XP2 pending 0x27b1f90
int32 GameCore::Cache::Lua::IUnitManager::lRequestCommandImmediate(lua_State * L) {
    /* XP2 assembly
    0x27b1f90: push   rbp
    0x27b1f91: push   r14
    0x27b1f93: push   rbx
    0x27b1f94: sub    rsp,0x60
    0x27b1f98: mov    rbp,rdi
    0x27b1f9b: mov    esi,0x1
    0x27b1fa0: mov    edx,0x1
    0x27b1fa5: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b1faa: mov    rbx,rax
    0x27b1fad: test   rbx,rbx
    0x27b1fb0: je     27b2010
    0x27b1fb2: mov    esi,0x2
    0x27b1fb7: mov    rdi,rbp
    0x27b1fba: call   27b3830 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x27b1fbf: mov    r14d,eax
    0x27b1fc2: lea    rdi,[rsp+0x8]
    0x27b1fc7: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1fcc: mov    rdi,rbp
    0x27b1fcf: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b1fd4: cmp    eax,0x3
    0x27b1fd7: jl     27b1feb
    0x27b1fd9: lea    rdx,[rsp+0x8]
    0x27b1fde: mov    esi,0x3
    0x27b1fe3: mov    rdi,rbp
    0x27b1fe6: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1feb: mov    rdi,rsp
    0x27b1fee: mov    rsi,rbx
    0x27b1ff1: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1ff6: mov    rdi,rsp
    0x27b1ff9: lea    rdx,[rsp+0x8]
    0x27b1ffe: mov    esi,r14d
    0x27b2001: call   1fb6110 <GameCore::Cache::Unit::Manager::RequestCommandImmediate(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&)@plt>
    0x27b2006: lea    rdi,[rsp+0x8]
    0x27b200b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b2010: xor    eax,eax
    0x27b2012: add    rsp,0x60
    0x27b2016: pop    rbx
    0x27b2017: pop    r14
    0x27b2019: pop    rbp
    0x27b201a: ret
    0x27b201b: jmp    27b201d
    0x27b201d: mov    rbx,rax
    0x27b2020: lea    rdi,[rsp+0x8]
    0x27b2025: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b202a: mov    rdi,rbx
    0x27b202d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1f90";
}
// XP2 pending 0x27b1d20
int32 GameCore::Cache::Lua::IUnitManager::lGetCommandTargets(lua_State * L) {
    /* XP2 assembly
    0x27b1d20: push   rbp
    0x27b1d21: push   r14
    0x27b1d23: push   rbx
    0x27b1d24: sub    rsp,0xc0
    0x27b1d2b: mov    rbx,rdi
    0x27b1d2e: mov    esi,0x1
    0x27b1d33: mov    edx,0x1
    0x27b1d38: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b1d3d: mov    rbp,rax
    0x27b1d40: test   rbp,rbp
    0x27b1d43: je     27b1df9
    0x27b1d49: mov    esi,0x2
    0x27b1d4e: mov    rdi,rbx
    0x27b1d51: call   27b3830 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x27b1d56: mov    r14d,eax
    0x27b1d59: lea    rdi,[rsp+0x68]
    0x27b1d5e: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1d63: mov    rdi,rbx
    0x27b1d66: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b1d6b: cmp    eax,0x3
    0x27b1d6e: jl     27b1d93
    0x27b1d70: mov    esi,0x3
    0x27b1d75: mov    rdi,rbx
    0x27b1d78: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27b1d7d: test   eax,eax
    0x27b1d7f: je     27b1d93
    0x27b1d81: lea    rdx,[rsp+0x68]
    0x27b1d86: mov    esi,0x3
    0x27b1d8b: mov    rdi,rbx
    0x27b1d8e: call   1f2d2a0 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x27b1d93: lea    rdi,[rsp+0x10]
    0x27b1d98: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27b1d9d: lea    rdi,[rsp+0x8]
    0x27b1da2: mov    rsi,rbp
    0x27b1da5: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b1daa: lea    rdi,[rsp+0x8]
    0x27b1daf: lea    rdx,[rsp+0x68]
    0x27b1db4: lea    r8,[rsp+0x10]
    0x27b1db9: xor    ecx,ecx
    0x27b1dbb: mov    esi,r14d
    0x27b1dbe: call   1eec100 <GameCore::Cache::Unit::Manager::CanStartCommand(GameCore::Player::ComponentID const&, GameCore::Unit::Commands::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x27b1dc3: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27b1dc8: mov    rbp,QWORD PTR [rax]
    0x27b1dcb: lea    rdx,[rsp+0x10]
    0x27b1dd0: xor    ecx,ecx
    0x27b1dd2: mov    rdi,rax
    0x27b1dd5: mov    rsi,rbx
    0x27b1dd8: call   QWORD PTR [rbp+0xa8]
    0x27b1dde: lea    rdi,[rsp+0x10]
    0x27b1de3: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1de8: lea    rdi,[rsp+0x68]
    0x27b1ded: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1df2: mov    eax,0x1
    0x27b1df7: jmp    27b1dfb
    0x27b1df9: xor    eax,eax
    0x27b1dfb: add    rsp,0xc0
    0x27b1e02: pop    rbx
    0x27b1e03: pop    r14
    0x27b1e05: pop    rbp
    0x27b1e06: ret
    0x27b1e07: jmp    27b1e13
    0x27b1e09: mov    rbx,rax
    0x27b1e0c: jmp    27b1e20
    0x27b1e0e: mov    rbx,rax
    0x27b1e11: jmp    27b1e20
    0x27b1e13: mov    rbx,rax
    0x27b1e16: lea    rdi,[rsp+0x10]
    0x27b1e1b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1e20: lea    rdi,[rsp+0x68]
    0x27b1e25: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27b1e2a: mov    rdi,rbx
    0x27b1e2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1d20";
}
// XP2 pending 0x27b1e40
int32 GameCore::Cache::Lua::IUnitManager::lGetCommandHelpText(lua_State * L) {
    /* XP2 assembly
    0x27b1e40: push   rbp
    0x27b1e41: push   r15
    0x27b1e43: push   r14
    0x27b1e45: push   rbx
    0x27b1e46: sub    rsp,0x88
    0x27b1e4d: mov    rbx,rdi
    0x27b1e50: mov    esi,0x1
    0x27b1e55: call   27b3830 <GameCore::Cache::Lua::GetCommandType(lua_State*, int)>
    0x27b1e5a: mov    r14d,eax
    0x27b1e5d: mov    esi,0x2
    0x27b1e62: mov    rdi,rbx
    0x27b1e65: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b1e6a: mov    ebp,eax
    0x27b1e6c: mov    esi,0x3
    0x27b1e71: xor    edx,edx
    0x27b1e73: mov    rdi,rbx
    0x27b1e76: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b1e7b: lea    r15,[rsp+0x8]
    0x27b1e80: mov    rdi,r15
    0x27b1e83: mov    esi,r14d
    0x27b1e86: mov    edx,ebp
    0x27b1e88: mov    rcx,rax
    0x27b1e8b: call   1f1dfb0 <GameCore::Cache::Unit::Manager::GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash, GameCore::PlayerTypes, GameCore::Cache::Unit::Instance*)@plt>
    0x27b1e90: mov    rdi,r15
    0x27b1e93: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b1e98: mov    rdi,rbx
    0x27b1e9b: mov    rsi,rax
    0x27b1e9e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b1ea3: lea    rdi,[rsp+0x8]
    0x27b1ea8: call   1e2f960 <Localization::String::~String()@plt>
    0x27b1ead: mov    eax,0x1
    0x27b1eb2: add    rsp,0x88
    0x27b1eb9: pop    rbx
    0x27b1eba: pop    r14
    0x27b1ebc: pop    r15
    0x27b1ebe: pop    rbp
    0x27b1ebf: ret
    0x27b1ec0: mov    rbx,rax
    0x27b1ec3: lea    rdi,[rsp+0x8]
    0x27b1ec8: call   1e2f960 <Localization::String::~String()@plt>
    0x27b1ecd: mov    rdi,rbx
    0x27b1ed0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b1e40";
}
// XP2 pending 0x27b2040
int32 GameCore::Cache::Lua::IUnitManager::lGetAbilitySummaries(lua_State * L) {
    /* XP2 assembly
    0x27b2040: push   rbp
    0x27b2041: push   r15
    0x27b2043: push   r14
    0x27b2045: push   r12
    0x27b2047: push   rbx
    0x27b2048: sub    rsp,0x20
    0x27b204c: mov    r14,rdi
    0x27b204f: mov    esi,0x1
    0x27b2054: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b2059: mov    ebx,eax
    0x27b205b: lea    rbp,[rsp+0x8]
    0x27b2060: mov    rdi,rbp
    0x27b2063: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b2068: mov    edi,ebx
    0x27b206a: mov    rsi,rbp
    0x27b206d: call   1e4c240 <GameCore::Cache::Unit::Manager::GetUnitAbilitySummaries(GameCore::UnitAbilityTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x27b2072: lea    rdi,[rsp+0x8]
    0x27b2077: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b207c: xor    edx,edx
    0x27b207e: mov    rdi,r14
    0x27b2081: mov    esi,eax
    0x27b2083: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b2088: lea    rbp,[rsp+0x8]
    0x27b208d: mov    rdi,rbp
    0x27b2090: call   1f5c030 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b2095: mov    rbx,rax
    0x27b2098: mov    rdi,rbp
    0x27b209b: call   1f125e0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b20a0: mov    r15,rax
    0x27b20a3: cmp    rbx,r15
    0x27b20a6: je     27b20f1
    0x27b20a8: mov    ebp,0x1
    0x27b20ad: mov    r12,rsp
    0x27b20b0: mov    rdi,r12
    0x27b20b3: mov    rsi,rbx
    0x27b20b6: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27b20bb: mov    rdi,r12
    0x27b20be: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27b20c3: mov    rdi,r14
    0x27b20c6: mov    rsi,rax
    0x27b20c9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b20ce: mov    esi,0xfffffffe
    0x27b20d3: mov    rdi,r14
    0x27b20d6: mov    edx,ebp
    0x27b20d8: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b20dd: add    ebp,0x1
    0x27b20e0: mov    rdi,r12
    0x27b20e3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b20e8: add    rbx,0x8
    0x27b20ec: cmp    r15,rbx
    0x27b20ef: jne    27b20b0
    0x27b20f1: lea    rdi,[rsp+0x8]
    0x27b20f6: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b20fb: mov    eax,0x1
    0x27b2100: add    rsp,0x20
    0x27b2104: pop    rbx
    0x27b2105: pop    r12
    0x27b2107: pop    r14
    0x27b2109: pop    r15
    0x27b210b: pop    rbp
    0x27b210c: ret
    0x27b210d: mov    rbx,rax
    0x27b2110: jmp    27b2122
    0x27b2112: mov    rbx,rax
    0x27b2115: jmp    27b2122
    0x27b2117: mov    rbx,rax
    0x27b211a: mov    rdi,rsp
    0x27b211d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27b2122: lea    rdi,[rsp+0x8]
    0x27b2127: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b212c: mov    rdi,rbx
    0x27b212f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b2040";
}
// XP2 pending 0x27b2140
int32 GameCore::Cache::Lua::IUnitManager::lGetTypeName(lua_State * L) {
    /* XP2 assembly
    0x27b2140: push   rbp
    0x27b2141: push   rbx
    0x27b2142: push   rax
    0x27b2143: mov    rbx,rdi
    0x27b2146: mov    esi,0x1
    0x27b214b: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27b2150: test   eax,eax
    0x27b2152: je     27b2181
    0x27b2154: mov    esi,0x1
    0x27b2159: mov    rdi,rbx
    0x27b215c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b2161: mov    ebp,eax
    0x27b2163: mov    edi,ebp
    0x27b2165: call   1f19e20 <GameCore::Cache::Unit::Manager::GetTypeName(GameCore::UnitTypes)@plt>
    0x27b216a: mov    rdi,rbx
    0x27b216d: mov    rsi,rax
    0x27b2170: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b2175: mov    eax,0x1
    0x27b217a: add    rsp,0x8
    0x27b217e: pop    rbx
    0x27b217f: pop    rbp
    0x27b2180: ret
    0x27b2181: call   1e94240 <GameCore::Cache::Lua::IUnit::GetTypeName()@plt>
    0x27b2186: mov    esi,0x1
    0x27b218b: mov    rdi,rbx
    0x27b218e: mov    rdx,rax
    0x27b2191: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b2196: mov    ebp,0xffffffff
    0x27b219b: test   al,al
    0x27b219d: je     27b2163
    0x27b219f: mov    esi,0x1
    0x27b21a4: mov    edx,0x1
    0x27b21a9: mov    rdi,rbx
    0x27b21ac: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b21b1: test   rax,rax
    0x27b21b4: je     27b2163
    0x27b21b6: mov    rdi,rax
    0x27b21b9: call   1fb8c48 <GameCore::Cache::Unit::Instance::GetUnitType() const@plt>
    0x27b21be: jmp    27b2161
    */
    throw "TODO: reconstruct 0x27b2140";
}
// XP2 pending 0x27b21c0
int32 GameCore::Cache::Lua::IUnitManager::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27b21c0: push   rbp
    0x27b21c1: push   r15
    0x27b21c3: push   r14
    0x27b21c5: push   rbx
    0x27b21c6: push   rax
    0x27b21c7: mov    rbx,rdi
    0x27b21ca: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b21cf: mov    ebp,eax
    0x27b21d1: xor    r14d,r14d
    0x27b21d4: test   ebp,ebp
    0x27b21d6: jle    27b2257
    0x27b21d8: mov    r15,rsp
    0x27b21db: mov    rdi,r15
    0x27b21de: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27b21e3: mov    edx,0x1
    0x27b21e8: mov    rdi,rbx
    0x27b21eb: mov    rsi,r15
    0x27b21ee: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x27b21f3: cmp    ebp,0x2
    0x27b21f6: jne    27b222d
    0x27b21f8: test   al,al
    0x27b21fa: jne    27b222d
    0x27b21fc: mov    esi,0x1
    0x27b2201: mov    rdi,rbx
    0x27b2204: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b2209: mov    rbp,rsp
    0x27b220c: mov    rdi,rbp
    0x27b220f: mov    esi,eax
    0x27b2211: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x27b2216: mov    esi,0x2
    0x27b221b: mov    rdi,rbx
    0x27b221e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b2223: mov    rdi,rbp
    0x27b2226: mov    esi,eax
    0x27b2228: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x27b222d: mov    rdi,rsp
    0x27b2230: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b2235: test   al,al
    0x27b2237: je     27b2257
    0x27b2239: mov    rdi,rsp
    0x27b223c: call   1e35060 <GameCore::Cache::Unit::Manager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x27b2241: test   rax,rax
    0x27b2244: je     27b2257
    0x27b2246: mov    rdi,rbx
    0x27b2249: mov    rsi,rax
    0x27b224c: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b2251: mov    r14d,0x1
    0x27b2257: mov    eax,r14d
    0x27b225a: add    rsp,0x8
    0x27b225e: pop    rbx
    0x27b225f: pop    r14
    0x27b2261: pop    r15
    0x27b2263: pop    rbp
    0x27b2264: ret
    */
    throw "TODO: reconstruct 0x27b21c0";
}
// XP2 pending 0x27b2270
int32 GameCore::Cache::Lua::IUnitManager::lGetActivityType(lua_State * L) {
    /* XP2 assembly
    0x27b2270: push   rbp
    0x27b2271: push   rbx
    0x27b2272: push   rax
    0x27b2273: mov    rbx,rdi
    0x27b2276: mov    ebp,0x1
    0x27b227b: mov    esi,0x1
    0x27b2280: mov    edx,0x1
    0x27b2285: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b228a: test   rax,rax
    0x27b228d: je     27b22a3
    0x27b228f: mov    rdi,rax
    0x27b2292: call   1f26d00 <GameCore::Cache::Unit::Instance::GetActivityType() const@plt>
    0x27b2297: mov    rdi,rbx
    0x27b229a: mov    esi,eax
    0x27b229c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b22a1: jmp    27b22a5
    0x27b22a3: xor    ebp,ebp
    0x27b22a5: mov    eax,ebp
    0x27b22a7: add    rsp,0x8
    0x27b22ab: pop    rbx
    0x27b22ac: pop    rbp
    0x27b22ad: ret
    */
    throw "TODO: reconstruct 0x27b2270";
}
// XP2 pending 0x27b22b0
int32 GameCore::Cache::Lua::IUnitManager::lGetUnitMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27b22b0: push   rbp
    0x27b22b1: push   r14
    0x27b22b3: push   rbx
    0x27b22b4: mov    rbx,rdi
    0x27b22b7: mov    esi,0x1
    0x27b22bc: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27b22c1: mov    ebp,eax
    0x27b22c3: xor    r14d,r14d
    0x27b22c6: cmp    ebp,0xffffffff
    0x27b22c9: je     27b22ea
    0x27b22cb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x27b22d0: mov    rdi,rax
    0x27b22d3: mov    esi,ebp
    0x27b22d5: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x27b22da: test   rax,rax
    0x27b22dd: je     27b22ea
    0x27b22df: mov    rdi,rax
    0x27b22e2: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x27b22e7: mov    r14d,eax
    0x27b22ea: mov    rdi,rbx
    0x27b22ed: mov    esi,r14d
    0x27b22f0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b22f5: mov    eax,0x1
    0x27b22fa: pop    rbx
    0x27b22fb: pop    r14
    0x27b22fd: pop    rbp
    0x27b22fe: ret
    */
    throw "TODO: reconstruct 0x27b22b0";
}
// XP2 pending 0x27b2300
int32 GameCore::Cache::Lua::IUnitManager::lGetUnitCorpsMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27b2300: push   rbp
    0x27b2301: push   r15
    0x27b2303: push   r14
    0x27b2305: push   rbx
    0x27b2306: sub    rsp,0x18
    0x27b230a: mov    r14,rdi
    0x27b230d: mov    esi,0x1
    0x27b2312: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27b2317: mov    ebx,eax
    0x27b2319: xor    ebp,ebp
    0x27b231b: cmp    ebx,0xffffffff
    0x27b231e: je     27b2384
    0x27b2320: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x27b2325: mov    rdi,rax
    0x27b2328: mov    esi,ebx
    0x27b232a: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x27b232f: test   rax,rax
    0x27b2332: je     27b2384
    0x27b2334: mov    rdi,rax
    0x27b2337: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x27b233c: test   eax,eax
    0x27b233e: jle    27b2384
    0x27b2340: lea    r15,[rsp+0x8]
    0x27b2345: mov    rdi,r15
    0x27b2348: mov    esi,eax
    0x27b234a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27b234f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x27b2354: mov    rdi,rax
    0x27b2357: call   1e38dd0 <GameCore::Game::GlobalParameters::UNIT_CORPS_COST_MODIFIER() const@plt>
    0x27b235c: mov    rbp,rsp
    0x27b235f: mov    rdi,rbp
    0x27b2362: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x27b2367: lea    rbx,[rsp+0x10]
    0x27b236c: mov    rdi,rbx
    0x27b236f: mov    rsi,r15
    0x27b2372: mov    rdx,rbp
    0x27b2375: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x27b237a: mov    rdi,rbx
    0x27b237d: call   1e6e580 <FixedPointT<8u>::Round() const@plt>
    0x27b2382: mov    ebp,eax
    0x27b2384: mov    rdi,r14
    0x27b2387: mov    esi,ebp
    0x27b2389: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b238e: mov    eax,0x1
    0x27b2393: add    rsp,0x18
    0x27b2397: pop    rbx
    0x27b2398: pop    r14
    0x27b239a: pop    r15
    0x27b239c: pop    rbp
    0x27b239d: ret
    */
    throw "TODO: reconstruct 0x27b2300";
}
// XP2 pending 0x27b23a0
int32 GameCore::Cache::Lua::IUnitManager::lGetUnitArmyMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27b23a0: push   rbp
    0x27b23a1: push   r15
    0x27b23a3: push   r14
    0x27b23a5: push   rbx
    0x27b23a6: sub    rsp,0x18
    0x27b23aa: mov    r14,rdi
    0x27b23ad: mov    esi,0x1
    0x27b23b2: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27b23b7: mov    ebx,eax
    0x27b23b9: xor    ebp,ebp
    0x27b23bb: cmp    ebx,0xffffffff
    0x27b23be: je     27b2424
    0x27b23c0: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x27b23c5: mov    rdi,rax
    0x27b23c8: mov    esi,ebx
    0x27b23ca: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x27b23cf: test   rax,rax
    0x27b23d2: je     27b2424
    0x27b23d4: mov    rdi,rax
    0x27b23d7: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x27b23dc: test   eax,eax
    0x27b23de: jle    27b2424
    0x27b23e0: lea    r15,[rsp+0x8]
    0x27b23e5: mov    rdi,r15
    0x27b23e8: mov    esi,eax
    0x27b23ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27b23ef: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x27b23f4: mov    rdi,rax
    0x27b23f7: call   1e1b5f0 <GameCore::Game::GlobalParameters::UNIT_ARMY_COST_MODIFIER() const@plt>
    0x27b23fc: mov    rbp,rsp
    0x27b23ff: mov    rdi,rbp
    0x27b2402: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x27b2407: lea    rbx,[rsp+0x10]
    0x27b240c: mov    rdi,rbx
    0x27b240f: mov    rsi,r15
    0x27b2412: mov    rdx,rbp
    0x27b2415: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x27b241a: mov    rdi,rbx
    0x27b241d: call   1e6e580 <FixedPointT<8u>::Round() const@plt>
    0x27b2422: mov    ebp,eax
    0x27b2424: mov    rdi,r14
    0x27b2427: mov    esi,ebp
    0x27b2429: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b242e: mov    eax,0x1
    0x27b2433: add    rsp,0x18
    0x27b2437: pop    rbx
    0x27b2438: pop    r14
    0x27b243a: pop    r15
    0x27b243c: pop    rbp
    0x27b243d: ret
    */
    throw "TODO: reconstruct 0x27b23a0";
}
// XP2 pending 0x27b2440
int32 GameCore::Cache::Lua::IUnitManager::lGetQueuedDestination(lua_State * L) {
    /* XP2 assembly
    0x27b2440: push   r14
    0x27b2442: push   rbx
    0x27b2443: push   rax
    0x27b2444: mov    rbx,rdi
    0x27b2447: mov    esi,0x1
    0x27b244c: mov    edx,0x1
    0x27b2451: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b2456: test   rax,rax
    0x27b2459: je     27b2482
    0x27b245b: mov    r14,rsp
    0x27b245e: mov    rdi,r14
    0x27b2461: mov    rsi,rax
    0x27b2464: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b2469: mov    rdi,r14
    0x27b246c: call   1f45b80 <GameCore::Cache::Unit::Manager::GetQueuedDestination(GameCore::Player::ComponentID const&)@plt>
    0x27b2471: cmp    eax,0xffffffff
    0x27b2474: je     27b2482
    0x27b2476: mov    rdi,rbx
    0x27b2479: mov    esi,eax
    0x27b247b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b2480: jmp    27b248a
    0x27b2482: mov    rdi,rbx
    0x27b2485: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x27b248a: mov    eax,0x1
    0x27b248f: add    rsp,0x8
    0x27b2493: pop    rbx
    0x27b2494: pop    r14
    0x27b2496: ret
    */
    throw "TODO: reconstruct 0x27b2440";
}
// XP2 pending 0x27b24a0
int32 GameCore::Cache::Lua::IUnitManager::lGetMoveToPath(lua_State * L) {
    /* XP2 assembly
    0x27b24a0: push   rbp
    0x27b24a1: push   r15
    0x27b24a3: push   r14
    0x27b24a5: push   r12
    0x27b24a7: push   rbx
    0x27b24a8: sub    rsp,0x450
    0x27b24af: mov    r12,rdi
    0x27b24b2: mov    esi,0x1
    0x27b24b7: mov    edx,0x1
    0x27b24bc: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b24c1: mov    rbp,rax
    0x27b24c4: test   rbp,rbp
    0x27b24c7: je     27b2682
    0x27b24cd: mov    esi,0x2
    0x27b24d2: mov    rdi,r12
    0x27b24d5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b24da: mov    ebx,eax
    0x27b24dc: lea    rdi,[rsp+0x8]
    0x27b24e1: call   1ec24d0 <GameCore::Cache::Unit::MovementNodeArray::MovementNodeArray()@plt>
    0x27b24e6: lea    rdi,[rsp+0x28]
    0x27b24eb: call   1ef60b0 <GameCore::Cache::Unit::MovementObstacles::MovementObstacles()@plt>
    0x27b24f0: lea    rdi,[rsp+0x20]
    0x27b24f5: mov    rsi,rbp
    0x27b24f8: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b24fd: lea    rdi,[rsp+0x20]
    0x27b2502: lea    rdx,[rsp+0x8]
    0x27b2507: lea    rcx,[rsp+0x28]
    0x27b250c: mov    esi,ebx
    0x27b250e: call   1ed8a00 <GameCore::Cache::Unit::Manager::GetMoveToPath(GameCore::Player::ComponentID const&, unsigned int, GameCore::Cache::Unit::MovementNodeArray&, GameCore::Cache::Unit::MovementObstacles&)@plt>
    0x27b2513: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b2518: mov    r15,rax
    0x27b251b: lea    rdi,[rsp+0x8]
    0x27b2520: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b2525: xor    edx,edx
    0x27b2527: mov    rdi,r12
    0x27b252a: mov    esi,eax
    0x27b252c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b2531: lea    rbx,[rsp+0x8]
    0x27b2536: mov    rdi,rbx
    0x27b2539: call   1f0eb40 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b253e: mov    r14,rax
    0x27b2541: mov    rdi,rbx
    0x27b2544: call   1e70cf0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b2549: mov    rbx,rax
    0x27b254c: cmp    rbx,r14
    0x27b254f: jbe    27b2595
    0x27b2551: mov    ebp,0x1
    0x27b2556: cs nop WORD PTR [rax+rax*1+0x0]
    0x27b2560: movsx  esi,WORD PTR [rbx-0x8]
    0x27b2564: movsx  edx,WORD PTR [rbx-0x6]
    0x27b2568: mov    rdi,r15
    0x27b256b: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27b2570: mov    rdi,r12
    0x27b2573: mov    esi,eax
    0x27b2575: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b257a: mov    esi,0xfffffffe
    0x27b257f: mov    rdi,r12
    0x27b2582: mov    edx,ebp
    0x27b2584: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b2589: add    rbx,0xffffffffffffffec
    0x27b258d: add    ebp,0x1
    0x27b2590: cmp    rbx,r14
    0x27b2593: ja     27b2560
    0x27b2595: lea    rdi,[rsp+0x8]
    0x27b259a: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b259f: xor    edx,edx
    0x27b25a1: mov    rdi,r12
    0x27b25a4: mov    esi,eax
    0x27b25a6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b25ab: lea    rdi,[rsp+0x8]
    0x27b25b0: call   1e70cf0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b25b5: mov    rbx,rax
    0x27b25b8: cmp    rbx,r14
    0x27b25bb: jbe    27b25fd
    0x27b25bd: mov    ebp,0x1
    0x27b25c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b25d0: add    rbx,0xffffffffffffffec
    0x27b25d4: mov    rdi,rbx
    0x27b25d7: call   1f4eaf0 <GameCore::Pathfinder::ResultNode::GetTurns() const@plt>
    0x27b25dc: mov    rdi,r12
    0x27b25df: mov    esi,eax
    0x27b25e1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b25e6: mov    esi,0xfffffffe
    0x27b25eb: mov    rdi,r12
    0x27b25ee: mov    edx,ebp
    0x27b25f0: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b25f5: add    ebp,0x1
    0x27b25f8: cmp    rbx,r14
    0x27b25fb: ja     27b25d0
    0x27b25fd: lea    rdi,[rsp+0x28]
    0x27b2602: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2607: xor    edx,edx
    0x27b2609: mov    rdi,r12
    0x27b260c: mov    esi,eax
    0x27b260e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b2613: lea    rdi,[rsp+0x28]
    0x27b2618: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b261d: test   eax,eax
    0x27b261f: jle    27b2667
    0x27b2621: xor    ebx,ebx
    0x27b2623: lea    rbp,[rsp+0x28]
    0x27b2628: nop    DWORD PTR [rax+rax*1+0x0]
    0x27b2630: mov    rdi,rbp
    0x27b2633: mov    rsi,rbx
    0x27b2636: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b263b: mov    esi,DWORD PTR [rax]
    0x27b263d: mov    rdi,r12
    0x27b2640: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b2645: add    rbx,0x1
    0x27b2649: mov    esi,0xfffffffe
    0x27b264e: mov    rdi,r12
    0x27b2651: mov    edx,ebx
    0x27b2653: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b2658: mov    rdi,rbp
    0x27b265b: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2660: cdqe
    0x27b2662: cmp    rbx,rax
    0x27b2665: jl     27b2630
    0x27b2667: lea    rdi,[rsp+0x28]
    0x27b266c: call   1eec5a0 <GameCore::Cache::Unit::MovementObstacles::~MovementObstacles()@plt>
    0x27b2671: lea    rdi,[rsp+0x8]
    0x27b2676: call   1ef6e40 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b267b: mov    eax,0x3
    0x27b2680: jmp    27b2684
    0x27b2682: xor    eax,eax
    0x27b2684: add    rsp,0x450
    0x27b268b: pop    rbx
    0x27b268c: pop    r12
    0x27b268e: pop    r14
    0x27b2690: pop    r15
    0x27b2692: pop    rbp
    0x27b2693: ret
    0x27b2694: jmp    27b26a3
    0x27b2696: mov    rbx,rax
    0x27b2699: jmp    27b26b0
    0x27b269b: jmp    27b26a3
    0x27b269d: jmp    27b26a3
    0x27b269f: jmp    27b26a3
    0x27b26a1: jmp    27b26a3
    0x27b26a3: mov    rbx,rax
    0x27b26a6: lea    rdi,[rsp+0x28]
    0x27b26ab: call   1eec5a0 <GameCore::Cache::Unit::MovementObstacles::~MovementObstacles()@plt>
    0x27b26b0: lea    rdi,[rsp+0x8]
    0x27b26b5: call   1ef6e40 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b26ba: mov    rdi,rbx
    0x27b26bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b24a0";
}
// XP2 pending 0x27b26d0
int32 GameCore::Cache::Lua::IUnitManager::lGetMoveToPathEx(lua_State * L) {
    /* XP2 assembly
    0x27b26d0: push   rbp
    0x27b26d1: push   r15
    0x27b26d3: push   r14
    0x27b26d5: push   r13
    0x27b26d7: push   r12
    0x27b26d9: push   rbx
    0x27b26da: sub    rsp,0x5b8
    0x27b26e1: mov    r14,rdi
    0x27b26e4: mov    esi,0x1
    0x27b26e9: mov    edx,0x1
    0x27b26ee: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b26f3: mov    rbp,rax
    0x27b26f6: test   rbp,rbp
    0x27b26f9: je     27b2c1f
    0x27b26ff: mov    esi,0x2
    0x27b2704: mov    rdi,r14
    0x27b2707: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b270c: mov    ebx,eax
    0x27b270e: lea    rdi,[rsp+0x30]
    0x27b2713: call   1ec24d0 <GameCore::Cache::Unit::MovementNodeArray::MovementNodeArray()@plt>
    0x27b2718: lea    rdi,[rsp+0x190]
    0x27b2720: call   1ef60b0 <GameCore::Cache::Unit::MovementObstacles::MovementObstacles()@plt>
    0x27b2725: lea    rdi,[rsp+0x20]
    0x27b272a: mov    rsi,rbp
    0x27b272d: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b2732: lea    rdi,[rsp+0x20]
    0x27b2737: lea    rdx,[rsp+0x30]
    0x27b273c: lea    rcx,[rsp+0x190]
    0x27b2744: mov    esi,ebx
    0x27b2746: call   1ed8a00 <GameCore::Cache::Unit::Manager::GetMoveToPath(GameCore::Player::ComponentID const&, unsigned int, GameCore::Cache::Unit::MovementNodeArray&, GameCore::Cache::Unit::MovementObstacles&)@plt>
    0x27b274b: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b2750: mov    r12,rax
    0x27b2753: lea    rdi,[rsp+0x20]
    0x27b2758: xor    edx,edx
    0x27b275a: mov    ecx,0x5
    0x27b275f: mov    rsi,r14
    0x27b2762: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b2767: lea    r15,[rsp+0x30]
    0x27b276c: mov    rdi,r15
    0x27b276f: call   1f0eb40 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b2774: mov    rbp,rax
    0x27b2777: mov    rdi,r15
    0x27b277a: call   1e70cf0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b277f: mov    rbx,rax
    0x27b2782: mov    rdi,r15
    0x27b2785: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b278a: lea    rdi,[rsp+0x8]
    0x27b278f: xor    ecx,ecx
    0x27b2791: mov    QWORD PTR [rsp+0x48],r14
    0x27b2796: mov    rsi,r14
    0x27b2799: mov    edx,eax
    0x27b279b: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b27a0: mov    QWORD PTR [rsp+0x18],rbp
    0x27b27a5: cmp    rbx,rbp
    0x27b27a8: jbe    27b2801
    0x27b27aa: mov    ebp,0x1
    0x27b27af: lea    r13,[rsp+0x178]
    0x27b27b7: lea    r14,[rsp+0x8]
    0x27b27bc: nop    DWORD PTR [rax+0x0]
    0x27b27c0: movsx  esi,WORD PTR [rbx-0x8]
    0x27b27c4: movsx  edx,WORD PTR [rbx-0x6]
    0x27b27c8: mov    rdi,r12
    0x27b27cb: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x27b27d0: mov    r15d,eax
    0x27b27d3: mov    rdi,r13
    0x27b27d6: mov    rsi,r14
    0x27b27d9: mov    edx,ebp
    0x27b27db: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b27e0: mov    rdi,r13
    0x27b27e3: mov    esi,r15d
    0x27b27e6: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b27eb: add    rbx,0xffffffffffffffec
    0x27b27ef: add    ebp,0x1
    0x27b27f2: mov    rdi,r13
    0x27b27f5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b27fa: cmp    rbx,QWORD PTR [rsp+0x18]
    0x27b27ff: ja     27b27c0
    0x27b2801: lea    rdi,[rsp+0x90]
    0x27b2809: lea    rsi,[rsp+0x8]
    0x27b280e: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b2813: lea    rdx,[rip+0x761b82]        # 2f1439c <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x21c>
    0x27b281a: lea    rdi,[rsp+0x100]
    0x27b2822: lea    rsi,[rsp+0x20]
    0x27b2827: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b282c: mov    r13,QWORD PTR [rsp+0x48]
    0x27b2831: lea    rdi,[rsp+0x100]
    0x27b2839: lea    rsi,[rsp+0x90]
    0x27b2841: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b2846: lea    rdi,[rsp+0x100]
    0x27b284e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2853: lea    rdi,[rsp+0x90]
    0x27b285b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2860: lea    rdi,[rsp+0x8]
    0x27b2865: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b286a: lea    rdi,[rsp+0x30]
    0x27b286f: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b2874: lea    rdi,[rsp+0x8]
    0x27b2879: xor    ecx,ecx
    0x27b287b: mov    rsi,r13
    0x27b287e: mov    edx,eax
    0x27b2880: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b2885: lea    rdi,[rsp+0x30]
    0x27b288a: call   1e70cf0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b288f: mov    rbx,rax
    0x27b2892: cmp    rbx,QWORD PTR [rsp+0x18]
    0x27b2897: jbe    27b28e9
    0x27b2899: mov    r15d,0x1
    0x27b289f: lea    r14,[rsp+0x160]
    0x27b28a7: lea    r12,[rsp+0x8]
    0x27b28ac: nop    DWORD PTR [rax+0x0]
    0x27b28b0: add    rbx,0xffffffffffffffec
    0x27b28b4: mov    rdi,rbx
    0x27b28b7: call   1f4eaf0 <GameCore::Pathfinder::ResultNode::GetTurns() const@plt>
    0x27b28bc: mov    ebp,eax
    0x27b28be: mov    rdi,r14
    0x27b28c1: mov    rsi,r12
    0x27b28c4: mov    edx,r15d
    0x27b28c7: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b28cc: mov    rdi,r14
    0x27b28cf: mov    esi,ebp
    0x27b28d1: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b28d6: add    r15d,0x1
    0x27b28da: mov    rdi,r14
    0x27b28dd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b28e2: cmp    rbx,QWORD PTR [rsp+0x18]
    0x27b28e7: ja     27b28b0
    0x27b28e9: lea    rdi,[rsp+0x80]
    0x27b28f1: lea    rsi,[rsp+0x8]
    0x27b28f6: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b28fb: lea    rdx,[rip+0x752674]        # 2f04f76 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0xb6>
    0x27b2902: lea    rdi,[rsp+0xe8]
    0x27b290a: lea    rsi,[rsp+0x20]
    0x27b290f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b2914: lea    rdi,[rsp+0xe8]
    0x27b291c: lea    rsi,[rsp+0x80]
    0x27b2924: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b2929: lea    rdi,[rsp+0xe8]
    0x27b2931: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2936: lea    rdi,[rsp+0x80]
    0x27b293e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2943: lea    rdi,[rsp+0x8]
    0x27b2948: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b294d: lea    rdi,[rsp+0x190]
    0x27b2955: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b295a: lea    rdi,[rsp+0x8]
    0x27b295f: xor    ecx,ecx
    0x27b2961: mov    rsi,r13
    0x27b2964: mov    edx,eax
    0x27b2966: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b296b: lea    rdi,[rsp+0x190]
    0x27b2973: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2978: test   eax,eax
    0x27b297a: jle    27b29df
    0x27b297c: xor    ebx,ebx
    0x27b297e: lea    r14,[rsp+0x190]
    0x27b2986: lea    r15,[rsp+0x148]
    0x27b298e: lea    r12,[rsp+0x8]
    0x27b2993: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b29a0: mov    rdi,r14
    0x27b29a3: mov    rsi,rbx
    0x27b29a6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b29ab: mov    ebp,DWORD PTR [rax]
    0x27b29ad: add    rbx,0x1
    0x27b29b1: mov    rdi,r15
    0x27b29b4: mov    rsi,r12
    0x27b29b7: mov    edx,ebx
    0x27b29b9: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b29be: mov    rdi,r15
    0x27b29c1: mov    esi,ebp
    0x27b29c3: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x27b29c8: mov    rdi,r15
    0x27b29cb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b29d0: mov    rdi,r14
    0x27b29d3: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b29d8: cdqe
    0x27b29da: cmp    rbx,rax
    0x27b29dd: jl     27b29a0
    0x27b29df: lea    rdi,[rsp+0x70]
    0x27b29e4: lea    rsi,[rsp+0x8]
    0x27b29e9: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b29ee: lea    rdx,[rip+0x7619ad]        # 2f143a2 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x222>
    0x27b29f5: lea    rdi,[rsp+0xd0]
    0x27b29fd: lea    rsi,[rsp+0x20]
    0x27b2a02: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b2a07: lea    rdi,[rsp+0xd0]
    0x27b2a0f: lea    rsi,[rsp+0x70]
    0x27b2a14: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b2a19: lea    rdi,[rsp+0xd0]
    0x27b2a21: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2a26: lea    rdi,[rsp+0x70]
    0x27b2a2b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2a30: lea    rdi,[rsp+0x8]
    0x27b2a35: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2a3a: lea    rdi,[rsp+0x30]
    0x27b2a3f: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b2a44: lea    rdi,[rsp+0x8]
    0x27b2a49: xor    ecx,ecx
    0x27b2a4b: mov    rsi,r13
    0x27b2a4e: mov    edx,eax
    0x27b2a50: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b2a55: lea    rdi,[rsp+0x30]
    0x27b2a5a: call   1e70cf0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b2a5f: mov    rbx,rax
    0x27b2a62: cmp    rbx,QWORD PTR [rsp+0x18]
    0x27b2a67: jbe    27b2ab4
    0x27b2a69: mov    r15d,0x1
    0x27b2a6f: lea    r14,[rsp+0x130]
    0x27b2a77: lea    r12,[rsp+0x8]
    0x27b2a7c: nop    DWORD PTR [rax+0x0]
    0x27b2a80: movzx  ebp,WORD PTR [rbx-0x4]
    0x27b2a84: mov    rdi,r14
    0x27b2a87: mov    rsi,r12
    0x27b2a8a: mov    edx,r15d
    0x27b2a8d: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b2a92: movsx  esi,bp
    0x27b2a95: mov    rdi,r14
    0x27b2a98: call   1fb3700 <Lua::Table::Field const& Lua::Table::Field::operator=<short>(short)@plt>
    0x27b2a9d: add    rbx,0xffffffffffffffec
    0x27b2aa1: add    r15d,0x1
    0x27b2aa5: mov    rdi,r14
    0x27b2aa8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2aad: cmp    rbx,QWORD PTR [rsp+0x18]
    0x27b2ab2: ja     27b2a80
    0x27b2ab4: lea    rdi,[rsp+0x60]
    0x27b2ab9: lea    rsi,[rsp+0x8]
    0x27b2abe: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b2ac3: lea    rdx,[rip+0x7618e2]        # 2f143ac <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x22c>
    0x27b2aca: lea    rdi,[rsp+0xb8]
    0x27b2ad2: lea    rsi,[rsp+0x20]
    0x27b2ad7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b2adc: lea    rdi,[rsp+0xb8]
    0x27b2ae4: lea    rsi,[rsp+0x60]
    0x27b2ae9: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b2aee: lea    rdi,[rsp+0xb8]
    0x27b2af6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2afb: lea    rdi,[rsp+0x60]
    0x27b2b00: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2b05: lea    rdi,[rsp+0x8]
    0x27b2b0a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2b0f: lea    rdi,[rsp+0x30]
    0x27b2b14: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b2b19: lea    rdi,[rsp+0x8]
    0x27b2b1e: xor    ecx,ecx
    0x27b2b20: mov    rsi,r13
    0x27b2b23: mov    edx,eax
    0x27b2b25: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27b2b2a: lea    rdi,[rsp+0x30]
    0x27b2b2f: call   1e70cf0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b2b34: mov    rbx,rax
    0x27b2b37: mov    r13,QWORD PTR [rsp+0x18]
    0x27b2b3c: cmp    rbx,r13
    0x27b2b3f: jbe    27b2b92
    0x27b2b41: mov    r15d,0x1
    0x27b2b47: lea    r14,[rsp+0x118]
    0x27b2b4f: lea    r12,[rsp+0x8]
    0x27b2b54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b2b60: movzx  ebp,WORD PTR [rbx-0x2]
    0x27b2b64: mov    rdi,r14
    0x27b2b67: mov    rsi,r12
    0x27b2b6a: mov    edx,r15d
    0x27b2b6d: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x27b2b72: movsx  esi,bp
    0x27b2b75: mov    rdi,r14
    0x27b2b78: call   1fb3700 <Lua::Table::Field const& Lua::Table::Field::operator=<short>(short)@plt>
    0x27b2b7d: add    rbx,0xffffffffffffffec
    0x27b2b81: add    r15d,0x1
    0x27b2b85: mov    rdi,r14
    0x27b2b88: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2b8d: cmp    rbx,r13
    0x27b2b90: ja     27b2b60
    0x27b2b92: lea    rdi,[rsp+0x50]
    0x27b2b97: lea    rsi,[rsp+0x8]
    0x27b2b9c: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27b2ba1: lea    rdx,[rip+0x761814]        # 2f143bc <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x23c>
    0x27b2ba8: lea    rdi,[rsp+0xa0]
    0x27b2bb0: lea    rsi,[rsp+0x20]
    0x27b2bb5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b2bba: lea    rdi,[rsp+0xa0]
    0x27b2bc2: lea    rsi,[rsp+0x50]
    0x27b2bc7: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x27b2bcc: lea    rdi,[rsp+0xa0]
    0x27b2bd4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2bd9: lea    rdi,[rsp+0x50]
    0x27b2bde: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2be3: lea    rdi,[rsp+0x8]
    0x27b2be8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2bed: lea    rdi,[rsp+0x20]
    0x27b2bf2: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27b2bf7: lea    rdi,[rsp+0x20]
    0x27b2bfc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2c01: lea    rdi,[rsp+0x190]
    0x27b2c09: call   1eec5a0 <GameCore::Cache::Unit::MovementObstacles::~MovementObstacles()@plt>
    0x27b2c0e: lea    rdi,[rsp+0x30]
    0x27b2c13: call   1ef6e40 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b2c18: mov    eax,0x1
    0x27b2c1d: jmp    27b2c21
    0x27b2c1f: xor    eax,eax
    0x27b2c21: add    rsp,0x5b8
    0x27b2c28: pop    rbx
    0x27b2c29: pop    r12
    0x27b2c2b: pop    r13
    0x27b2c2d: pop    r14
    0x27b2c2f: pop    r15
    0x27b2c31: pop    rbp
    0x27b2c32: ret
    0x27b2c33: mov    rbx,rax
    0x27b2c36: jmp    27b2dbd
    0x27b2c3b: mov    rbx,rax
    0x27b2c3e: lea    rdi,[rsp+0xa0]
    0x27b2c46: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2c4b: jmp    27b2c50
    0x27b2c4d: mov    rbx,rax
    0x27b2c50: lea    rdi,[rsp+0x50]
    0x27b2c55: jmp    27b2d1a
    0x27b2c5a: jmp    27b2db0
    0x27b2c5f: mov    rbx,rax
    0x27b2c62: jmp    27b2dbd
    0x27b2c67: mov    rbx,rax
    0x27b2c6a: lea    rdi,[rsp+0xb8]
    0x27b2c72: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2c77: lea    rdi,[rsp+0x60]
    0x27b2c7c: jmp    27b2d1a
    0x27b2c81: mov    rbx,rax
    0x27b2c84: lea    rdi,[rsp+0x60]
    0x27b2c89: jmp    27b2d1a
    0x27b2c8e: jmp    27b2db0
    0x27b2c93: mov    rbx,rax
    0x27b2c96: jmp    27b2dbd
    0x27b2c9b: mov    rbx,rax
    0x27b2c9e: lea    rdi,[rsp+0xd0]
    0x27b2ca6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2cab: lea    rdi,[rsp+0x70]
    0x27b2cb0: jmp    27b2d1a
    0x27b2cb2: mov    rbx,rax
    0x27b2cb5: lea    rdi,[rsp+0x70]
    0x27b2cba: jmp    27b2d1a
    0x27b2cbc: jmp    27b2db0
    0x27b2cc1: mov    rbx,rax
    0x27b2cc4: jmp    27b2dbd
    0x27b2cc9: mov    rbx,rax
    0x27b2ccc: lea    rdi,[rsp+0xe8]
    0x27b2cd4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2cd9: lea    rdi,[rsp+0x80]
    0x27b2ce1: jmp    27b2d1a
    0x27b2ce3: mov    rbx,rax
    0x27b2ce6: lea    rdi,[rsp+0x80]
    0x27b2cee: jmp    27b2d1a
    0x27b2cf0: jmp    27b2db0
    0x27b2cf5: mov    rbx,rax
    0x27b2cf8: jmp    27b2dbd
    0x27b2cfd: mov    rbx,rax
    0x27b2d00: lea    rdi,[rsp+0x100]
    0x27b2d08: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2d0d: jmp    27b2d12
    0x27b2d0f: mov    rbx,rax
    0x27b2d12: lea    rdi,[rsp+0x90]
    0x27b2d1a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2d1f: jmp    27b2db3
    0x27b2d24: jmp    27b2db0
    0x27b2d29: mov    rbx,rax
    0x27b2d2c: jmp    27b2dbd
    0x27b2d31: mov    rbx,rax
    0x27b2d34: jmp    27b2dc7
    0x27b2d39: mov    rbx,rax
    0x27b2d3c: jmp    27b2dc7
    0x27b2d41: mov    rbx,rax
    0x27b2d44: jmp    27b2dd4
    0x27b2d49: mov    rbx,rax
    0x27b2d4c: jmp    27b2dc7
    0x27b2d4e: mov    rbx,rax
    0x27b2d51: lea    rdi,[rsp+0x118]
    0x27b2d59: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2d5e: jmp    27b2db3
    0x27b2d60: jmp    27b2db0
    0x27b2d62: mov    rbx,rax
    0x27b2d65: lea    rdi,[rsp+0x130]
    0x27b2d6d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2d72: jmp    27b2db3
    0x27b2d74: jmp    27b2db0
    0x27b2d76: mov    rbx,rax
    0x27b2d79: lea    rdi,[rsp+0x148]
    0x27b2d81: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2d86: jmp    27b2db3
    0x27b2d88: jmp    27b2db0
    0x27b2d8a: mov    rbx,rax
    0x27b2d8d: lea    rdi,[rsp+0x160]
    0x27b2d95: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2d9a: jmp    27b2db3
    0x27b2d9c: jmp    27b2db0
    0x27b2d9e: mov    rbx,rax
    0x27b2da1: lea    rdi,[rsp+0x178]
    0x27b2da9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b2dae: jmp    27b2db3
    0x27b2db0: mov    rbx,rax
    0x27b2db3: lea    rdi,[rsp+0x8]
    0x27b2db8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2dbd: lea    rdi,[rsp+0x20]
    0x27b2dc2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b2dc7: lea    rdi,[rsp+0x190]
    0x27b2dcf: call   1eec5a0 <GameCore::Cache::Unit::MovementObstacles::~MovementObstacles()@plt>
    0x27b2dd4: lea    rdi,[rsp+0x30]
    0x27b2dd9: call   1ef6e40 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b2dde: mov    rdi,rbx
    0x27b2de1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b26d0";
}
// XP2 pending 0x27b2df0
int32 GameCore::Cache::Lua::IUnitManager::lGetReachableZonesOfControl(lua_State * L) {
    /* XP2 assembly
    0x27b2df0: push   rbp
    0x27b2df1: push   r15
    0x27b2df3: push   r14
    0x27b2df5: push   rbx
    0x27b2df6: sub    rsp,0x438
    0x27b2dfd: mov    rbx,rdi
    0x27b2e00: mov    esi,0x1
    0x27b2e05: mov    edx,0x1
    0x27b2e0a: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b2e0f: mov    rbp,rax
    0x27b2e12: test   rbp,rbp
    0x27b2e15: je     27b2ed9
    0x27b2e1b: mov    esi,0x2
    0x27b2e20: xor    edx,edx
    0x27b2e22: mov    rdi,rbx
    0x27b2e25: call   1eed3b0 <GameCore::luaL_optbool(lua_State*, int, bool)@plt>
    0x27b2e2a: mov    r14d,eax
    0x27b2e2d: lea    rdi,[rsp+0x10]
    0x27b2e32: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b2e37: lea    rdi,[rsp+0x8]
    0x27b2e3c: mov    rsi,rbp
    0x27b2e3f: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b2e44: movzx  edx,r14b
    0x27b2e48: lea    rdi,[rsp+0x8]
    0x27b2e4d: lea    rsi,[rsp+0x10]
    0x27b2e52: call   1f4a190 <GameCore::Cache::Unit::Manager::GetReachableZonesOfControl(GameCore::Player::ComponentID const&, Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, bool)@plt>
    0x27b2e57: lea    rdi,[rsp+0x10]
    0x27b2e5c: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2e61: test   eax,eax
    0x27b2e63: je     27b2ede
    0x27b2e65: lea    rdi,[rsp+0x10]
    0x27b2e6a: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2e6f: xor    edx,edx
    0x27b2e71: mov    rdi,rbx
    0x27b2e74: mov    esi,eax
    0x27b2e76: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b2e7b: lea    rdi,[rsp+0x10]
    0x27b2e80: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2e85: mov    r14d,0x1
    0x27b2e8b: test   eax,eax
    0x27b2e8d: jle    27b2ee1
    0x27b2e8f: xor    ebp,ebp
    0x27b2e91: lea    r15,[rsp+0x10]
    0x27b2e96: cs nop WORD PTR [rax+rax*1+0x0]
    0x27b2ea0: mov    rdi,r15
    0x27b2ea3: mov    rsi,rbp
    0x27b2ea6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b2eab: mov    esi,DWORD PTR [rax]
    0x27b2ead: mov    rdi,rbx
    0x27b2eb0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b2eb5: add    rbp,0x1
    0x27b2eb9: mov    esi,0xfffffffe
    0x27b2ebe: mov    rdi,rbx
    0x27b2ec1: mov    edx,ebp
    0x27b2ec3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b2ec8: mov    rdi,r15
    0x27b2ecb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b2ed0: cdqe
    0x27b2ed2: cmp    rbp,rax
    0x27b2ed5: jl     27b2ea0
    0x27b2ed7: jmp    27b2ee1
    0x27b2ed9: xor    r14d,r14d
    0x27b2edc: jmp    27b2eeb
    0x27b2ede: xor    r14d,r14d
    0x27b2ee1: lea    rdi,[rsp+0x10]
    0x27b2ee6: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b2eeb: mov    eax,r14d
    0x27b2eee: add    rsp,0x438
    0x27b2ef5: pop    rbx
    0x27b2ef6: pop    r14
    0x27b2ef8: pop    r15
    0x27b2efa: pop    rbp
    0x27b2efb: ret
    0x27b2efc: jmp    27b2f00
    0x27b2efe: jmp    27b2f00
    0x27b2f00: mov    rbx,rax
    0x27b2f03: lea    rdi,[rsp+0x10]
    0x27b2f08: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b2f0d: mov    rdi,rbx
    0x27b2f10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b2df0";
}
// XP2 pending 0x27b2f20
int32 GameCore::Cache::Lua::IUnitManager::lGetReachableMovement(lua_State * L) {
    /* XP2 assembly
    0x27b2f20: push   rbp
    0x27b2f21: push   r15
    0x27b2f23: push   r14
    0x27b2f25: push   rbx
    0x27b2f26: sub    rsp,0x838
    0x27b2f2d: mov    rbx,rdi
    0x27b2f30: mov    r14d,0x1
    0x27b2f36: mov    esi,0x1
    0x27b2f3b: mov    edx,0x1
    0x27b2f40: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b2f45: mov    rbp,rax
    0x27b2f48: test   rbp,rbp
    0x27b2f4b: je     27b3019
    0x27b2f51: mov    rdi,rbx
    0x27b2f54: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b2f59: cmp    eax,0x2
    0x27b2f5c: jl     27b2f6e
    0x27b2f5e: mov    esi,0x2
    0x27b2f63: mov    rdi,rbx
    0x27b2f66: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b2f6b: mov    r14d,eax
    0x27b2f6e: lea    rdi,[rsp+0x10]
    0x27b2f73: call   1eda2f0 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::Vector()@plt>
    0x27b2f78: lea    rdi,[rsp+0x8]
    0x27b2f7d: mov    rsi,rbp
    0x27b2f80: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b2f85: lea    rdi,[rsp+0x8]
    0x27b2f8a: lea    rdx,[rsp+0x10]
    0x27b2f8f: mov    esi,r14d
    0x27b2f92: call   1e20680 <GameCore::Cache::Unit::Manager::GetReachableMovement(GameCore::Player::ComponentID const&, int, Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >&)@plt>
    0x27b2f97: lea    rdi,[rsp+0x10]
    0x27b2f9c: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b2fa1: test   eax,eax
    0x27b2fa3: je     27b301e
    0x27b2fa5: lea    rdi,[rsp+0x10]
    0x27b2faa: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b2faf: xor    edx,edx
    0x27b2fb1: mov    rdi,rbx
    0x27b2fb4: mov    esi,eax
    0x27b2fb6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b2fbb: lea    rdi,[rsp+0x10]
    0x27b2fc0: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b2fc5: mov    r14d,0x1
    0x27b2fcb: test   eax,eax
    0x27b2fcd: jle    27b3021
    0x27b2fcf: xor    ebp,ebp
    0x27b2fd1: lea    r15,[rsp+0x10]
    0x27b2fd6: cs nop WORD PTR [rax+rax*1+0x0]
    0x27b2fe0: mov    rdi,r15
    0x27b2fe3: mov    rsi,rbp
    0x27b2fe6: call   1fa8900 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b2feb: mov    esi,DWORD PTR [rax]
    0x27b2fed: mov    rdi,rbx
    0x27b2ff0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b2ff5: add    rbp,0x1
    0x27b2ff9: mov    esi,0xfffffffe
    0x27b2ffe: mov    rdi,rbx
    0x27b3001: mov    edx,ebp
    0x27b3003: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b3008: mov    rdi,r15
    0x27b300b: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b3010: cdqe
    0x27b3012: cmp    rbp,rax
    0x27b3015: jl     27b2fe0
    0x27b3017: jmp    27b3021
    0x27b3019: xor    r14d,r14d
    0x27b301c: jmp    27b302b
    0x27b301e: xor    r14d,r14d
    0x27b3021: lea    rdi,[rsp+0x10]
    0x27b3026: call   1e812a0 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b302b: mov    eax,r14d
    0x27b302e: add    rsp,0x838
    0x27b3035: pop    rbx
    0x27b3036: pop    r14
    0x27b3038: pop    r15
    0x27b303a: pop    rbp
    0x27b303b: ret
    0x27b303c: jmp    27b3040
    0x27b303e: jmp    27b3040
    0x27b3040: mov    rbx,rax
    0x27b3043: lea    rdi,[rsp+0x10]
    0x27b3048: call   1e812a0 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b304d: mov    rdi,rbx
    0x27b3050: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b2f20";
}
// XP2 pending 0x27b3060
int32 GameCore::Cache::Lua::IUnitManager::lGetReachableTargets(lua_State * L) {
    /* XP2 assembly
    0x27b3060: push   rbp
    0x27b3061: push   r15
    0x27b3063: push   r14
    0x27b3065: push   r12
    0x27b3067: push   rbx
    0x27b3068: sub    rsp,0x8a0
    0x27b306f: mov    r12,rdi
    0x27b3072: mov    esi,0x1
    0x27b3077: mov    edx,0x1
    0x27b307c: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b3081: mov    r14,rax
    0x27b3084: test   r14,r14
    0x27b3087: je     27b318a
    0x27b308d: lea    rdi,[rsp+0x48]
    0x27b3092: call   1f92be0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b3097: lea    rdi,[rsp+0x30]
    0x27b309c: call   1f92be0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b30a1: mov    rdi,r12
    0x27b30a4: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b30a9: mov    r15d,0x1
    0x27b30af: cmp    eax,0x2
    0x27b30b2: jl     27b31a2
    0x27b30b8: mov    esi,0x2
    0x27b30bd: mov    rdi,r12
    0x27b30c0: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27b30c5: test   eax,eax
    0x27b30c7: je     27b3192
    0x27b30cd: lea    rdi,[rsp+0x8]
    0x27b30d2: mov    edx,0x2
    0x27b30d7: mov    rsi,r12
    0x27b30da: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27b30df: lea    rdx,[rip+0x64eaa8]        # 2e01b8e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x35e>
    0x27b30e6: lea    rdi,[rsp+0x78]
    0x27b30eb: lea    rsi,[rsp+0x8]
    0x27b30f0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b30f5: lea    rdi,[rsp+0x78]
    0x27b30fa: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x27b30ff: mov    r15d,0x1
    0x27b3105: test   al,al
    0x27b3107: je     27b3116
    0x27b3109: lea    rdi,[rsp+0x78]
    0x27b310e: call   1f38c00 <Lua::Table::Field::operator int<int>() const@plt>
    0x27b3113: mov    r15d,eax
    0x27b3116: lea    rdx,[rip+0x7612ab]        # 2f143c8 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x248>
    0x27b311d: lea    rdi,[rsp+0x18]
    0x27b3122: lea    rsi,[rsp+0x8]
    0x27b3127: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b312c: lea    rdi,[rsp+0x18]
    0x27b3131: lea    rsi,[rsp+0x48]
    0x27b3136: call   27b3890 <GameCore::Cache::Lua::GetCombatTypes(Lua::Table::Field const&, Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >&)>
    0x27b313b: lea    rdx,[rip+0x761299]        # 2f143db <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x25b>
    0x27b3142: lea    rdi,[rsp+0x60]
    0x27b3147: lea    rsi,[rsp+0x8]
    0x27b314c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27b3151: lea    rdi,[rsp+0x60]
    0x27b3156: lea    rsi,[rsp+0x30]
    0x27b315b: call   27b3890 <GameCore::Cache::Lua::GetCombatTypes(Lua::Table::Field const&, Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >&)>
    0x27b3160: lea    rdi,[rsp+0x60]
    0x27b3165: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b316a: lea    rdi,[rsp+0x18]
    0x27b316f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b3174: lea    rdi,[rsp+0x78]
    0x27b3179: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b317e: lea    rdi,[rsp+0x8]
    0x27b3183: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b3188: jmp    27b31a2
    0x27b318a: xor    r14d,r14d
    0x27b318d: jmp    27b3285
    0x27b3192: mov    esi,0x2
    0x27b3197: mov    rdi,r12
    0x27b319a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b319f: mov    r15d,eax
    0x27b31a2: lea    rdi,[rsp+0x78]
    0x27b31a7: call   1eda2f0 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::Vector()@plt>
    0x27b31ac: lea    rdi,[rsp+0x18]
    0x27b31b1: mov    rsi,r14
    0x27b31b4: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27b31b9: lea    rbx,[rsp+0x30]
    0x27b31be: mov    rdi,rbx
    0x27b31c1: call   1f82fb0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::empty() const@plt>
    0x27b31c6: xor    r14d,r14d
    0x27b31c9: test   al,al
    0x27b31cb: cmovne rbx,r14
    0x27b31cf: lea    rdi,[rsp+0x18]
    0x27b31d4: lea    rdx,[rsp+0x78]
    0x27b31d9: lea    rcx,[rsp+0x48]
    0x27b31de: mov    esi,r15d
    0x27b31e1: mov    r8,rbx
    0x27b31e4: call   1f719f0 <GameCore::Cache::Unit::Manager::GetReachableTargets(GameCore::Player::ComponentID const&, int, Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >&, Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> > const*, Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x27b31e9: lea    rdi,[rsp+0x78]
    0x27b31ee: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b31f3: test   eax,eax
    0x27b31f5: je     27b3267
    0x27b31f7: lea    rdi,[rsp+0x78]
    0x27b31fc: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b3201: xor    edx,edx
    0x27b3203: mov    rdi,r12
    0x27b3206: mov    esi,eax
    0x27b3208: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b320d: lea    rdi,[rsp+0x78]
    0x27b3212: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b3217: mov    r14d,0x1
    0x27b321d: test   eax,eax
    0x27b321f: jle    27b3267
    0x27b3221: xor    ebp,ebp
    0x27b3223: lea    rbx,[rsp+0x78]
    0x27b3228: nop    DWORD PTR [rax+rax*1+0x0]
    0x27b3230: mov    rdi,rbx
    0x27b3233: mov    rsi,rbp
    0x27b3236: call   1fa8900 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b323b: mov    esi,DWORD PTR [rax]
    0x27b323d: mov    rdi,r12
    0x27b3240: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b3245: add    rbp,0x1
    0x27b3249: mov    esi,0xfffffffe
    0x27b324e: mov    rdi,r12
    0x27b3251: mov    edx,ebp
    0x27b3253: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b3258: mov    rdi,rbx
    0x27b325b: call   1e9ae00 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::size() const@plt>
    0x27b3260: cdqe
    0x27b3262: cmp    rbp,rax
    0x27b3265: jl     27b3230
    0x27b3267: lea    rdi,[rsp+0x78]
    0x27b326c: call   1e812a0 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b3271: lea    rdi,[rsp+0x30]
    0x27b3276: call   1ecb0b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b327b: lea    rdi,[rsp+0x48]
    0x27b3280: call   1ecb0b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b3285: mov    eax,r14d
    0x27b3288: add    rsp,0x8a0
    0x27b328f: pop    rbx
    0x27b3290: pop    r12
    0x27b3292: pop    r14
    0x27b3294: pop    r15
    0x27b3296: pop    rbp
    0x27b3297: ret
    0x27b3298: mov    rbx,rax
    0x27b329b: lea    rdi,[rsp+0x60]
    0x27b32a0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b32a5: jmp    27b32ac
    0x27b32a7: jmp    27b32a9
    0x27b32a9: mov    rbx,rax
    0x27b32ac: lea    rdi,[rsp+0x18]
    0x27b32b1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b32b6: jmp    27b32c7
    0x27b32b8: jmp    27b32c4
    0x27b32ba: mov    rbx,rax
    0x27b32bd: jmp    27b32d1
    0x27b32bf: mov    rbx,rax
    0x27b32c2: jmp    27b32fd
    0x27b32c4: mov    rbx,rax
    0x27b32c7: lea    rdi,[rsp+0x78]
    0x27b32cc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27b32d1: lea    rdi,[rsp+0x8]
    0x27b32d6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27b32db: jmp    27b32fd
    0x27b32dd: jmp    27b32f0
    0x27b32df: mov    rbx,rax
    0x27b32e2: jmp    27b32fd
    0x27b32e4: mov    rbx,rax
    0x27b32e7: jmp    27b3307
    0x27b32e9: mov    rbx,rax
    0x27b32ec: jmp    27b32fd
    0x27b32ee: jmp    27b32f0
    0x27b32f0: mov    rbx,rax
    0x27b32f3: lea    rdi,[rsp+0x78]
    0x27b32f8: call   1e812a0 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b32fd: lea    rdi,[rsp+0x30]
    0x27b3302: call   1ecb0b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b3307: lea    rdi,[rsp+0x48]
    0x27b330c: call   1ecb0b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b3311: mov    rdi,rbx
    0x27b3314: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b3060";
}
// XP2 pending 0x27b3320
int32 GameCore::Cache::Lua::IUnitManager::lGetResultProbability(lua_State * L) {
    /* XP2 assembly
    0x27b3320: push   rbp
    0x27b3321: push   r15
    0x27b3323: push   r14
    0x27b3325: push   r13
    0x27b3327: push   r12
    0x27b3329: push   rbx
    0x27b332a: sub    rsp,0x18
    0x27b332e: mov    rbx,rdi
    0x27b3331: mov    esi,0x1
    0x27b3336: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b333b: mov    DWORD PTR [rsp+0x4],eax
    0x27b333f: mov    esi,0x2
    0x27b3344: mov    edx,0x1
    0x27b3349: mov    rdi,rbx
    0x27b334c: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b3351: mov    r12,rax
    0x27b3354: mov    esi,0x3
    0x27b3359: mov    edx,0x1
    0x27b335e: mov    rdi,rbx
    0x27b3361: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b3366: mov    r15,rax
    0x27b3369: test   r12,r12
    0x27b336c: je     27b34d8
    0x27b3372: xor    ebp,ebp
    0x27b3374: xor    esi,esi
    0x27b3376: mov    edx,0x6
    0x27b337b: mov    rdi,rbx
    0x27b337e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b3383: lea    r13,[rsp+0x10]
    0x27b3388: lea    r14,[rsp+0x8]
    0x27b338d: nop    DWORD PTR [rax]
    0x27b3390: mov    rdi,r13
    0x27b3393: mov    rsi,r15
    0x27b3396: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x27b339b: mov    rdi,r14
    0x27b339e: mov    esi,ebp
    0x27b33a0: mov    edx,DWORD PTR [rsp+0x4]
    0x27b33a4: mov    rcx,r12
    0x27b33a7: mov    r8,r13
    0x27b33aa: call   1e9fc50 <GameCore::Cache::Unit::Manager::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Cache::Unit::Instance*, GameCore::PlotCoord const&)@plt>
    0x27b33af: mov    eax,ebp
    0x27b33b1: and    eax,0x7fffffff
    0x27b33b6: cmp    eax,0x5
    0x27b33b9: ja     27b34c5
    0x27b33bf: lea    rcx,[rip+0x760d9a]        # 2f14160 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>+0x60>
    0x27b33c6: movsxd rax,DWORD PTR [rcx+rax*4]
    0x27b33ca: add    rax,rcx
    0x27b33cd: jmp    rax
    0x27b33cf: mov    rdi,r14
    0x27b33d2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27b33d7: cvtss2sd xmm0,xmm0
    0x27b33db: mov    rdi,rbx
    0x27b33de: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27b33e3: mov    esi,0xfffffffe
    0x27b33e8: mov    rdi,rbx
    0x27b33eb: lea    rdx,[rip+0x7ba27a]        # 2f6d66c <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x16c>
    0x27b33f2: jmp    27b34c0
    0x27b33f7: mov    rdi,r14
    0x27b33fa: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27b33ff: cvtss2sd xmm0,xmm0
    0x27b3403: mov    rdi,rbx
    0x27b3406: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27b340b: mov    esi,0xfffffffe
    0x27b3410: mov    rdi,rbx
    0x27b3413: lea    rdx,[rip+0x7ba23b]        # 2f6d655 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x155>
    0x27b341a: jmp    27b34c0
    0x27b341f: mov    rdi,r14
    0x27b3422: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27b3427: cvtss2sd xmm0,xmm0
    0x27b342b: mov    rdi,rbx
    0x27b342e: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27b3433: mov    esi,0xfffffffe
    0x27b3438: mov    rdi,rbx
    0x27b343b: lea    rdx,[rip+0x760fac]        # 2f143ee <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x26e>
    0x27b3442: jmp    27b34c0
    0x27b3444: mov    rdi,r14
    0x27b3447: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27b344c: cvtss2sd xmm0,xmm0
    0x27b3450: mov    rdi,rbx
    0x27b3453: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27b3458: mov    esi,0xfffffffe
    0x27b345d: mov    rdi,rbx
    0x27b3460: lea    rdx,[rip+0x760fa2]        # 2f14409 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x289>
    0x27b3467: jmp    27b34c0
    0x27b3469: mov    rdi,r14
    0x27b346c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27b3471: cvtss2sd xmm0,xmm0
    0x27b3475: mov    rdi,rbx
    0x27b3478: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27b347d: mov    esi,0xfffffffe
    0x27b3482: mov    rdi,rbx
    0x27b3485: lea    rdx,[rip+0x760f97]        # 2f14423 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x2a3>
    0x27b348c: jmp    27b34c0
    0x27b348e: mov    rdi,r14
    0x27b3491: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27b3496: cvtss2sd xmm0,xmm0
    0x27b349a: mov    rdi,rbx
    0x27b349d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27b34a2: mov    esi,0xfffffffe
    0x27b34a7: mov    rdi,rbx
    0x27b34aa: lea    rdx,[rip+0x760f90]        # 2f14441 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x2c1>
    0x27b34b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b34c0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b34c5: add    ebp,0x1
    0x27b34c8: cmp    ebp,0x6
    0x27b34cb: jne    27b3390
    0x27b34d1: mov    eax,0x1
    0x27b34d6: jmp    27b34da
    0x27b34d8: xor    eax,eax
    0x27b34da: add    rsp,0x18
    0x27b34de: pop    rbx
    0x27b34df: pop    r12
    0x27b34e1: pop    r13
    0x27b34e3: pop    r14
    0x27b34e5: pop    r15
    0x27b34e7: pop    rbp
    0x27b34e8: ret
    */
    throw "TODO: reconstruct 0x27b3320";
}
// XP2 pending 0x27b34f0
int32 GameCore::Cache::Lua::IUnitManager::lGetTimeToComplete(lua_State * L) {
    /* XP2 assembly
    0x27b34f0: push   rbp
    0x27b34f1: push   r14
    0x27b34f3: push   rbx
    0x27b34f4: mov    rbx,rdi
    0x27b34f7: mov    r14d,0x1
    0x27b34fd: mov    esi,0x1
    0x27b3502: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b3507: mov    ebp,eax
    0x27b3509: mov    esi,0x2
    0x27b350e: mov    edx,0x1
    0x27b3513: mov    rdi,rbx
    0x27b3516: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b351b: test   rax,rax
    0x27b351e: je     27b3536
    0x27b3520: mov    edi,ebp
    0x27b3522: mov    rsi,rax
    0x27b3525: call   1e5ed50 <GameCore::Cache::Unit::Manager::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Cache::Unit::Instance*)@plt>
    0x27b352a: mov    rdi,rbx
    0x27b352d: mov    esi,eax
    0x27b352f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b3534: jmp    27b3539
    0x27b3536: xor    r14d,r14d
    0x27b3539: mov    eax,r14d
    0x27b353c: pop    rbx
    0x27b353d: pop    r14
    0x27b353f: pop    rbp
    0x27b3540: ret
    */
    throw "TODO: reconstruct 0x27b34f0";
}
// XP2 pending 0x27b3550
int32 GameCore::Cache::Lua::IUnitManager::lGetOperationConfirmationText(lua_State * L) {
    /* XP2 assembly
    0x27b3550: push   rbp
    0x27b3551: push   r14
    0x27b3553: push   rbx
    0x27b3554: sub    rsp,0x80
    0x27b355b: mov    rbx,rdi
    0x27b355e: mov    esi,0x1
    0x27b3563: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b3568: mov    ebp,eax
    0x27b356a: mov    esi,0x2
    0x27b356f: mov    edx,0x1
    0x27b3574: mov    rdi,rbx
    0x27b3577: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b357c: test   rax,rax
    0x27b357f: je     27b35b3
    0x27b3581: mov    r14,rsp
    0x27b3584: mov    rdi,r14
    0x27b3587: mov    esi,ebp
    0x27b3589: mov    rdx,rax
    0x27b358c: call   1e53ec0 <GameCore::Cache::Unit::Manager::GetOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Cache::Unit::Instance*)@plt>
    0x27b3591: mov    rdi,r14
    0x27b3594: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b3599: mov    rdi,rbx
    0x27b359c: mov    rsi,rax
    0x27b359f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b35a4: mov    rdi,rsp
    0x27b35a7: call   1e2f960 <Localization::String::~String()@plt>
    0x27b35ac: mov    eax,0x1
    0x27b35b1: jmp    27b35b5
    0x27b35b3: xor    eax,eax
    0x27b35b5: add    rsp,0x80
    0x27b35bc: pop    rbx
    0x27b35bd: pop    r14
    0x27b35bf: pop    rbp
    0x27b35c0: ret
    0x27b35c1: mov    rbx,rax
    0x27b35c4: mov    rdi,rsp
    0x27b35c7: call   1e2f960 <Localization::String::~String()@plt>
    0x27b35cc: mov    rdi,rbx
    0x27b35cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b3550";
}
// XP2 pending 0x27b35e0
int32 GameCore::Cache::Lua::IUnitManager::lGetOperationDetailText(lua_State * L) {
    /* XP2 assembly
    0x27b35e0: push   rbp
    0x27b35e1: push   r15
    0x27b35e3: push   r14
    0x27b35e5: push   rbx
    0x27b35e6: sub    rsp,0x88
    0x27b35ed: mov    rbx,rdi
    0x27b35f0: mov    esi,0x1
    0x27b35f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b35fa: mov    r14d,eax
    0x27b35fd: mov    esi,0x2
    0x27b3602: mov    edx,0x1
    0x27b3607: mov    rdi,rbx
    0x27b360a: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b360f: mov    rbp,rax
    0x27b3612: test   rbp,rbp
    0x27b3615: je     27b3685
    0x27b3617: mov    rdi,rbx
    0x27b361a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b361f: cmp    eax,0x3
    0x27b3622: jl     27b364c
    0x27b3624: mov    esi,0x3
    0x27b3629: mov    rdi,rbx
    0x27b362c: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27b3631: test   eax,eax
    0x27b3633: jle    27b364c
    0x27b3635: mov    esi,0x3
    0x27b363a: mov    edx,0x1
    0x27b363f: mov    rdi,rbx
    0x27b3642: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b3647: mov    rcx,rax
    0x27b364a: jmp    27b364e
    0x27b364c: xor    ecx,ecx
    0x27b364e: lea    r15,[rsp+0x8]
    0x27b3653: mov    rdi,r15
    0x27b3656: mov    esi,r14d
    0x27b3659: mov    rdx,rbp
    0x27b365c: call   1f64cc0 <GameCore::Cache::Unit::Manager::GetOperationDetailText(GameCore::UnitOperationTypes, GameCore::Cache::Unit::Instance*, GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x27b3661: mov    rdi,r15
    0x27b3664: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27b3669: mov    rdi,rbx
    0x27b366c: mov    rsi,rax
    0x27b366f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b3674: lea    rdi,[rsp+0x8]
    0x27b3679: call   1e2f960 <Localization::String::~String()@plt>
    0x27b367e: mov    eax,0x1
    0x27b3683: jmp    27b3687
    0x27b3685: xor    eax,eax
    0x27b3687: add    rsp,0x88
    0x27b368e: pop    rbx
    0x27b368f: pop    r14
    0x27b3691: pop    r15
    0x27b3693: pop    rbp
    0x27b3694: ret
    0x27b3695: mov    rbx,rax
    0x27b3698: lea    rdi,[rsp+0x8]
    0x27b369d: call   1e2f960 <Localization::String::~String()@plt>
    0x27b36a2: mov    rdi,rbx
    0x27b36a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b35e0";
}
// XP2 pending 0x27b36b0
int32 GameCore::Cache::Lua::IUnitManager::lGetTravelTime(lua_State * L) {
    /* XP2 assembly
    0x27b36b0: push   r14
    0x27b36b2: push   rbx
    0x27b36b3: push   rax
    0x27b36b4: mov    rbx,rdi
    0x27b36b7: mov    esi,0x1
    0x27b36bc: mov    edx,0x1
    0x27b36c1: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b36c6: mov    r14,rax
    0x27b36c9: mov    esi,0x2
    0x27b36ce: mov    edx,0x1
    0x27b36d3: mov    rdi,rbx
    0x27b36d6: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b36db: mov    rcx,rax
    0x27b36de: xor    eax,eax
    0x27b36e0: test   r14,r14
    0x27b36e3: je     27b3704
    0x27b36e5: test   rcx,rcx
    0x27b36e8: je     27b3704
    0x27b36ea: mov    rdi,r14
    0x27b36ed: mov    rsi,rcx
    0x27b36f0: call   1f0e300 <GameCore::Cache::Unit::Manager::GetTravelTime(GameCore::Cache::Unit::Instance*, GameCore::Cache::City::Instance*)@plt>
    0x27b36f5: mov    rdi,rbx
    0x27b36f8: mov    esi,eax
    0x27b36fa: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b36ff: mov    eax,0x1
    0x27b3704: add    rsp,0x8
    0x27b3708: pop    rbx
    0x27b3709: pop    r14
    0x27b370b: ret
    */
    throw "TODO: reconstruct 0x27b36b0";
}
// XP2 pending 0x27b3710
int32 GameCore::Cache::Lua::IUnitManager::lGetEstablishInCityTime(lua_State * L) {
    /* XP2 assembly
    0x27b3710: push   rbp
    0x27b3711: push   r14
    0x27b3713: push   rbx
    0x27b3714: mov    rbx,rdi
    0x27b3717: mov    r14d,0x1
    0x27b371d: mov    esi,0x1
    0x27b3722: mov    edx,0x1
    0x27b3727: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b372c: mov    rbp,rax
    0x27b372f: mov    esi,0x2
    0x27b3734: mov    edx,0x1
    0x27b3739: mov    rdi,rbx
    0x27b373c: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27b3741: test   rbp,rbp
    0x27b3744: je     27b375d
    0x27b3746: mov    rdi,rbp
    0x27b3749: mov    rsi,rax
    0x27b374c: call   1ec42a0 <GameCore::Cache::Unit::Manager::GetEstablishInCityTime(GameCore::Cache::Unit::Instance*, GameCore::Cache::City::Instance*)@plt>
    0x27b3751: mov    rdi,rbx
    0x27b3754: mov    esi,eax
    0x27b3756: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b375b: jmp    27b3760
    0x27b375d: xor    r14d,r14d
    0x27b3760: mov    eax,r14d
    0x27b3763: pop    rbx
    0x27b3764: pop    r14
    0x27b3766: pop    rbp
    0x27b3767: ret
    */
    throw "TODO: reconstruct 0x27b3710";
}
// XP2 pending 0x27b3770
int32 GameCore::Cache::Lua::IUnitManager::lIsUnit(lua_State * L) {
    /* XP2 assembly
    0x27b3770: push   rbx
    0x27b3771: mov    rbx,rdi
    0x27b3774: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27b3779: test   eax,eax
    0x27b377b: jle    27b3797
    0x27b377d: call   1e94240 <GameCore::Cache::Lua::IUnit::GetTypeName()@plt>
    0x27b3782: mov    esi,0x1
    0x27b3787: mov    rdi,rbx
    0x27b378a: mov    rdx,rax
    0x27b378d: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x27b3792: movzx  esi,al
    0x27b3795: jmp    27b3799
    0x27b3797: xor    esi,esi
    0x27b3799: mov    rdi,rbx
    0x27b379c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b37a1: mov    eax,0x1
    0x27b37a6: pop    rbx
    0x27b37a7: ret
    */
    throw "TODO: reconstruct 0x27b3770";
}
// XP2 pending 0x27b37b0
int32 GameCore::Cache::Lua::IUnitManager::lGetUnitTypeBaseLifespan(lua_State * L) {
    /* XP2 assembly
    0x27b37b0: push   rbx
    0x27b37b1: mov    rbx,rdi
    0x27b37b4: mov    esi,0x1
    0x27b37b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b37be: mov    edi,eax
    0x27b37c0: call   1ebc620 <GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(GameCore::UnitTypes)@plt>
    0x27b37c5: mov    rdi,rbx
    0x27b37c8: mov    esi,eax
    0x27b37ca: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b37cf: mov    eax,0x1
    0x27b37d4: pop    rbx
    0x27b37d5: ret
    */
    throw "TODO: reconstruct 0x27b37b0";
}
#endif // XP2 scaffold
