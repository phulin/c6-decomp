
#if 0 // XP2 scaffold
// GameCore::Lua::IDeal
// XP2 pending 0x2ca81b0
void GameCore::Lua::IDeal::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca81b0: push   rbp
    0x2ca81b1: push   rbx
    0x2ca81b2: push   rax
    0x2ca81b3: mov    ebp,esi
    0x2ca81b5: mov    rbx,rdi
    0x2ca81b8: mov    rsi,QWORD PTR [rip+0xe783d1]        # 3b20590 <GameCore::Lua::IDeal::lGetPlayer1ID(lua_State*)+0xe77fe0>
    0x2ca81bf: lea    rcx,[rip+0x2d371e]        # 2f7b8e4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x74>
    0x2ca81c6: xor    edx,edx
    0x2ca81c8: xor    r8d,r8d
    0x2ca81cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca81d0: lea    rdx,[rip+0x2d370e]        # 2f7b8e5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x75>
    0x2ca81d7: mov    rdi,rbx
    0x2ca81da: mov    esi,ebp
    0x2ca81dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca81e1: mov    rsi,QWORD PTR [rip+0xe72140]        # 3b1a328 <GameCore::Lua::IDeal::lGetPlayer2ID(lua_State*)+0xe71d48>
    0x2ca81e8: lea    rcx,[rip+0x2d3703]        # 2f7b8f2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x82>
    0x2ca81ef: xor    edx,edx
    0x2ca81f1: xor    r8d,r8d
    0x2ca81f4: mov    rdi,rbx
    0x2ca81f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca81fc: lea    rdx,[rip+0x2d36f0]        # 2f7b8f3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x83>
    0x2ca8203: mov    rdi,rbx
    0x2ca8206: mov    esi,ebp
    0x2ca8208: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca820d: mov    rsi,QWORD PTR [rip+0xe785b4]        # 3b207c8 <GameCore::Lua::IDeal::lGetOtherPlayerID(lua_State*)+0xe781b8>
    0x2ca8214: lea    rcx,[rip+0x2d36e5]        # 2f7b900 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x90>
    0x2ca821b: xor    edx,edx
    0x2ca821d: xor    r8d,r8d
    0x2ca8220: mov    rdi,rbx
    0x2ca8223: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8228: lea    rdx,[rip+0x2d36d2]        # 2f7b901 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x91>
    0x2ca822f: mov    rdi,rbx
    0x2ca8232: mov    esi,ebp
    0x2ca8234: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8239: mov    rsi,QWORD PTR [rip+0xe761b8]        # 3b1e3f8 <GameCore::Lua::IDeal::lGetItemCount(lua_State*)+0xe75d98>
    0x2ca8240: lea    rcx,[rip+0x2d36cb]        # 2f7b912 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa2>
    0x2ca8247: xor    edx,edx
    0x2ca8249: xor    r8d,r8d
    0x2ca824c: mov    rdi,rbx
    0x2ca824f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8254: lea    rdx,[rip+0x2d36b8]        # 2f7b913 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa3>
    0x2ca825b: mov    rdi,rbx
    0x2ca825e: mov    esi,ebp
    0x2ca8260: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8265: mov    rsi,QWORD PTR [rip+0xe673c4]        # 3b0f630 <GameCore::Lua::IDeal::lClearItemsByValue(lua_State*)+0xe66ea0>
    0x2ca826c: lea    rcx,[rip+0x2d36ad]        # 2f7b920 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb0>
    0x2ca8273: xor    edx,edx
    0x2ca8275: xor    r8d,r8d
    0x2ca8278: mov    rdi,rbx
    0x2ca827b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8280: lea    rdx,[rip+0x2d369a]        # 2f7b921 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb1>
    0x2ca8287: mov    rdi,rbx
    0x2ca828a: mov    esi,ebp
    0x2ca828c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8291: mov    rsi,QWORD PTR [rip+0xe77970]        # 3b1fc08 <GameCore::Lua::IDeal::lClearItemsByType(lua_State*)+0xe773c8>
    0x2ca8298: lea    rcx,[rip+0x2d3694]        # 2f7b933 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc3>
    0x2ca829f: xor    edx,edx
    0x2ca82a1: xor    r8d,r8d
    0x2ca82a4: mov    rdi,rbx
    0x2ca82a7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca82ac: lea    rdx,[rip+0x2d3681]        # 2f7b934 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc4>
    0x2ca82b3: mov    rdi,rbx
    0x2ca82b6: mov    esi,ebp
    0x2ca82b8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca82bd: mov    rsi,QWORD PTR [rip+0xe6304c]        # 3b0b310 <GameCore::Lua::IDeal::lIsValid(lua_State*)+0xe629b0>
    0x2ca82c4: lea    rcx,[rip+0x2d367a]        # 2f7b945 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd5>
    0x2ca82cb: xor    edx,edx
    0x2ca82cd: xor    r8d,r8d
    0x2ca82d0: mov    rdi,rbx
    0x2ca82d3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca82d8: lea    rdx,[rip+0x2d3667]        # 2f7b946 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd6>
    0x2ca82df: mov    rdi,rbx
    0x2ca82e2: mov    esi,ebp
    0x2ca82e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca82e9: mov    rsi,QWORD PTR [rip+0xe5f630]        # 3b07920 <GameCore::Lua::IDeal::lValidate(lua_State*)+0xe5eed0>
    0x2ca82f0: lea    rcx,[rip+0x2d3657]        # 2f7b94e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xde>
    0x2ca82f7: xor    edx,edx
    0x2ca82f9: xor    r8d,r8d
    0x2ca82fc: mov    rdi,rbx
    0x2ca82ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8304: lea    rdx,[rip+0x2d3644]        # 2f7b94f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xdf>
    0x2ca830b: mov    rdi,rbx
    0x2ca830e: mov    esi,ebp
    0x2ca8310: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8315: mov    rsi,QWORD PTR [rip+0xe6b3c4]        # 3b136e0 <GameCore::Lua::IDeal::lAddItemOfType(lua_State*)+0xe6ac50>
    0x2ca831c: lea    rcx,[rip+0x2d3635]        # 2f7b958 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe8>
    0x2ca8323: xor    edx,edx
    0x2ca8325: xor    r8d,r8d
    0x2ca8328: mov    rdi,rbx
    0x2ca832b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8330: lea    rdx,[rip+0x2d3622]        # 2f7b959 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe9>
    0x2ca8337: mov    rdi,rbx
    0x2ca833a: mov    esi,ebp
    0x2ca833c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8341: mov    rsi,QWORD PTR [rip+0xe6e5c8]        # 3b16910 <GameCore::Lua::IDeal::lRemoveItem(lua_State*)+0xe6dcb0>
    0x2ca8348: lea    rcx,[rip+0x2d3618]        # 2f7b967 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf7>
    0x2ca834f: xor    edx,edx
    0x2ca8351: xor    r8d,r8d
    0x2ca8354: mov    rdi,rbx
    0x2ca8357: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca835c: lea    rdx,[rip+0x2d3605]        # 2f7b968 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf8>
    0x2ca8363: mov    rdi,rbx
    0x2ca8366: mov    esi,ebp
    0x2ca8368: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca836d: mov    rsi,QWORD PTR [rip+0xe6af04]        # 3b13278 <GameCore::Lua::IDeal::lRemoveItemByID(lua_State*)+0xe69d18>
    0x2ca8374: lea    rcx,[rip+0x2d35f8]        # 2f7b973 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x103>
    0x2ca837b: xor    edx,edx
    0x2ca837d: xor    r8d,r8d
    0x2ca8380: mov    rdi,rbx
    0x2ca8383: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8388: lea    rdx,[rip+0x2d35e5]        # 2f7b974 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x104>
    0x2ca838f: mov    rdi,rbx
    0x2ca8392: mov    esi,ebp
    0x2ca8394: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8399: mov    rsi,QWORD PTR [rip+0xe62388]        # 3b0a728 <GameCore::Lua::IDeal::lSetUnacceptableItem(lua_State*)+0xe611b8>
    0x2ca83a0: lea    rcx,[rip+0x2d35dc]        # 2f7b983 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x113>
    0x2ca83a7: xor    edx,edx
    0x2ca83a9: xor    r8d,r8d
    0x2ca83ac: mov    rdi,rbx
    0x2ca83af: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca83b4: lea    rdx,[rip+0x2d35c9]        # 2f7b984 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x114>
    0x2ca83bb: mov    rdi,rbx
    0x2ca83be: mov    esi,ebp
    0x2ca83c0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca83c5: mov    rsi,QWORD PTR [rip+0xe5fe7c]        # 3b08248 <GameCore::Lua::IDeal::lSetUnacceptableItemByID(lua_State*)+0xe5ecc8>
    0x2ca83cc: lea    rcx,[rip+0x2d35c5]        # 2f7b998 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x128>
    0x2ca83d3: xor    edx,edx
    0x2ca83d5: xor    r8d,r8d
    0x2ca83d8: mov    rdi,rbx
    0x2ca83db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca83e0: lea    rdx,[rip+0x2d35b2]        # 2f7b999 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x129>
    0x2ca83e7: mov    rdi,rbx
    0x2ca83ea: mov    esi,ebp
    0x2ca83ec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca83f1: mov    rsi,QWORD PTR [rip+0xe6f828]        # 3b17c20 <GameCore::Lua::IDeal::lHasUnacceptableItems(lua_State*)+0xe6e690>
    0x2ca83f8: lea    rcx,[rip+0x2d35b2]        # 2f7b9b1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x141>
    0x2ca83ff: xor    edx,edx
    0x2ca8401: xor    r8d,r8d
    0x2ca8404: mov    rdi,rbx
    0x2ca8407: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca840c: lea    rdx,[rip+0x2d359f]        # 2f7b9b2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x142>
    0x2ca8413: mov    rdi,rbx
    0x2ca8416: mov    esi,ebp
    0x2ca8418: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca841d: mov    rsi,QWORD PTR [rip+0xe6fc4c]        # 3b18070 <GameCore::Lua::IDeal::lIsDemand(lua_State*)+0xe6ead0>
    0x2ca8424: lea    rcx,[rip+0x2d359c]        # 2f7b9c7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x157>
    0x2ca842b: xor    edx,edx
    0x2ca842d: xor    r8d,r8d
    0x2ca8430: mov    rdi,rbx
    0x2ca8433: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8438: lea    rdx,[rip+0x2d3589]        # 2f7b9c8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x158>
    0x2ca843f: mov    rdi,rbx
    0x2ca8442: mov    esi,ebp
    0x2ca8444: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8449: mov    rsi,QWORD PTR [rip+0xe77158]        # 3b1f5a8 <GameCore::Lua::IDeal::lIsGift(lua_State*)+0xe75ff8>
    0x2ca8450: lea    rcx,[rip+0x2d357a]        # 2f7b9d1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x161>
    0x2ca8457: xor    edx,edx
    0x2ca8459: xor    r8d,r8d
    0x2ca845c: mov    rdi,rbx
    0x2ca845f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8464: lea    rdx,[rip+0x2d3567]        # 2f7b9d2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x162>
    0x2ca846b: mov    rdi,rbx
    0x2ca846e: mov    esi,ebp
    0x2ca8470: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8475: mov    rsi,QWORD PTR [rip+0xe7861c]        # 3b20a98 <GameCore::Lua::IDeal::lFindItemsByValueType(lua_State*)+0xe77db8>
    0x2ca847c: lea    rcx,[rip+0x2d3556]        # 2f7b9d9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x169>
    0x2ca8483: xor    edx,edx
    0x2ca8485: xor    r8d,r8d
    0x2ca8488: mov    rdi,rbx
    0x2ca848b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8490: lea    rdx,[rip+0x2d3543]        # 2f7b9da <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16a>
    0x2ca8497: mov    rdi,rbx
    0x2ca849a: mov    esi,ebp
    0x2ca849c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca84a1: mov    rsi,QWORD PTR [rip+0xe605b8]        # 3b08a60 <GameCore::Lua::IDeal::lFindItemByValueType(lua_State*)+0xe5fb60>
    0x2ca84a8: lea    rcx,[rip+0x2d3540]        # 2f7b9ef <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17f>
    0x2ca84af: xor    edx,edx
    0x2ca84b1: xor    r8d,r8d
    0x2ca84b4: mov    rdi,rbx
    0x2ca84b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca84bc: lea    rdx,[rip+0x2d352d]        # 2f7b9f0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x180>
    0x2ca84c3: mov    rdi,rbx
    0x2ca84c6: mov    esi,ebp
    0x2ca84c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca84cd: mov    rsi,QWORD PTR [rip+0xe63584]        # 3b0ba58 <GameCore::Lua::IDeal::lFindItemsByType(lua_State*)+0xe62a58>
    0x2ca84d4: lea    rcx,[rip+0x2d3529]        # 2f7ba04 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x194>
    0x2ca84db: xor    edx,edx
    0x2ca84dd: xor    r8d,r8d
    0x2ca84e0: mov    rdi,rbx
    0x2ca84e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca84e8: lea    rdx,[rip+0x2d3516]        # 2f7ba05 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x195>
    0x2ca84ef: mov    rdi,rbx
    0x2ca84f2: mov    esi,ebp
    0x2ca84f4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca84f9: mov    rsi,QWORD PTR [rip+0xe74268]        # 3b1c768 <GameCore::Lua::IDeal::lFindItemByType(lua_State*)+0xe73568>
    0x2ca8500: lea    rcx,[rip+0x2d350e]        # 2f7ba15 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a5>
    0x2ca8507: xor    edx,edx
    0x2ca8509: xor    r8d,r8d
    0x2ca850c: mov    rdi,rbx
    0x2ca850f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8514: lea    rdx,[rip+0x2d34fb]        # 2f7ba16 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a6>
    0x2ca851b: mov    rdi,rbx
    0x2ca851e: mov    esi,ebp
    0x2ca8520: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8525: mov    rsi,QWORD PTR [rip+0xe74064]        # 3b1c590 <GameCore::Lua::IDeal::lFindItemByID(lua_State*)+0xe732a0>
    0x2ca852c: lea    rcx,[rip+0x2d34f2]        # 2f7ba25 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b5>
    0x2ca8533: xor    edx,edx
    0x2ca8535: xor    r8d,r8d
    0x2ca8538: mov    rdi,rbx
    0x2ca853b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8540: lea    rdx,[rip+0x2d34df]        # 2f7ba26 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b6>
    0x2ca8547: mov    rdi,rbx
    0x2ca854a: mov    esi,ebp
    0x2ca854c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca8551: mov    rsi,QWORD PTR [rip+0xe6d9a0]        # 3b15ef8 <GameCore::Lua::IDeal::lGetItemParent(lua_State*)+0xe6cb98>
    0x2ca8558: lea    rcx,[rip+0x2d34d4]        # 2f7ba33 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c3>
    0x2ca855f: xor    edx,edx
    0x2ca8561: xor    r8d,r8d
    0x2ca8564: mov    rdi,rbx
    0x2ca8567: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca856c: lea    rdx,[rip+0x2d34c1]        # 2f7ba34 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c4>
    0x2ca8573: mov    rdi,rbx
    0x2ca8576: mov    esi,ebp
    0x2ca8578: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca857d: mov    rsi,QWORD PTR [rip+0xe76e34]        # 3b1f3b8 <GameCore::Lua::IDeal::lItems(lua_State*)+0xe75fc8>
    0x2ca8584: lea    rcx,[rip+0x190479]        # 2e38a04 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2de4>
    0x2ca858b: xor    edx,edx
    0x2ca858d: xor    r8d,r8d
    0x2ca8590: mov    rdi,rbx
    0x2ca8593: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca8598: lea    rdx,[rip+0x1eeb83]        # 2e97122 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19f2>
    0x2ca859f: mov    rdi,rbx
    0x2ca85a2: mov    esi,ebp
    0x2ca85a4: add    rsp,0x8
    0x2ca85a8: pop    rbx
    0x2ca85a9: pop    rbp
    0x2ca85aa: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca81b0";
}
// XP2 pending 0x2ca9440
void GameCore::Lua::IDeal::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca9440: jmp    1ee4e70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca9440";
}
// XP2 pending 0x2ca9bc0
const char * GameCore::Lua::IDeal::GetTypeName() {
    /* XP2 assembly
    0x2ca9bc0: lea    rax,[rip+0x2d1e9e]        # 2f7ba65 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f5>
    0x2ca9bc7: ret
    */
    throw "TODO: reconstruct 0x2ca9bc0";
}
// XP2 pending 0x2ca85b0
int32 GameCore::Lua::IDeal::lGetPlayer1ID(lua_State * L) {
    /* XP2 assembly
    0x2ca85b0: push   rbx
    0x2ca85b1: mov    rbx,rdi
    0x2ca85b4: mov    esi,0x1
    0x2ca85b9: mov    edx,0x1
    0x2ca85be: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca85c3: mov    rdi,rax
    0x2ca85c6: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca85cb: mov    rdi,rbx
    0x2ca85ce: mov    esi,eax
    0x2ca85d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca85d5: mov    eax,0x1
    0x2ca85da: pop    rbx
    0x2ca85db: ret
    */
    throw "TODO: reconstruct 0x2ca85b0";
}
// XP2 pending 0x2ca85e0
int32 GameCore::Lua::IDeal::lGetPlayer2ID(lua_State * L) {
    /* XP2 assembly
    0x2ca85e0: push   rbx
    0x2ca85e1: mov    rbx,rdi
    0x2ca85e4: mov    esi,0x1
    0x2ca85e9: mov    edx,0x1
    0x2ca85ee: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca85f3: mov    rdi,rax
    0x2ca85f6: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca85fb: mov    rdi,rbx
    0x2ca85fe: mov    esi,eax
    0x2ca8600: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca8605: mov    eax,0x1
    0x2ca860a: pop    rbx
    0x2ca860b: ret
    */
    throw "TODO: reconstruct 0x2ca85e0";
}
// XP2 pending 0x2ca8610
int32 GameCore::Lua::IDeal::lGetOtherPlayerID(lua_State * L) {
    /* XP2 assembly
    0x2ca8610: push   r14
    0x2ca8612: push   rbx
    0x2ca8613: push   rax
    0x2ca8614: mov    rbx,rdi
    0x2ca8617: mov    esi,0x1
    0x2ca861c: mov    edx,0x1
    0x2ca8621: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8626: mov    r14,rax
    0x2ca8629: mov    esi,0x2
    0x2ca862e: mov    rdi,rbx
    0x2ca8631: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8636: mov    rdi,r14
    0x2ca8639: mov    esi,eax
    0x2ca863b: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2ca8640: mov    rdi,rbx
    0x2ca8643: mov    esi,eax
    0x2ca8645: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca864a: mov    eax,0x1
    0x2ca864f: add    rsp,0x8
    0x2ca8653: pop    rbx
    0x2ca8654: pop    r14
    0x2ca8656: ret
    */
    throw "TODO: reconstruct 0x2ca8610";
}
// XP2 pending 0x2ca8660
int32 GameCore::Lua::IDeal::lGetItemCount(lua_State * L) {
    /* XP2 assembly
    0x2ca8660: push   rbp
    0x2ca8661: push   r15
    0x2ca8663: push   r14
    0x2ca8665: push   r12
    0x2ca8667: push   rbx
    0x2ca8668: mov    rbx,rdi
    0x2ca866b: mov    esi,0x1
    0x2ca8670: mov    edx,0x1
    0x2ca8675: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca867a: mov    r14,rax
    0x2ca867d: mov    rdi,rbx
    0x2ca8680: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8685: xor    esi,esi
    0x2ca8687: add    eax,0xffffffff
    0x2ca868a: cmp    eax,0x4
    0x2ca868d: ja     2ca8772
    0x2ca8693: lea    rcx,[rip+0x2d3222]        # 2f7b8bc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4c>
    0x2ca869a: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2ca869e: add    rax,rcx
    0x2ca86a1: jmp    rax
    0x2ca86a3: mov    rdi,r14
    0x2ca86a6: call   1f44de0 <GameCore::Diplomacy::Deal::Instance::GetItemCount() const@plt>
    0x2ca86ab: jmp    2ca8770
    0x2ca86b0: mov    esi,0x2
    0x2ca86b5: mov    rdi,rbx
    0x2ca86b8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca86bd: mov    ebp,eax
    0x2ca86bf: mov    esi,0x3
    0x2ca86c4: mov    rdi,rbx
    0x2ca86c7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca86cc: mov    ecx,0xc4facbf2
    0x2ca86d1: mov    r8d,0xffffffff
    0x2ca86d7: mov    rdi,r14
    0x2ca86da: mov    esi,ebp
    0x2ca86dc: mov    edx,eax
    0x2ca86de: jmp    2ca876b
    0x2ca86e3: mov    esi,0x2
    0x2ca86e8: mov    rdi,rbx
    0x2ca86eb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca86f0: mov    r15d,eax
    0x2ca86f3: mov    esi,0x3
    0x2ca86f8: mov    rdi,rbx
    0x2ca86fb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8700: mov    ebp,eax
    0x2ca8702: mov    esi,0x4
    0x2ca8707: mov    rdi,rbx
    0x2ca870a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca870f: mov    r8d,0xffffffff
    0x2ca8715: mov    rdi,r14
    0x2ca8718: mov    esi,r15d
    0x2ca871b: mov    edx,ebp
    0x2ca871d: mov    ecx,eax
    0x2ca871f: jmp    2ca876b
    0x2ca8721: mov    esi,0x2
    0x2ca8726: mov    rdi,rbx
    0x2ca8729: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca872e: mov    r15d,eax
    0x2ca8731: mov    esi,0x3
    0x2ca8736: mov    rdi,rbx
    0x2ca8739: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca873e: mov    r12d,eax
    0x2ca8741: mov    esi,0x4
    0x2ca8746: mov    rdi,rbx
    0x2ca8749: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca874e: mov    ebp,eax
    0x2ca8750: mov    esi,0x5
    0x2ca8755: mov    rdi,rbx
    0x2ca8758: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca875d: mov    rdi,r14
    0x2ca8760: mov    esi,r15d
    0x2ca8763: mov    edx,r12d
    0x2ca8766: mov    ecx,ebp
    0x2ca8768: mov    r8d,eax
    0x2ca876b: call   1e98d40 <GameCore::Diplomacy::Deal::Instance::GetItemCount(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int) const@plt>
    0x2ca8770: mov    esi,eax
    0x2ca8772: mov    rdi,rbx
    0x2ca8775: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca877a: mov    eax,0x1
    0x2ca877f: pop    rbx
    0x2ca8780: pop    r12
    0x2ca8782: pop    r14
    0x2ca8784: pop    r15
    0x2ca8786: pop    rbp
    0x2ca8787: ret
    */
    throw "TODO: reconstruct 0x2ca8660";
}
// XP2 pending 0x2ca8840
int32 GameCore::Lua::IDeal::lClearItemsByType(lua_State * L) {
    /* XP2 assembly
    0x2ca8840: push   rbp
    0x2ca8841: push   r15
    0x2ca8843: push   r14
    0x2ca8845: push   r12
    0x2ca8847: push   rbx
    0x2ca8848: mov    rbx,rdi
    0x2ca884b: mov    esi,0x1
    0x2ca8850: mov    edx,0x1
    0x2ca8855: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca885a: mov    r14,rax
    0x2ca885d: mov    rdi,rbx
    0x2ca8860: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8865: add    eax,0xffffffff
    0x2ca8868: cmp    eax,0x4
    0x2ca886b: ja     2ca8948
    0x2ca8871: lea    rcx,[rip+0x2d3058]        # 2f7b8d0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x60>
    0x2ca8878: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2ca887c: add    rax,rcx
    0x2ca887f: jmp    rax
    0x2ca8881: mov    rdi,r14
    0x2ca8884: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2ca8889: jmp    2ca8948
    0x2ca888e: mov    esi,0x2
    0x2ca8893: mov    rdi,rbx
    0x2ca8896: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca889b: mov    ebp,eax
    0x2ca889d: mov    esi,0x3
    0x2ca88a2: mov    rdi,rbx
    0x2ca88a5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca88aa: mov    ecx,0xc4facbf2
    0x2ca88af: xor    r8d,r8d
    0x2ca88b2: mov    rdi,r14
    0x2ca88b5: mov    esi,ebp
    0x2ca88b7: mov    edx,eax
    0x2ca88b9: jmp    2ca8943
    0x2ca88be: mov    esi,0x2
    0x2ca88c3: mov    rdi,rbx
    0x2ca88c6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca88cb: mov    r15d,eax
    0x2ca88ce: mov    esi,0x3
    0x2ca88d3: mov    rdi,rbx
    0x2ca88d6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca88db: mov    ebp,eax
    0x2ca88dd: mov    esi,0x4
    0x2ca88e2: mov    rdi,rbx
    0x2ca88e5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca88ea: xor    r8d,r8d
    0x2ca88ed: mov    rdi,r14
    0x2ca88f0: mov    esi,r15d
    0x2ca88f3: mov    edx,ebp
    0x2ca88f5: mov    ecx,eax
    0x2ca88f7: jmp    2ca8943
    0x2ca88f9: mov    esi,0x2
    0x2ca88fe: mov    rdi,rbx
    0x2ca8901: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8906: mov    r15d,eax
    0x2ca8909: mov    esi,0x3
    0x2ca890e: mov    rdi,rbx
    0x2ca8911: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8916: mov    r12d,eax
    0x2ca8919: mov    esi,0x4
    0x2ca891e: mov    rdi,rbx
    0x2ca8921: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8926: mov    ebp,eax
    0x2ca8928: mov    esi,0x5
    0x2ca892d: mov    rdi,rbx
    0x2ca8930: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8935: mov    rdi,r14
    0x2ca8938: mov    esi,r15d
    0x2ca893b: mov    edx,r12d
    0x2ca893e: mov    ecx,ebp
    0x2ca8940: mov    r8d,eax
    0x2ca8943: call   1f3ee10 <GameCore::Diplomacy::Deal::Instance::ClearItemsByType(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int)@plt>
    0x2ca8948: xor    eax,eax
    0x2ca894a: pop    rbx
    0x2ca894b: pop    r12
    0x2ca894d: pop    r14
    0x2ca894f: pop    r15
    0x2ca8951: pop    rbp
    0x2ca8952: ret
    */
    throw "TODO: reconstruct 0x2ca8840";
}
// XP2 pending 0x2ca8790
int32 GameCore::Lua::IDeal::lClearItemsByValue(lua_State * L) {
    /* XP2 assembly
    0x2ca8790: push   rbp
    0x2ca8791: push   r15
    0x2ca8793: push   r14
    0x2ca8795: push   r13
    0x2ca8797: push   r12
    0x2ca8799: push   rbx
    0x2ca879a: push   rax
    0x2ca879b: mov    rbx,rdi
    0x2ca879e: mov    esi,0x1
    0x2ca87a3: mov    edx,0x1
    0x2ca87a8: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca87ad: mov    r14,rax
    0x2ca87b0: mov    rdi,rbx
    0x2ca87b3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca87b8: cmp    eax,0x6
    0x2ca87bb: jne    2ca8820
    0x2ca87bd: mov    esi,0x2
    0x2ca87c2: mov    rdi,rbx
    0x2ca87c5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca87ca: mov    r15d,eax
    0x2ca87cd: mov    esi,0x3
    0x2ca87d2: mov    rdi,rbx
    0x2ca87d5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca87da: mov    r12d,eax
    0x2ca87dd: mov    esi,0x4
    0x2ca87e2: mov    rdi,rbx
    0x2ca87e5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca87ea: mov    r13d,eax
    0x2ca87ed: mov    esi,0x5
    0x2ca87f2: mov    rdi,rbx
    0x2ca87f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca87fa: mov    ebp,eax
    0x2ca87fc: mov    esi,0x6
    0x2ca8801: mov    rdi,rbx
    0x2ca8804: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8809: mov    rdi,r14
    0x2ca880c: mov    esi,r15d
    0x2ca880f: mov    edx,r12d
    0x2ca8812: mov    ecx,r13d
    0x2ca8815: mov    r8d,ebp
    0x2ca8818: mov    r9d,eax
    0x2ca881b: call   1e041a0 <GameCore::Diplomacy::Deal::Instance::ClearItemsByValue(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int, unsigned int)@plt>
    0x2ca8820: xor    eax,eax
    0x2ca8822: add    rsp,0x8
    0x2ca8826: pop    rbx
    0x2ca8827: pop    r12
    0x2ca8829: pop    r13
    0x2ca882b: pop    r14
    0x2ca882d: pop    r15
    0x2ca882f: pop    rbp
    0x2ca8830: ret
    */
    throw "TODO: reconstruct 0x2ca8790";
}
// XP2 pending 0x2ca8960
int32 GameCore::Lua::IDeal::lIsValid(lua_State * L) {
    /* XP2 assembly
    0x2ca8960: push   rbp
    0x2ca8961: push   r14
    0x2ca8963: push   rbx
    0x2ca8964: sub    rsp,0x60
    0x2ca8968: mov    rbx,rdi
    0x2ca896b: mov    esi,0x1
    0x2ca8970: mov    edx,0x1
    0x2ca8975: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca897a: mov    r14,rax
    0x2ca897d: mov    rdi,rbx
    0x2ca8980: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8985: cmp    eax,0x2
    0x2ca8988: jl     2ca89fc
    0x2ca898a: mov    esi,0x2
    0x2ca898f: mov    rdi,rbx
    0x2ca8992: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca8997: test   al,al
    0x2ca8999: je     2ca89fc
    0x2ca899b: lea    rbp,[rsp+0x8]
    0x2ca89a0: mov    rdi,rbp
    0x2ca89a3: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2ca89a8: mov    rdi,r14
    0x2ca89ab: mov    rsi,rbp
    0x2ca89ae: call   1e0f010 <GameCore::Diplomacy::Deal::Instance::IsValid(Data::TypedVariantMap*) const@plt>
    0x2ca89b3: mov    ebp,eax
    0x2ca89b5: xor    esi,esi
    0x2ca89b7: cmp    ebp,0x1
    0x2ca89ba: sete   sil
    0x2ca89be: mov    rdi,rbx
    0x2ca89c1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca89c6: mov    rdi,rbx
    0x2ca89c9: mov    esi,ebp
    0x2ca89cb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca89d0: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ca89d5: mov    rbp,QWORD PTR [rax]
    0x2ca89d8: lea    rdx,[rsp+0x8]
    0x2ca89dd: xor    ecx,ecx
    0x2ca89df: mov    rdi,rax
    0x2ca89e2: mov    rsi,rbx
    0x2ca89e5: call   QWORD PTR [rbp+0xb0]
    0x2ca89eb: lea    rdi,[rsp+0x8]
    0x2ca89f0: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca89f5: mov    eax,0x3
    0x2ca89fa: jmp    2ca8a28
    0x2ca89fc: xor    esi,esi
    0x2ca89fe: mov    rdi,r14
    0x2ca8a01: call   1e0f010 <GameCore::Diplomacy::Deal::Instance::IsValid(Data::TypedVariantMap*) const@plt>
    0x2ca8a06: mov    ebp,eax
    0x2ca8a08: xor    esi,esi
    0x2ca8a0a: cmp    ebp,0x1
    0x2ca8a0d: sete   sil
    0x2ca8a11: mov    rdi,rbx
    0x2ca8a14: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca8a19: mov    rdi,rbx
    0x2ca8a1c: mov    esi,ebp
    0x2ca8a1e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca8a23: mov    eax,0x2
    0x2ca8a28: add    rsp,0x60
    0x2ca8a2c: pop    rbx
    0x2ca8a2d: pop    r14
    0x2ca8a2f: pop    rbp
    0x2ca8a30: ret
    0x2ca8a31: mov    rbx,rax
    0x2ca8a34: lea    rdi,[rsp+0x8]
    0x2ca8a39: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2ca8a3e: mov    rdi,rbx
    0x2ca8a41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca8960";
}
// XP2 pending 0x2ca8a50
int32 GameCore::Lua::IDeal::lValidate(lua_State * L) {
    /* XP2 assembly
    0x2ca8a50: push   rbx
    0x2ca8a51: mov    rbx,rdi
    0x2ca8a54: mov    esi,0x1
    0x2ca8a59: mov    edx,0x1
    0x2ca8a5e: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8a63: test   rax,rax
    0x2ca8a66: je     2ca8a77
    0x2ca8a68: mov    rdi,rax
    0x2ca8a6b: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2ca8a70: mov    rdi,rbx
    0x2ca8a73: mov    esi,eax
    0x2ca8a75: jmp    2ca8a7c
    0x2ca8a77: xor    esi,esi
    0x2ca8a79: mov    rdi,rbx
    0x2ca8a7c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca8a81: mov    eax,0x1
    0x2ca8a86: pop    rbx
    0x2ca8a87: ret
    */
    throw "TODO: reconstruct 0x2ca8a50";
}
// XP2 pending 0x2ca8a90
int32 GameCore::Lua::IDeal::lAddItemOfType(lua_State * L) {
    /* XP2 assembly
    0x2ca8a90: push   rbp
    0x2ca8a91: push   r15
    0x2ca8a93: push   r14
    0x2ca8a95: push   r13
    0x2ca8a97: push   r12
    0x2ca8a99: push   rbx
    0x2ca8a9a: sub    rsp,0x28
    0x2ca8a9e: mov    rbx,rdi
    0x2ca8aa1: mov    esi,0x1
    0x2ca8aa6: mov    edx,0x1
    0x2ca8aab: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8ab0: mov    r14,rax
    0x2ca8ab3: mov    rdi,r14
    0x2ca8ab6: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca8abb: mov    r15d,eax
    0x2ca8abe: mov    rdi,r14
    0x2ca8ac1: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca8ac6: mov    r12d,eax
    0x2ca8ac9: mov    esi,0x2
    0x2ca8ace: mov    rdi,rbx
    0x2ca8ad1: call   1f08b80 <GameCore::Lua::IDealItem::GetItemType(lua_State*, int)@plt>
    0x2ca8ad6: mov    ebp,eax
    0x2ca8ad8: mov    rdi,rbx
    0x2ca8adb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8ae0: cmp    eax,0x3
    0x2ca8ae3: jl     2ca8b1f
    0x2ca8ae5: mov    esi,0x3
    0x2ca8aea: mov    rdi,rbx
    0x2ca8aed: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8af2: mov    r15d,eax
    0x2ca8af5: mov    rdi,rbx
    0x2ca8af8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8afd: cmp    eax,0x4
    0x2ca8b00: jl     2ca8b11
    0x2ca8b02: mov    esi,0x4
    0x2ca8b07: mov    rdi,rbx
    0x2ca8b0a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8b0f: jmp    2ca8b1c
    0x2ca8b11: mov    rdi,r14
    0x2ca8b14: mov    esi,r15d
    0x2ca8b17: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2ca8b1c: mov    r12d,eax
    0x2ca8b1f: lea    rdi,[rsp+0x8]
    0x2ca8b24: mov    esi,ebp
    0x2ca8b26: call   1f60800 <GameCore::Diplomacy::Deal::Manager::CreateDealItem(GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2ca8b2b: cmp    QWORD PTR [rsp+0x8],0x0
    0x2ca8b31: je     2ca8c03
    0x2ca8b37: mov    rdi,rbx
    0x2ca8b3a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8b3f: cmp    eax,0x5
    0x2ca8b42: jl     2ca8b5e
    0x2ca8b44: mov    esi,0x5
    0x2ca8b49: mov    rdi,rbx
    0x2ca8b4c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8b51: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca8b56: mov    rcx,QWORD PTR [rdi]
    0x2ca8b59: mov    esi,eax
    0x2ca8b5b: call   QWORD PTR [rcx+0x20]
    0x2ca8b5e: mov    rdi,rbx
    0x2ca8b61: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8b66: cmp    eax,0x6
    0x2ca8b69: jl     2ca8ba6
    0x2ca8b6b: mov    esi,0x6
    0x2ca8b70: mov    rdi,rbx
    0x2ca8b73: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8b78: mov    rbp,QWORD PTR [rsp+0x8]
    0x2ca8b7d: mov    rcx,QWORD PTR [rbp+0x0]
    0x2ca8b81: mov    r13,QWORD PTR [rcx+0x60]
    0x2ca8b85: lea    rdi,[rsp+0x10]
    0x2ca8b8a: mov    esi,eax
    0x2ca8b8c: call   1f7a610 <Data::TypedVariant::TypedVariant(int)@plt>
    0x2ca8b91: lea    rsi,[rsp+0x10]
    0x2ca8b96: mov    rdi,rbp
    0x2ca8b99: call   r13
    0x2ca8b9c: lea    rdi,[rsp+0x10]
    0x2ca8ba1: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2ca8ba6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca8bab: mov    esi,r15d
    0x2ca8bae: call   1f60df0 <GameCore::Diplomacy::Deal::Item::Instance::SetFromPlayer(GameCore::PlayerTypes)@plt>
    0x2ca8bb3: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca8bb8: mov    esi,r12d
    0x2ca8bbb: call   1e81530 <GameCore::Diplomacy::Deal::Item::Instance::SetToPlayer(GameCore::PlayerTypes)@plt>
    0x2ca8bc0: mov    rsi,QWORD PTR [rsp+0x8]
    0x2ca8bc5: mov    rdi,r14
    0x2ca8bc8: call   1eb6630 <GameCore::Diplomacy::Deal::Instance::AddItem(GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca8bcd: mov    rsi,QWORD PTR [rsp+0x8]
    0x2ca8bd2: mov    QWORD PTR [rsp+0x8],0x0
    0x2ca8bdb: mov    rdi,rbx
    0x2ca8bde: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca8be3: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca8be8: mov    QWORD PTR [rsp+0x8],0x0
    0x2ca8bf1: mov    ebx,0x1
    0x2ca8bf6: test   rdi,rdi
    0x2ca8bf9: je     2ca8c0e
    0x2ca8bfb: mov    rax,QWORD PTR [rdi]
    0x2ca8bfe: call   QWORD PTR [rax+0x8]
    0x2ca8c01: jmp    2ca8c0e
    0x2ca8c03: mov    QWORD PTR [rsp+0x8],0x0
    0x2ca8c0c: xor    ebx,ebx
    0x2ca8c0e: mov    eax,ebx
    0x2ca8c10: add    rsp,0x28
    0x2ca8c14: pop    rbx
    0x2ca8c15: pop    r12
    0x2ca8c17: pop    r13
    0x2ca8c19: pop    r14
    0x2ca8c1b: pop    r15
    0x2ca8c1d: pop    rbp
    0x2ca8c1e: ret
    0x2ca8c1f: mov    rbx,rax
    0x2ca8c22: lea    rdi,[rsp+0x10]
    0x2ca8c27: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2ca8c2c: jmp    2ca8c37
    0x2ca8c2e: jmp    2ca8c34
    0x2ca8c30: jmp    2ca8c34
    0x2ca8c32: jmp    2ca8c34
    0x2ca8c34: mov    rbx,rax
    0x2ca8c37: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca8c3c: mov    QWORD PTR [rsp+0x8],0x0
    0x2ca8c45: test   rdi,rdi
    0x2ca8c48: je     2ca8c50
    0x2ca8c4a: mov    rax,QWORD PTR [rdi]
    0x2ca8c4d: call   QWORD PTR [rax+0x8]
    0x2ca8c50: mov    rdi,rbx
    0x2ca8c53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca8a90";
}
// XP2 pending 0x2ca8c60
int32 GameCore::Lua::IDeal::lRemoveItem(lua_State * L) {
    /* XP2 assembly
    0x2ca8c60: push   r14
    0x2ca8c62: push   rbx
    0x2ca8c63: push   rax
    0x2ca8c64: mov    rbx,rdi
    0x2ca8c67: mov    esi,0x1
    0x2ca8c6c: mov    edx,0x1
    0x2ca8c71: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8c76: mov    r14,rax
    0x2ca8c79: call   1f21660 <GameCore::Lua::IDealItem::GetTypeName()@plt>
    0x2ca8c7e: mov    esi,0x2
    0x2ca8c83: mov    rdi,rbx
    0x2ca8c86: mov    rdx,rax
    0x2ca8c89: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca8c8e: mov    esi,0x2
    0x2ca8c93: test   al,al
    0x2ca8c95: je     2ca8cb6
    0x2ca8c97: mov    edx,0x1
    0x2ca8c9c: mov    rdi,rbx
    0x2ca8c9f: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8ca4: test   rax,rax
    0x2ca8ca7: je     2ca8cc8
    0x2ca8ca9: mov    rdi,r14
    0x2ca8cac: mov    rsi,rax
    0x2ca8caf: call   1f47f60 <GameCore::Diplomacy::Deal::Instance::RemoveItem(GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca8cb4: jmp    2ca8cc8
    0x2ca8cb6: mov    rdi,rbx
    0x2ca8cb9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8cbe: mov    rdi,r14
    0x2ca8cc1: mov    esi,eax
    0x2ca8cc3: call   1f8a5f0 <GameCore::Diplomacy::Deal::Instance::RemoveItemIndex(unsigned int)@plt>
    0x2ca8cc8: xor    eax,eax
    0x2ca8cca: add    rsp,0x8
    0x2ca8cce: pop    rbx
    0x2ca8ccf: pop    r14
    0x2ca8cd1: ret
    */
    throw "TODO: reconstruct 0x2ca8c60";
}
// XP2 pending 0x2ca9560
int32 GameCore::Lua::IDeal::lRemoveItemByID(lua_State * L) {
    /* XP2 assembly
    0x2ca9560: mov    rsi,QWORD PTR [rip+0xe67cb1]        # 3b11218 <GameCore::Diplomacy::Deal::Instance::RemoveItemByID(unsigned int)+0xea8d48>
    0x2ca9567: xor    edx,edx
    0x2ca9569: jmp    1edcb50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::BasicLuaMethod<bool, unsigned int>(lua_State*, bool (GameCore::Diplomacy::Deal::Instance::*)(unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2ca9560";
}
// XP2 pending 0x2ca9570
int32 GameCore::Lua::IDeal::lSetUnacceptableItem(lua_State * L) {
    /* XP2 assembly
    0x2ca9570: mov    rsi,QWORD PTR [rip+0xe5f681]        # 3b08bf8 <GameCore::Diplomacy::Deal::Instance::SetUnacceptableItem(int)+0xe9f4e8>
    0x2ca9577: xor    edx,edx
    0x2ca9579: jmp    1f1de90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::Diplomacy::Deal::Instance::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ca9570";
}
// XP2 pending 0x2ca9580
int32 GameCore::Lua::IDeal::lSetUnacceptableItemByID(lua_State * L) {
    /* XP2 assembly
    0x2ca9580: mov    rsi,QWORD PTR [rip+0xe76841]        # 3b1fdc8 <GameCore::Diplomacy::Deal::Instance::SetUnacceptableItemByID(unsigned int)+0xeb6668>
    0x2ca9587: xor    edx,edx
    0x2ca9589: jmp    1e01880 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::BasicLuaMethod<unsigned int>(lua_State*, void (GameCore::Diplomacy::Deal::Instance::*)(unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2ca9580";
}
// XP2 pending 0x2ca9590
int32 GameCore::Lua::IDeal::lHasUnacceptableItems(lua_State * L) {
    /* XP2 assembly
    0x2ca9590: mov    rsi,QWORD PTR [rip+0xe5cc41]        # 3b061d8 <GameCore::Diplomacy::Deal::Instance::HasUnacceptableItems() const+0xe9c998>
    0x2ca9597: xor    edx,edx
    0x2ca9599: jmp    1f25440 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Diplomacy::Deal::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca9590";
}
// XP2 pending 0x2ca95a0
int32 GameCore::Lua::IDeal::lIsDemand(lua_State * L) {
    /* XP2 assembly
    0x2ca95a0: mov    rsi,QWORD PTR [rip+0xe70849]        # 3b19df0 <GameCore::Diplomacy::Deal::Instance::IsDemand() const+0x1aaa620>
    0x2ca95a7: xor    edx,edx
    0x2ca95a9: jmp    1f25440 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Diplomacy::Deal::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca95a0";
}
// XP2 pending 0x2ca95b0
int32 GameCore::Lua::IDeal::lIsGift(lua_State * L) {
    /* XP2 assembly
    0x2ca95b0: mov    rsi,QWORD PTR [rip+0xe76a29]        # 3b1ffe0 <GameCore::Diplomacy::Deal::Instance::IsGift() const+0x1ab07c0>
    0x2ca95b7: xor    edx,edx
    0x2ca95b9: jmp    1f25440 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Diplomacy::Deal::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca95b0";
}
// XP2 pending 0x2ca8f00
int32 GameCore::Lua::IDeal::lFindItemByValueType(lua_State * L) {
    /* XP2 assembly
    0x2ca8f00: push   rbp
    0x2ca8f01: push   r15
    0x2ca8f03: push   r14
    0x2ca8f05: push   r13
    0x2ca8f07: push   r12
    0x2ca8f09: push   rbx
    0x2ca8f0a: push   rax
    0x2ca8f0b: mov    rbx,rdi
    0x2ca8f0e: mov    esi,0x1
    0x2ca8f13: mov    edx,0x1
    0x2ca8f18: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8f1d: mov    r14,rax
    0x2ca8f20: mov    rdi,r14
    0x2ca8f23: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca8f28: mov    r15d,eax
    0x2ca8f2b: mov    rdi,r14
    0x2ca8f2e: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca8f33: mov    r13d,eax
    0x2ca8f36: mov    esi,0x2
    0x2ca8f3b: mov    rdi,rbx
    0x2ca8f3e: call   1f08b80 <GameCore::Lua::IDealItem::GetItemType(lua_State*, int)@plt>
    0x2ca8f43: mov    r12d,eax
    0x2ca8f46: mov    esi,0x3
    0x2ca8f4b: mov    rdi,rbx
    0x2ca8f4e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8f53: mov    ebp,eax
    0x2ca8f55: mov    esi,0x4
    0x2ca8f5a: mov    rdi,rbx
    0x2ca8f5d: mov    edx,r12d
    0x2ca8f60: mov    ecx,ebp
    0x2ca8f62: call   1fb7c80 <GameCore::Lua::IDealItem::GetItemValueType(lua_State*, int, GameCore::Diplomacy::Deal::Item::Types, unsigned int)@plt>
    0x2ca8f67: mov    DWORD PTR [rsp+0x4],eax
    0x2ca8f6b: mov    rdi,rbx
    0x2ca8f6e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8f73: cmp    eax,0x5
    0x2ca8f76: jl     2ca8fb2
    0x2ca8f78: mov    esi,0x5
    0x2ca8f7d: mov    rdi,rbx
    0x2ca8f80: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8f85: mov    r15d,eax
    0x2ca8f88: mov    rdi,rbx
    0x2ca8f8b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8f90: cmp    eax,0x6
    0x2ca8f93: jl     2ca8fa4
    0x2ca8f95: mov    esi,0x6
    0x2ca8f9a: mov    rdi,rbx
    0x2ca8f9d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8fa2: jmp    2ca8faf
    0x2ca8fa4: mov    rdi,r14
    0x2ca8fa7: mov    esi,r15d
    0x2ca8faa: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2ca8faf: mov    r13d,eax
    0x2ca8fb2: mov    rdi,r14
    0x2ca8fb5: mov    esi,r15d
    0x2ca8fb8: mov    edx,r13d
    0x2ca8fbb: mov    ecx,r12d
    0x2ca8fbe: mov    r8d,ebp
    0x2ca8fc1: mov    r9d,DWORD PTR [rsp+0x4]
    0x2ca8fc6: call   1fab540 <GameCore::Diplomacy::Deal::Instance::EditItemByValue(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int, unsigned int)@plt>
    0x2ca8fcb: test   rax,rax
    0x2ca8fce: je     2ca8fe2
    0x2ca8fd0: mov    rdi,rbx
    0x2ca8fd3: mov    rsi,rax
    0x2ca8fd6: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca8fdb: mov    eax,0x1
    0x2ca8fe0: jmp    2ca8fe4
    0x2ca8fe2: xor    eax,eax
    0x2ca8fe4: add    rsp,0x8
    0x2ca8fe8: pop    rbx
    0x2ca8fe9: pop    r12
    0x2ca8feb: pop    r13
    0x2ca8fed: pop    r14
    0x2ca8fef: pop    r15
    0x2ca8ff1: pop    rbp
    0x2ca8ff2: ret
    */
    throw "TODO: reconstruct 0x2ca8f00";
}
// XP2 pending 0x2ca9200
int32 GameCore::Lua::IDeal::lFindItemByType(lua_State * L) {
    /* XP2 assembly
    0x2ca9200: push   rbp
    0x2ca9201: push   r15
    0x2ca9203: push   r14
    0x2ca9205: push   r13
    0x2ca9207: push   r12
    0x2ca9209: push   rbx
    0x2ca920a: push   rax
    0x2ca920b: mov    rbx,rdi
    0x2ca920e: mov    esi,0x1
    0x2ca9213: mov    edx,0x1
    0x2ca9218: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca921d: mov    r14,rax
    0x2ca9220: mov    rdi,r14
    0x2ca9223: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca9228: mov    r12d,eax
    0x2ca922b: mov    rdi,r14
    0x2ca922e: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca9233: mov    ebp,eax
    0x2ca9235: mov    esi,0x2
    0x2ca923a: mov    rdi,rbx
    0x2ca923d: call   1f08b80 <GameCore::Lua::IDealItem::GetItemType(lua_State*, int)@plt>
    0x2ca9242: mov    r15d,eax
    0x2ca9245: mov    rdi,rbx
    0x2ca9248: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca924d: xor    r13d,r13d
    0x2ca9250: cmp    eax,0x3
    0x2ca9253: jl     2ca9265
    0x2ca9255: mov    esi,0x3
    0x2ca925a: mov    rdi,rbx
    0x2ca925d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca9262: mov    r13d,eax
    0x2ca9265: mov    rdi,rbx
    0x2ca9268: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca926d: cmp    eax,0x4
    0x2ca9270: jl     2ca92ab
    0x2ca9272: mov    esi,0x4
    0x2ca9277: mov    rdi,rbx
    0x2ca927a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca927f: mov    r12d,eax
    0x2ca9282: mov    rdi,rbx
    0x2ca9285: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca928a: cmp    eax,0x5
    0x2ca928d: jl     2ca929e
    0x2ca928f: mov    esi,0x5
    0x2ca9294: mov    rdi,rbx
    0x2ca9297: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca929c: jmp    2ca92a9
    0x2ca929e: mov    rdi,r14
    0x2ca92a1: mov    esi,r12d
    0x2ca92a4: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2ca92a9: mov    ebp,eax
    0x2ca92ab: mov    rdi,r14
    0x2ca92ae: mov    esi,r12d
    0x2ca92b1: mov    edx,ebp
    0x2ca92b3: mov    ecx,r15d
    0x2ca92b6: mov    r8d,r13d
    0x2ca92b9: call   1eec1b0 <GameCore::Diplomacy::Deal::Instance::EditItemByType(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, unsigned int)@plt>
    0x2ca92be: test   rax,rax
    0x2ca92c1: je     2ca92d5
    0x2ca92c3: mov    rdi,rbx
    0x2ca92c6: mov    rsi,rax
    0x2ca92c9: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca92ce: mov    eax,0x1
    0x2ca92d3: jmp    2ca92d7
    0x2ca92d5: xor    eax,eax
    0x2ca92d7: add    rsp,0x8
    0x2ca92db: pop    rbx
    0x2ca92dc: pop    r12
    0x2ca92de: pop    r13
    0x2ca92e0: pop    r14
    0x2ca92e2: pop    r15
    0x2ca92e4: pop    rbp
    0x2ca92e5: ret
    */
    throw "TODO: reconstruct 0x2ca9200";
}
// XP2 pending 0x2ca92f0
int32 GameCore::Lua::IDeal::lFindItemByID(lua_State * L) {
    /* XP2 assembly
    0x2ca92f0: push   rbp
    0x2ca92f1: push   r14
    0x2ca92f3: push   rbx
    0x2ca92f4: mov    rbx,rdi
    0x2ca92f7: mov    r14d,0x1
    0x2ca92fd: mov    esi,0x1
    0x2ca9302: mov    edx,0x1
    0x2ca9307: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca930c: mov    rbp,rax
    0x2ca930f: mov    rdi,rbp
    0x2ca9312: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca9317: mov    rdi,rbp
    0x2ca931a: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca931f: mov    esi,0x2
    0x2ca9324: mov    rdi,rbx
    0x2ca9327: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca932c: mov    rdi,rbp
    0x2ca932f: mov    esi,eax
    0x2ca9331: call   1f51d60 <GameCore::Diplomacy::Deal::Instance::EditItemByID(unsigned int)@plt>
    0x2ca9336: test   rax,rax
    0x2ca9339: je     2ca9348
    0x2ca933b: mov    rdi,rbx
    0x2ca933e: mov    rsi,rax
    0x2ca9341: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca9346: jmp    2ca934b
    0x2ca9348: xor    r14d,r14d
    0x2ca934b: mov    eax,r14d
    0x2ca934e: pop    rbx
    0x2ca934f: pop    r14
    0x2ca9351: pop    rbp
    0x2ca9352: ret
    */
    throw "TODO: reconstruct 0x2ca92f0";
}
// XP2 pending 0x2ca9000
int32 GameCore::Lua::IDeal::lFindItemsByType(lua_State * L) {
    /* XP2 assembly
    0x2ca9000: push   rbp
    0x2ca9001: push   r15
    0x2ca9003: push   r14
    0x2ca9005: push   r13
    0x2ca9007: push   r12
    0x2ca9009: push   rbx
    0x2ca900a: sub    rsp,0x18
    0x2ca900e: mov    rbx,rdi
    0x2ca9011: mov    esi,0x1
    0x2ca9016: mov    edx,0x1
    0x2ca901b: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9020: mov    r12,rax
    0x2ca9023: mov    rdi,r12
    0x2ca9026: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca902b: mov    r14d,eax
    0x2ca902e: mov    rdi,r12
    0x2ca9031: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca9036: mov    esi,0x2
    0x2ca903b: mov    rdi,rbx
    0x2ca903e: call   1f08b80 <GameCore::Lua::IDealItem::GetItemType(lua_State*, int)@plt>
    0x2ca9043: mov    r15d,eax
    0x2ca9046: mov    rdi,rbx
    0x2ca9049: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca904e: xor    r13d,r13d
    0x2ca9051: cmp    eax,0x3
    0x2ca9054: jl     2ca9066
    0x2ca9056: mov    esi,0x3
    0x2ca905b: mov    rdi,rbx
    0x2ca905e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca9063: mov    r13d,eax
    0x2ca9066: mov    rdi,rbx
    0x2ca9069: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca906e: cmp    eax,0x4
    0x2ca9071: jl     2ca90aa
    0x2ca9073: mov    esi,0x4
    0x2ca9078: mov    rdi,rbx
    0x2ca907b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca9080: mov    r14d,eax
    0x2ca9083: mov    rdi,rbx
    0x2ca9086: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca908b: cmp    eax,0x5
    0x2ca908e: jl     2ca909f
    0x2ca9090: mov    esi,0x5
    0x2ca9095: mov    rdi,rbx
    0x2ca9098: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca909d: jmp    2ca90aa
    0x2ca909f: mov    rdi,r12
    0x2ca90a2: mov    esi,r14d
    0x2ca90a5: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2ca90aa: mov    QWORD PTR [rsp+0x10],rbx
    0x2ca90af: mov    rdi,r12
    0x2ca90b2: call   1ebd540 <GameCore::Diplomacy::Deal::Instance::EditItems()@plt>
    0x2ca90b7: mov    r12,rax
    0x2ca90ba: mov    rdi,r12
    0x2ca90bd: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2ca90c2: mov    rbp,rax
    0x2ca90c5: mov    rdi,r12
    0x2ca90c8: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2ca90cd: mov    rbx,rax
    0x2ca90d0: cmp    rbp,rbx
    0x2ca90d3: je     2ca91e0
    0x2ca90d9: mov    DWORD PTR [rsp+0xc],r14d
    0x2ca90de: xor    r14d,r14d
    0x2ca90e1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ca90f0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2ca90f4: mov    rax,QWORD PTR [rdi]
    0x2ca90f7: call   QWORD PTR [rax+0x10]
    0x2ca90fa: cmp    eax,r15d
    0x2ca90fd: jne    2ca9128
    0x2ca90ff: test   r13d,r13d
    0x2ca9102: je     2ca9113
    0x2ca9104: mov    rdi,QWORD PTR [rbp+0x0]
    0x2ca9108: mov    rax,QWORD PTR [rdi]
    0x2ca910b: call   QWORD PTR [rax+0x18]
    0x2ca910e: cmp    eax,r13d
    0x2ca9111: jne    2ca9128
    0x2ca9113: mov    rdi,QWORD PTR [rbp+0x0]
    0x2ca9117: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2ca911c: xor    ecx,ecx
    0x2ca911e: cmp    eax,DWORD PTR [rsp+0xc]
    0x2ca9122: sete   cl
    0x2ca9125: add    r14d,ecx
    0x2ca9128: add    rbp,0x8
    0x2ca912c: cmp    rbx,rbp
    0x2ca912f: jne    2ca90f0
    0x2ca9131: test   r14d,r14d
    0x2ca9134: jle    2ca91e0
    0x2ca913a: xor    edx,edx
    0x2ca913c: mov    rbx,QWORD PTR [rsp+0x10]
    0x2ca9141: mov    rdi,rbx
    0x2ca9144: mov    esi,r14d
    0x2ca9147: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca914c: mov    rdi,r12
    0x2ca914f: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2ca9154: mov    rbp,rax
    0x2ca9157: mov    rdi,r12
    0x2ca915a: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2ca915f: mov    r12,rax
    0x2ca9162: cmp    rbp,r12
    0x2ca9165: je     2ca91d9
    0x2ca9167: mov    r14d,0x1
    0x2ca916d: nop    DWORD PTR [rax]
    0x2ca9170: mov    rdi,QWORD PTR [rbp+0x0]
    0x2ca9174: mov    rax,QWORD PTR [rdi]
    0x2ca9177: call   QWORD PTR [rax+0x10]
    0x2ca917a: cmp    eax,r15d
    0x2ca917d: jne    2ca91d0
    0x2ca917f: test   r13d,r13d
    0x2ca9182: je     2ca9193
    0x2ca9184: mov    rdi,QWORD PTR [rbp+0x0]
    0x2ca9188: mov    rax,QWORD PTR [rdi]
    0x2ca918b: call   QWORD PTR [rax+0x18]
    0x2ca918e: cmp    eax,r13d
    0x2ca9191: jne    2ca91d0
    0x2ca9193: mov    rdi,QWORD PTR [rbp+0x0]
    0x2ca9197: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2ca919c: cmp    eax,DWORD PTR [rsp+0xc]
    0x2ca91a0: jne    2ca91d0
    0x2ca91a2: mov    rsi,QWORD PTR [rbp+0x0]
    0x2ca91a6: mov    rdi,rbx
    0x2ca91a9: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca91ae: mov    esi,0xfffffffe
    0x2ca91b3: mov    rdi,rbx
    0x2ca91b6: mov    edx,r14d
    0x2ca91b9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ca91be: add    r14d,0x1
    0x2ca91c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ca91d0: add    rbp,0x8
    0x2ca91d4: cmp    r12,rbp
    0x2ca91d7: jne    2ca9170
    0x2ca91d9: mov    eax,0x1
    0x2ca91de: jmp    2ca91e2
    0x2ca91e0: xor    eax,eax
    0x2ca91e2: add    rsp,0x18
    0x2ca91e6: pop    rbx
    0x2ca91e7: pop    r12
    0x2ca91e9: pop    r13
    0x2ca91eb: pop    r14
    0x2ca91ed: pop    r15
    0x2ca91ef: pop    rbp
    0x2ca91f0: ret
    */
    throw "TODO: reconstruct 0x2ca9000";
}
// XP2 pending 0x2ca8ce0
int32 GameCore::Lua::IDeal::lFindItemsByValueType(lua_State * L) {
    /* XP2 assembly
    0x2ca8ce0: push   rbp
    0x2ca8ce1: push   r15
    0x2ca8ce3: push   r14
    0x2ca8ce5: push   r13
    0x2ca8ce7: push   r12
    0x2ca8ce9: push   rbx
    0x2ca8cea: sub    rsp,0x18
    0x2ca8cee: mov    rbp,rdi
    0x2ca8cf1: mov    esi,0x1
    0x2ca8cf6: mov    edx,0x1
    0x2ca8cfb: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca8d00: mov    rbx,rax
    0x2ca8d03: mov    rdi,rbx
    0x2ca8d06: call   1f05590 <GameCore::Diplomacy::Deal::Instance::GetPlayer1() const@plt>
    0x2ca8d0b: mov    rdi,rbx
    0x2ca8d0e: call   1f44a60 <GameCore::Diplomacy::Deal::Instance::GetPlayer2() const@plt>
    0x2ca8d13: mov    esi,0x2
    0x2ca8d18: mov    rdi,rbp
    0x2ca8d1b: call   1f08b80 <GameCore::Lua::IDealItem::GetItemType(lua_State*, int)@plt>
    0x2ca8d20: mov    r14d,eax
    0x2ca8d23: mov    esi,0x3
    0x2ca8d28: mov    rdi,rbp
    0x2ca8d2b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8d30: mov    r13d,eax
    0x2ca8d33: mov    esi,0x4
    0x2ca8d38: mov    rdi,rbp
    0x2ca8d3b: mov    edx,r14d
    0x2ca8d3e: mov    ecx,r13d
    0x2ca8d41: call   1fb7c80 <GameCore::Lua::IDealItem::GetItemValueType(lua_State*, int, GameCore::Diplomacy::Deal::Item::Types, unsigned int)@plt>
    0x2ca8d46: mov    DWORD PTR [rsp+0x4],eax
    0x2ca8d4a: mov    rdi,rbp
    0x2ca8d4d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8d52: cmp    eax,0x5
    0x2ca8d55: jl     2ca8d8e
    0x2ca8d57: mov    esi,0x5
    0x2ca8d5c: mov    rdi,rbp
    0x2ca8d5f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8d64: mov    r12d,eax
    0x2ca8d67: mov    rdi,rbp
    0x2ca8d6a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca8d6f: cmp    eax,0x6
    0x2ca8d72: jl     2ca8d83
    0x2ca8d74: mov    esi,0x6
    0x2ca8d79: mov    rdi,rbp
    0x2ca8d7c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca8d81: jmp    2ca8d8e
    0x2ca8d83: mov    rdi,rbx
    0x2ca8d86: mov    esi,r12d
    0x2ca8d89: call   1f25f40 <GameCore::Diplomacy::Deal::Instance::GetOtherPlayer(GameCore::PlayerTypes) const@plt>
    0x2ca8d8e: mov    QWORD PTR [rsp+0x8],rbp
    0x2ca8d93: mov    rdi,rbx
    0x2ca8d96: call   1ebd540 <GameCore::Diplomacy::Deal::Instance::EditItems()@plt>
    0x2ca8d9b: mov    rbp,rax
    0x2ca8d9e: mov    rdi,rbp
    0x2ca8da1: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2ca8da6: mov    rbx,rax
    0x2ca8da9: mov    rdi,rbp
    0x2ca8dac: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2ca8db1: mov    r12,rax
    0x2ca8db4: cmp    rbx,r12
    0x2ca8db7: je     2ca8ee0
    0x2ca8dbd: mov    QWORD PTR [rsp+0x10],rbp
    0x2ca8dc2: xor    ebp,ebp
    0x2ca8dc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ca8dd0: mov    rdi,QWORD PTR [rbx]
    0x2ca8dd3: mov    rax,QWORD PTR [rdi]
    0x2ca8dd6: call   QWORD PTR [rax+0x10]
    0x2ca8dd9: cmp    eax,r14d
    0x2ca8ddc: jne    2ca8e0d
    0x2ca8dde: test   r13d,r13d
    0x2ca8de1: je     2ca8df1
    0x2ca8de3: mov    rdi,QWORD PTR [rbx]
    0x2ca8de6: mov    rax,QWORD PTR [rdi]
    0x2ca8de9: call   QWORD PTR [rax+0x18]
    0x2ca8dec: cmp    eax,r13d
    0x2ca8def: jne    2ca8e0d
    0x2ca8df1: mov    rdi,QWORD PTR [rbx]
    0x2ca8df4: mov    rax,QWORD PTR [rdi]
    0x2ca8df7: call   QWORD PTR [rax+0x58]
    0x2ca8dfa: mov    rdi,rax
    0x2ca8dfd: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2ca8e02: xor    ecx,ecx
    0x2ca8e04: cmp    DWORD PTR [rsp+0x4],eax
    0x2ca8e08: sete   cl
    0x2ca8e0b: add    ebp,ecx
    0x2ca8e0d: add    rbx,0x8
    0x2ca8e11: cmp    r12,rbx
    0x2ca8e14: jne    2ca8dd0
    0x2ca8e16: test   ebp,ebp
    0x2ca8e18: jle    2ca8ee0
    0x2ca8e1e: xor    edx,edx
    0x2ca8e20: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca8e25: mov    esi,ebp
    0x2ca8e27: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca8e2c: mov    rbp,QWORD PTR [rsp+0x10]
    0x2ca8e31: mov    rdi,rbp
    0x2ca8e34: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2ca8e39: mov    rbx,rax
    0x2ca8e3c: mov    rdi,rbp
    0x2ca8e3f: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2ca8e44: mov    rbp,rax
    0x2ca8e47: cmp    rbx,rbp
    0x2ca8e4a: je     2ca8ed9
    0x2ca8e50: mov    r15d,0x1
    0x2ca8e56: cs nop WORD PTR [rax+rax*1+0x0]
    0x2ca8e60: mov    rdi,QWORD PTR [rbx]
    0x2ca8e63: mov    rax,QWORD PTR [rdi]
    0x2ca8e66: call   QWORD PTR [rax+0x10]
    0x2ca8e69: cmp    eax,r14d
    0x2ca8e6c: jne    2ca8ed0
    0x2ca8e6e: test   r13d,r13d
    0x2ca8e71: je     2ca8e81
    0x2ca8e73: mov    rdi,QWORD PTR [rbx]
    0x2ca8e76: mov    rax,QWORD PTR [rdi]
    0x2ca8e79: call   QWORD PTR [rax+0x18]
    0x2ca8e7c: cmp    eax,r13d
    0x2ca8e7f: jne    2ca8ed0
    0x2ca8e81: mov    rdi,QWORD PTR [rbx]
    0x2ca8e84: mov    rax,QWORD PTR [rdi]
    0x2ca8e87: call   QWORD PTR [rax+0x58]
    0x2ca8e8a: mov    rdi,rax
    0x2ca8e8d: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2ca8e92: cmp    DWORD PTR [rsp+0x4],eax
    0x2ca8e96: jne    2ca8ed0
    0x2ca8e98: mov    rsi,QWORD PTR [rbx]
    0x2ca8e9b: mov    r12,rbp
    0x2ca8e9e: mov    rbp,QWORD PTR [rsp+0x8]
    0x2ca8ea3: mov    rdi,rbp
    0x2ca8ea6: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca8eab: mov    esi,0xfffffffe
    0x2ca8eb0: mov    rdi,rbp
    0x2ca8eb3: mov    rbp,r12
    0x2ca8eb6: mov    edx,r15d
    0x2ca8eb9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ca8ebe: add    r15d,0x1
    0x2ca8ec2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ca8ed0: add    rbx,0x8
    0x2ca8ed4: cmp    rbp,rbx
    0x2ca8ed7: jne    2ca8e60
    0x2ca8ed9: mov    eax,0x1
    0x2ca8ede: jmp    2ca8ee2
    0x2ca8ee0: xor    eax,eax
    0x2ca8ee2: add    rsp,0x18
    0x2ca8ee6: pop    rbx
    0x2ca8ee7: pop    r12
    0x2ca8ee9: pop    r13
    0x2ca8eeb: pop    r14
    0x2ca8eed: pop    r15
    0x2ca8eef: pop    rbp
    0x2ca8ef0: ret
    */
    throw "TODO: reconstruct 0x2ca8ce0";
}
// XP2 pending 0x2ca9360
int32 GameCore::Lua::IDeal::lGetItemParent(lua_State * L) {
    /* XP2 assembly
    0x2ca9360: push   r14
    0x2ca9362: push   rbx
    0x2ca9363: push   rax
    0x2ca9364: mov    rbx,rdi
    0x2ca9367: mov    esi,0x1
    0x2ca936c: mov    edx,0x1
    0x2ca9371: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9376: mov    r14,rax
    0x2ca9379: call   1f21660 <GameCore::Lua::IDealItem::GetTypeName()@plt>
    0x2ca937e: mov    esi,0x2
    0x2ca9383: mov    rdi,rbx
    0x2ca9386: mov    rdx,rax
    0x2ca9389: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ca938e: mov    esi,0x2
    0x2ca9393: test   al,al
    0x2ca9395: je     2ca93ab
    0x2ca9397: mov    edx,0x1
    0x2ca939c: mov    rdi,rbx
    0x2ca939f: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca93a4: test   rax,rax
    0x2ca93a7: jne    2ca93c2
    0x2ca93a9: jmp    2ca93e4
    0x2ca93ab: mov    rdi,rbx
    0x2ca93ae: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca93b3: mov    rdi,r14
    0x2ca93b6: mov    esi,eax
    0x2ca93b8: call   1f51d60 <GameCore::Diplomacy::Deal::Instance::EditItemByID(unsigned int)@plt>
    0x2ca93bd: test   rax,rax
    0x2ca93c0: je     2ca93e4
    0x2ca93c2: mov    rdi,r14
    0x2ca93c5: mov    rsi,rax
    0x2ca93c8: call   1f38b40 <GameCore::Diplomacy::Deal::Instance::EditItemParent(GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca93cd: test   rax,rax
    0x2ca93d0: je     2ca93e4
    0x2ca93d2: mov    rdi,rbx
    0x2ca93d5: mov    rsi,rax
    0x2ca93d8: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca93dd: mov    eax,0x1
    0x2ca93e2: jmp    2ca93e6
    0x2ca93e4: xor    eax,eax
    0x2ca93e6: add    rsp,0x8
    0x2ca93ea: pop    rbx
    0x2ca93eb: pop    r14
    0x2ca93ed: ret
    */
    throw "TODO: reconstruct 0x2ca9360";
}
// XP2 pending 0x2ca93f0
int32 GameCore::Lua::IDeal::lItems(lua_State * L) {
    /* XP2 assembly
    0x2ca93f0: push   rbx
    0x2ca93f1: mov    rbx,rdi
    0x2ca93f4: mov    esi,0x1
    0x2ca93f9: xor    edx,edx
    0x2ca93fb: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca9400: mov    rsi,QWORD PTR [rip+0xe787b1]        # 3b21bb8 <GameCore::Lua::IDeal::lItemsAux(lua_State*)+0xe78768>
    0x2ca9407: lea    rcx,[rip+0x2d2634]        # 2f7ba42 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d2>
    0x2ca940e: mov    edx,0x1
    0x2ca9413: xor    r8d,r8d
    0x2ca9416: mov    rdi,rbx
    0x2ca9419: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca941e: mov    esi,0x1
    0x2ca9423: mov    rdi,rbx
    0x2ca9426: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca942b: mov    eax,0x2
    0x2ca9430: pop    rbx
    0x2ca9431: ret
    */
    throw "TODO: reconstruct 0x2ca93f0";
}
// XP2 pending 0x2ca9450
int32 GameCore::Lua::IDeal::lItemsAux(lua_State * L) {
    /* XP2 assembly
    0x2ca9450: push   rbp
    0x2ca9451: push   r15
    0x2ca9453: push   r14
    0x2ca9455: push   r12
    0x2ca9457: push   rbx
    0x2ca9458: mov    rbx,rdi
    0x2ca945b: mov    r15d,0x1
    0x2ca9461: mov    esi,0x1
    0x2ca9466: mov    edx,0x1
    0x2ca946b: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9470: mov    rbp,rax
    0x2ca9473: mov    esi,0xffffd8ed
    0x2ca9478: mov    rdi,rbx
    0x2ca947b: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca9480: mov    rdi,rbx
    0x2ca9483: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ca9488: mov    r14d,eax
    0x2ca948b: mov    edx,0x1
    0x2ca9490: mov    rdi,rbx
    0x2ca9493: mov    esi,r14d
    0x2ca9496: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2ca949b: mov    rdi,rbp
    0x2ca949e: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x2ca94a3: mov    rbp,rax
    0x2ca94a6: mov    esi,0xffffffff
    0x2ca94ab: mov    rdi,rbx
    0x2ca94ae: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ca94b3: test   eax,eax
    0x2ca94b5: jle    2ca94e4
    0x2ca94b7: mov    esi,0xffffffff
    0x2ca94bc: mov    rdi,rbx
    0x2ca94bf: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca94c4: mov    r15d,eax
    0x2ca94c7: mov    rdi,rbp
    0x2ca94ca: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2ca94cf: cmp    eax,r15d
    0x2ca94d2: jle    2ca94ff
    0x2ca94d4: mov    rdi,rbp
    0x2ca94d7: mov    esi,r15d
    0x2ca94da: call   1e6cd30 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int) const@plt>
    0x2ca94df: mov    r12,QWORD PTR [rax]
    0x2ca94e2: jmp    2ca9502
    0x2ca94e4: mov    rdi,rbp
    0x2ca94e7: call   1ec0aa0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::size() const@plt>
    0x2ca94ec: test   eax,eax
    0x2ca94ee: je     2ca9552
    0x2ca94f0: xor    esi,esi
    0x2ca94f2: mov    rdi,rbp
    0x2ca94f5: call   1e6cd30 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::at(unsigned int) const@plt>
    0x2ca94fa: mov    r12,QWORD PTR [rax]
    0x2ca94fd: jmp    2ca9506
    0x2ca94ff: xor    r12d,r12d
    0x2ca9502: add    r15d,0x1
    0x2ca9506: mov    ebp,0x1
    0x2ca950b: mov    esi,0x1
    0x2ca9510: mov    rdi,rbx
    0x2ca9513: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca9518: mov    rdi,rbx
    0x2ca951b: mov    esi,r15d
    0x2ca951e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca9523: mov    edx,0x1
    0x2ca9528: mov    rdi,rbx
    0x2ca952b: mov    esi,r14d
    0x2ca952e: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ca9533: test   r12,r12
    0x2ca9536: je     2ca9545
    0x2ca9538: mov    rdi,rbx
    0x2ca953b: mov    rsi,r12
    0x2ca953e: call   1ece900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::Push(lua_State*, GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x2ca9543: jmp    2ca9547
    0x2ca9545: xor    ebp,ebp
    0x2ca9547: mov    eax,ebp
    0x2ca9549: pop    rbx
    0x2ca954a: pop    r12
    0x2ca954c: pop    r14
    0x2ca954e: pop    r15
    0x2ca9550: pop    rbp
    0x2ca9551: ret
    0x2ca9552: xor    r12d,r12d
    0x2ca9555: jmp    2ca9506
    */
    throw "TODO: reconstruct 0x2ca9450";
}
#endif // XP2 scaffold
