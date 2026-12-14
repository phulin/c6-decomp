
#if 0 // XP2 scaffold
// GameCore::Lua::INotificationInstance
// XP2 pending 0x2ccf790
void GameCore::Lua::INotificationInstance::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ccf790: push   rbp
    0x2ccf791: push   rbx
    0x2ccf792: push   rax
    0x2ccf793: mov    ebp,esi
    0x2ccf795: mov    rbx,rdi
    0x2ccf798: mov    rsi,QWORD PTR [rip+0xe38c11]        # 3b083b0 <GameCore::Lua::INotificationInstance::lAutoExpires(lua_State*)+0xe382e0>
    0x2ccf79f: lea    rcx,[rip+0x2b1dda]        # 2f81580 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdc0>
    0x2ccf7a6: xor    edx,edx
    0x2ccf7a8: xor    r8d,r8d
    0x2ccf7ab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf7b0: lea    rdx,[rip+0x2b1dca]        # 2f81581 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdc1>
    0x2ccf7b7: mov    rdi,rbx
    0x2ccf7ba: mov    esi,ebp
    0x2ccf7bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf7c1: mov    rsi,QWORD PTR [rip+0xe3da48]        # 3b0d210 <GameCore::Lua::INotificationInstance::lCanUserDismiss(lua_State*)+0xe3d130>
    0x2ccf7c8: lea    rcx,[rip+0x2b1dbe]        # 2f8158d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdcd>
    0x2ccf7cf: xor    edx,edx
    0x2ccf7d1: xor    r8d,r8d
    0x2ccf7d4: mov    rdi,rbx
    0x2ccf7d7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf7dc: lea    rdx,[rip+0x2b1dab]        # 2f8158e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdce>
    0x2ccf7e3: mov    rdi,rbx
    0x2ccf7e6: mov    esi,ebp
    0x2ccf7e8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf7ed: mov    rsi,QWORD PTR [rip+0xe3aa24]        # 3b0a218 <GameCore::Lua::INotificationInstance::lGetAddedTurn(lua_State*)+0xe3a128>
    0x2ccf7f4: lea    rcx,[rip+0x2b1da2]        # 2f8159d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xddd>
    0x2ccf7fb: xor    edx,edx
    0x2ccf7fd: xor    r8d,r8d
    0x2ccf800: mov    rdi,rbx
    0x2ccf803: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf808: lea    rdx,[rip+0x2b1d8f]        # 2f8159e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdde>
    0x2ccf80f: mov    rdi,rbx
    0x2ccf812: mov    esi,ebp
    0x2ccf814: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf819: mov    rsi,QWORD PTR [rip+0xe491e8]        # 3b18a08 <GameCore::Lua::INotificationInstance::lGetCount(lua_State*)+0xe48908>
    0x2ccf820: lea    rcx,[rip+0x23ba4c]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x2ccf827: xor    edx,edx
    0x2ccf829: xor    r8d,r8d
    0x2ccf82c: mov    rdi,rbx
    0x2ccf82f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf834: lea    rdx,[rip+0x23ba39]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2ccf83b: mov    rdi,rbx
    0x2ccf83e: mov    esi,ebp
    0x2ccf840: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf845: mov    rsi,QWORD PTR [rip+0xe369ac]        # 3b061f8 <GameCore::Lua::INotificationInstance::lGetEndTurnBlocking(lua_State*)+0xe360e8>
    0x2ccf84c: lea    rcx,[rip+0x2b1d58]        # 2f815ab <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdeb>
    0x2ccf853: xor    edx,edx
    0x2ccf855: xor    r8d,r8d
    0x2ccf858: mov    rdi,rbx
    0x2ccf85b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf860: lea    rdx,[rip+0x2b1d45]        # 2f815ac <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdec>
    0x2ccf867: mov    rdi,rbx
    0x2ccf86a: mov    esi,ebp
    0x2ccf86c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf871: mov    rsi,QWORD PTR [rip+0xe38010]        # 3b07888 <GameCore::Lua::INotificationInstance::lGetExpireTurn(lua_State*)+0xe37768>
    0x2ccf878: lea    rcx,[rip+0x2b1d40]        # 2f815bf <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdff>
    0x2ccf87f: xor    edx,edx
    0x2ccf881: xor    r8d,r8d
    0x2ccf884: mov    rdi,rbx
    0x2ccf887: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf88c: lea    rdx,[rip+0x2b1d2d]        # 2f815c0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe00>
    0x2ccf893: mov    rdi,rbx
    0x2ccf896: mov    esi,ebp
    0x2ccf898: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf89d: mov    rsi,QWORD PTR [rip+0xe3f81c]        # 3b0f0c0 <GameCore::Lua::INotificationInstance::lGetGroup(lua_State*)+0xe3ef90>
    0x2ccf8a4: lea    rcx,[rip+0x2b1d23]        # 2f815ce <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe0e>
    0x2ccf8ab: xor    edx,edx
    0x2ccf8ad: xor    r8d,r8d
    0x2ccf8b0: mov    rdi,rbx
    0x2ccf8b3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf8b8: lea    rdx,[rip+0x2b1d10]        # 2f815cf <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe0f>
    0x2ccf8bf: mov    rdi,rbx
    0x2ccf8c2: mov    esi,ebp
    0x2ccf8c4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf8c9: mov    rsi,QWORD PTR [rip+0xe50cf8]        # 3b205c8 <GameCore::Lua::INotificationInstance::lGetID(lua_State*)+0xe50958>
    0x2ccf8d0: lea    rcx,[rip+0x23a4f3]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2ccf8d7: xor    edx,edx
    0x2ccf8d9: xor    r8d,r8d
    0x2ccf8dc: mov    rdi,rbx
    0x2ccf8df: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf8e4: lea    rdx,[rip+0x23a4e0]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2ccf8eb: mov    rdi,rbx
    0x2ccf8ee: mov    esi,ebp
    0x2ccf8f0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf8f5: mov    rsi,QWORD PTR [rip+0xe43454]        # 3b12d50 <GameCore::Lua::INotificationInstance::lGetLocation(lua_State*)+0xe43090>
    0x2ccf8fc: lea    rcx,[rip+0x23a4ba]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x2ccf903: xor    edx,edx
    0x2ccf905: xor    r8d,r8d
    0x2ccf908: mov    rdi,rbx
    0x2ccf90b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf910: lea    rdx,[rip+0x23a4a7]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x2ccf917: mov    rdi,rbx
    0x2ccf91a: mov    esi,ebp
    0x2ccf91c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf921: mov    rsi,QWORD PTR [rip+0xe3ae70]        # 3b0a798 <GameCore::Lua::INotificationInstance::lGetMessage(lua_State*)+0xe3aa88>
    0x2ccf928: lea    rcx,[rip+0x2b1ca9]        # 2f815d8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe18>
    0x2ccf92f: xor    edx,edx
    0x2ccf931: xor    r8d,r8d
    0x2ccf934: mov    rdi,rbx
    0x2ccf937: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf93c: lea    rdx,[rip+0x2b1c96]        # 2f815d9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe19>
    0x2ccf943: mov    rdi,rbx
    0x2ccf946: mov    esi,ebp
    0x2ccf948: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf94d: mov    rsi,QWORD PTR [rip+0xe44cb4]        # 3b14608 <GameCore::Lua::INotificationInstance::lGetPlayerID(lua_State*)+0xe444c8>
    0x2ccf954: lea    rcx,[rip+0x2b1c89]        # 2f815e4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe24>
    0x2ccf95b: xor    edx,edx
    0x2ccf95d: xor    r8d,r8d
    0x2ccf960: mov    rdi,rbx
    0x2ccf963: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf968: lea    rdx,[rip+0x2b1c76]        # 2f815e5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe25>
    0x2ccf96f: mov    rdi,rbx
    0x2ccf972: mov    esi,ebp
    0x2ccf974: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf979: mov    rsi,QWORD PTR [rip+0xe49670]        # 3b18ff0 <GameCore::Lua::INotificationInstance::lGetSeverity(lua_State*)+0xe48ea0>
    0x2ccf980: lea    rcx,[rip+0x2b1c6a]        # 2f815f1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe31>
    0x2ccf987: xor    edx,edx
    0x2ccf989: xor    r8d,r8d
    0x2ccf98c: mov    rdi,rbx
    0x2ccf98f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf994: lea    rdx,[rip+0x2b1c57]        # 2f815f2 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe32>
    0x2ccf99b: mov    rdi,rbx
    0x2ccf99e: mov    esi,ebp
    0x2ccf9a0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf9a5: mov    rsi,QWORD PTR [rip+0xe4ae0c]        # 3b1a7b8 <GameCore::Lua::INotificationInstance::lGetSummary(lua_State*)+0xe4aa68>
    0x2ccf9ac: lea    rcx,[rip+0x2b1c4b]        # 2f815fe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe3e>
    0x2ccf9b3: xor    edx,edx
    0x2ccf9b5: xor    r8d,r8d
    0x2ccf9b8: mov    rdi,rbx
    0x2ccf9bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf9c0: lea    rdx,[rip+0x2b1c38]        # 2f815ff <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe3f>
    0x2ccf9c7: mov    rdi,rbx
    0x2ccf9ca: mov    esi,ebp
    0x2ccf9cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf9d1: mov    rsi,QWORD PTR [rip+0xe4eb80]        # 3b1e558 <GameCore::Lua::INotificationInstance::lGetTarget(lua_State*)+0xe4e7c8>
    0x2ccf9d8: lea    rcx,[rip+0x2b1c2b]        # 2f8160a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe4a>
    0x2ccf9df: xor    edx,edx
    0x2ccf9e1: xor    r8d,r8d
    0x2ccf9e4: mov    rdi,rbx
    0x2ccf9e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf9ec: lea    rdx,[rip+0x2b1c18]        # 2f8160b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe4b>
    0x2ccf9f3: mov    rdi,rbx
    0x2ccf9f6: mov    esi,ebp
    0x2ccf9f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf9fd: mov    rsi,QWORD PTR [rip+0xe3c484]        # 3b0be88 <GameCore::Lua::INotificationInstance::lGetType(lua_State*)+0xe3bd28>
    0x2ccfa04: lea    rcx,[rip+0x23cef4]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x2ccfa0b: xor    edx,edx
    0x2ccfa0d: xor    r8d,r8d
    0x2ccfa10: mov    rdi,rbx
    0x2ccfa13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfa18: lea    rdx,[rip+0x23cee1]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x2ccfa1f: mov    rdi,rbx
    0x2ccfa22: mov    esi,ebp
    0x2ccfa24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfa29: mov    rsi,QWORD PTR [rip+0xe45a80]        # 3b154b0 <GameCore::Lua::INotificationInstance::lGetTypeName(lua_State*)+0xe456a0>
    0x2ccfa30: lea    rcx,[rip+0x23cc1f]        # 2f0c656 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x66>
    0x2ccfa37: xor    edx,edx
    0x2ccfa39: xor    r8d,r8d
    0x2ccfa3c: mov    rdi,rbx
    0x2ccfa3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfa44: lea    rdx,[rip+0x23cc0c]        # 2f0c657 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x67>
    0x2ccfa4b: mov    rdi,rbx
    0x2ccfa4e: mov    esi,ebp
    0x2ccfa50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfa55: mov    rsi,QWORD PTR [rip+0xe49404]        # 3b18e60 <GameCore::Lua::INotificationInstance::lIsAutoNotify(lua_State*)+0xe48cf0>
    0x2ccfa5c: lea    rcx,[rip+0x2b1bb2]        # 2f81615 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe55>
    0x2ccfa63: xor    edx,edx
    0x2ccfa65: xor    r8d,r8d
    0x2ccfa68: mov    rdi,rbx
    0x2ccfa6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfa70: lea    rdx,[rip+0x2b1b9f]        # 2f81616 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe56>
    0x2ccfa77: mov    rdi,rbx
    0x2ccfa7a: mov    esi,ebp
    0x2ccfa7c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfa81: mov    rsi,QWORD PTR [rip+0xe3d0f0]        # 3b0cb78 <GameCore::Lua::INotificationInstance::lIsDismissed(lua_State*)+0xe3c9f8>
    0x2ccfa88: lea    rcx,[rip+0x2b1b94]        # 2f81623 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe63>
    0x2ccfa8f: xor    edx,edx
    0x2ccfa91: xor    r8d,r8d
    0x2ccfa94: mov    rdi,rbx
    0x2ccfa97: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfa9c: lea    rdx,[rip+0x2b1b81]        # 2f81624 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe64>
    0x2ccfaa3: mov    rdi,rbx
    0x2ccfaa6: mov    esi,ebp
    0x2ccfaa8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfaad: mov    rsi,QWORD PTR [rip+0xe45e8c]        # 3b15940 <GameCore::Lua::INotificationInstance::lIsExpired(lua_State*)+0xe457b0>
    0x2ccfab4: lea    rcx,[rip+0x2ac0c0]        # 2f7bb7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30b>
    0x2ccfabb: xor    edx,edx
    0x2ccfabd: xor    r8d,r8d
    0x2ccfac0: mov    rdi,rbx
    0x2ccfac3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfac8: lea    rdx,[rip+0x2ac0ad]        # 2f7bb7c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30c>
    0x2ccfacf: mov    rdi,rbx
    0x2ccfad2: mov    esi,ebp
    0x2ccfad4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfad9: mov    rsi,QWORD PTR [rip+0xe3abe8]        # 3b0a6c8 <GameCore::Lua::INotificationInstance::lIsLocationValid(lua_State*)+0xe3a528>
    0x2ccfae0: lea    rcx,[rip+0x2b1b49]        # 2f81630 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe70>
    0x2ccfae7: xor    edx,edx
    0x2ccfae9: xor    r8d,r8d
    0x2ccfaec: mov    rdi,rbx
    0x2ccfaef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfaf4: lea    rdx,[rip+0x2b1b36]        # 2f81631 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe71>
    0x2ccfafb: mov    rdi,rbx
    0x2ccfafe: mov    esi,ebp
    0x2ccfb00: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfb05: mov    rsi,QWORD PTR [rip+0xe3834c]        # 3b07e58 <GameCore::Lua::INotificationInstance::lIsNeeded(lua_State*)+0xe37ca8>
    0x2ccfb0c: lea    rcx,[rip+0x2b1b2e]        # 2f81641 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe81>
    0x2ccfb13: xor    edx,edx
    0x2ccfb15: xor    r8d,r8d
    0x2ccfb18: mov    rdi,rbx
    0x2ccfb1b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfb20: lea    rdx,[rip+0x2b1b1b]        # 2f81642 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe82>
    0x2ccfb27: mov    rdi,rbx
    0x2ccfb2a: mov    esi,ebp
    0x2ccfb2c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfb31: mov    rsi,QWORD PTR [rip+0xe3f370]        # 3b0eea8 <GameCore::Lua::INotificationInstance::lIsTargetValid(lua_State*)+0xe3ece8>
    0x2ccfb38: lea    rcx,[rip+0x2b1b0c]        # 2f8164b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe8b>
    0x2ccfb3f: xor    edx,edx
    0x2ccfb41: xor    r8d,r8d
    0x2ccfb44: mov    rdi,rbx
    0x2ccfb47: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfb4c: lea    rdx,[rip+0x2b1af9]        # 2f8164c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe8c>
    0x2ccfb53: mov    rdi,rbx
    0x2ccfb56: mov    esi,ebp
    0x2ccfb58: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfb5d: mov    rsi,QWORD PTR [rip+0xe3a5d4]        # 3b0a138 <GameCore::Lua::INotificationInstance::lIsValidForPhase(lua_State*)+0xe39f68>
    0x2ccfb64: lea    rcx,[rip+0x2b1aef]        # 2f8165a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe9a>
    0x2ccfb6b: xor    edx,edx
    0x2ccfb6d: xor    r8d,r8d
    0x2ccfb70: mov    rdi,rbx
    0x2ccfb73: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfb78: lea    rdx,[rip+0x2b1adc]        # 2f8165b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe9b>
    0x2ccfb7f: mov    rdi,rbx
    0x2ccfb82: mov    esi,ebp
    0x2ccfb84: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfb89: mov    rsi,QWORD PTR [rip+0xe4b9c0]        # 3b1b550 <GameCore::Lua::INotificationInstance::lIsVisibleInUI(lua_State*)+0xe4b370>
    0x2ccfb90: lea    rcx,[rip+0x2b1ad4]        # 2f8166b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xeab>
    0x2ccfb97: xor    edx,edx
    0x2ccfb99: xor    r8d,r8d
    0x2ccfb9c: mov    rdi,rbx
    0x2ccfb9f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfba4: lea    rdx,[rip+0x2b1ac1]        # 2f8166c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xeac>
    0x2ccfbab: mov    rdi,rbx
    0x2ccfbae: mov    esi,ebp
    0x2ccfbb0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfbb5: mov    rsi,QWORD PTR [rip+0xe4295c]        # 3b12518 <GameCore::Lua::INotificationInstance::lIsIconDisplayable(lua_State*)+0xe42328>
    0x2ccfbbc: lea    rcx,[rip+0x2b1ab7]        # 2f8167a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xeba>
    0x2ccfbc3: xor    edx,edx
    0x2ccfbc5: xor    r8d,r8d
    0x2ccfbc8: mov    rdi,rbx
    0x2ccfbcb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfbd0: lea    rdx,[rip+0x2b1aa4]        # 2f8167b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xebb>
    0x2ccfbd7: mov    rdi,rbx
    0x2ccfbda: mov    esi,ebp
    0x2ccfbdc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfbe1: mov    rsi,QWORD PTR [rip+0xe427c0]        # 3b123a8 <GameCore::Lua::INotificationInstance::lActivate(lua_State*)+0xe42538>
    0x2ccfbe8: lea    rcx,[rip+0x2b1a9e]        # 2f8168d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xecd>
    0x2ccfbef: xor    edx,edx
    0x2ccfbf1: xor    r8d,r8d
    0x2ccfbf4: mov    rdi,rbx
    0x2ccfbf7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfbfc: lea    rdx,[rip+0x2b1a8b]        # 2f8168e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xece>
    0x2ccfc03: mov    rdi,rbx
    0x2ccfc06: mov    esi,ebp
    0x2ccfc08: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfc0d: mov    rsi,QWORD PTR [rip+0xe4fd1c]        # 3b1f930 <GameCore::Lua::INotificationInstance::lGetValue(lua_State*)+0xe4fa60>
    0x2ccfc14: lea    rcx,[rip+0x2b1a7c]        # 2f81697 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xed7>
    0x2ccfc1b: xor    edx,edx
    0x2ccfc1d: xor    r8d,r8d
    0x2ccfc20: mov    rdi,rbx
    0x2ccfc23: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfc28: lea    rdx,[rip+0x2b1a69]        # 2f81698 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xed8>
    0x2ccfc2f: mov    rdi,rbx
    0x2ccfc32: mov    esi,ebp
    0x2ccfc34: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccfc39: mov    rsi,QWORD PTR [rip+0xe42138]        # 3b11d78 <GameCore::Lua::INotificationInstance::lGetIconName(lua_State*)+0xe41de8>
    0x2ccfc40: lea    rcx,[rip+0x2b1a5a]        # 2f816a1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xee1>
    0x2ccfc47: xor    edx,edx
    0x2ccfc49: xor    r8d,r8d
    0x2ccfc4c: mov    rdi,rbx
    0x2ccfc4f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccfc54: lea    rdx,[rip+0x2b1a47]        # 2f816a2 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xee2>
    0x2ccfc5b: mov    rdi,rbx
    0x2ccfc5e: mov    esi,ebp
    0x2ccfc60: add    rsp,0x8
    0x2ccfc64: pop    rbx
    0x2ccfc65: pop    rbp
    0x2ccfc66: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ccf790";
}
// XP2 pending 0x2cd00c0
void GameCore::Lua::INotificationInstance::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd00c0: jmp    1f5bc20 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd00c0";
}
// XP2 pending 0x2cd0670
const char * GameCore::Lua::INotificationInstance::GetTypeName() {
    /* XP2 assembly
    0x2cd0670: lea    rax,[rip+0x2b103f]        # 2f816b6 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xef6>
    0x2cd0677: ret
    */
    throw "TODO: reconstruct 0x2cd0670";
}
// XP2 pending 0x2cd00d0
int32 GameCore::Lua::INotificationInstance::lAutoExpires(lua_State * L) {
    /* XP2 assembly
    0x2cd00d0: mov    esi,0x41
    0x2cd00d5: xor    edx,edx
    0x2cd00d7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd00d0";
}
// XP2 pending 0x2cd00e0
int32 GameCore::Lua::INotificationInstance::lCanUserDismiss(lua_State * L) {
    /* XP2 assembly
    0x2cd00e0: mov    esi,0x49
    0x2cd00e5: xor    edx,edx
    0x2cd00e7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd00e0";
}
// XP2 pending 0x2cd00f0
int32 GameCore::Lua::INotificationInstance::lGetAddedTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd00f0: mov    rsi,QWORD PTR [rip+0xe4fd19]        # 3b1fe10 <GameCore::Reporting::Notification::Instance::GetAddedTurn() const+0xe4fa00>
    0x2cd00f7: xor    edx,edx
    0x2cd00f9: jmp    1f9e2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd00f0";
}
// XP2 pending 0x2cd0100
int32 GameCore::Lua::INotificationInstance::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cd0100: mov    rsi,QWORD PTR [rip+0xe4b399]        # 3b1b4a0 <GameCore::Reporting::Notification::Instance::GetCount() const+0xe4b080>
    0x2cd0107: xor    edx,edx
    0x2cd0109: jmp    1f9e2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0100";
}
// XP2 pending 0x2cd0110
int32 GameCore::Lua::INotificationInstance::lGetEndTurnBlocking(lua_State * L) {
    /* XP2 assembly
    0x2cd0110: mov    esi,0x51
    0x2cd0115: xor    edx,edx
    0x2cd0117: jmp    1e401f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::EndTurnBlockingTypes>(lua_State*, GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0110";
}
// XP2 pending 0x2cd0120
int32 GameCore::Lua::INotificationInstance::lGetExpireTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd0120: mov    rsi,QWORD PTR [rip+0xe364d1]        # 3b065f8 <GameCore::Reporting::Notification::Instance::GetExpireTurn() const+0xe36168>
    0x2cd0127: xor    edx,edx
    0x2cd0129: jmp    1f9e2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0120";
}
// XP2 pending 0x2cd0130
int32 GameCore::Lua::INotificationInstance::lGetGroup(lua_State * L) {
    /* XP2 assembly
    0x2cd0130: mov    rsi,QWORD PTR [rip+0xe44d21]        # 3b14e58 <GameCore::Reporting::Notification::Instance::GetGroup() const+0xe44968>
    0x2cd0137: xor    edx,edx
    0x2cd0139: jmp    1f1c6e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Group::Types>(lua_State*, GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0130";
}
// XP2 pending 0x2ccfc70
int32 GameCore::Lua::INotificationInstance::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ccfc70: push   r14
    0x2ccfc72: push   rbx
    0x2ccfc73: push   rax
    0x2ccfc74: mov    rbx,rdi
    0x2ccfc77: mov    esi,0x1
    0x2ccfc7c: mov    edx,0x1
    0x2ccfc81: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfc86: mov    r14,rsp
    0x2ccfc89: mov    rdi,r14
    0x2ccfc8c: mov    rsi,rax
    0x2ccfc8f: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2ccfc94: mov    rdi,r14
    0x2ccfc97: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ccfc9c: mov    rdi,rbx
    0x2ccfc9f: mov    esi,eax
    0x2ccfca1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfca6: mov    eax,0x1
    0x2ccfcab: add    rsp,0x8
    0x2ccfcaf: pop    rbx
    0x2ccfcb0: pop    r14
    0x2ccfcb2: ret
    */
    throw "TODO: reconstruct 0x2ccfc70";
}
// XP2 pending 0x2ccfcc0
int32 GameCore::Lua::INotificationInstance::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2ccfcc0: push   r14
    0x2ccfcc2: push   rbx
    0x2ccfcc3: push   rax
    0x2ccfcc4: mov    r14,rdi
    0x2ccfcc7: mov    esi,0x1
    0x2ccfccc: mov    edx,0x1
    0x2ccfcd1: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfcd6: mov    rdi,rax
    0x2ccfcd9: call   1edb600 <GameCore::Reporting::Notification::Instance::GetLocation() const@plt>
    0x2ccfcde: mov    rbx,rax
    0x2ccfce1: mov    esi,DWORD PTR [rbx]
    0x2ccfce3: mov    rdi,r14
    0x2ccfce6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfceb: mov    esi,DWORD PTR [rbx+0x4]
    0x2ccfcee: mov    rdi,r14
    0x2ccfcf1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfcf6: mov    eax,0x2
    0x2ccfcfb: add    rsp,0x8
    0x2ccfcff: pop    rbx
    0x2ccfd00: pop    r14
    0x2ccfd02: ret
    */
    throw "TODO: reconstruct 0x2ccfcc0";
}
// XP2 pending 0x2ccfd10
int32 GameCore::Lua::INotificationInstance::lGetMessage(lua_State * L) {
    /* XP2 assembly
    0x2ccfd10: push   rbx
    0x2ccfd11: mov    rbx,rdi
    0x2ccfd14: mov    esi,0x1
    0x2ccfd19: mov    edx,0x1
    0x2ccfd1e: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfd23: mov    rdi,rax
    0x2ccfd26: call   1f0a870 <GameCore::Reporting::Notification::Instance::GetMessageA() const@plt>
    0x2ccfd2b: mov    rdi,rax
    0x2ccfd2e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccfd33: mov    rdi,rbx
    0x2ccfd36: mov    rsi,rax
    0x2ccfd39: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccfd3e: mov    eax,0x1
    0x2ccfd43: pop    rbx
    0x2ccfd44: ret
    */
    throw "TODO: reconstruct 0x2ccfd10";
}
// XP2 pending 0x2cd0140
int32 GameCore::Lua::INotificationInstance::lGetPlayerID(lua_State * L) {
    /* XP2 assembly
    0x2cd0140: mov    rsi,QWORD PTR [rip+0xe44f49]        # 3b15090 <GameCore::Reporting::Notification::Instance::GetPlayerID() const+0xe44b30>
    0x2cd0147: xor    edx,edx
    0x2cd0149: jmp    1e44cd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0140";
}
// XP2 pending 0x2cd0150
int32 GameCore::Lua::INotificationInstance::lGetSeverity(lua_State * L) {
    /* XP2 assembly
    0x2cd0150: mov    rsi,QWORD PTR [rip+0xe41359]        # 3b114b0 <GameCore::Reporting::Notification::Instance::GetSeverity() const+0xe40ef0>
    0x2cd0157: xor    edx,edx
    0x2cd0159: jmp    1e42290 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Severity::Types>(lua_State*, GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0150";
}
// XP2 pending 0x2ccfd50
int32 GameCore::Lua::INotificationInstance::lGetSummary(lua_State * L) {
    /* XP2 assembly
    0x2ccfd50: push   rbx
    0x2ccfd51: mov    rbx,rdi
    0x2ccfd54: mov    esi,0x1
    0x2ccfd59: mov    edx,0x1
    0x2ccfd5e: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfd63: mov    rdi,rax
    0x2ccfd66: call   1f46520 <GameCore::Reporting::Notification::Instance::GetSummary() const@plt>
    0x2ccfd6b: mov    rdi,rax
    0x2ccfd6e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccfd73: mov    rdi,rbx
    0x2ccfd76: mov    rsi,rax
    0x2ccfd79: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccfd7e: mov    eax,0x1
    0x2ccfd83: pop    rbx
    0x2ccfd84: ret
    */
    throw "TODO: reconstruct 0x2ccfd50";
}
// XP2 pending 0x2ccfd90
int32 GameCore::Lua::INotificationInstance::lGetTarget(lua_State * L) {
    /* XP2 assembly
    0x2ccfd90: push   r14
    0x2ccfd92: push   rbx
    0x2ccfd93: push   rax
    0x2ccfd94: mov    r14,rdi
    0x2ccfd97: mov    esi,0x1
    0x2ccfd9c: mov    edx,0x1
    0x2ccfda1: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfda6: mov    rdi,rax
    0x2ccfda9: call   1e3f0a0 <GameCore::Reporting::Notification::Instance::GetTarget() const@plt>
    0x2ccfdae: mov    rbx,rax
    0x2ccfdb1: mov    rdi,rbx
    0x2ccfdb4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ccfdb9: mov    ecx,eax
    0x2ccfdbb: xor    eax,eax
    0x2ccfdbd: test   cl,cl
    0x2ccfdbf: je     2ccfdfc
    0x2ccfdc1: mov    rdi,rbx
    0x2ccfdc4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ccfdc9: mov    rdi,r14
    0x2ccfdcc: mov    esi,eax
    0x2ccfdce: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfdd3: mov    rdi,rbx
    0x2ccfdd6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ccfddb: mov    rdi,r14
    0x2ccfdde: mov    esi,eax
    0x2ccfde0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfde5: mov    rdi,rbx
    0x2ccfde8: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ccfded: mov    rdi,r14
    0x2ccfdf0: mov    esi,eax
    0x2ccfdf2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfdf7: mov    eax,0x3
    0x2ccfdfc: add    rsp,0x8
    0x2ccfe00: pop    rbx
    0x2ccfe01: pop    r14
    0x2ccfe03: ret
    */
    throw "TODO: reconstruct 0x2ccfd90";
}
// XP2 pending 0x2cd0160
int32 GameCore::Lua::INotificationInstance::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2cd0160: mov    rsi,QWORD PTR [rip+0xe3a0d1]        # 3b0a238 <GameCore::Reporting::Notification::Instance::GetType() const+0x13e7478>
    0x2cd0167: xor    edx,edx
    0x2cd0169: jmp    1eaff90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Types>(lua_State*, GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0160";
}
// XP2 pending 0x2ccfe10
int32 GameCore::Lua::INotificationInstance::lGetTypeName(lua_State * L) {
    /* XP2 assembly
    0x2ccfe10: push   rbp
    0x2ccfe11: push   r14
    0x2ccfe13: push   rbx
    0x2ccfe14: mov    rbx,rdi
    0x2ccfe17: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2ccfe1c: mov    rbp,rax
    0x2ccfe1f: mov    r14d,0x1
    0x2ccfe25: mov    esi,0x1
    0x2ccfe2a: mov    edx,0x1
    0x2ccfe2f: mov    rdi,rbx
    0x2ccfe32: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfe37: mov    rdi,rax
    0x2ccfe3a: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2ccfe3f: mov    rdi,rbp
    0x2ccfe42: mov    esi,eax
    0x2ccfe44: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2ccfe49: test   rax,rax
    0x2ccfe4c: je     2ccfe63
    0x2ccfe4e: mov    rdi,rax
    0x2ccfe51: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x2ccfe56: mov    rdi,rbx
    0x2ccfe59: mov    rsi,rax
    0x2ccfe5c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccfe61: jmp    2ccfe66
    0x2ccfe63: xor    r14d,r14d
    0x2ccfe66: mov    eax,r14d
    0x2ccfe69: pop    rbx
    0x2ccfe6a: pop    r14
    0x2ccfe6c: pop    rbp
    0x2ccfe6d: ret
    */
    throw "TODO: reconstruct 0x2ccfe10";
}
// XP2 pending 0x2cd0170
int32 GameCore::Lua::INotificationInstance::lIsAutoNotify(lua_State * L) {
    /* XP2 assembly
    0x2cd0170: mov    rsi,QWORD PTR [rip+0xe4b0a9]        # 3b1b220 <GameCore::Reporting::Notification::Instance::IsAutoNotify() const+0xe4abe0>
    0x2cd0177: xor    edx,edx
    0x2cd0179: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0170";
}
// XP2 pending 0x2cd0180
int32 GameCore::Lua::INotificationInstance::lIsDismissed(lua_State * L) {
    /* XP2 assembly
    0x2cd0180: mov    rsi,QWORD PTR [rip+0xe3f3f1]        # 3b0f578 <GameCore::Reporting::Notification::Instance::IsDismissed() const+0x13ec7a8>
    0x2cd0187: xor    edx,edx
    0x2cd0189: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0180";
}
// XP2 pending 0x2cd0190
int32 GameCore::Lua::INotificationInstance::lIsExpired(lua_State * L) {
    /* XP2 assembly
    0x2cd0190: mov    esi,0x29
    0x2cd0195: xor    edx,edx
    0x2cd0197: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd0190";
}
// XP2 pending 0x2cd01a0
int32 GameCore::Lua::INotificationInstance::lIsLocationValid(lua_State * L) {
    /* XP2 assembly
    0x2cd01a0: mov    rsi,QWORD PTR [rip+0xe433b9]        # 3b13560 <GameCore::Reporting::Notification::Instance::IsLocationValid() const+0xe42f10>
    0x2cd01a7: xor    edx,edx
    0x2cd01a9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd01a0";
}
// XP2 pending 0x2cd01b0
int32 GameCore::Lua::INotificationInstance::lIsNeeded(lua_State * L) {
    /* XP2 assembly
    0x2cd01b0: mov    esi,0x39
    0x2cd01b5: xor    edx,edx
    0x2cd01b7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd01b0";
}
// XP2 pending 0x2cd01c0
int32 GameCore::Lua::INotificationInstance::lIsTargetValid(lua_State * L) {
    /* XP2 assembly
    0x2cd01c0: mov    rsi,QWORD PTR [rip+0xe50749]        # 3b20910 <GameCore::Reporting::Notification::Instance::IsTargetValid() const+0xe502b0>
    0x2cd01c7: xor    edx,edx
    0x2cd01c9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd01c0";
}
// XP2 pending 0x2cd01d0
int32 GameCore::Lua::INotificationInstance::lIsValidForPhase(lua_State * L) {
    /* XP2 assembly
    0x2cd01d0: mov    esi,0x31
    0x2cd01d5: xor    edx,edx
    0x2cd01d7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd01d0";
}
// XP2 pending 0x2cd01e0
int32 GameCore::Lua::INotificationInstance::lIsVisibleInUI(lua_State * L) {
    /* XP2 assembly
    0x2cd01e0: mov    rsi,QWORD PTR [rip+0xe42251]        # 3b12438 <GameCore::Reporting::Notification::Instance::IsVisibleInUI() const+0xde3f38>
    0x2cd01e7: xor    edx,edx
    0x2cd01e9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd01e0";
}
// XP2 pending 0x2cd01f0
int32 GameCore::Lua::INotificationInstance::lIsIconDisplayable(lua_State * L) {
    /* XP2 assembly
    0x2cd01f0: mov    rsi,QWORD PTR [rip+0xe42301]        # 3b124f8 <GameCore::Reporting::Notification::Instance::IsIconDisplayable() const+0xde3fa8>
    0x2cd01f7: xor    edx,edx
    0x2cd01f9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd01f0";
}
// XP2 pending 0x2ccfe70
int32 GameCore::Lua::INotificationInstance::lActivate(lua_State * L) {
    /* XP2 assembly
    0x2ccfe70: push   r14
    0x2ccfe72: push   rbx
    0x2ccfe73: push   rax
    0x2ccfe74: mov    rbx,rdi
    0x2ccfe77: mov    esi,0x1
    0x2ccfe7c: mov    edx,0x1
    0x2ccfe81: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfe86: mov    r14,rax
    0x2ccfe89: test   r14,r14
    0x2ccfe8c: je     2ccfebb
    0x2ccfe8e: mov    rdi,rbx
    0x2ccfe91: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccfe96: cmp    eax,0x2
    0x2ccfe99: jl     2ccfeaa
    0x2ccfe9b: mov    esi,0x2
    0x2ccfea0: mov    rdi,rbx
    0x2ccfea3: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ccfea8: jmp    2ccfeac
    0x2ccfeaa: xor    eax,eax
    0x2ccfeac: mov    rcx,QWORD PTR [r14]
    0x2ccfeaf: movzx  esi,al
    0x2ccfeb2: mov    rdi,r14
    0x2ccfeb5: call   QWORD PTR [rcx+0x88]
    0x2ccfebb: xor    eax,eax
    0x2ccfebd: add    rsp,0x8
    0x2ccfec1: pop    rbx
    0x2ccfec2: pop    r14
    0x2ccfec4: ret
    */
    throw "TODO: reconstruct 0x2ccfe70";
}
// XP2 pending 0x2ccfed0
int32 GameCore::Lua::INotificationInstance::lGetValue(lua_State * L) {
    /* XP2 assembly
    0x2ccfed0: push   rbp
    0x2ccfed1: push   r15
    0x2ccfed3: push   r14
    0x2ccfed5: push   rbx
    0x2ccfed6: push   rax
    0x2ccfed7: mov    rbx,rdi
    0x2ccfeda: mov    esi,0x1
    0x2ccfedf: mov    edx,0x1
    0x2ccfee4: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfee9: mov    rbp,rax
    0x2ccfeec: xor    r14d,r14d
    0x2ccfeef: test   rbp,rbp
    0x2ccfef2: je     2ccff73
    0x2ccfef4: mov    esi,0x2
    0x2ccfef9: mov    rdi,rbx
    0x2ccfefc: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ccff01: mov    esi,0x2
    0x2ccff06: mov    rdi,rbx
    0x2ccff09: test   eax,eax
    0x2ccff0b: je     2ccff14
    0x2ccff0d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccff12: jmp    2ccff37
    0x2ccff14: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2ccff19: test   eax,eax
    0x2ccff1b: je     2ccff73
    0x2ccff1d: mov    esi,0x2
    0x2ccff22: mov    rdi,rbx
    0x2ccff25: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ccff2a: cmp    BYTE PTR [rax],0x0
    0x2ccff2d: je     2ccff73
    0x2ccff2f: mov    rdi,rax
    0x2ccff32: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2ccff37: mov    r15d,eax
    0x2ccff3a: mov    rdi,rbp
    0x2ccff3d: call   1f666e0 <GameCore::Reporting::Notification::Instance::GetParameters() const@plt>
    0x2ccff42: mov    rcx,QWORD PTR [rax]
    0x2ccff45: mov    rdi,rax
    0x2ccff48: mov    esi,r15d
    0x2ccff4b: call   QWORD PTR [rcx+0x60]
    0x2ccff4e: mov    rbp,rax
    0x2ccff51: test   rbp,rbp
    0x2ccff54: je     2ccff73
    0x2ccff56: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ccff5b: mov    rcx,QWORD PTR [rax]
    0x2ccff5e: mov    rdi,rax
    0x2ccff61: mov    rsi,rbx
    0x2ccff64: mov    rdx,rbp
    0x2ccff67: call   QWORD PTR [rcx+0xa0]
    0x2ccff6d: mov    r14d,0x1
    0x2ccff73: mov    eax,r14d
    0x2ccff76: add    rsp,0x8
    0x2ccff7a: pop    rbx
    0x2ccff7b: pop    r14
    0x2ccff7d: pop    r15
    0x2ccff7f: pop    rbp
    0x2ccff80: ret
    */
    throw "TODO: reconstruct 0x2ccfed0";
}
// XP2 pending 0x2ccff90
int32 GameCore::Lua::INotificationInstance::lGetIconName(lua_State * L) {
    /* XP2 assembly
    0x2ccff90: push   rbp
    0x2ccff91: push   r15
    0x2ccff93: push   r14
    0x2ccff95: push   rbx
    0x2ccff96: sub    rsp,0x218
    0x2ccff9d: mov    r14,rdi
    0x2ccffa0: mov    esi,0x1
    0x2ccffa5: mov    edx,0x1
    0x2ccffaa: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccffaf: mov    rbp,rax
    0x2ccffb2: xor    r15d,r15d
    0x2ccffb5: test   rbp,rbp
    0x2ccffb8: je     2cd0093
    0x2ccffbe: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2ccffc3: mov    rbx,rax
    0x2ccffc6: mov    esi,0x1
    0x2ccffcb: mov    edx,0x1
    0x2ccffd0: mov    rdi,r14
    0x2ccffd3: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccffd8: mov    rdi,rax
    0x2ccffdb: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2ccffe0: mov    rdi,rbx
    0x2ccffe3: mov    esi,eax
    0x2ccffe5: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2ccffea: mov    rbx,rax
    0x2ccffed: test   rbx,rbx
    0x2ccfff0: je     2cd0009
    0x2ccfff2: mov    rdi,rbx
    0x2ccfff5: call   1e24c20 <GameCore::Definition::Notification::GetIcon() const@plt>
    0x2ccfffa: test   rax,rax
    0x2ccfffd: je     2cd0009
    0x2ccffff: mov    rdi,rbx
    0x2cd0002: call   1e24c20 <GameCore::Definition::Notification::GetIcon() const@plt>
    0x2cd0007: jmp    2cd0031
    0x2cd0009: mov    rdi,rbp
    0x2cd000c: call   1f666e0 <GameCore::Reporting::Notification::Instance::GetParameters() const@plt>
    0x2cd0011: mov    rcx,QWORD PTR [rax]
    0x2cd0014: mov    esi,0x3a59791a
    0x2cd0019: mov    rdi,rax
    0x2cd001c: call   QWORD PTR [rcx+0x60]
    0x2cd001f: test   rax,rax
    0x2cd0022: je     2cd003e
    0x2cd0024: mov    rdi,rax
    0x2cd0027: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2cd002c: test   rax,rax
    0x2cd002f: je     2cd003e
    0x2cd0031: mov    rdi,r14
    0x2cd0034: mov    rsi,rax
    0x2cd0037: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd003c: jmp    2cd008d
    0x2cd003e: test   rbx,rbx
    0x2cd0041: je     2cd0093
    0x2cd0043: lea    rdi,[rsp+0x8]
    0x2cd0048: call   1f31aa0 <String::Buffer<512u, (String::Encoding)0>::Buffer()@plt>
    0x2cd004d: mov    rdi,rbx
    0x2cd0050: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x2cd0055: mov    rcx,rax
    0x2cd0058: lea    rsi,[rip+0x2b164f]        # 2f816ae <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xeee>
    0x2cd005f: lea    rdi,[rsp+0x8]
    0x2cd0064: xor    eax,eax
    0x2cd0066: mov    rdx,rcx
    0x2cd0069: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2cd006e: lea    rdi,[rsp+0x8]
    0x2cd0073: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cd0078: mov    rdi,r14
    0x2cd007b: mov    rsi,rax
    0x2cd007e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd0083: lea    rdi,[rsp+0x8]
    0x2cd0088: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cd008d: mov    r15d,0x1
    0x2cd0093: mov    eax,r15d
    0x2cd0096: add    rsp,0x218
    0x2cd009d: pop    rbx
    0x2cd009e: pop    r14
    0x2cd00a0: pop    r15
    0x2cd00a2: pop    rbp
    0x2cd00a3: ret
    0x2cd00a4: mov    rbx,rax
    0x2cd00a7: lea    rdi,[rsp+0x8]
    0x2cd00ac: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cd00b1: mov    rdi,rbx
    0x2cd00b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccff90";
}
#endif // XP2 scaffold
