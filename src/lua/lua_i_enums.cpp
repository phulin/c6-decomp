
#if 0 // XP2 scaffold
// GameCore::Lua::IEnums
// XP2 pending 0x2cac3a0
void GameCore::Lua::IEnums::Register(lua_State * L) {
    /* XP2 assembly
    0x2cac3a0: mov    rsi,QWORD PTR [rip+0xe64929]        # 3b10cd0 <GameCore::Lua::IEnums::pRegister(lua_State*)+0xe64920>
    0x2cac3a7: xor    edx,edx
    0x2cac3a9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cac3a0";
}
// XP2 pending 0x2cb14f0
void GameCore::Lua::IEnums::RegisterForUI(lua_State * L) {
    /* XP2 assembly
    0x2cb14f0: mov    rsi,QWORD PTR [rip+0xe5f7d9]        # 3b10cd0 <GameCore::Lua::IEnums::pRegister(lua_State*)+0xe64920>
    0x2cb14f7: xor    edx,edx
    0x2cb14f9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cb14f0";
}
// XP2 pending 0x2cac3b0
int GameCore::Lua::IEnums::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cac3b0: push   rbp
    0x2cac3b1: push   r15
    0x2cac3b3: push   r14
    0x2cac3b5: push   r13
    0x2cac3b7: push   r12
    0x2cac3b9: push   rbx
    0x2cac3ba: push   rax
    0x2cac3bb: mov    rbx,rdi
    0x2cac3be: lea    rsi,[rip+0x2cf8cf]        # 2f7bc94 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x424>
    0x2cac3c5: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac3ca: lea    rsi,[rip+0x2cf8cf]        # 2f7bca0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x430>
    0x2cac3d1: mov    edx,0x40
    0x2cac3d6: mov    rdi,rbx
    0x2cac3d9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac3de: lea    rsi,[rip+0x2cf8c7]        # 2f7bcac <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x43c>
    0x2cac3e5: mov    edx,0x16
    0x2cac3ea: mov    rdi,rbx
    0x2cac3ed: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac3f2: mov    rdi,rbx
    0x2cac3f5: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cac3fa: lea    rsi,[rip+0x2cf8ba]        # 2f7bcbb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x44b>
    0x2cac401: mov    rdi,rbx
    0x2cac404: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac409: lea    rsi,[rip+0x15ea3c]        # 2e0ae4c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xac>
    0x2cac410: mov    edx,0xffffffff
    0x2cac415: mov    rdi,rbx
    0x2cac418: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac41d: lea    rsi,[rip+0x1861ad]        # 2e325d1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xe1>
    0x2cac424: xor    edx,edx
    0x2cac426: mov    rdi,rbx
    0x2cac429: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac42e: lea    rsi,[rip+0x14e8da]        # 2dfad0f <_fini+0xd3b>
    0x2cac435: mov    edx,0x1
    0x2cac43a: mov    rdi,rbx
    0x2cac43d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac442: lea    rsi,[rip+0x1eb3f9]        # 2e97842 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2112>
    0x2cac449: mov    edx,0x2
    0x2cac44e: mov    rdi,rbx
    0x2cac451: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac456: lea    rsi,[rip+0x2cf86a]        # 2f7bcc7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x457>
    0x2cac45d: mov    edx,0x3
    0x2cac462: mov    rdi,rbx
    0x2cac465: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac46a: lea    rsi,[rip+0x2cf866]        # 2f7bcd7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x467>
    0x2cac471: mov    edx,0x4
    0x2cac476: mov    rdi,rbx
    0x2cac479: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac47e: lea    rsi,[rip+0x2cf85f]        # 2f7bce4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x474>
    0x2cac485: mov    edx,0x5
    0x2cac48a: mov    rdi,rbx
    0x2cac48d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac492: mov    rdi,rbx
    0x2cac495: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cac49a: lea    rsi,[rip+0x2cf854]        # 2f7bcf5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x485>
    0x2cac4a1: mov    rdi,rbx
    0x2cac4a4: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac4a9: lea    rsi,[rip+0x2cf853]        # 2f7bd03 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x493>
    0x2cac4b0: mov    edx,0xffffffff
    0x2cac4b5: mov    rdi,rbx
    0x2cac4b8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac4bd: lea    rsi,[rip+0x2cf84b]        # 2f7bd0f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x49f>
    0x2cac4c4: mov    edx,0x6b25012e
    0x2cac4c9: mov    rdi,rbx
    0x2cac4cc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac4d1: lea    rsi,[rip+0x2cf846]        # 2f7bd1e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4ae>
    0x2cac4d8: mov    edx,0x47c048b
    0x2cac4dd: mov    rdi,rbx
    0x2cac4e0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac4e5: lea    rsi,[rip+0x2cf840]        # 2f7bd2c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4bc>
    0x2cac4ec: mov    edx,0x24a74eb
    0x2cac4f1: mov    rdi,rbx
    0x2cac4f4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac4f9: lea    rsi,[rip+0x2cf83b]        # 2f7bd3b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4cb>
    0x2cac500: mov    edx,0xb29e7722
    0x2cac505: mov    rdi,rbx
    0x2cac508: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac50d: lea    rsi,[rip+0x2cf835]        # 2f7bd49 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4d9>
    0x2cac514: mov    edx,0xd0aed661
    0x2cac519: mov    rdi,rbx
    0x2cac51c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac521: lea    rsi,[rip+0x2cf831]        # 2f7bd59 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4e9>
    0x2cac528: mov    edx,0x5ff1bbdf
    0x2cac52d: mov    rdi,rbx
    0x2cac530: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac535: lea    rsi,[rip+0x2cf830]        # 2f7bd6c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4fc>
    0x2cac53c: mov    edx,0x490cc8e1
    0x2cac541: mov    rdi,rbx
    0x2cac544: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac549: mov    rdi,rbx
    0x2cac54c: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cac551: lea    rsi,[rip+0x2cf84c]        # 2f7bda4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x534>
    0x2cac558: mov    rdi,rbx
    0x2cac55b: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac560: lea    rsi,[rip+0x2cf818]        # 2f7bd7f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x50f>
    0x2cac567: mov    edx,0xffffffff
    0x2cac56c: mov    rdi,rbx
    0x2cac56f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac574: lea    rsi,[rip+0x2cf861]        # 2f7bddc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x56c>
    0x2cac57b: xor    edx,edx
    0x2cac57d: mov    rdi,rbx
    0x2cac580: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac585: lea    rsi,[rip+0x28a87f]        # 2f36e0b <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x5cb>
    0x2cac58c: mov    edx,0x1
    0x2cac591: mov    rdi,rbx
    0x2cac594: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac599: lea    rsi,[rip+0x2cf854]        # 2f7bdf4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x584>
    0x2cac5a0: mov    edx,0x2
    0x2cac5a5: mov    rdi,rbx
    0x2cac5a8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac5ad: lea    rsi,[rip+0x2cf86c]        # 2f7be20 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x5b0>
    0x2cac5b4: mov    edx,0x3
    0x2cac5b9: mov    rdi,rbx
    0x2cac5bc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac5c1: lea    rsi,[rip+0x28a888]        # 2f36e50 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x610>
    0x2cac5c8: mov    edx,0x4
    0x2cac5cd: mov    rdi,rbx
    0x2cac5d0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac5d5: lea    rsi,[rip+0x2cf85c]        # 2f7be38 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x5c8>
    0x2cac5dc: mov    edx,0x5
    0x2cac5e1: mov    rdi,rbx
    0x2cac5e4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac5e9: lea    rsi,[rip+0x2cf79c]        # 2f7bd8c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x51c>
    0x2cac5f0: mov    edx,0x6
    0x2cac5f5: mov    rdi,rbx
    0x2cac5f8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac5fd: mov    rdi,rbx
    0x2cac600: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cac605: lea    rsi,[rip+0x2cf794]        # 2f7bda0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x530>
    0x2cac60c: mov    rdi,rbx
    0x2cac60f: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac614: lea    rsi,[rip+0x2cf798]        # 2f7bdb3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x543>
    0x2cac61b: mov    edx,0xffffffff
    0x2cac620: mov    rdi,rbx
    0x2cac623: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac628: lea    rsi,[rip+0x2cf795]        # 2f7bdc4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x554>
    0x2cac62f: xor    edx,edx
    0x2cac631: mov    rdi,rbx
    0x2cac634: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac639: lea    rsi,[rip+0x2cf798]        # 2f7bdd8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x568>
    0x2cac640: mov    edx,0x1
    0x2cac645: mov    rdi,rbx
    0x2cac648: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac64d: lea    rsi,[rip+0x2cf79c]        # 2f7bdf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x580>
    0x2cac654: mov    edx,0x2
    0x2cac659: mov    rdi,rbx
    0x2cac65c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac661: lea    rsi,[rip+0x2cf7a0]        # 2f7be08 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x598>
    0x2cac668: mov    edx,0x3
    0x2cac66d: mov    rdi,rbx
    0x2cac670: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac675: lea    rsi,[rip+0x2cf7a0]        # 2f7be1c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x5ac>
    0x2cac67c: mov    edx,0x4
    0x2cac681: mov    rdi,rbx
    0x2cac684: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac689: lea    rsi,[rip+0x2cf7a4]        # 2f7be34 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x5c4>
    0x2cac690: mov    edx,0x5
    0x2cac695: mov    rdi,rbx
    0x2cac698: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac69d: lea    rsi,[rip+0x2cf7a8]        # 2f7be4c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x5dc>
    0x2cac6a4: mov    edx,0x6
    0x2cac6a9: mov    rdi,rbx
    0x2cac6ac: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac6b1: lea    rsi,[rip+0x2cf7ac]        # 2f7be64 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x5f4>
    0x2cac6b8: mov    edx,0x1
    0x2cac6bd: mov    rdi,rbx
    0x2cac6c0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac6c5: lea    rsi,[rip+0x2cf7b1]        # 2f7be7d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x60d>
    0x2cac6cc: mov    edx,0x2
    0x2cac6d1: mov    rdi,rbx
    0x2cac6d4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac6d9: lea    rsi,[rip+0x2cf7b6]        # 2f7be96 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x626>
    0x2cac6e0: mov    edx,0x4
    0x2cac6e5: mov    rdi,rbx
    0x2cac6e8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac6ed: lea    rsi,[rip+0x2cf7bf]        # 2f7beb3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x643>
    0x2cac6f4: mov    edx,0x8
    0x2cac6f9: mov    rdi,rbx
    0x2cac6fc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac701: lea    rsi,[rip+0x2cf7c8]        # 2f7bed0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x660>
    0x2cac708: mov    edx,0x10
    0x2cac70d: mov    rdi,rbx
    0x2cac710: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac715: lea    rsi,[rip+0x2cf7d1]        # 2f7beed <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x67d>
    0x2cac71c: mov    edx,0x20
    0x2cac721: mov    rdi,rbx
    0x2cac724: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac729: mov    rdi,rbx
    0x2cac72c: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cac731: lea    rsi,[rip+0x191aaa]        # 2e3e1e2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x85c2>
    0x2cac738: mov    rdi,rbx
    0x2cac73b: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac740: lea    rsi,[rip+0x2cf7c3]        # 2f7bf0a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x69a>
    0x2cac747: mov    edx,0xffffffff
    0x2cac74c: mov    rdi,rbx
    0x2cac74f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac754: lea    rsi,[rip+0x2cf7be]        # 2f7bf19 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x6a9>
    0x2cac75b: mov    edx,0xfff6ad73
    0x2cac760: mov    rdi,rbx
    0x2cac763: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac768: lea    rsi,[rip+0x2cf7bd]        # 2f7bf2c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x6bc>
    0x2cac76f: mov    edx,0x66241e7b
    0x2cac774: mov    rdi,rbx
    0x2cac777: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac77c: lea    rsi,[rip+0x2cf7be]        # 2f7bf41 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x6d1>
    0x2cac783: mov    edx,0xd49dbf8f
    0x2cac788: mov    rdi,rbx
    0x2cac78b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac790: lea    rsi,[rip+0x2cf7c8]        # 2f7bf5f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x6ef>
    0x2cac797: mov    edx,0x76a31604
    0x2cac79c: mov    rdi,rbx
    0x2cac79f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac7a4: lea    rsi,[rip+0x2cf7c6]        # 2f7bf71 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x701>
    0x2cac7ab: mov    edx,0xc345363f
    0x2cac7b0: mov    rdi,rbx
    0x2cac7b3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac7b8: lea    rsi,[rip+0x2cf7c8]        # 2f7bf87 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x717>
    0x2cac7bf: mov    edx,0xb68a2b28
    0x2cac7c4: mov    rdi,rbx
    0x2cac7c7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac7cc: lea    rsi,[rip+0x2cf7c9]        # 2f7bf9c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x72c>
    0x2cac7d3: mov    edx,0x895f2b5e
    0x2cac7d8: mov    rdi,rbx
    0x2cac7db: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac7e0: lea    rsi,[rip+0x2cf7cb]        # 2f7bfb2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x742>
    0x2cac7e7: mov    edx,0x536178f1
    0x2cac7ec: mov    rdi,rbx
    0x2cac7ef: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac7f4: lea    rsi,[rip+0x2cf7cb]        # 2f7bfc6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x756>
    0x2cac7fb: mov    edx,0xad622ff5
    0x2cac800: mov    rdi,rbx
    0x2cac803: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac808: lea    rsi,[rip+0x2cf7ce]        # 2f7bfdd <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x76d>
    0x2cac80f: mov    edx,0x1601cacc
    0x2cac814: mov    rdi,rbx
    0x2cac817: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac81c: lea    rsi,[rip+0x2cf7cf]        # 2f7bff2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x782>
    0x2cac823: mov    edx,0xe6d72764
    0x2cac828: mov    rdi,rbx
    0x2cac82b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac830: lea    rsi,[rip+0x2cf7df]        # 2f7c016 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x7a6>
    0x2cac837: mov    edx,0x2403a7a2
    0x2cac83c: mov    rdi,rbx
    0x2cac83f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac844: lea    rsi,[rip+0x2cf7e2]        # 2f7c02d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x7bd>
    0x2cac84b: mov    edx,0x52ab403e
    0x2cac850: mov    rdi,rbx
    0x2cac853: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac858: lea    rsi,[rip+0x2cf7e6]        # 2f7c045 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x7d5>
    0x2cac85f: mov    edx,0x26009007
    0x2cac864: mov    rdi,rbx
    0x2cac867: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac86c: lea    rsi,[rip+0x2cf7ea]        # 2f7c05d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x7ed>
    0x2cac873: mov    edx,0x49a17d1
    0x2cac878: mov    rdi,rbx
    0x2cac87b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac880: lea    rsi,[rip+0x2cf7f0]        # 2f7c077 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x807>
    0x2cac887: mov    edx,0xc49926ac
    0x2cac88c: mov    rdi,rbx
    0x2cac88f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac894: lea    rsi,[rip+0x2cf7f5]        # 2f7c090 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x820>
    0x2cac89b: mov    edx,0x4de4292b
    0x2cac8a0: mov    rdi,rbx
    0x2cac8a3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac8a8: lea    rsi,[rip+0x2cf7f8]        # 2f7c0a7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x837>
    0x2cac8af: mov    edx,0x6305dd79
    0x2cac8b4: mov    rdi,rbx
    0x2cac8b7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac8bc: lea    rsi,[rip+0x2cf7f8]        # 2f7c0bb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x84b>
    0x2cac8c3: mov    edx,0x35283dd0
    0x2cac8c8: mov    rdi,rbx
    0x2cac8cb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac8d0: lea    rsi,[rip+0x2cf7fd]        # 2f7c0d4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x864>
    0x2cac8d7: mov    edx,0x971e8b56
    0x2cac8dc: mov    rdi,rbx
    0x2cac8df: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac8e4: lea    rsi,[rip+0x2cf7fe]        # 2f7c0e9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x879>
    0x2cac8eb: mov    edx,0xfbc552df
    0x2cac8f0: mov    rdi,rbx
    0x2cac8f3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac8f8: lea    rsi,[rip+0x2cf801]        # 2f7c100 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x890>
    0x2cac8ff: mov    edx,0x3bda8bb9
    0x2cac904: mov    rdi,rbx
    0x2cac907: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac90c: lea    rsi,[rip+0x2cf802]        # 2f7c115 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x8a5>
    0x2cac913: mov    edx,0xa6fe45c4
    0x2cac918: mov    rdi,rbx
    0x2cac91b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac920: lea    rsi,[rip+0x2cf808]        # 2f7c12f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x8bf>
    0x2cac927: mov    edx,0x569de29b
    0x2cac92c: mov    rdi,rbx
    0x2cac92f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac934: lea    rsi,[rip+0x2cf812]        # 2f7c14d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x8dd>
    0x2cac93b: mov    edx,0xf2750f18
    0x2cac940: mov    rdi,rbx
    0x2cac943: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac948: lea    rsi,[rip+0x2cf815]        # 2f7c164 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x8f4>
    0x2cac94f: mov    edx,0xa136e882
    0x2cac954: mov    rdi,rbx
    0x2cac957: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac95c: lea    rsi,[rip+0x2cf812]        # 2f7c175 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x905>
    0x2cac963: mov    edx,0xe902fdb8
    0x2cac968: mov    rdi,rbx
    0x2cac96b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac970: lea    rsi,[rip+0x2cf80e]        # 2f7c185 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x915>
    0x2cac977: mov    edx,0x73ce4e3b
    0x2cac97c: mov    rdi,rbx
    0x2cac97f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac984: mov    rdi,rbx
    0x2cac987: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cac98c: lea    rsi,[rip+0x2cf809]        # 2f7c19c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x92c>
    0x2cac993: mov    rdi,rbx
    0x2cac996: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cac99b: lea    rsi,[rip+0x2cf80e]        # 2f7c1b0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x940>
    0x2cac9a2: mov    edx,0xffffffff
    0x2cac9a7: mov    rdi,rbx
    0x2cac9aa: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac9af: lea    rsi,[rip+0x167603]        # 2e13fb9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2509>
    0x2cac9b6: xor    edx,edx
    0x2cac9b8: mov    rdi,rbx
    0x2cac9bb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac9c0: lea    rsi,[rip+0x2cf7f6]        # 2f7c1bd <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x94d>
    0x2cac9c7: mov    edx,0x1
    0x2cac9cc: mov    rdi,rbx
    0x2cac9cf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac9d4: lea    rsi,[rip+0x2cf7f4]        # 2f7c1cf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x95f>
    0x2cac9db: mov    edx,0x2
    0x2cac9e0: mov    rdi,rbx
    0x2cac9e3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac9e8: lea    rsi,[rip+0x2cf7f6]        # 2f7c1e5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x975>
    0x2cac9ef: mov    edx,0x3
    0x2cac9f4: mov    rdi,rbx
    0x2cac9f7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cac9fc: lea    rsi,[rip+0x2cf7fb]        # 2f7c1fe <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x98e>
    0x2caca03: mov    edx,0x4
    0x2caca08: mov    rdi,rbx
    0x2caca0b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca10: lea    rsi,[rip+0x2cf7fa]        # 2f7c211 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x9a1>
    0x2caca17: mov    edx,0x5
    0x2caca1c: mov    rdi,rbx
    0x2caca1f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca24: lea    rsi,[rip+0x2cf7ff]        # 2f7c22a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x9ba>
    0x2caca2b: mov    edx,0x6
    0x2caca30: mov    rdi,rbx
    0x2caca33: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca38: lea    rsi,[rip+0x2cf7fb]        # 2f7c23a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x9ca>
    0x2caca3f: mov    edx,0x7
    0x2caca44: mov    rdi,rbx
    0x2caca47: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca4c: lea    rsi,[rip+0x2cf7fe]        # 2f7c251 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x9e1>
    0x2caca53: mov    edx,0x8
    0x2caca58: mov    rdi,rbx
    0x2caca5b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca60: lea    rsi,[rip+0x2cf7fc]        # 2f7c263 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x9f3>
    0x2caca67: mov    edx,0x9
    0x2caca6c: mov    rdi,rbx
    0x2caca6f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca74: mov    rdi,rbx
    0x2caca77: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caca7c: lea    rsi,[rip+0x2cf7f1]        # 2f7c274 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa04>
    0x2caca83: mov    rdi,rbx
    0x2caca86: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caca8b: lea    rsi,[rip+0x2cf7f7]        # 2f7c289 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa19>
    0x2caca92: mov    edx,0xffffffff
    0x2caca97: mov    rdi,rbx
    0x2caca9a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caca9f: lea    rsi,[rip+0x2cf7f6]        # 2f7c29c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa2c>
    0x2cacaa6: mov    edx,0x5953bf98
    0x2cacaab: mov    rdi,rbx
    0x2cacaae: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacab3: lea    rsi,[rip+0x2cf806]        # 2f7c2c0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa50>
    0x2cacaba: mov    edx,0xc819e0a3
    0x2cacabf: mov    rdi,rbx
    0x2cacac2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacac7: lea    rsi,[rip+0x2cf814]        # 2f7c2e2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa72>
    0x2cacace: mov    edx,0xf8705d00
    0x2cacad3: mov    rdi,rbx
    0x2cacad6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacadb: lea    rsi,[rip+0x2cf81d]        # 2f7c2ff <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xa8f>
    0x2cacae2: mov    edx,0xe96ca959
    0x2cacae7: mov    rdi,rbx
    0x2cacaea: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacaef: lea    rsi,[rip+0x2cf820]        # 2f7c316 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xaa6>
    0x2cacaf6: mov    edx,0xc25143f9
    0x2cacafb: mov    rdi,rbx
    0x2cacafe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb03: lea    rsi,[rip+0x2cf82c]        # 2f7c336 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xac6>
    0x2cacb0a: mov    edx,0x7530bd65
    0x2cacb0f: mov    rdi,rbx
    0x2cacb12: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb17: lea    rsi,[rip+0x2cf837]        # 2f7c355 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xae5>
    0x2cacb1e: mov    edx,0x3d5ff1a2
    0x2cacb23: mov    rdi,rbx
    0x2cacb26: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb2b: lea    rsi,[rip+0x2cf843]        # 2f7c375 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb05>
    0x2cacb32: mov    edx,0xc1a005d2
    0x2cacb37: mov    rdi,rbx
    0x2cacb3a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb3f: lea    rsi,[rip+0x2cf852]        # 2f7c398 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb28>
    0x2cacb46: mov    edx,0xbcfe99b8
    0x2cacb4b: mov    rdi,rbx
    0x2cacb4e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb53: lea    rsi,[rip+0x2cf860]        # 2f7c3ba <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb4a>
    0x2cacb5a: mov    edx,0x112d393
    0x2cacb5f: mov    rdi,rbx
    0x2cacb62: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb67: mov    rdi,rbx
    0x2cacb6a: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cacb6f: lea    rsi,[rip+0x2cf868]        # 2f7c3de <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb6e>
    0x2cacb76: mov    rdi,rbx
    0x2cacb79: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cacb7e: lea    rsi,[rip+0x2cf86e]        # 2f7c3f3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb83>
    0x2cacb85: xor    edx,edx
    0x2cacb87: mov    rdi,rbx
    0x2cacb8a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacb8f: lea    rsi,[rip+0x2cf871]        # 2f7c407 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xb97>
    0x2cacb96: mov    edx,0xf1ff2b17
    0x2cacb9b: mov    rdi,rbx
    0x2cacb9e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacba3: lea    rsi,[rip+0x2cf877]        # 2f7c421 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xbb1>
    0x2cacbaa: mov    edx,0x9bf97d5
    0x2cacbaf: mov    rdi,rbx
    0x2cacbb2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacbb7: lea    rsi,[rip+0x2cf87b]        # 2f7c439 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xbc9>
    0x2cacbbe: mov    edx,0x62a2365
    0x2cacbc3: mov    rdi,rbx
    0x2cacbc6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacbcb: lea    rsi,[rip+0x2cf88a]        # 2f7c45c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xbec>
    0x2cacbd2: mov    edx,0x86bfebd1
    0x2cacbd7: mov    rdi,rbx
    0x2cacbda: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacbdf: lea    rsi,[rip+0x2cf88d]        # 2f7c473 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc03>
    0x2cacbe6: mov    edx,0xc44c30ae
    0x2cacbeb: mov    rdi,rbx
    0x2cacbee: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacbf3: lea    rsi,[rip+0x2cf89d]        # 2f7c497 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc27>
    0x2cacbfa: mov    edx,0x57bcfe42
    0x2cacbff: mov    rdi,rbx
    0x2cacc02: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc07: lea    rsi,[rip+0x2cf8b5]        # 2f7c4c3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc53>
    0x2cacc0e: mov    edx,0xf510ddc3
    0x2cacc13: mov    rdi,rbx
    0x2cacc16: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc1b: lea    rsi,[rip+0x2cf8c5]        # 2f7c4e7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc77>
    0x2cacc22: mov    edx,0xfb6f82a8
    0x2cacc27: mov    rdi,rbx
    0x2cacc2a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc2f: lea    rsi,[rip+0x2cf8d8]        # 2f7c50e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc9e>
    0x2cacc36: mov    edx,0xa0064eea
    0x2cacc3b: mov    rdi,rbx
    0x2cacc3e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc43: lea    rsi,[rip+0x2cf8e5]        # 2f7c52f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xcbf>
    0x2cacc4a: mov    edx,0xf7228303
    0x2cacc4f: mov    rdi,rbx
    0x2cacc52: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc57: lea    rsi,[rip+0x2cf8f7]        # 2f7c555 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xce5>
    0x2cacc5e: mov    edx,0x9be487a6
    0x2cacc63: mov    rdi,rbx
    0x2cacc66: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc6b: lea    rsi,[rip+0x2cf8fd]        # 2f7c56f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xcff>
    0x2cacc72: mov    edx,0xe162694f
    0x2cacc77: mov    rdi,rbx
    0x2cacc7a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc7f: lea    rsi,[rip+0x2cf905]        # 2f7c58b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd1b>
    0x2cacc86: mov    edx,0xa94fbfc2
    0x2cacc8b: mov    rdi,rbx
    0x2cacc8e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacc93: lea    rsi,[rip+0x2cf90b]        # 2f7c5a5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd35>
    0x2cacc9a: mov    edx,0xeef11bf9
    0x2cacc9f: mov    rdi,rbx
    0x2cacca2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacca7: lea    rsi,[rip+0x2cf911]        # 2f7c5bf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd4f>
    0x2caccae: mov    edx,0x7a1a0383
    0x2caccb3: mov    rdi,rbx
    0x2caccb6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caccbb: lea    rsi,[rip+0x2cf92a]        # 2f7c5ec <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd7c>
    0x2caccc2: mov    edx,0x52971241
    0x2caccc7: mov    rdi,rbx
    0x2caccca: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacccf: lea    rsi,[rip+0x2cf93f]        # 2f7c615 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xda5>
    0x2caccd6: mov    edx,0xe78aaf89
    0x2caccdb: mov    rdi,rbx
    0x2caccde: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacce3: lea    rsi,[rip+0x2cf94a]        # 2f7c634 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xdc4>
    0x2caccea: mov    edx,0x169297f
    0x2caccef: mov    rdi,rbx
    0x2caccf2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caccf7: lea    rsi,[rip+0x2cf94d]        # 2f7c64b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xddb>
    0x2caccfe: mov    edx,0x24bd94c9
    0x2cacd03: mov    rdi,rbx
    0x2cacd06: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd0b: lea    rsi,[rip+0x2cf95c]        # 2f7c66e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xdfe>
    0x2cacd12: mov    edx,0x65bb38f4
    0x2cacd17: mov    rdi,rbx
    0x2cacd1a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd1f: lea    rsi,[rip+0x2cf968]        # 2f7c68e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe1e>
    0x2cacd26: mov    edx,0x37acd856
    0x2cacd2b: mov    rdi,rbx
    0x2cacd2e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd33: lea    rsi,[rip+0x2cf97a]        # 2f7c6b4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe44>
    0x2cacd3a: mov    edx,0x4a1de3c5
    0x2cacd3f: mov    rdi,rbx
    0x2cacd42: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd47: lea    rsi,[rip+0x2cf98c]        # 2f7c6da <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe6a>
    0x2cacd4e: mov    edx,0x764af0dc
    0x2cacd53: mov    rdi,rbx
    0x2cacd56: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd5b: lea    rsi,[rip+0x2cf99c]        # 2f7c6fe <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe8e>
    0x2cacd62: mov    edx,0x2e8dba23
    0x2cacd67: mov    rdi,rbx
    0x2cacd6a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd6f: lea    rsi,[rip+0x2cf9a7]        # 2f7c71d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xead>
    0x2cacd76: mov    edx,0xdb118dc0
    0x2cacd7b: mov    rdi,rbx
    0x2cacd7e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd83: lea    rsi,[rip+0x2cf9bb]        # 2f7c745 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xed5>
    0x2cacd8a: mov    edx,0x7014723a
    0x2cacd8f: mov    rdi,rbx
    0x2cacd92: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacd97: lea    rsi,[rip+0x2cf9d2]        # 2f7c770 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf00>
    0x2cacd9e: mov    edx,0x31782ea7
    0x2cacda3: mov    rdi,rbx
    0x2cacda6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacdab: lea    rsi,[rip+0x2cf9e7]        # 2f7c799 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf29>
    0x2cacdb2: mov    edx,0x672ed501
    0x2cacdb7: mov    rdi,rbx
    0x2cacdba: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacdbf: lea    rsi,[rip+0x2cf9f8]        # 2f7c7be <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf4e>
    0x2cacdc6: mov    edx,0xb8251565
    0x2cacdcb: mov    rdi,rbx
    0x2cacdce: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacdd3: mov    rdi,rbx
    0x2cacdd6: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cacddb: lea    rsi,[rip+0x2d1aea]        # 2f7e8cc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x305c>
    0x2cacde2: mov    rdi,rbx
    0x2cacde5: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cacdea: lea    rsi,[rip+0x2cf9f5]        # 2f7c7e6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf76>
    0x2cacdf1: mov    edx,0xffffffff
    0x2cacdf6: mov    rdi,rbx
    0x2cacdf9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacdfe: lea    rsi,[rip+0x2cf9eb]        # 2f7c7f0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf80>
    0x2cace05: mov    edx,0x2cc9a6b5
    0x2cace0a: mov    rdi,rbx
    0x2cace0d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cace12: lea    rsi,[rip+0x2cf9e6]        # 2f7c7ff <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf8f>
    0x2cace19: mov    edx,0xf14e497e
    0x2cace1e: mov    rdi,rbx
    0x2cace21: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cace26: lea    rsi,[rip+0x2cf9e0]        # 2f7c80d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf9d>
    0x2cace2d: mov    edx,0xbdab643d
    0x2cace32: mov    rdi,rbx
    0x2cace35: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cace3a: mov    rdi,rbx
    0x2cace3d: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cace42: lea    rsi,[rip+0x2cf9d7]        # 2f7c820 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xfb0>
    0x2cace49: mov    rdi,rbx
    0x2cace4c: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cace51: lea    r14,[rip+0x1f2e6a]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x2cace58: mov    edx,0xffffffff
    0x2cace5d: mov    rdi,rbx
    0x2cace60: mov    rsi,r14
    0x2cace63: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cace68: mov    rdi,rbx
    0x2cace6b: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cace70: lea    rsi,[rip+0x2cf9b4]        # 2f7c82b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xfbb>
    0x2cace77: mov    rdi,rbx
    0x2cace7a: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cace7f: mov    edx,0xffffffff
    0x2cace84: mov    rdi,rbx
    0x2cace87: mov    rsi,r14
    0x2cace8a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cace8f: mov    rdi,rbx
    0x2cace92: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cace97: lea    rsi,[rip+0x2cf996]        # 2f7c834 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xfc4>
    0x2cace9e: mov    rdi,rbx
    0x2cacea1: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cacea6: mov    edx,0xffffffff
    0x2caceab: mov    rdi,rbx
    0x2caceae: mov    rsi,r14
    0x2caceb1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caceb6: lea    rsi,[rip+0x2cf983]        # 2f7c840 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xfd0>
    0x2cacebd: mov    edx,0x3e8
    0x2cacec2: mov    rdi,rbx
    0x2cacec5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caceca: mov    rdi,rbx
    0x2cacecd: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caced2: lea    rsi,[rip+0x2cf970]        # 2f7c849 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xfd9>
    0x2caced9: mov    rdi,rbx
    0x2cacedc: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cacee1: lea    rsi,[rip+0x164cc1]        # 2e11ba9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf9>
    0x2cacee8: mov    edx,0x5b4ebf7c
    0x2caceed: mov    rdi,rbx
    0x2cacef0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacef5: lea    rsi,[rip+0x2cf960]        # 2f7c85c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xfec>
    0x2cacefc: mov    edx,0xe547bc17
    0x2cacf01: mov    rdi,rbx
    0x2cacf04: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf09: lea    rsi,[rip+0x2cf952]        # 2f7c862 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xff2>
    0x2cacf10: mov    edx,0x1f633b1e
    0x2cacf15: mov    rdi,rbx
    0x2cacf18: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf1d: lea    rsi,[rip+0x2cf949]        # 2f7c86d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xffd>
    0x2cacf24: mov    edx,0x6d0db38f
    0x2cacf29: mov    rdi,rbx
    0x2cacf2c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf31: lea    rsi,[rip+0x2cf942]        # 2f7c87a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x100a>
    0x2cacf38: mov    edx,0x47fd7dd9
    0x2cacf3d: mov    rdi,rbx
    0x2cacf40: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf45: lea    rsi,[rip+0x2cf93f]        # 2f7c88b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x101b>
    0x2cacf4c: mov    edx,0x6faa7868
    0x2cacf51: mov    rdi,rbx
    0x2cacf54: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf59: lea    rsi,[rip+0x2cf947]        # 2f7c8a7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1037>
    0x2cacf60: mov    edx,0xd738b9d6
    0x2cacf65: mov    rdi,rbx
    0x2cacf68: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf6d: lea    rsi,[rip+0x2cf940]        # 2f7c8b4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1044>
    0x2cacf74: mov    edx,0xa00d8824
    0x2cacf79: mov    rdi,rbx
    0x2cacf7c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf81: lea    rsi,[rip+0x2ecf63]        # 2f99eeb <typeinfo name for GameCore::Unit::Operations::XP1::TeleportToCity+0xeb>
    0x2cacf88: mov    edx,0x1d60e778
    0x2cacf8d: mov    rdi,rbx
    0x2cacf90: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacf95: lea    rsi,[rip+0x2cf928]        # 2f7c8c4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1054>
    0x2cacf9c: mov    edx,0x38541ac6
    0x2cacfa1: mov    rdi,rbx
    0x2cacfa4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacfa9: lea    rsi,[rip+0x2cf92f]        # 2f7c8df <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x106f>
    0x2cacfb0: mov    edx,0x6e68aef
    0x2cacfb5: mov    rdi,rbx
    0x2cacfb8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacfbd: lea    rsi,[rip+0x2cf927]        # 2f7c8eb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x107b>
    0x2cacfc4: mov    edx,0x7fdbab5a
    0x2cacfc9: mov    rdi,rbx
    0x2cacfcc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacfd1: lea    rsi,[rip+0x2cf92a]        # 2f7c902 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1092>
    0x2cacfd8: mov    edx,0x9582ab1e
    0x2cacfdd: mov    rdi,rbx
    0x2cacfe0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacfe5: lea    rsi,[rip+0x1f6b9c]        # 2ea3b88 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe458>
    0x2cacfec: mov    edx,0xcfb9b561
    0x2cacff1: mov    rdi,rbx
    0x2cacff4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cacff9: lea    rsi,[rip+0x2cf916]        # 2f7c916 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10a6>
    0x2cad000: mov    edx,0x14153aa4
    0x2cad005: mov    rdi,rbx
    0x2cad008: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad00d: lea    rsi,[rip+0x2cf909]        # 2f7c91d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10ad>
    0x2cad014: mov    edx,0x324e52e7
    0x2cad019: mov    rdi,rbx
    0x2cad01c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad021: lea    rsi,[rip+0x2b913e]        # 2f66166 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x186>
    0x2cad028: mov    edx,0xa590ba46
    0x2cad02d: mov    rdi,rbx
    0x2cad030: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad035: lea    rsi,[rip+0x2cf8e4]        # 2f7c920 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10b0>
    0x2cad03c: mov    edx,0x1124b3d3
    0x2cad041: mov    rdi,rbx
    0x2cad044: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad049: lea    rsi,[rip+0x2927a9]        # 2f3f7f9 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x179>
    0x2cad050: mov    edx,0x5733ac6c
    0x2cad055: mov    rdi,rbx
    0x2cad058: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad05d: lea    rsi,[rip+0x2cf8c3]        # 2f7c927 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10b7>
    0x2cad064: mov    edx,0xd3a6f7e8
    0x2cad069: mov    rdi,rbx
    0x2cad06c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad071: lea    rsi,[rip+0x2d3f97]        # 2f8100f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x84f>
    0x2cad078: mov    edx,0xf4027acc
    0x2cad07d: mov    rdi,rbx
    0x2cad080: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad085: lea    rsi,[rip+0x2cf8a3]        # 2f7c92f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10bf>
    0x2cad08c: mov    edx,0x8374d954
    0x2cad091: mov    rdi,rbx
    0x2cad094: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad099: lea    rsi,[rip+0x2cfdf2]        # 2f7ce92 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1622>
    0x2cad0a0: mov    edx,0x580f2f68
    0x2cad0a5: mov    rdi,rbx
    0x2cad0a8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad0ad: lea    rsi,[rip+0x2cf88c]        # 2f7c940 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10d0>
    0x2cad0b4: mov    edx,0x59047564
    0x2cad0b9: mov    rdi,rbx
    0x2cad0bc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad0c1: lea    rsi,[rip+0x2929ed]        # 2f3fab5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x435>
    0x2cad0c8: mov    edx,0x4885d724
    0x2cad0cd: mov    rdi,rbx
    0x2cad0d0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad0d5: lea    rsi,[rip+0x2cf425]        # 2f7c501 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc91>
    0x2cad0dc: mov    edx,0x9d0292a
    0x2cad0e1: mov    rdi,rbx
    0x2cad0e4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad0e9: lea    rsi,[rip+0x2cf85d]        # 2f7c94d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10dd>
    0x2cad0f0: mov    edx,0xc124d677
    0x2cad0f5: mov    rdi,rbx
    0x2cad0f8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad0fd: lea    rsi,[rip+0x2d3eca]        # 2f80fce <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x80e>
    0x2cad104: mov    edx,0xd1fde2e6
    0x2cad109: mov    rdi,rbx
    0x2cad10c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad111: lea    rsi,[rip+0x2739d5]        # 2f20aed <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x57d>
    0x2cad118: mov    edx,0xb1a33524
    0x2cad11d: mov    rdi,rbx
    0x2cad120: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad125: lea    rsi,[rip+0x273865]        # 2f20991 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x421>
    0x2cad12c: mov    edx,0x8ca367f
    0x2cad131: mov    rdi,rbx
    0x2cad134: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad139: lea    rsi,[rip+0x2cf814]        # 2f7c954 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10e4>
    0x2cad140: mov    edx,0x41df0e9f
    0x2cad145: mov    rdi,rbx
    0x2cad148: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad14d: lea    rsi,[rip+0x1ea955]        # 2e97aa9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2379>
    0x2cad154: mov    edx,0x411ac6df
    0x2cad159: mov    rdi,rbx
    0x2cad15c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad161: lea    rsi,[rip+0x2cf7f4]        # 2f7c95c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10ec>
    0x2cad168: mov    edx,0x886ffcd1
    0x2cad16d: mov    rdi,rbx
    0x2cad170: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad175: lea    rsi,[rip+0x15ce94]        # 2e0a010 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0xe0>
    0x2cad17c: mov    edx,0xc31647e8
    0x2cad181: mov    rdi,rbx
    0x2cad184: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad189: lea    rsi,[rip+0x15cf73]        # 2e0a103 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x1d3>
    0x2cad190: mov    edx,0x96b7df5a
    0x2cad195: mov    rdi,rbx
    0x2cad198: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad19d: lea    rsi,[rip+0x15cf83]        # 2e0a127 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x1f7>
    0x2cad1a4: mov    edx,0xa5d4e1a9
    0x2cad1a9: mov    rdi,rbx
    0x2cad1ac: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad1b1: lea    rsi,[rip+0x2eabca]        # 2f97d82 <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x232>
    0x2cad1b8: mov    edx,0xed72b77d
    0x2cad1bd: mov    rdi,rbx
    0x2cad1c0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad1c5: lea    rsi,[rip+0x15cef1]        # 2e0a0bd <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x18d>
    0x2cad1cc: mov    edx,0x1cf0d742
    0x2cad1d1: mov    rdi,rbx
    0x2cad1d4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad1d9: lea    rsi,[rip+0x15ce53]        # 2e0a033 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x103>
    0x2cad1e0: mov    edx,0xc70c4768
    0x2cad1e5: mov    rdi,rbx
    0x2cad1e8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad1ed: lea    rsi,[rip+0x15cf53]        # 2e0a147 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x217>
    0x2cad1f4: mov    edx,0xc08a9ad9
    0x2cad1f9: mov    rdi,rbx
    0x2cad1fc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad201: lea    rsi,[rip+0x15ce4c]        # 2e0a054 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x124>
    0x2cad208: mov    edx,0xd575985b
    0x2cad20d: mov    rdi,rbx
    0x2cad210: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad215: lea    rsi,[rip+0x15ce5c]        # 2e0a078 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x148>
    0x2cad21c: mov    edx,0x9c1ecc1
    0x2cad221: mov    rdi,rbx
    0x2cad224: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad229: lea    rsi,[rip+0x15ce6e]        # 2e0a09e <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x16e>
    0x2cad230: mov    edx,0x223eea54
    0x2cad235: mov    rdi,rbx
    0x2cad238: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad23d: lea    rsi,[rip+0x15ce9c]        # 2e0a0e0 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x1b0>
    0x2cad244: mov    edx,0xd8687469
    0x2cad249: mov    rdi,rbx
    0x2cad24c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad251: lea    rsi,[rip+0x2cf713]        # 2f7c96b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10fb>
    0x2cad258: mov    edx,0xb2cca377
    0x2cad25d: mov    rdi,rbx
    0x2cad260: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad265: lea    rsi,[rip+0x2cf713]        # 2f7c97f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x110f>
    0x2cad26c: mov    edx,0x8c676517
    0x2cad271: mov    rdi,rbx
    0x2cad274: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad279: lea    rsi,[rip+0x2cf70b]        # 2f7c98b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x111b>
    0x2cad280: mov    edx,0x7fa205d1
    0x2cad285: mov    rdi,rbx
    0x2cad288: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad28d: lea    rsi,[rip+0x2cf702]        # 2f7c996 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1126>
    0x2cad294: mov    edx,0x1e5838b9
    0x2cad299: mov    rdi,rbx
    0x2cad29c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad2a1: lea    rsi,[rip+0x2bfa01]        # 2f6cca9 <typeinfo name for GameCore::Rules::Civilizations::Shared::Instance+0x5f9>
    0x2cad2a8: mov    edx,0xd25fe9ae
    0x2cad2ad: mov    rdi,rbx
    0x2cad2b0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad2b5: lea    rsi,[rip+0x2cf6eb]        # 2f7c9a7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1137>
    0x2cad2bc: mov    edx,0xcbb2f941
    0x2cad2c1: mov    rdi,rbx
    0x2cad2c4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad2c9: lea    rsi,[rip+0x292cdd]        # 2f3ffad <typeinfo name for GameCore::Game::Gossip::Occurrence+0x92d>
    0x2cad2d0: mov    edx,0x98eca9ea
    0x2cad2d5: mov    rdi,rbx
    0x2cad2d8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad2dd: lea    rsi,[rip+0x2cf6cc]        # 2f7c9b0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1140>
    0x2cad2e4: mov    edx,0x513d5f37
    0x2cad2e9: mov    rdi,rbx
    0x2cad2ec: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad2f1: lea    r15,[rip+0x2cf6cd]        # 2f7c9c5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1155>
    0x2cad2f8: mov    edx,0xc65a8ea6
    0x2cad2fd: mov    rdi,rbx
    0x2cad300: mov    rsi,r15
    0x2cad303: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad308: lea    rbp,[rip+0x2cf6c2]        # 2f7c9d1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1161>
    0x2cad30f: mov    edx,0x97b20a17
    0x2cad314: mov    rdi,rbx
    0x2cad317: mov    rsi,rbp
    0x2cad31a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad31f: lea    rsi,[rip+0x2cf6bb]        # 2f7c9e1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1171>
    0x2cad326: mov    edx,0x53777b05
    0x2cad32b: mov    rdi,rbx
    0x2cad32e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad333: lea    rsi,[rip+0x2cf6b0]        # 2f7c9ea <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x117a>
    0x2cad33a: mov    edx,0x4a6c4a44
    0x2cad33f: mov    rdi,rbx
    0x2cad342: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad347: lea    rsi,[rip+0x2cf6a5]        # 2f7c9f3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1183>
    0x2cad34e: mov    edx,0x24704b93
    0x2cad353: mov    rdi,rbx
    0x2cad356: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad35b: lea    rsi,[rip+0x2cf69a]        # 2f7c9fc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x118c>
    0x2cad362: mov    edx,0x3d6b7ad2
    0x2cad367: mov    rdi,rbx
    0x2cad36a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad36f: lea    rsi,[rip+0x2cf68f]        # 2f7ca05 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1195>
    0x2cad376: mov    edx,0x7d835547
    0x2cad37b: mov    rdi,rbx
    0x2cad37e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad383: lea    rsi,[rip+0x2cf68b]        # 2f7ca15 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11a5>
    0x2cad38a: mov    edx,0xd6ee6f87
    0x2cad38f: mov    rdi,rbx
    0x2cad392: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad397: lea    rsi,[rip+0x2cf68a]        # 2f7ca28 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11b8>
    0x2cad39e: mov    edx,0x438a2440
    0x2cad3a3: mov    rdi,rbx
    0x2cad3a6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad3ab: lea    rsi,[rip+0x2cf685]        # 2f7ca37 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11c7>
    0x2cad3b2: mov    edx,0x1a446f19
    0x2cad3b7: mov    rdi,rbx
    0x2cad3ba: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad3bf: lea    rsi,[rip+0x2cf684]        # 2f7ca4a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11da>
    0x2cad3c6: mov    edx,0xfb364325
    0x2cad3cb: mov    rdi,rbx
    0x2cad3ce: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad3d3: lea    rsi,[rip+0x2cf67f]        # 2f7ca59 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11e9>
    0x2cad3da: mov    edx,0x3fefdf17
    0x2cad3df: mov    rdi,rbx
    0x2cad3e2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad3e7: lea    rsi,[rip+0x2cf67e]        # 2f7ca6c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11fc>
    0x2cad3ee: mov    edx,0x7b21f796
    0x2cad3f3: mov    rdi,rbx
    0x2cad3f6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad3fb: lea    rsi,[rip+0x2cf679]        # 2f7ca7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x120b>
    0x2cad402: mov    edx,0xf345df89
    0x2cad407: mov    rdi,rbx
    0x2cad40a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad40f: lea    r12,[rip+0x2cf678]        # 2f7ca8e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x121e>
    0x2cad416: mov    edx,0xc39d90f3
    0x2cad41b: mov    rdi,rbx
    0x2cad41e: mov    rsi,r12
    0x2cad421: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad426: lea    rsi,[rip+0x2cf670]        # 2f7ca9d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x122d>
    0x2cad42d: mov    edx,0xf6ddb036
    0x2cad432: mov    rdi,rbx
    0x2cad435: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad43a: lea    rsi,[rip+0x2cf671]        # 2f7cab2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1242>
    0x2cad441: mov    edx,0xcbcb6fb5
    0x2cad446: mov    rdi,rbx
    0x2cad449: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad44e: lea    rsi,[rip+0x2cf675]        # 2f7caca <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x125a>
    0x2cad455: mov    edx,0x1d070345
    0x2cad45a: mov    rdi,rbx
    0x2cad45d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad462: lea    rsi,[rip+0x2cf677]        # 2f7cae0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1270>
    0x2cad469: mov    edx,0xdc096efa
    0x2cad46e: mov    rdi,rbx
    0x2cad471: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad476: lea    rsi,[rip+0x2cf673]        # 2f7caf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1280>
    0x2cad47d: mov    edx,0x53777b05
    0x2cad482: mov    rdi,rbx
    0x2cad485: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad48a: lea    rsi,[rip+0x2cf667]        # 2f7caf8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1288>
    0x2cad491: mov    edx,0x4a6c4a44
    0x2cad496: mov    rdi,rbx
    0x2cad499: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad49e: lea    rsi,[rip+0x2cf65b]        # 2f7cb00 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1290>
    0x2cad4a5: mov    edx,0xd6ee6f87
    0x2cad4aa: mov    rdi,rbx
    0x2cad4ad: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad4b2: lea    r13,[rip+0x2cf659]        # 2f7cb12 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12a2>
    0x2cad4b9: mov    edx,0x438a2440
    0x2cad4be: mov    rdi,rbx
    0x2cad4c1: mov    rsi,r13
    0x2cad4c4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad4c9: lea    rsi,[rip+0x2cf650]        # 2f7cb20 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12b0>
    0x2cad4d0: mov    edx,0x3fefdf17
    0x2cad4d5: mov    rdi,rbx
    0x2cad4d8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad4dd: lea    rsi,[rip+0x2cf64e]        # 2f7cb32 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12c2>
    0x2cad4e4: mov    edx,0x7b21f796
    0x2cad4e9: mov    rdi,rbx
    0x2cad4ec: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad4f1: lea    rsi,[rip+0x2cf648]        # 2f7cb40 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12d0>
    0x2cad4f8: mov    edx,0xf6ddb036
    0x2cad4fd: mov    rdi,rbx
    0x2cad500: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad505: lea    rsi,[rip+0x2cf648]        # 2f7cb54 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12e4>
    0x2cad50c: mov    edx,0xcbcb6fb5
    0x2cad511: mov    rdi,rbx
    0x2cad514: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad519: lea    rsi,[rip+0x2cf64b]        # 2f7cb6b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12fb>
    0x2cad520: mov    edx,0xdc096efa
    0x2cad525: mov    rdi,rbx
    0x2cad528: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad52d: lea    rsi,[rip+0x2cf646]        # 2f7cb7a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x130a>
    0x2cad534: mov    edx,0x2e3e9c6c
    0x2cad539: mov    rdi,rbx
    0x2cad53c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad541: lea    rsi,[rip+0x2cf648]        # 2f7cb90 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1320>
    0x2cad548: mov    edx,0x72147d8e
    0x2cad54d: mov    rdi,rbx
    0x2cad550: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad555: lea    rsi,[rip+0x2cf64a]        # 2f7cba6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1336>
    0x2cad55c: mov    edx,0xa783eab4
    0x2cad561: mov    rdi,rbx
    0x2cad564: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad569: mov    rdi,rbx
    0x2cad56c: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cad571: lea    rsi,[rip+0x2cf639]        # 2f7cbb1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1341>
    0x2cad578: mov    rdi,rbx
    0x2cad57b: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cad580: xor    edx,edx
    0x2cad582: mov    rdi,rbx
    0x2cad585: mov    rsi,r14
    0x2cad588: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad58d: lea    rsi,[rip+0x2cf638]        # 2f7cbcc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x135c>
    0x2cad594: mov    edx,0x1
    0x2cad599: mov    rdi,rbx
    0x2cad59c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad5a1: lea    rsi,[rip+0x2cf63c]        # 2f7cbe4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1374>
    0x2cad5a8: mov    edx,0x2
    0x2cad5ad: mov    rdi,rbx
    0x2cad5b0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad5b5: lea    rsi,[rip+0x2cf63b]        # 2f7cbf7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1387>
    0x2cad5bc: mov    edx,0x4
    0x2cad5c1: mov    rdi,rbx
    0x2cad5c4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad5c9: lea    rsi,[rip+0x2cf637]        # 2f7cc07 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1397>
    0x2cad5d0: mov    edx,0x8
    0x2cad5d5: mov    rdi,rbx
    0x2cad5d8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad5dd: lea    rsi,[rip+0x2cf9d5]        # 2f7cfb9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1749>
    0x2cad5e4: mov    edx,0x10
    0x2cad5e9: mov    rdi,rbx
    0x2cad5ec: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad5f1: lea    rsi,[rip+0x2cfae3]        # 2f7d0db <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x186b>
    0x2cad5f8: mov    edx,0x20
    0x2cad5fd: mov    rdi,rbx
    0x2cad600: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad605: lea    rsi,[rip+0x2cf609]        # 2f7cc15 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x13a5>
    0x2cad60c: mov    edx,0x40
    0x2cad611: mov    rdi,rbx
    0x2cad614: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad619: lea    rsi,[rip+0x2cf606]        # 2f7cc26 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x13b6>
    0x2cad620: mov    edx,0x80
    0x2cad625: mov    rdi,rbx
    0x2cad628: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad62d: lea    rsi,[rip+0x2cf5ff]        # 2f7cc33 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x13c3>
    0x2cad634: mov    edx,0x200
    0x2cad639: mov    rdi,rbx
    0x2cad63c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad641: lea    rsi,[rip+0x2cf5f5]        # 2f7cc3d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x13cd>
    0x2cad648: mov    edx,0x400
    0x2cad64d: mov    rdi,rbx
    0x2cad650: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad655: lea    rsi,[rip+0x165d9a]        # 2e133f6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1946>
    0x2cad65c: mov    edx,0x800
    0x2cad661: mov    rdi,rbx
    0x2cad664: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad669: lea    rsi,[rip+0x2cf5e4]        # 2f7cc54 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x13e4>
    0x2cad670: mov    edx,0x1000
    0x2cad675: mov    rdi,rbx
    0x2cad678: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad67d: lea    rsi,[rip+0x2cf5eb]        # 2f7cc6f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x13ff>
    0x2cad684: mov    edx,0x4000
    0x2cad689: mov    rdi,rbx
    0x2cad68c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad691: mov    rdi,rbx
    0x2cad694: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cad699: lea    rsi,[rip+0x2cf5f2]        # 2f7cc92 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1422>
    0x2cad6a0: mov    rdi,rbx
    0x2cad6a3: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cad6a8: lea    rsi,[rip+0x2cf814]        # 2f7cec3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1653>
    0x2cad6af: mov    edx,0x7341ab55
    0x2cad6b4: mov    rdi,rbx
    0x2cad6b7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad6bc: lea    rsi,[rip+0x2d0a2e]        # 2f7e0f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2881>
    0x2cad6c3: mov    edx,0x2bcc4eb1
    0x2cad6c8: mov    rdi,rbx
    0x2cad6cb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad6d0: lea    rsi,[rip+0x28e083]        # 2f3b75a <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x69a>
    0x2cad6d7: mov    edx,0x1525901c
    0x2cad6dc: mov    rdi,rbx
    0x2cad6df: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad6e4: lea    rsi,[rip+0x2d13a0]        # 2f7ea8b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x321b>
    0x2cad6eb: mov    edx,0x85339de1
    0x2cad6f0: mov    rdi,rbx
    0x2cad6f3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad6f8: lea    rsi,[rip+0x2cf5a8]        # 2f7cca7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1437>
    0x2cad6ff: mov    edx,0xab9bf27c
    0x2cad704: mov    rdi,rbx
    0x2cad707: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad70c: lea    rsi,[rip+0x1e9daa]        # 2e974bd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d8d>
    0x2cad713: mov    edx,0x315247e7
    0x2cad718: mov    rdi,rbx
    0x2cad71b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad720: lea    rsi,[rip+0x1eb843]        # 2e98f6a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x383a>
    0x2cad727: mov    edx,0x257d8b5f
    0x2cad72c: mov    rdi,rbx
    0x2cad72f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad734: xor    edx,edx
    0x2cad736: mov    rdi,rbx
    0x2cad739: mov    rsi,r14
    0x2cad73c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad741: lea    rsi,[rip+0x2cf570]        # 2f7ccb8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1448>
    0x2cad748: mov    edx,0xc282e3b8
    0x2cad74d: mov    rdi,rbx
    0x2cad750: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad755: lea    rsi,[rip+0x2cf568]        # 2f7ccc4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1454>
    0x2cad75c: mov    edx,0x8f2d3630
    0x2cad761: mov    rdi,rbx
    0x2cad764: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad769: lea    rsi,[rip+0x2cf55f]        # 2f7cccf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x145f>
    0x2cad770: mov    edx,0x34fec04d
    0x2cad775: mov    rdi,rbx
    0x2cad778: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad77d: lea    rsi,[rip+0x2cf55e]        # 2f7cce2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1472>
    0x2cad784: xor    edx,edx
    0x2cad786: mov    rdi,rbx
    0x2cad789: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad78e: lea    rsi,[rip+0x2cf55b]        # 2f7ccf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1480>
    0x2cad795: mov    edx,0x87150719
    0x2cad79a: mov    rdi,rbx
    0x2cad79d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad7a2: lea    rsi,[rip+0x2cf557]        # 2f7cd00 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1490>
    0x2cad7a9: mov    edx,0x1f6eef50
    0x2cad7ae: mov    rdi,rbx
    0x2cad7b1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad7b6: lea    rsi,[rip+0x2cf54f]        # 2f7cd0c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x149c>
    0x2cad7bd: mov    edx,0xa3540d8d
    0x2cad7c2: mov    rdi,rbx
    0x2cad7c5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad7ca: lea    rsi,[rip+0x1efeae]        # 2e9d67f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f4f>
    0x2cad7d1: mov    edx,0x3c0dec5b
    0x2cad7d6: mov    rdi,rbx
    0x2cad7d9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad7de: lea    rsi,[rip+0x2e373d]        # 2f90f22 <typeinfo name for GameCore::Unit::Commands::ActivateGreatPerson+0x652>
    0x2cad7e5: mov    edx,0x947248c1
    0x2cad7ea: mov    rdi,rbx
    0x2cad7ed: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad7f2: lea    rsi,[rip+0x2cf52a]        # 2f7cd23 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14b3>
    0x2cad7f9: mov    edx,0x3b130e7b
    0x2cad7fe: mov    rdi,rbx
    0x2cad801: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad806: mov    rdi,rbx
    0x2cad809: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cad80e: lea    rsi,[rip+0x2cf519]        # 2f7cd2e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14be>
    0x2cad815: mov    rdi,rbx
    0x2cad818: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cad81d: lea    rsi,[rip+0x25b696]        # 2f08eba <typeinfo name for GameCore::Cache::GameHeroesManager::EventStream::Manager+0xaa>
    0x2cad824: mov    edx,0x2c0f4a46
    0x2cad829: mov    rdi,rbx
    0x2cad82c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad831: mov    edx,0xc65a8ea6
    0x2cad836: mov    rdi,rbx
    0x2cad839: mov    rsi,r15
    0x2cad83c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad841: mov    edx,0x97b20a17
    0x2cad846: mov    rdi,rbx
    0x2cad849: mov    rsi,rbp
    0x2cad84c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad851: lea    rsi,[rip+0x2cf4e9]        # 2f7cd41 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14d1>
    0x2cad858: mov    edx,0xb5361112
    0x2cad85d: mov    rdi,rbx
    0x2cad860: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad865: lea    rsi,[rip+0x2cf4e9]        # 2f7cd55 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14e5>
    0x2cad86c: mov    edx,0x5fae19ef
    0x2cad871: mov    rdi,rbx
    0x2cad874: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad879: lea    rsi,[rip+0x2cf4e9]        # 2f7cd69 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14f9>
    0x2cad880: mov    edx,0x8ec26d13
    0x2cad885: mov    rdi,rbx
    0x2cad888: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad88d: lea    rsi,[rip+0x2cf4e5]        # 2f7cd79 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1509>
    0x2cad894: mov    edx,0xa803a54b
    0x2cad899: mov    rdi,rbx
    0x2cad89c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad8a1: lea    rsi,[rip+0x2cf4e4]        # 2f7cd8c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x151c>
    0x2cad8a8: mov    edx,0x53af4ae
    0x2cad8ad: mov    rdi,rbx
    0x2cad8b0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad8b5: lea    rsi,[rip+0x2cf71b]        # 2f7cfd7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1767>
    0x2cad8bc: mov    edx,0x7ec3eadf
    0x2cad8c1: mov    rdi,rbx
    0x2cad8c4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad8c9: lea    rsi,[rip+0x2cf4d2]        # 2f7cda2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1532>
    0x2cad8d0: mov    edx,0xac2fdc09
    0x2cad8d5: mov    rdi,rbx
    0x2cad8d8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad8dd: lea    rsi,[rip+0x2cf4d0]        # 2f7cdb4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1544>
    0x2cad8e4: mov    edx,0x2ebeeed3
    0x2cad8e9: mov    rdi,rbx
    0x2cad8ec: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad8f1: lea    rsi,[rip+0x2cf4d1]        # 2f7cdc9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1559>
    0x2cad8f8: mov    edx,0xd6587e0d
    0x2cad8fd: mov    rdi,rbx
    0x2cad900: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad905: lea    rsi,[rip+0x2cf4d9]        # 2f7cde5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1575>
    0x2cad90c: mov    edx,0xa03d9c9a
    0x2cad911: mov    rdi,rbx
    0x2cad914: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad919: lea    rsi,[rip+0x2cf4e6]        # 2f7ce06 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1596>
    0x2cad920: mov    edx,0x39d9fbb1
    0x2cad925: mov    rdi,rbx
    0x2cad928: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad92d: lea    rsi,[rip+0x2cf4e0]        # 2f7ce14 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15a4>
    0x2cad934: mov    edx,0x1609071a
    0x2cad939: mov    rdi,rbx
    0x2cad93c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad941: lea    rsi,[rip+0x2cf4d9]        # 2f7ce21 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15b1>
    0x2cad948: mov    edx,0x97fea5c6
    0x2cad94d: mov    rdi,rbx
    0x2cad950: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad955: lea    rsi,[rip+0x2cf4d5]        # 2f7ce31 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15c1>
    0x2cad95c: mov    edx,0xd3a03c77
    0x2cad961: mov    rdi,rbx
    0x2cad964: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad969: lea    rsi,[rip+0x2cf4d1]        # 2f7ce41 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15d1>
    0x2cad970: mov    edx,0xa7792282
    0x2cad975: mov    rdi,rbx
    0x2cad978: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad97d: lea    rsi,[rip+0x2cf4cd]        # 2f7ce51 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15e1>
    0x2cad984: mov    edx,0x53d9d24d
    0x2cad989: mov    rdi,rbx
    0x2cad98c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad991: lea    rsi,[rip+0x2cf4c8]        # 2f7ce60 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15f0>
    0x2cad998: mov    edx,0x2b00ae42
    0x2cad99d: mov    rdi,rbx
    0x2cad9a0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad9a5: lea    rsi,[rip+0x2cf4c4]        # 2f7ce70 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1600>
    0x2cad9ac: mov    edx,0xad93938e
    0x2cad9b1: mov    rdi,rbx
    0x2cad9b4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad9b9: lea    rsi,[rip+0x2cf4c1]        # 2f7ce81 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1611>
    0x2cad9c0: mov    edx,0xb9dd137c
    0x2cad9c5: mov    rdi,rbx
    0x2cad9c8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad9cd: lea    rsi,[rip+0x2cf4b8]        # 2f7ce8c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x161c>
    0x2cad9d4: mov    edx,0xf65158f0
    0x2cad9d9: mov    rdi,rbx
    0x2cad9dc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad9e1: lea    rsi,[rip+0x2cf4b2]        # 2f7ce9a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x162a>
    0x2cad9e8: mov    edx,0x6f471c0c
    0x2cad9ed: mov    rdi,rbx
    0x2cad9f0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cad9f5: mov    edx,0x53777b05
    0x2cad9fa: mov    rdi,rbx
    0x2cad9fd: lea    rsi,[rip+0x2cefdd]        # 2f7c9e1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1171>
    0x2cada04: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada09: mov    edx,0x4a6c4a44
    0x2cada0e: mov    rdi,rbx
    0x2cada11: lea    rsi,[rip+0x2cefd2]        # 2f7c9ea <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x117a>
    0x2cada18: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada1d: mov    edx,0x24704b93
    0x2cada22: mov    rdi,rbx
    0x2cada25: lea    rsi,[rip+0x2cefc7]        # 2f7c9f3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1183>
    0x2cada2c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada31: mov    edx,0x3d6b7ad2
    0x2cada36: mov    rdi,rbx
    0x2cada39: lea    rsi,[rip+0x2cefbc]        # 2f7c9fc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x118c>
    0x2cada40: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada45: mov    edx,0xd6ee6f87
    0x2cada4a: mov    rdi,rbx
    0x2cada4d: lea    rsi,[rip+0x2cefc1]        # 2f7ca15 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11a5>
    0x2cada54: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada59: mov    edx,0x438a2440
    0x2cada5e: mov    rdi,rbx
    0x2cada61: lea    rsi,[rip+0x2cefc0]        # 2f7ca28 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11b8>
    0x2cada68: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada6d: mov    edx,0x1a446f19
    0x2cada72: mov    rdi,rbx
    0x2cada75: lea    rsi,[rip+0x2cefbb]        # 2f7ca37 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11c7>
    0x2cada7c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada81: mov    edx,0xfb364325
    0x2cada86: mov    rdi,rbx
    0x2cada89: lea    rsi,[rip+0x2cefba]        # 2f7ca4a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11da>
    0x2cada90: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cada95: mov    edx,0x3fefdf17
    0x2cada9a: mov    rdi,rbx
    0x2cada9d: lea    r15,[rip+0x2cefb5]        # 2f7ca59 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11e9>
    0x2cadaa4: mov    rsi,r15
    0x2cadaa7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadaac: mov    edx,0x7b21f796
    0x2cadab1: mov    rdi,rbx
    0x2cadab4: lea    rbp,[rip+0x2cefb1]        # 2f7ca6c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11fc>
    0x2cadabb: mov    rsi,rbp
    0x2cadabe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadac3: mov    edx,0xf345df89
    0x2cadac8: mov    rdi,rbx
    0x2cadacb: lea    rsi,[rip+0x2cefa9]        # 2f7ca7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x120b>
    0x2cadad2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadad7: mov    edx,0xc39d90f3
    0x2cadadc: mov    rdi,rbx
    0x2cadadf: mov    rsi,r12
    0x2cadae2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadae7: mov    edx,0x53777b05
    0x2cadaec: mov    rdi,rbx
    0x2cadaef: lea    rsi,[rip+0x2ceffa]        # 2f7caf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1280>
    0x2cadaf6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadafb: mov    edx,0x4a6c4a44
    0x2cadb00: mov    rdi,rbx
    0x2cadb03: lea    rsi,[rip+0x2cefee]        # 2f7caf8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1288>
    0x2cadb0a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb0f: mov    edx,0xd6ee6f87
    0x2cadb14: mov    rdi,rbx
    0x2cadb17: lea    rax,[rip+0x2cefe2]        # 2f7cb00 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1290>
    0x2cadb1e: mov    rsi,rax
    0x2cadb21: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb26: mov    edx,0x438a2440
    0x2cadb2b: mov    rdi,rbx
    0x2cadb2e: mov    rsi,r13
    0x2cadb31: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb36: mov    edx,0x3fefdf17
    0x2cadb3b: mov    rdi,rbx
    0x2cadb3e: mov    rsi,r15
    0x2cadb41: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb46: mov    edx,0x7b21f796
    0x2cadb4b: mov    rdi,rbx
    0x2cadb4e: mov    rsi,rbp
    0x2cadb51: mov    r12,rbp
    0x2cadb54: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb59: mov    rdi,rbx
    0x2cadb5c: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cadb61: lea    rsi,[rip+0x2cf33e]        # 2f7cea6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1636>
    0x2cadb68: mov    rdi,rbx
    0x2cadb6b: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cadb70: mov    edx,0x7341ab55
    0x2cadb75: mov    rdi,rbx
    0x2cadb78: lea    rax,[rip+0x2cf344]        # 2f7cec3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1653>
    0x2cadb7f: mov    rsi,rax
    0x2cadb82: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb87: lea    rsi,[rip+0x2cf32d]        # 2f7cebb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x164b>
    0x2cadb8e: mov    edx,0xb66e0de5
    0x2cadb93: mov    rdi,rbx
    0x2cadb96: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadb9b: lea    rsi,[rip+0x2cf327]        # 2f7cec9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1659>
    0x2cadba2: mov    edx,0xfdae9b1e
    0x2cadba7: mov    rdi,rbx
    0x2cadbaa: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadbaf: lea    rsi,[rip+0x2cf325]        # 2f7cedb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x166b>
    0x2cadbb6: mov    edx,0x2c755c3a
    0x2cadbbb: mov    rdi,rbx
    0x2cadbbe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadbc3: mov    edx,0x2bcc4eb1
    0x2cadbc8: mov    rdi,rbx
    0x2cadbcb: lea    rsi,[rip+0x2d051f]        # 2f7e0f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2881>
    0x2cadbd2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadbd7: mov    edx,0x1525901c
    0x2cadbdc: mov    rdi,rbx
    0x2cadbdf: lea    r13,[rip+0x28db74]        # 2f3b75a <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x69a>
    0x2cadbe6: mov    rsi,r13
    0x2cadbe9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadbee: mov    edx,0x257d8b5f
    0x2cadbf3: mov    rdi,rbx
    0x2cadbf6: lea    r14,[rip+0x1eb36d]        # 2e98f6a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x383a>
    0x2cadbfd: mov    rsi,r14
    0x2cadc00: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc05: xor    edx,edx
    0x2cadc07: mov    rdi,rbx
    0x2cadc0a: lea    rsi,[rip+0x1f20b1]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x2cadc11: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc16: mov    edx,0x87150719
    0x2cadc1b: mov    rdi,rbx
    0x2cadc1e: lea    rsi,[rip+0x2cf0cb]        # 2f7ccf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1480>
    0x2cadc25: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc2a: lea    rsi,[rip+0x2cf2b9]        # 2f7ceea <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x167a>
    0x2cadc31: mov    edx,0x65b91e04
    0x2cadc36: mov    rdi,rbx
    0x2cadc39: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc3e: lea    rsi,[rip+0x2cf2b8]        # 2f7cefd <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x168d>
    0x2cadc45: mov    edx,0x3652555a
    0x2cadc4a: mov    rdi,rbx
    0x2cadc4d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc52: lea    rsi,[rip+0x2cf2b4]        # 2f7cf0d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x169d>
    0x2cadc59: mov    edx,0x5b6ee26b
    0x2cadc5e: mov    rdi,rbx
    0x2cadc61: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc66: lea    rsi,[rip+0x2cf2c3]        # 2f7cf30 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16c0>
    0x2cadc6d: mov    edx,0xe0f3226c
    0x2cadc72: mov    rdi,rbx
    0x2cadc75: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc7a: lea    rsi,[rip+0x2cf29b]        # 2f7cf1c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16ac>
    0x2cadc81: mov    edx,0x21864f9f
    0x2cadc86: mov    rdi,rbx
    0x2cadc89: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadc8e: lea    rsi,[rip+0x2cf294]        # 2f7cf29 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16b9>
    0x2cadc95: mov    edx,0x1e46e15e
    0x2cadc9a: mov    rdi,rbx
    0x2cadc9d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadca2: lea    rsi,[rip+0x272f33]        # 2f20bdc <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x66c>
    0x2cadca9: mov    edx,0x42fe8848
    0x2cadcae: mov    rdi,rbx
    0x2cadcb1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadcb6: mov    rdi,rbx
    0x2cadcb9: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cadcbe: lea    rsi,[rip+0x2cf274]        # 2f7cf39 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16c9>
    0x2cadcc5: mov    rdi,rbx
    0x2cadcc8: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cadccd: lea    rsi,[rip+0x1ed0f4]        # 2e9adc8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5698>
    0x2cadcd4: mov    edx,0x58dbb288
    0x2cadcd9: mov    rdi,rbx
    0x2cadcdc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadce1: mov    edx,0x8abcccc1
    0x2cadce6: mov    rdi,rbx
    0x2cadce9: lea    rsi,[rip+0x2ce811]        # 2f7c501 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc91>
    0x2cadcf0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadcf5: lea    rsi,[rip+0x2cf24e]        # 2f7cf4a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16da>
    0x2cadcfc: mov    edx,0x8d20552a
    0x2cadd01: mov    rdi,rbx
    0x2cadd04: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd09: lea    rsi,[rip+0x2cf244]        # 2f7cf54 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16e4>
    0x2cadd10: mov    edx,0x7b72d9ea
    0x2cadd15: mov    rdi,rbx
    0x2cadd18: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd1d: lea    rsi,[rip+0x2cf238]        # 2f7cf5c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16ec>
    0x2cadd24: mov    edx,0x2b759233
    0x2cadd29: mov    rdi,rbx
    0x2cadd2c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd31: mov    edx,0x28a1a8d9
    0x2cadd36: mov    rdi,rbx
    0x2cadd39: lea    rsi,[rip+0x29226d]        # 2f3ffad <typeinfo name for GameCore::Game::Gossip::Occurrence+0x92d>
    0x2cadd40: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd45: lea    rsi,[rip+0x2cf250]        # 2f7cf9c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x172c>
    0x2cadd4c: mov    edx,0xb894d3b7
    0x2cadd51: mov    rdi,rbx
    0x2cadd54: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd59: lea    rsi,[rip+0x2cf203]        # 2f7cf63 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16f3>
    0x2cadd60: mov    edx,0xd79111d4
    0x2cadd65: mov    rdi,rbx
    0x2cadd68: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd6d: mov    edx,0xc65a8ea6
    0x2cadd72: mov    rdi,rbx
    0x2cadd75: lea    rsi,[rip+0x2cec49]        # 2f7c9c5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1155>
    0x2cadd7c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd81: mov    edx,0x97b20a17
    0x2cadd86: mov    rdi,rbx
    0x2cadd89: lea    rsi,[rip+0x2cec41]        # 2f7c9d1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1161>
    0x2cadd90: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadd95: mov    edx,0xb5361112
    0x2cadd9a: mov    rdi,rbx
    0x2cadd9d: lea    rsi,[rip+0x2cef9d]        # 2f7cd41 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14d1>
    0x2cadda4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadda9: mov    edx,0x5fae19ef
    0x2caddae: mov    rdi,rbx
    0x2caddb1: lea    rsi,[rip+0x2cef9d]        # 2f7cd55 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14e5>
    0x2caddb8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caddbd: mov    edx,0x8ec26d13
    0x2caddc2: mov    rdi,rbx
    0x2caddc5: lea    rsi,[rip+0x2cef9d]        # 2f7cd69 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14f9>
    0x2caddcc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caddd1: mov    edx,0xa803a54b
    0x2caddd6: mov    rdi,rbx
    0x2caddd9: lea    rsi,[rip+0x2cef99]        # 2f7cd79 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1509>
    0x2cadde0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadde5: lea    rsi,[rip+0x2cf181]        # 2f7cf6d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16fd>
    0x2caddec: mov    edx,0xd17440ae
    0x2caddf1: mov    rdi,rbx
    0x2caddf4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caddf9: lea    rsi,[rip+0x2cf181]        # 2f7cf81 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1711>
    0x2cade00: mov    edx,0x3e129982
    0x2cade05: mov    rdi,rbx
    0x2cade08: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade0d: lea    rsi,[rip+0x2cf182]        # 2f7cf96 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1726>
    0x2cade14: mov    edx,0xe40e23e4
    0x2cade19: mov    rdi,rbx
    0x2cade1c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade21: lea    rsi,[rip+0x2cf184]        # 2f7cfac <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x173c>
    0x2cade28: mov    edx,0xa7c85586
    0x2cade2d: mov    rdi,rbx
    0x2cade30: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade35: lea    rsi,[rip+0x2cf184]        # 2f7cfc0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1750>
    0x2cade3c: mov    edx,0x2b8aba02
    0x2cade41: mov    rdi,rbx
    0x2cade44: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade49: mov    edx,0xa7c79e07
    0x2cade4e: mov    rdi,rbx
    0x2cade51: lea    rsi,[rip+0x2ced13]        # 2f7cb6b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12fb>
    0x2cade58: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade5d: lea    rsi,[rip+0x2cf16d]        # 2f7cfd1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1761>
    0x2cade64: mov    edx,0x7ec3eadf
    0x2cade69: mov    rdi,rbx
    0x2cade6c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade71: lea    rsi,[rip+0x2cf177]        # 2f7cfef <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x177f>
    0x2cade78: mov    edx,0xd98081f5
    0x2cade7d: mov    rdi,rbx
    0x2cade80: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade85: lea    rsi,[rip+0x2cf16e]        # 2f7cffa <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x178a>
    0x2cade8c: mov    edx,0xd6fcf3e4
    0x2cade91: mov    rdi,rbx
    0x2cade94: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cade99: lea    rsi,[rip+0x2cf166]        # 2f7d006 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1796>
    0x2cadea0: mov    edx,0xa1fbc372
    0x2cadea5: mov    rdi,rbx
    0x2cadea8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadead: lea    rsi,[rip+0x2cf15e]        # 2f7d012 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17a2>
    0x2cadeb4: mov    edx,0x38f292c8
    0x2cadeb9: mov    rdi,rbx
    0x2cadebc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadec1: lea    rsi,[rip+0x2cf156]        # 2f7d01e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17ae>
    0x2cadec8: mov    edx,0x4ff5a25e
    0x2cadecd: mov    rdi,rbx
    0x2caded0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caded5: mov    edx,0x53777b05
    0x2cadeda: mov    rdi,rbx
    0x2cadedd: lea    rsi,[rip+0x2ceafd]        # 2f7c9e1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1171>
    0x2cadee4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadee9: mov    edx,0x4a6c4a44
    0x2cadeee: mov    rdi,rbx
    0x2cadef1: lea    rsi,[rip+0x2ceaf2]        # 2f7c9ea <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x117a>
    0x2cadef8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadefd: mov    edx,0x24704b93
    0x2cadf02: mov    rdi,rbx
    0x2cadf05: lea    rsi,[rip+0x2ceae7]        # 2f7c9f3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1183>
    0x2cadf0c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf11: mov    edx,0x3d6b7ad2
    0x2cadf16: mov    rdi,rbx
    0x2cadf19: lea    rsi,[rip+0x2ceadc]        # 2f7c9fc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x118c>
    0x2cadf20: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf25: mov    edx,0xd6ee6f87
    0x2cadf2a: mov    rdi,rbx
    0x2cadf2d: lea    rsi,[rip+0x2ceae1]        # 2f7ca15 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11a5>
    0x2cadf34: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf39: mov    edx,0x438a2440
    0x2cadf3e: mov    rdi,rbx
    0x2cadf41: lea    rsi,[rip+0x2ceae0]        # 2f7ca28 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11b8>
    0x2cadf48: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf4d: mov    edx,0x1a446f19
    0x2cadf52: mov    rdi,rbx
    0x2cadf55: lea    rsi,[rip+0x2ceadb]        # 2f7ca37 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11c7>
    0x2cadf5c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf61: mov    edx,0xfb364325
    0x2cadf66: mov    rdi,rbx
    0x2cadf69: lea    rsi,[rip+0x2ceada]        # 2f7ca4a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x11da>
    0x2cadf70: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf75: mov    edx,0x3fefdf17
    0x2cadf7a: mov    rdi,rbx
    0x2cadf7d: mov    rsi,r15
    0x2cadf80: mov    rbp,r15
    0x2cadf83: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf88: mov    edx,0x7b21f796
    0x2cadf8d: mov    rdi,rbx
    0x2cadf90: mov    rsi,r12
    0x2cadf93: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadf98: mov    edx,0xf345df89
    0x2cadf9d: mov    rdi,rbx
    0x2cadfa0: lea    rsi,[rip+0x2cead4]        # 2f7ca7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x120b>
    0x2cadfa7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadfac: mov    edx,0xc39d90f3
    0x2cadfb1: mov    rdi,rbx
    0x2cadfb4: lea    rsi,[rip+0x2cead3]        # 2f7ca8e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x121e>
    0x2cadfbb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadfc0: mov    edx,0x53777b05
    0x2cadfc5: mov    rdi,rbx
    0x2cadfc8: lea    rsi,[rip+0x2ceb21]        # 2f7caf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1280>
    0x2cadfcf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadfd4: mov    edx,0x4a6c4a44
    0x2cadfd9: mov    rdi,rbx
    0x2cadfdc: lea    rsi,[rip+0x2ceb15]        # 2f7caf8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1288>
    0x2cadfe3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadfe8: mov    edx,0xd6ee6f87
    0x2cadfed: mov    rdi,rbx
    0x2cadff0: lea    rsi,[rip+0x2ceb09]        # 2f7cb00 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1290>
    0x2cadff7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cadffc: mov    edx,0x438a2440
    0x2cae001: mov    rdi,rbx
    0x2cae004: lea    r15,[rip+0x2ceb07]        # 2f7cb12 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12a2>
    0x2cae00b: mov    rsi,r15
    0x2cae00e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae013: mov    edx,0x3fefdf17
    0x2cae018: mov    rdi,rbx
    0x2cae01b: mov    rsi,rbp
    0x2cae01e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae023: mov    edx,0x7b21f796
    0x2cae028: mov    rdi,rbx
    0x2cae02b: mov    rsi,r12
    0x2cae02e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae033: mov    rdi,rbx
    0x2cae036: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cae03b: lea    rsi,[rip+0x2cefe8]        # 2f7d02a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17ba>
    0x2cae042: mov    rdi,rbx
    0x2cae045: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cae04a: mov    edx,0x7341ab55
    0x2cae04f: mov    rdi,rbx
    0x2cae052: lea    rsi,[rip+0x2cee6a]        # 2f7cec3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1653>
    0x2cae059: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae05e: mov    edx,0x2bcc4eb1
    0x2cae063: mov    rdi,rbx
    0x2cae066: lea    rsi,[rip+0x2d0084]        # 2f7e0f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2881>
    0x2cae06d: mov    r12,rsi
    0x2cae070: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae075: mov    edx,0x1525901c
    0x2cae07a: mov    rdi,rbx
    0x2cae07d: mov    rsi,r13
    0x2cae080: mov    rbp,r13
    0x2cae083: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae088: mov    edx,0x257d8b5f
    0x2cae08d: mov    rdi,rbx
    0x2cae090: mov    rsi,r14
    0x2cae093: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae098: mov    edx,0x34fec04d
    0x2cae09d: mov    rdi,rbx
    0x2cae0a0: lea    r14,[rip+0x2cec28]        # 2f7cccf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x145f>
    0x2cae0a7: mov    rsi,r14
    0x2cae0aa: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae0af: xor    edx,edx
    0x2cae0b1: mov    rdi,rbx
    0x2cae0b4: lea    rsi,[rip+0x2cec27]        # 2f7cce2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1472>
    0x2cae0bb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae0c0: mov    edx,0xe0f3226c
    0x2cae0c5: mov    rdi,rbx
    0x2cae0c8: lea    rsi,[rip+0x2cee61]        # 2f7cf30 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16c0>
    0x2cae0cf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae0d4: mov    edx,0x21864f9f
    0x2cae0d9: mov    rdi,rbx
    0x2cae0dc: lea    rsi,[rip+0x2cee39]        # 2f7cf1c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16ac>
    0x2cae0e3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae0e8: mov    edx,0x1e46e15e
    0x2cae0ed: mov    rdi,rbx
    0x2cae0f0: lea    rsi,[rip+0x2cee32]        # 2f7cf29 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x16b9>
    0x2cae0f7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae0fc: mov    edx,0x87150719
    0x2cae101: mov    rdi,rbx
    0x2cae104: lea    rsi,[rip+0x2cebe5]        # 2f7ccf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1480>
    0x2cae10b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae110: mov    rdi,rbx
    0x2cae113: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cae118: lea    rsi,[rip+0x2cef1e]        # 2f7d03d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17cd>
    0x2cae11f: mov    rdi,rbx
    0x2cae122: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cae127: lea    rsi,[rip+0x28f3f6]        # 2f3d524 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x2464>
    0x2cae12e: mov    edx,0xba0d34de
    0x2cae133: mov    rdi,rbx
    0x2cae136: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae13b: lea    rsi,[rip+0x2cef0d]        # 2f7d04f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17df>
    0x2cae142: mov    edx,0x9368ee51
    0x2cae147: mov    rdi,rbx
    0x2cae14a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae14f: lea    rsi,[rip+0x28f490]        # 2f3d5e6 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x2526>
    0x2cae156: mov    edx,0x1586d03c
    0x2cae15b: mov    rdi,rbx
    0x2cae15e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae163: lea    rsi,[rip+0x28fa52]        # 2f3dbbc <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x2afc>
    0x2cae16a: mov    edx,0xd3fb88ac
    0x2cae16f: mov    rdi,rbx
    0x2cae172: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae177: mov    rdi,rbx
    0x2cae17a: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cae17f: lea    rsi,[rip+0x2ceed1]        # 2f7d057 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17e7>
    0x2cae186: mov    rdi,rbx
    0x2cae189: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cae18e: lea    rsi,[rip+0x2ce7c1]        # 2f7c956 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x10e6>
    0x2cae195: xor    edx,edx
    0x2cae197: mov    rdi,rbx
    0x2cae19a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae19f: lea    rsi,[rip+0x271bde]        # 2f1fd84 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0xa4>
    0x2cae1a6: mov    edx,0x1
    0x2cae1ab: mov    rdi,rbx
    0x2cae1ae: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae1b3: lea    rsi,[rip+0x15a63b]        # 2e087f5 <typeinfo name for GameCore::AI::StateVector+0x945>
    0x2cae1ba: mov    edx,0x2
    0x2cae1bf: mov    rdi,rbx
    0x2cae1c2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae1c7: lea    rsi,[rip+0x2cdee5]        # 2f7c0b3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x843>
    0x2cae1ce: mov    edx,0x3
    0x2cae1d3: mov    rdi,rbx
    0x2cae1d6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae1db: mov    rdi,rbx
    0x2cae1de: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cae1e3: lea    rsi,[rip+0x2cee86]        # 2f7d070 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1800>
    0x2cae1ea: mov    rdi,rbx
    0x2cae1ed: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cae1f2: lea    rsi,[rip+0x2cee8d]        # 2f7d086 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1816>
    0x2cae1f9: xor    edx,edx
    0x2cae1fb: mov    rdi,rbx
    0x2cae1fe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae203: lea    rsi,[rip+0x2cee8d]        # 2f7d097 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1827>
    0x2cae20a: mov    edx,0x1
    0x2cae20f: mov    rdi,rbx
    0x2cae212: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae217: lea    rsi,[rip+0x2cee91]        # 2f7d0af <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x183f>
    0x2cae21e: mov    edx,0x2
    0x2cae223: mov    rdi,rbx
    0x2cae226: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae22b: lea    rsi,[rip+0x2cee82]        # 2f7d0b4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1844>
    0x2cae232: mov    edx,0x3
    0x2cae237: mov    rdi,rbx
    0x2cae23a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae23f: lea    rsi,[rip+0x2cee73]        # 2f7d0b9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1849>
    0x2cae246: mov    edx,0x4
    0x2cae24b: mov    rdi,rbx
    0x2cae24e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae253: mov    rdi,rbx
    0x2cae256: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cae25b: lea    rsi,[rip+0x2cee5e]        # 2f7d0c0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1850>
    0x2cae262: mov    rdi,rbx
    0x2cae265: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cae26a: lea    rsi,[rip+0x1ee25a]        # 2e9c4cb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d9b>
    0x2cae271: mov    edx,0x6e273371
    0x2cae276: mov    rdi,rbx
    0x2cae279: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae27e: lea    rsi,[rip+0x2cee4c]        # 2f7d0d1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1861>
    0x2cae285: mov    edx,0xb6e469af
    0x2cae28a: mov    rdi,rbx
    0x2cae28d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae292: lea    rsi,[rip+0x2cee4e]        # 2f7d0e7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1877>
    0x2cae299: mov    edx,0x19a71b70
    0x2cae29e: mov    rdi,rbx
    0x2cae2a1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae2a6: lea    rsi,[rip+0x2b7d73]        # 2f66020 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x40>
    0x2cae2ad: mov    edx,0x9fa5c528
    0x2cae2b2: mov    rdi,rbx
    0x2cae2b5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae2ba: lea    rsi,[rip+0x2b7d6e]        # 2f6602f <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x4f>
    0x2cae2c1: mov    edx,0x9671c7d1
    0x2cae2c6: mov    rdi,rbx
    0x2cae2c9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae2ce: lea    rsi,[rip+0x29b740]        # 2f49a15 <typeinfo name for GameCore::Game::GreatPeople+0x3b5>
    0x2cae2d5: mov    edx,0xa4daffb5
    0x2cae2da: mov    rdi,rbx
    0x2cae2dd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae2e2: lea    rsi,[rip+0x1e8d35]        # 2e9701e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18ee>
    0x2cae2e9: mov    edx,0xf8828e24
    0x2cae2ee: mov    rdi,rbx
    0x2cae2f1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae2f6: lea    rsi,[rip+0x2ce243]        # 2f7c540 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xcd0>
    0x2cae2fd: mov    edx,0x99ec0bce
    0x2cae302: mov    rdi,rbx
    0x2cae305: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae30a: lea    rsi,[rip+0x2b7d2d]        # 2f6603e <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x5e>
    0x2cae311: mov    edx,0xe8e854ba
    0x2cae316: mov    rdi,rbx
    0x2cae319: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae31e: lea    rsi,[rip+0x2b7d2e]        # 2f66053 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x73>
    0x2cae325: mov    edx,0x5ace248
    0x2cae32a: mov    rdi,rbx
    0x2cae32d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae332: lea    rsi,[rip+0x2b7d2e]        # 2f66067 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x87>
    0x2cae339: mov    edx,0xebdeb9f6
    0x2cae33e: mov    rdi,rbx
    0x2cae341: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae346: lea    rsi,[rip+0x2b7d31]        # 2f6607e <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x9e>
    0x2cae34d: mov    edx,0xbd51f5f4
    0x2cae352: mov    rdi,rbx
    0x2cae355: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae35a: lea    rsi,[rip+0x1f61a7]        # 2ea4508 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xedd8>
    0x2cae361: mov    edx,0xe6e2dbb2
    0x2cae366: mov    rdi,rbx
    0x2cae369: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae36e: lea    rsi,[rip+0x2b7d19]        # 2f6608e <typeinfo name for GameCore::Player::Operations::ExecuteScript+0xae>
    0x2cae375: mov    edx,0x61aee7dd
    0x2cae37a: mov    rdi,rbx
    0x2cae37d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae382: lea    rsi,[rip+0x2b7d1c]        # 2f660a5 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0xc5>
    0x2cae389: mov    edx,0x63737dc4
    0x2cae38e: mov    rdi,rbx
    0x2cae391: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae396: lea    rsi,[rip+0x2b7d19]        # 2f660b6 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0xd6>
    0x2cae39d: mov    edx,0x7247e03
    0x2cae3a2: mov    rdi,rbx
    0x2cae3a5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae3aa: lea    rsi,[rip+0x2b7d1c]        # 2f660cd <typeinfo name for GameCore::Player::Operations::ExecuteScript+0xed>
    0x2cae3b1: mov    edx,0x291d387e
    0x2cae3b6: mov    rdi,rbx
    0x2cae3b9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae3be: mov    edx,0xc665ad08
    0x2cae3c3: mov    rdi,rbx
    0x2cae3c6: lea    rsi,[rip+0x2b7d99]        # 2f66166 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x186>
    0x2cae3cd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae3d2: lea    rsi,[rip+0x2b7d04]        # 2f660dd <typeinfo name for GameCore::Player::Operations::ExecuteScript+0xfd>
    0x2cae3d9: mov    edx,0xa68659ab
    0x2cae3de: mov    rdi,rbx
    0x2cae3e1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae3e6: lea    rsi,[rip+0x2b7d01]        # 2f660ee <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x10e>
    0x2cae3ed: mov    edx,0xf97c278b
    0x2cae3f2: mov    rdi,rbx
    0x2cae3f5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae3fa: lea    rsi,[rip+0x2b7cfd]        # 2f660fe <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x11e>
    0x2cae401: mov    edx,0x7d3da99d
    0x2cae406: mov    rdi,rbx
    0x2cae409: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae40e: lea    rsi,[rip+0x2b7cfa]        # 2f6610f <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x12f>
    0x2cae415: mov    edx,0x9e4ddfd9
    0x2cae41a: mov    rdi,rbx
    0x2cae41d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae422: lea    rsi,[rip+0x2b7cf2]        # 2f6611b <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x13b>
    0x2cae429: mov    edx,0x9fc14f7a
    0x2cae42e: mov    rdi,rbx
    0x2cae431: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae436: lea    rsi,[rip+0x2b7cf6]        # 2f66133 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x153>
    0x2cae43d: mov    edx,0xd57e9eb6
    0x2cae442: mov    rdi,rbx
    0x2cae445: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae44a: lea    rsi,[rip+0x2b7cf3]        # 2f66144 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x164>
    0x2cae451: mov    edx,0xedbb0064
    0x2cae456: mov    rdi,rbx
    0x2cae459: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae45e: lea    rsi,[rip+0x2cec97]        # 2f7d0fc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x188c>
    0x2cae465: mov    edx,0x4f830671
    0x2cae46a: mov    rdi,rbx
    0x2cae46d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae472: lea    rsi,[rip+0x2ceca1]        # 2f7d11a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x18aa>
    0x2cae479: mov    edx,0xb0cfd998
    0x2cae47e: mov    rdi,rbx
    0x2cae481: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae486: lea    rsi,[rip+0x2cecac]        # 2f7d139 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x18c9>
    0x2cae48d: mov    edx,0x89885d57
    0x2cae492: mov    rdi,rbx
    0x2cae495: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae49a: lea    rsi,[rip+0x2cecbc]        # 2f7d15d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x18ed>
    0x2cae4a1: mov    edx,0x456ca949
    0x2cae4a6: mov    rdi,rbx
    0x2cae4a9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae4ae: lea    rsi,[rip+0x2cecc7]        # 2f7d17c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x190c>
    0x2cae4b5: mov    edx,0xe4d75de3
    0x2cae4ba: mov    rdi,rbx
    0x2cae4bd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae4c2: lea    rsi,[rip+0x2cecd7]        # 2f7d1a0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1930>
    0x2cae4c9: mov    edx,0x20260530
    0x2cae4ce: mov    rdi,rbx
    0x2cae4d1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae4d6: lea    rsi,[rip+0x2cece2]        # 2f7d1bf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x194f>
    0x2cae4dd: mov    edx,0x1b75025a
    0x2cae4e2: mov    rdi,rbx
    0x2cae4e5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae4ea: lea    rsi,[rip+0x2cecf1]        # 2f7d1e2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1972>
    0x2cae4f1: mov    edx,0x35239b93
    0x2cae4f6: mov    rdi,rbx
    0x2cae4f9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae4fe: lea    rsi,[rip+0x2b7c70]        # 2f66175 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x195>
    0x2cae505: mov    edx,0xdaa47655
    0x2cae50a: mov    rdi,rbx
    0x2cae50d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae512: lea    rsi,[rip+0x2b7c70]        # 2f66189 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x1a9>
    0x2cae519: mov    edx,0x93d53977
    0x2cae51e: mov    rdi,rbx
    0x2cae521: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae526: lea    rsi,[rip+0x2b7c66]        # 2f66193 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x1b3>
    0x2cae52d: mov    edx,0x5229c613
    0x2cae532: mov    rdi,rbx
    0x2cae535: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae53a: lea    rsi,[rip+0x2b7c5d]        # 2f6619e <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x1be>
    0x2cae541: mov    edx,0x3bcabf44
    0x2cae546: mov    rdi,rbx
    0x2cae549: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae54e: lea    rsi,[rip+0x2b7c55]        # 2f661aa <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x1ca>
    0x2cae555: mov    edx,0xd2a827ab
    0x2cae55a: mov    rdi,rbx
    0x2cae55d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae562: lea    rsi,[rip+0x2b7bec]        # 2f66155 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x175>
    0x2cae569: mov    edx,0x14180186
    0x2cae56e: mov    rdi,rbx
    0x2cae571: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae576: mov    edx,0xc65a8ea6
    0x2cae57b: mov    rdi,rbx
    0x2cae57e: lea    rsi,[rip+0x2ce440]        # 2f7c9c5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1155>
    0x2cae585: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae58a: mov    edx,0x97b20a17
    0x2cae58f: mov    rdi,rbx
    0x2cae592: lea    rsi,[rip+0x2ce438]        # 2f7c9d1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1161>
    0x2cae599: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae59e: mov    edx,0xac2fdc09
    0x2cae5a3: mov    rdi,rbx
    0x2cae5a6: lea    rsi,[rip+0x2ce7f5]        # 2f7cda2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1532>
    0x2cae5ad: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae5b2: mov    edx,0x39d9fbb1
    0x2cae5b7: mov    rdi,rbx
    0x2cae5ba: lea    rsi,[rip+0x2ce845]        # 2f7ce06 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1596>
    0x2cae5c1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae5c6: mov    edx,0x1609071a
    0x2cae5cb: mov    rdi,rbx
    0x2cae5ce: lea    rsi,[rip+0x2ce83f]        # 2f7ce14 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15a4>
    0x2cae5d5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae5da: mov    edx,0x97fea5c6
    0x2cae5df: mov    rdi,rbx
    0x2cae5e2: lea    rsi,[rip+0x2ce838]        # 2f7ce21 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15b1>
    0x2cae5e9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae5ee: mov    edx,0x2b8aba02
    0x2cae5f3: mov    rdi,rbx
    0x2cae5f6: lea    rsi,[rip+0x2ce9c3]        # 2f7cfc0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1750>
    0x2cae5fd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae602: lea    rsi,[rip+0x2cebf4]        # 2f7d1fd <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x198d>
    0x2cae609: mov    edx,0x14b7f8a8
    0x2cae60e: mov    rdi,rbx
    0x2cae611: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae616: lea    rsi,[rip+0x2cebf0]        # 2f7d20d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x199d>
    0x2cae61d: mov    edx,0xa60f82f4
    0x2cae622: mov    rdi,rbx
    0x2cae625: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae62a: mov    edx,0x1c32c6fc
    0x2cae62f: mov    rdi,rbx
    0x2cae632: lea    rsi,[rip+0x2ce507]        # 2f7cb40 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12d0>
    0x2cae639: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae63e: lea    rsi,[rip+0x2cebd9]        # 2f7d21e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x19ae>
    0x2cae645: mov    edx,0xa44b2907
    0x2cae64a: mov    rdi,rbx
    0x2cae64d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae652: lea    rsi,[rip+0x2cebd7]        # 2f7d230 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x19c0>
    0x2cae659: mov    edx,0x22a25b8b
    0x2cae65e: mov    rdi,rbx
    0x2cae661: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae666: lea    rsi,[rip+0x2cebd7]        # 2f7d244 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x19d4>
    0x2cae66d: mov    edx,0xaddd95f
    0x2cae672: mov    rdi,rbx
    0x2cae675: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae67a: lea    rsi,[rip+0x2cebde]        # 2f7d25f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x19ef>
    0x2cae681: mov    edx,0x71730cc2
    0x2cae686: mov    rdi,rbx
    0x2cae689: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae68e: mov    edx,0x5fae19ef
    0x2cae693: mov    rdi,rbx
    0x2cae696: lea    rsi,[rip+0x2ce6b8]        # 2f7cd55 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14e5>
    0x2cae69d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae6a2: lea    rsi,[rip+0x2cebd4]        # 2f7d27d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a0d>
    0x2cae6a9: mov    edx,0x4ba1e5ce
    0x2cae6ae: mov    rdi,rbx
    0x2cae6b1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae6b6: lea    rsi,[rip+0x2cebcf]        # 2f7d28c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a1c>
    0x2cae6bd: mov    edx,0x2007e959
    0x2cae6c2: mov    rdi,rbx
    0x2cae6c5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae6ca: lea    rsi,[rip+0x2cebca]        # 2f7d29b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a2b>
    0x2cae6d1: mov    edx,0x483191c
    0x2cae6d6: mov    rdi,rbx
    0x2cae6d9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae6de: lea    rsi,[rip+0x2cebc7]        # 2f7d2ac <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a3c>
    0x2cae6e5: mov    edx,0x6f25158b
    0x2cae6ea: mov    rdi,rbx
    0x2cae6ed: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae6f2: lea    rsi,[rip+0x2cebc4]        # 2f7d2bd <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a4d>
    0x2cae6f9: mov    edx,0xba2f6c9f
    0x2cae6fe: mov    rdi,rbx
    0x2cae701: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae706: lea    rsi,[rip+0x2cebc3]        # 2f7d2d0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a60>
    0x2cae70d: mov    edx,0x385fc342
    0x2cae712: mov    rdi,rbx
    0x2cae715: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae71a: mov    edx,0xc26f6f5b
    0x2cae71f: mov    rdi,rbx
    0x2cae722: mov    rsi,r15
    0x2cae725: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae72a: lea    rsi,[rip+0x2cebc2]        # 2f7d2f3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a83>
    0x2cae731: mov    edx,0x3c0415e2
    0x2cae736: mov    rdi,rbx
    0x2cae739: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae73e: lea    rsi,[rip+0x2cebbd]        # 2f7d302 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1a92>
    0x2cae745: mov    edx,0x57a21975
    0x2cae74a: mov    rdi,rbx
    0x2cae74d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae752: lea    rsi,[rip+0x2cebb8]        # 2f7d311 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1aa1>
    0x2cae759: mov    edx,0xdc6e26b0
    0x2cae75e: mov    rdi,rbx
    0x2cae761: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae766: mov    edx,0xb5361112
    0x2cae76b: mov    rdi,rbx
    0x2cae76e: lea    rsi,[rip+0x2ce5cc]        # 2f7cd41 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x14d1>
    0x2cae775: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae77a: lea    rsi,[rip+0x2ceba7]        # 2f7d328 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ab8>
    0x2cae781: mov    edx,0x2baddf94
    0x2cae786: mov    rdi,rbx
    0x2cae789: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae78e: lea    rsi,[rip+0x2ceb9e]        # 2f7d333 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ac3>
    0x2cae795: mov    edx,0xd893a64
    0x2cae79a: mov    rdi,rbx
    0x2cae79d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae7a2: lea    rsi,[rip+0x2ceb99]        # 2f7d342 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ad2>
    0x2cae7a9: mov    edx,0x662f36f3
    0x2cae7ae: mov    rdi,rbx
    0x2cae7b1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae7b6: lea    rsi,[rip+0x2ceb94]        # 2f7d351 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ae1>
    0x2cae7bd: mov    edx,0x262cb79e
    0x2cae7c2: mov    rdi,rbx
    0x2cae7c5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae7ca: lea    rsi,[rip+0x2ceb8f]        # 2f7d360 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1af0>
    0x2cae7d1: mov    edx,0xe5f2cf9b
    0x2cae7d6: mov    rdi,rbx
    0x2cae7d9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae7de: lea    rsi,[rip+0x2ceb8b]        # 2f7d370 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b00>
    0x2cae7e5: mov    edx,0x84dbad68
    0x2cae7ea: mov    rdi,rbx
    0x2cae7ed: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae7f2: lea    rsi,[rip+0x2ceb8a]        # 2f7d383 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b13>
    0x2cae7f9: mov    edx,0xb18e6fa8
    0x2cae7fe: mov    rdi,rbx
    0x2cae801: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae806: lea    rsi,[rip+0x2ceb8a]        # 2f7d397 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b27>
    0x2cae80d: mov    edx,0xaf5e1625
    0x2cae812: mov    rdi,rbx
    0x2cae815: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae81a: lea    rsi,[rip+0x2ceb8a]        # 2f7d3ab <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b3b>
    0x2cae821: mov    edx,0x6d4bd4ea
    0x2cae826: mov    rdi,rbx
    0x2cae829: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae82e: lea    rsi,[rip+0x2ceb94]        # 2f7d3c9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b59>
    0x2cae835: mov    edx,0xdcbf23c7
    0x2cae83a: mov    rdi,rbx
    0x2cae83d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae842: lea    rsi,[rip+0x2ceb90]        # 2f7d3d9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b69>
    0x2cae849: mov    edx,0x15323433
    0x2cae84e: mov    rdi,rbx
    0x2cae851: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae856: lea    rsi,[rip+0x2ceb91]        # 2f7d3ee <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b7e>
    0x2cae85d: mov    edx,0x6a475e64
    0x2cae862: mov    rdi,rbx
    0x2cae865: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae86a: lea    rsi,[rip+0x2ceb96]        # 2f7d407 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1b97>
    0x2cae871: mov    edx,0x4adaf2b8
    0x2cae876: mov    rdi,rbx
    0x2cae879: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae87e: lea    rsi,[rip+0x2ceb9d]        # 2f7d422 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1bb2>
    0x2cae885: mov    edx,0xee7635d
    0x2cae88a: mov    rdi,rbx
    0x2cae88d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae892: lea    rsi,[rip+0x2ceb9f]        # 2f7d438 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1bc8>
    0x2cae899: mov    edx,0xfb44138c
    0x2cae89e: mov    rdi,rbx
    0x2cae8a1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae8a6: lea    rsi,[rip+0x2ceba1]        # 2f7d44e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1bde>
    0x2cae8ad: mov    edx,0xf6c73455
    0x2cae8b2: mov    rdi,rbx
    0x2cae8b5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae8ba: lea    rsi,[rip+0x2ceba8]        # 2f7d469 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1bf9>
    0x2cae8c1: mov    edx,0xdf52dc5b
    0x2cae8c6: mov    rdi,rbx
    0x2cae8c9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae8ce: mov    rdi,rbx
    0x2cae8d1: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cae8d6: lea    rsi,[rip+0x2ceba4]        # 2f7d481 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c11>
    0x2cae8dd: mov    rdi,rbx
    0x2cae8e0: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cae8e5: mov    edx,0x7341ab55
    0x2cae8ea: mov    rdi,rbx
    0x2cae8ed: lea    r13,[rip+0x2ce5cf]        # 2f7cec3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1653>
    0x2cae8f4: mov    rsi,r13
    0x2cae8f7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae8fc: mov    edx,0x2bcc4eb1
    0x2cae901: mov    rdi,rbx
    0x2cae904: mov    rsi,r12
    0x2cae907: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae90c: mov    edx,0x1525901c
    0x2cae911: mov    rdi,rbx
    0x2cae914: mov    rsi,rbp
    0x2cae917: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae91c: mov    edx,0x85339de1
    0x2cae921: mov    rdi,rbx
    0x2cae924: lea    rsi,[rip+0x2d0160]        # 2f7ea8b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x321b>
    0x2cae92b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae930: lea    rsi,[rip+0x1e8a83]        # 2e973ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c8a>
    0x2cae937: mov    edx,0x95376df0
    0x2cae93c: mov    rdi,rbx
    0x2cae93f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae944: mov    edx,0x257d8b5f
    0x2cae949: mov    rdi,rbx
    0x2cae94c: lea    rsi,[rip+0x1ea617]        # 2e98f6a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x383a>
    0x2cae953: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae958: xor    edx,edx
    0x2cae95a: mov    rdi,rbx
    0x2cae95d: lea    r15,[rip+0x1f135e]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x2cae964: mov    rsi,r15
    0x2cae967: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae96c: mov    edx,0xc282e3b8
    0x2cae971: mov    rdi,rbx
    0x2cae974: lea    rsi,[rip+0x2ce33d]        # 2f7ccb8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1448>
    0x2cae97b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae980: mov    edx,0x8f2d3630
    0x2cae985: mov    rdi,rbx
    0x2cae988: lea    rsi,[rip+0x2ce335]        # 2f7ccc4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1454>
    0x2cae98f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae994: mov    edx,0x34fec04d
    0x2cae999: mov    rdi,rbx
    0x2cae99c: mov    rsi,r14
    0x2cae99f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae9a4: xor    edx,edx
    0x2cae9a6: mov    rdi,rbx
    0x2cae9a9: lea    rsi,[rip+0x2ce332]        # 2f7cce2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1472>
    0x2cae9b0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae9b5: mov    edx,0x87150719
    0x2cae9ba: mov    rdi,rbx
    0x2cae9bd: lea    r14,[rip+0x2ce32c]        # 2f7ccf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1480>
    0x2cae9c4: mov    rsi,r14
    0x2cae9c7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae9cc: mov    edx,0x1f6eef50
    0x2cae9d1: mov    rdi,rbx
    0x2cae9d4: lea    rsi,[rip+0x2ce325]        # 2f7cd00 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1490>
    0x2cae9db: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae9e0: mov    edx,0xa3540d8d
    0x2cae9e5: mov    rdi,rbx
    0x2cae9e8: lea    rsi,[rip+0x2ce31d]        # 2f7cd0c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x149c>
    0x2cae9ef: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cae9f4: mov    edx,0x3c0dec5b
    0x2cae9f9: mov    rdi,rbx
    0x2cae9fc: lea    r12,[rip+0x1eec7c]        # 2e9d67f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7f4f>
    0x2caea03: mov    rsi,r12
    0x2caea06: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caea0b: lea    rsi,[rip+0x2549dc]        # 2f033ee <typeinfo name for GameCore::Quests::Manager+0x12e>
    0x2caea12: mov    edx,0x88f401ab
    0x2caea17: mov    rdi,rbx
    0x2caea1a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caea1f: mov    edx,0x947248c1
    0x2caea24: mov    rdi,rbx
    0x2caea27: lea    rsi,[rip+0x2e24f4]        # 2f90f22 <typeinfo name for GameCore::Unit::Commands::ActivateGreatPerson+0x652>
    0x2caea2e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caea33: mov    rdi,rbx
    0x2caea36: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caea3b: lea    rsi,[rip+0x2cea56]        # 2f7d498 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c28>
    0x2caea42: mov    rdi,rbx
    0x2caea45: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caea4a: mov    rax,QWORD PTR [rip+0xe67d5f]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x2caea51: mov    edx,DWORD PTR [rax]
    0x2caea53: lea    rsi,[rip+0x2cea49]        # 2f7d4a3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c33>
    0x2caea5a: mov    rdi,rbx
    0x2caea5d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caea62: mov    rax,QWORD PTR [rip+0xe5ddef]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x2caea69: mov    edx,DWORD PTR [rax]
    0x2caea6b: lea    rsi,[rip+0x164966]        # 2e133d8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1928>
    0x2caea72: mov    rdi,rbx
    0x2caea75: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caea7a: mov    rax,QWORD PTR [rip+0xe5df7f]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2caea81: mov    edx,DWORD PTR [rax]
    0x2caea83: lea    rsi,[rip+0x2a58eb]        # 2f54375 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xb5>
    0x2caea8a: mov    rdi,rbx
    0x2caea8d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caea92: mov    rax,QWORD PTR [rip+0xe64faf]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x2caea99: mov    edx,DWORD PTR [rax]
    0x2caea9b: lea    rsi,[rip+0x255017]        # 2f03ab9 <typeinfo name for GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}+0x1a9>
    0x2caeaa2: mov    rdi,rbx
    0x2caeaa5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeaaa: mov    rax,QWORD PTR [rip+0xe6e43f]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x2caeab1: mov    edx,DWORD PTR [rax]
    0x2caeab3: lea    rsi,[rip+0x254fdf]        # 2f03a99 <typeinfo name for GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}+0x189>
    0x2caeaba: mov    rdi,rbx
    0x2caeabd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeac2: mov    rax,QWORD PTR [rip+0xe60faf]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2caeac9: mov    edx,DWORD PTR [rax]
    0x2caeacb: lea    rsi,[rip+0x2cfb63]        # 2f7e635 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2dc5>
    0x2caead2: mov    rdi,rbx
    0x2caead5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeada: mov    rdi,rbx
    0x2caeadd: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caeae2: lea    rsi,[rip+0x2ce9bf]        # 2f7d4a8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c38>
    0x2caeae9: mov    rdi,rbx
    0x2caeaec: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caeaf1: mov    edx,0xa242ce59
    0x2caeaf6: mov    rdi,rbx
    0x2caeaf9: lea    rsi,[rip+0x1630a9]        # 2e11ba9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf9>
    0x2caeb00: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb05: lea    rsi,[rip+0x2ce9ad]        # 2f7d4b9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c49>
    0x2caeb0c: mov    edx,0xb4edd43f
    0x2caeb11: mov    rdi,rbx
    0x2caeb14: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb19: mov    edx,0xd34b69c0
    0x2caeb1e: mov    rdi,rbx
    0x2caeb21: lea    rsi,[rip+0x2be181]        # 2f6cca9 <typeinfo name for GameCore::Rules::Civilizations::Shared::Instance+0x5f9>
    0x2caeb28: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb2d: lea    rsi,[rip+0x2ce98d]        # 2f7d4c1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c51>
    0x2caeb34: mov    edx,0x353e51f5
    0x2caeb39: mov    rdi,rbx
    0x2caeb3c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb41: lea    rsi,[rip+0x2cd1d1]        # 2f7bd19 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x4a9>
    0x2caeb48: mov    edx,0xbf458e5
    0x2caeb4d: mov    rdi,rbx
    0x2caeb50: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb55: lea    rsi,[rip+0x1f0ac5]        # 2e9f621 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ef1>
    0x2caeb5c: mov    edx,0x1fc9af6d
    0x2caeb61: mov    rdi,rbx
    0x2caeb64: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb69: lea    rsi,[rip+0x2ce95a]        # 2f7d4ca <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c5a>
    0x2caeb70: mov    edx,0x9c9e40c4
    0x2caeb75: mov    rdi,rbx
    0x2caeb78: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb7d: lea    rsi,[rip+0x2ce956]        # 2f7d4da <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c6a>
    0x2caeb84: mov    edx,0x73cd1698
    0x2caeb89: mov    rdi,rbx
    0x2caeb8c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeb91: lea    rsi,[rip+0x2ce4ba]        # 2f7d052 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x17e2>
    0x2caeb98: mov    edx,0x8ae0007d
    0x2caeb9d: mov    rdi,rbx
    0x2caeba0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeba5: lea    rsi,[rip+0x2ce935]        # 2f7d4e1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c71>
    0x2caebac: mov    edx,0xc9903c80
    0x2caebb1: mov    rdi,rbx
    0x2caebb4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caebb9: lea    rsi,[rip+0x2ce931]        # 2f7d4f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c81>
    0x2caebc0: mov    edx,0xfcfe4c4d
    0x2caebc5: mov    rdi,rbx
    0x2caebc8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caebcd: lea    rsi,[rip+0x2bb456]        # 2f6a02a <RecycledIDContainerVersion_Current+0x416>
    0x2caebd4: mov    edx,0x1d13421d
    0x2caebd9: mov    rdi,rbx
    0x2caebdc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caebe1: lea    rsi,[rip+0x2bb459]        # 2f6a041 <RecycledIDContainerVersion_Current+0x42d>
    0x2caebe8: mov    edx,0xae2337d1
    0x2caebed: mov    rdi,rbx
    0x2caebf0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caebf5: lea    rsi,[rip+0x2ce904]        # 2f7d500 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1c90>
    0x2caebfc: mov    edx,0x5ea751e8
    0x2caec01: mov    rdi,rbx
    0x2caec04: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec09: lea    rsi,[rip+0x2ce904]        # 2f7d514 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ca4>
    0x2caec10: mov    edx,0xad2ecad4
    0x2caec15: mov    rdi,rbx
    0x2caec18: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec1d: lea    rsi,[rip+0x16431b]        # 2e12f3f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x148f>
    0x2caec24: mov    edx,0xb8e60f7f
    0x2caec29: mov    rdi,rbx
    0x2caec2c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec31: lea    rsi,[rip+0x1f52cb]        # 2ea3f03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7d3>
    0x2caec38: mov    edx,0x666d2d87
    0x2caec3d: mov    rdi,rbx
    0x2caec40: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec45: lea    rsi,[rip+0x2ce8d2]        # 2f7d51e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1cae>
    0x2caec4c: mov    edx,0x2a50a9d8
    0x2caec51: mov    rdi,rbx
    0x2caec54: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec59: lea    rsi,[rip+0x2ce8c6]        # 2f7d526 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1cb6>
    0x2caec60: mov    edx,0xd854f833
    0x2caec65: mov    rdi,rbx
    0x2caec68: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec6d: lea    rsi,[rip+0x1641e9]        # 2e12e5d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13ad>
    0x2caec74: mov    edx,0xb3ec17d3
    0x2caec79: mov    rdi,rbx
    0x2caec7c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec81: lea    rsi,[rip+0x2ce8a7]        # 2f7d52f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1cbf>
    0x2caec88: mov    edx,0xdc60e164
    0x2caec8d: mov    rdi,rbx
    0x2caec90: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caec95: lea    rsi,[rip+0x2ce8a3]        # 2f7d53f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ccf>
    0x2caec9c: mov    edx,0x940a6c81
    0x2caeca1: mov    rdi,rbx
    0x2caeca4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeca9: lea    rsi,[rip+0x2ce89f]        # 2f7d54f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1cdf>
    0x2caecb0: mov    edx,0x9ff82652
    0x2caecb5: mov    rdi,rbx
    0x2caecb8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caecbd: mov    edx,0x4d75cf01
    0x2caecc2: mov    rdi,rbx
    0x2caecc5: lea    rsi,[rip+0x2b749a]        # 2f66166 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x186>
    0x2caeccc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caecd1: lea    rsi,[rip+0x2ce881]        # 2f7d559 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ce9>
    0x2caecd8: mov    edx,0x19d6e65c
    0x2caecdd: mov    rdi,rbx
    0x2caece0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caece5: lea    rsi,[rip+0x2ce87e]        # 2f7d56a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1cfa>
    0x2caecec: mov    edx,0xa46efbb1
    0x2caecf1: mov    rdi,rbx
    0x2caecf4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caecf9: lea    rsi,[rip+0x2ce879]        # 2f7d579 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d09>
    0x2caed00: mov    edx,0x5fb835b2
    0x2caed05: mov    rdi,rbx
    0x2caed08: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed0d: lea    rsi,[rip+0x2ce878]        # 2f7d58c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d1c>
    0x2caed14: mov    edx,0x9b988476
    0x2caed19: mov    rdi,rbx
    0x2caed1c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed21: lea    rsi,[rip+0x2ce874]        # 2f7d59c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d2c>
    0x2caed28: mov    edx,0x5ea3895f
    0x2caed2d: mov    rdi,rbx
    0x2caed30: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed35: lea    rsi,[rip+0x2ce871]        # 2f7d5ad <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d3d>
    0x2caed3c: mov    edx,0xad4cd51e
    0x2caed41: mov    rdi,rbx
    0x2caed44: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed49: lea    rsi,[rip+0x2ce867]        # 2f7d5b7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d47>
    0x2caed50: mov    edx,0x25eb8706
    0x2caed55: mov    rdi,rbx
    0x2caed58: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed5d: mov    edx,0xd6ee6f87
    0x2caed62: mov    rdi,rbx
    0x2caed65: lea    rsi,[rip+0x2cdd94]        # 2f7cb00 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1290>
    0x2caed6c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed71: mov    edx,0x438a2440
    0x2caed76: mov    rdi,rbx
    0x2caed79: lea    rsi,[rip+0x2cdd92]        # 2f7cb12 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12a2>
    0x2caed80: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed85: mov    edx,0x53777b05
    0x2caed8a: mov    rdi,rbx
    0x2caed8d: lea    rsi,[rip+0x2cdd5c]        # 2f7caf0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1280>
    0x2caed94: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caed99: mov    edx,0x4a6c4a44
    0x2caed9e: mov    rdi,rbx
    0x2caeda1: lea    rsi,[rip+0x2cdd50]        # 2f7caf8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1288>
    0x2caeda8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caedad: mov    edx,0x3fefdf17
    0x2caedb2: mov    rdi,rbx
    0x2caedb5: lea    rsi,[rip+0x2cdd64]        # 2f7cb20 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12b0>
    0x2caedbc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caedc1: mov    edx,0x7b21f796
    0x2caedc6: mov    rdi,rbx
    0x2caedc9: lea    rsi,[rip+0x2cdd62]        # 2f7cb32 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x12c2>
    0x2caedd0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caedd5: mov    edx,0xd98081f5
    0x2caedda: mov    rdi,rbx
    0x2caeddd: lea    rsi,[rip+0x2ce20b]        # 2f7cfef <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x177f>
    0x2caede4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caede9: lea    rsi,[rip+0x2ce7d5]        # 2f7d5c5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d55>
    0x2caedf0: mov    edx,0xc8b78a39
    0x2caedf5: mov    rdi,rbx
    0x2caedf8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caedfd: mov    rdi,rbx
    0x2caee00: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caee05: lea    rsi,[rip+0x2ce7ce]        # 2f7d5da <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d6a>
    0x2caee0c: mov    rdi,rbx
    0x2caee0f: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caee14: mov    edx,0x1525901c
    0x2caee19: mov    rdi,rbx
    0x2caee1c: mov    rsi,rbp
    0x2caee1f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caee24: mov    edx,0x315247e7
    0x2caee29: mov    rdi,rbx
    0x2caee2c: lea    rsi,[rip+0x1e868a]        # 2e974bd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d8d>
    0x2caee33: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caee38: mov    edx,0x7341ab55
    0x2caee3d: mov    rdi,rbx
    0x2caee40: mov    rsi,r13
    0x2caee43: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caee48: mov    edx,0x3c0dec5b
    0x2caee4d: mov    rdi,rbx
    0x2caee50: mov    rsi,r12
    0x2caee53: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caee58: mov    edx,0x87150719
    0x2caee5d: mov    rdi,rbx
    0x2caee60: mov    rsi,r14
    0x2caee63: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caee68: mov    rdi,rbx
    0x2caee6b: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caee70: lea    rsi,[rip+0x2ce776]        # 2f7d5ed <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d7d>
    0x2caee77: mov    rdi,rbx
    0x2caee7a: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caee7f: lea    rsi,[rip+0x2ce77e]        # 2f7d604 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d94>
    0x2caee86: mov    edx,0x55592f25
    0x2caee8b: mov    rdi,rbx
    0x2caee8e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caee93: lea    rsi,[rip+0x1eb70f]        # 2e9a5a9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e79>
    0x2caee9a: mov    edx,0x9eb82c8b
    0x2caee9f: mov    rdi,rbx
    0x2caeea2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeea7: lea    rsi,[rip+0x275e16]        # 2f24cc4 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x1d4>
    0x2caeeae: mov    edx,0x2eea931f
    0x2caeeb3: mov    rdi,rbx
    0x2caeeb6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeebb: lea    rsi,[rip+0x27650e]        # 2f253d0 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x8e0>
    0x2caeec2: mov    edx,0x1d6a8599
    0x2caeec7: mov    rdi,rbx
    0x2caeeca: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeecf: lea    rsi,[rip+0x2d8d01]        # 2f87bd7 <GameSummaryRepository_CurrentVersion+0x567>
    0x2caeed6: mov    edx,0x57c6ed30
    0x2caeedb: mov    rdi,rbx
    0x2caeede: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeee3: lea    rsi,[rip+0x2ce74d]        # 2f7d637 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1dc7>
    0x2caeeea: mov    edx,0x730c22a7
    0x2caeeef: mov    rdi,rbx
    0x2caeef2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeef7: lea    rsi,[rip+0x2ce70f]        # 2f7d60d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1d9d>
    0x2caeefe: mov    edx,0xa544d916
    0x2caef03: mov    rdi,rbx
    0x2caef06: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef0b: lea    rsi,[rip+0x2ce707]        # 2f7d619 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1da9>
    0x2caef12: mov    edx,0xc6d9cb06
    0x2caef17: mov    rdi,rbx
    0x2caef1a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef1f: lea    rsi,[rip+0x2ce709]        # 2f7d62f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1dbf>
    0x2caef26: mov    edx,0x6d8dcc3e
    0x2caef2b: mov    rdi,rbx
    0x2caef2e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef33: lea    rsi,[rip+0x2ce6ef]        # 2f7d629 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1db9>
    0x2caef3a: mov    edx,0x786c210
    0x2caef3f: mov    rdi,rbx
    0x2caef42: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef47: lea    rsi,[rip+0x1e9bad]        # 2e98afb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33cb>
    0x2caef4e: mov    edx,0xb223c62d
    0x2caef53: mov    rdi,rbx
    0x2caef56: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef5b: lea    rsi,[rip+0x1e9d9c]        # 2e98cfe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35ce>
    0x2caef62: mov    edx,0x4292e3cf
    0x2caef67: mov    rdi,rbx
    0x2caef6a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef6f: lea    rsi,[rip+0x28d162]        # 2f3c0d8 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x1018>
    0x2caef76: mov    edx,0xd385cd83
    0x2caef7b: mov    rdi,rbx
    0x2caef7e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef83: lea    rsi,[rip+0x2ce6b7]        # 2f7d641 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1dd1>
    0x2caef8a: mov    edx,0xb4b611cf
    0x2caef8f: mov    rdi,rbx
    0x2caef92: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caef97: lea    rsi,[rip+0x2ce6ba]        # 2f7d658 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1de8>
    0x2caef9e: mov    edx,0xaf6eeeff
    0x2caefa3: mov    rdi,rbx
    0x2caefa6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caefab: lea    r14,[rip+0x255c76]        # 2f04c28 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6e8>
    0x2caefb2: mov    edx,0x95f2cf6e
    0x2caefb7: mov    rdi,rbx
    0x2caefba: mov    rsi,r14
    0x2caefbd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caefc2: lea    rsi,[rip+0x2ce6a1]        # 2f7d66a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1dfa>
    0x2caefc9: mov    edx,0xfb690aab
    0x2caefce: mov    rdi,rbx
    0x2caefd1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caefd6: lea    rsi,[rip+0x2ce6a1]        # 2f7d67e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e0e>
    0x2caefdd: mov    edx,0x82a7e998
    0x2caefe2: mov    rdi,rbx
    0x2caefe5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caefea: lea    rsi,[rip+0x2ce699]        # 2f7d68a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e1a>
    0x2caeff1: mov    edx,0xe13c019
    0x2caeff6: mov    rdi,rbx
    0x2caeff9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caeffe: lea    rsi,[rip+0x2cdb6c]        # 2f7cb71 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1301>
    0x2caf005: mov    edx,0xa7c79e07
    0x2caf00a: mov    rdi,rbx
    0x2caf00d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf012: lea    rsi,[rip+0x2ce681]        # 2f7d69a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e2a>
    0x2caf019: mov    edx,0x1bf8bff0
    0x2caf01e: mov    rdi,rbx
    0x2caf021: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf026: lea    rsi,[rip+0x2ce67e]        # 2f7d6ab <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e3b>
    0x2caf02d: mov    edx,0x2a10b898
    0x2caf032: mov    rdi,rbx
    0x2caf035: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf03a: lea    rsi,[rip+0x1ec163]        # 2e9b1a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a74>
    0x2caf041: mov    edx,0x32d7cbf4
    0x2caf046: mov    rdi,rbx
    0x2caf049: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf04e: lea    rsi,[rip+0x2ce661]        # 2f7d6b6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e46>
    0x2caf055: mov    edx,0x3399a202
    0x2caf05a: mov    rdi,rbx
    0x2caf05d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf062: lea    rsi,[rip+0x2ce65f]        # 2f7d6c8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e58>
    0x2caf069: mov    edx,0x23adddf8
    0x2caf06e: mov    rdi,rbx
    0x2caf071: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf076: lea    rsi,[rip+0x2ce65f]        # 2f7d6dc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e6c>
    0x2caf07d: mov    edx,0x38e3f060
    0x2caf082: mov    rdi,rbx
    0x2caf085: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf08a: lea    rsi,[rip+0x271b74]        # 2f20c05 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x695>
    0x2caf091: mov    edx,0xef680bed
    0x2caf096: mov    rdi,rbx
    0x2caf099: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf09e: lea    rsi,[rip+0x2ce649]        # 2f7d6ee <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e7e>
    0x2caf0a5: mov    edx,0x19cc5583
    0x2caf0aa: mov    rdi,rbx
    0x2caf0ad: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf0b2: lea    rsi,[rip+0x2ce63f]        # 2f7d6f8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1e88>
    0x2caf0b9: mov    edx,0xffa71056
    0x2caf0be: mov    rdi,rbx
    0x2caf0c1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf0c6: lea    rsi,[rip+0x2ce652]        # 2f7d71f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1eaf>
    0x2caf0cd: mov    edx,0x19d2b3f6
    0x2caf0d2: mov    rdi,rbx
    0x2caf0d5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf0da: lea    rsi,[rip+0x2ce652]        # 2f7d733 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ec3>
    0x2caf0e1: mov    edx,0xb2971e4
    0x2caf0e6: mov    rdi,rbx
    0x2caf0e9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf0ee: lea    rsi,[rip+0x2ce64d]        # 2f7d742 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ed2>
    0x2caf0f5: mov    edx,0x240b41bc
    0x2caf0fa: mov    rdi,rbx
    0x2caf0fd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf102: lea    rsi,[rip+0x2ce64e]        # 2f7d757 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ee7>
    0x2caf109: mov    edx,0x3e03e415
    0x2caf10e: mov    rdi,rbx
    0x2caf111: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf116: lea    rsi,[rip+0x2ce650]        # 2f7d76d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1efd>
    0x2caf11d: mov    edx,0x3c8e1717
    0x2caf122: mov    rdi,rbx
    0x2caf125: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf12a: lea    rsi,[rip+0x2ce652]        # 2f7d783 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f13>
    0x2caf131: mov    edx,0xb064dc49
    0x2caf136: mov    rdi,rbx
    0x2caf139: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf13e: lea    rsi,[rip+0x2ce652]        # 2f7d797 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f27>
    0x2caf145: mov    edx,0xdf5078d4
    0x2caf14a: mov    rdi,rbx
    0x2caf14d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf152: lea    rsi,[rip+0x2ce652]        # 2f7d7ab <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f3b>
    0x2caf159: mov    edx,0x6839883c
    0x2caf15e: mov    rdi,rbx
    0x2caf161: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf166: lea    rsi,[rip+0x2ce655]        # 2f7d7c2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f52>
    0x2caf16d: mov    edx,0xac8b21a7
    0x2caf172: mov    rdi,rbx
    0x2caf175: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf17a: lea    rsi,[rip+0x2ce657]        # 2f7d7d8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f68>
    0x2caf181: mov    edx,0xb3ac66b4
    0x2caf186: mov    rdi,rbx
    0x2caf189: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf18e: lea    rsi,[rip+0x2ce65c]        # 2f7d7f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f81>
    0x2caf195: mov    edx,0x41370dd6
    0x2caf19a: mov    rdi,rbx
    0x2caf19d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf1a2: lea    rsi,[rip+0x2ce65e]        # 2f7d807 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1f97>
    0x2caf1a9: mov    edx,0x46421e43
    0x2caf1ae: mov    rdi,rbx
    0x2caf1b1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf1b6: mov    rdi,rbx
    0x2caf1b9: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf1be: lea    rsi,[rip+0x2ce659]        # 2f7d81e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1fae>
    0x2caf1c5: mov    rdi,rbx
    0x2caf1c8: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf1cd: lea    rsi,[rip+0x2ce661]        # 2f7d835 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1fc5>
    0x2caf1d4: xor    edx,edx
    0x2caf1d6: mov    rdi,rbx
    0x2caf1d9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf1de: lea    rsi,[rip+0x2ce663]        # 2f7d848 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1fd8>
    0x2caf1e5: mov    edx,0x1
    0x2caf1ea: mov    rdi,rbx
    0x2caf1ed: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf1f2: lea    rsi,[rip+0x2ce65f]        # 2f7d858 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1fe8>
    0x2caf1f9: mov    edx,0x2
    0x2caf1fe: mov    rdi,rbx
    0x2caf201: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf206: lea    rsi,[rip+0x2ce65a]        # 2f7d867 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1ff7>
    0x2caf20d: mov    rdi,rbx
    0x2caf210: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf215: lea    rsi,[rip+0x25b8de]        # 2f0aafa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x28a>
    0x2caf21c: xor    edx,edx
    0x2caf21e: mov    rdi,rbx
    0x2caf221: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf226: lea    rsi,[rip+0x2ce654]        # 2f7d881 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2011>
    0x2caf22d: mov    edx,0x1
    0x2caf232: mov    rdi,rbx
    0x2caf235: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf23a: lea    rsi,[rip+0x2ce64f]        # 2f7d890 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2020>
    0x2caf241: mov    edx,0x2
    0x2caf246: mov    rdi,rbx
    0x2caf249: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf24e: lea    rsi,[rip+0x2ce64b]        # 2f7d8a0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2030>
    0x2caf255: mov    rdi,rbx
    0x2caf258: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf25d: xor    edx,edx
    0x2caf25f: mov    rdi,rbx
    0x2caf262: mov    rsi,r15
    0x2caf265: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf26a: lea    rsi,[rip+0x2e2ed0]        # 2f92141 <typeinfo name for GameCore::Unit::Commands::HarvestWonder+0xb1>
    0x2caf271: mov    edx,0x2
    0x2caf276: mov    rdi,rbx
    0x2caf279: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf27e: lea    rsi,[rip+0x2ce631]        # 2f7d8b6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2046>
    0x2caf285: mov    edx,0x4
    0x2caf28a: mov    rdi,rbx
    0x2caf28d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf292: lea    rsi,[rip+0x277e40]        # 2f270d9 <GameCore::Configuration::Game::CurrentVersion+0x17fd>
    0x2caf299: mov    edx,0x1
    0x2caf29e: mov    rdi,rbx
    0x2caf2a1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf2a6: mov    rdi,rbx
    0x2caf2a9: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf2ae: lea    rsi,[rip+0x2ce60c]        # 2f7d8c1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2051>
    0x2caf2b5: mov    rdi,rbx
    0x2caf2b8: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf2bd: lea    r13,[rip+0x1efc61]        # 2e9ef25 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97f5>
    0x2caf2c4: mov    edx,0x11351026
    0x2caf2c9: mov    rdi,rbx
    0x2caf2cc: mov    rsi,r13
    0x2caf2cf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf2d4: mov    edx,0xf7a356cf
    0x2caf2d9: mov    rdi,rbx
    0x2caf2dc: lea    rsi,[rip+0x2cf7a8]        # 2f7ea8b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x321b>
    0x2caf2e3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf2e8: lea    rsi,[rip+0x28d0f2]        # 2f3c3e1 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x1321>
    0x2caf2ef: mov    edx,0xd180288f
    0x2caf2f4: mov    rdi,rbx
    0x2caf2f7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf2fc: lea    rsi,[rip+0x164988]        # 2e13c8b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21db>
    0x2caf303: mov    edx,0xa8a6f95c
    0x2caf308: mov    rdi,rbx
    0x2caf30b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf310: lea    rsi,[rip+0x2bbb8c]        # 2f6aea3 <typeinfo name for GameCore::Map::Player::Visibility::Manager::ChangeRadiusVisibilityCount(GameCore::PlayerTypes, int, int, int)::$_0+0x73>
    0x2caf317: mov    edx,0xb6f48e2b
    0x2caf31c: mov    rdi,rbx
    0x2caf31f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf324: lea    rsi,[rip+0x2ce5ab]        # 2f7d8d6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2066>
    0x2caf32b: mov    edx,0xb6f48e2b
    0x2caf330: mov    rdi,rbx
    0x2caf333: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf338: mov    rdi,rbx
    0x2caf33b: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf340: lea    rsi,[rip+0x2ce598]        # 2f7d8df <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x206f>
    0x2caf347: mov    rdi,rbx
    0x2caf34a: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf34f: lea    rsi,[rip+0x27945e]        # 2f287b4 <GameCore::Configuration::Game::CurrentVersion+0x2ed8>
    0x2caf356: mov    edx,0xffffffff
    0x2caf35b: mov    rdi,rbx
    0x2caf35e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf363: lea    rsi,[rip+0x2ce57f]        # 2f7d8e9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2079>
    0x2caf36a: xor    edx,edx
    0x2caf36c: mov    rdi,rbx
    0x2caf36f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf374: lea    rsi,[rip+0x158f88]        # 2e08303 <typeinfo name for GameCore::AI::StateVector+0x453>
    0x2caf37b: mov    edx,0x1
    0x2caf380: mov    rdi,rbx
    0x2caf383: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf388: lea    rsi,[rip+0x1ec791]        # 2e9bb20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x63f0>
    0x2caf38f: mov    edx,0x2
    0x2caf394: mov    rdi,rbx
    0x2caf397: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf39c: lea    rsi,[rip+0x158ff3]        # 2e08396 <typeinfo name for GameCore::AI::StateVector+0x4e6>
    0x2caf3a3: mov    edx,0x3
    0x2caf3a8: mov    rdi,rbx
    0x2caf3ab: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf3b0: mov    rdi,rbx
    0x2caf3b3: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf3b8: lea    rsi,[rip+0x2ce532]        # 2f7d8f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2081>
    0x2caf3bf: mov    rdi,rbx
    0x2caf3c2: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf3c7: lea    rsi,[rip+0x2ce530]        # 2f7d8fe <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x208e>
    0x2caf3ce: mov    edx,0x6da56a3d
    0x2caf3d3: mov    rdi,rbx
    0x2caf3d6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf3db: lea    rsi,[rip+0x2ce52b]        # 2f7d90d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x209d>
    0x2caf3e2: mov    edx,0x5e97d629
    0x2caf3e7: mov    rdi,rbx
    0x2caf3ea: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf3ef: mov    rdi,rbx
    0x2caf3f2: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf3f7: lea    rsi,[rip+0x2ce521]        # 2f7d91f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x20af>
    0x2caf3fe: mov    rdi,rbx
    0x2caf401: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf406: lea    r12,[rip+0x257f7a]        # 2f07387 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x387>
    0x2caf40d: mov    edx,0x1
    0x2caf412: mov    rdi,rbx
    0x2caf415: mov    rsi,r12
    0x2caf418: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf41d: lea    rsi,[rip+0x17c113]        # 2e2b537 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x377>
    0x2caf424: mov    edx,0x2
    0x2caf429: mov    rdi,rbx
    0x2caf42c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf431: lea    r15,[rip+0x2ccb5b]        # 2f7bf93 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x723>
    0x2caf438: mov    edx,0x3
    0x2caf43d: mov    rdi,rbx
    0x2caf440: mov    rsi,r15
    0x2caf443: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf448: mov    rdi,rbx
    0x2caf44b: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf450: lea    rsi,[rip+0x2ce4d6]        # 2f7d92d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x20bd>
    0x2caf457: mov    rdi,rbx
    0x2caf45a: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf45f: lea    rsi,[rip+0x1645a9]        # 2e13a0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f5f>
    0x2caf466: mov    edx,0xa5eea1c0
    0x2caf46b: mov    rdi,rbx
    0x2caf46e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf473: lea    rsi,[rip+0x28e346]        # 2f3d7c0 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x2700>
    0x2caf47a: mov    edx,0x51330671
    0x2caf47f: mov    rdi,rbx
    0x2caf482: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf487: lea    rsi,[rip+0x28fc62]        # 2f3f0f0 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x4030>
    0x2caf48e: mov    edx,0xccb6d5be
    0x2caf493: mov    rdi,rbx
    0x2caf496: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf49b: lea    rsi,[rip+0x1f5dcb]        # 2ea526d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb3d>
    0x2caf4a2: mov    edx,0x8256dbe1
    0x2caf4a7: mov    rdi,rbx
    0x2caf4aa: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf4af: lea    rsi,[rip+0x28cc14]        # 2f3c0ca <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x100a>
    0x2caf4b6: mov    edx,0x1ecf6c15
    0x2caf4bb: mov    rdi,rbx
    0x2caf4be: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf4c3: mov    edx,0x15d11e18
    0x2caf4c8: mov    rdi,rbx
    0x2caf4cb: mov    rsi,r12
    0x2caf4ce: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf4d3: lea    rbp,[rip+0x2cca5e]        # 2f7bf38 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x6c8>
    0x2caf4da: mov    edx,0xd8a30267
    0x2caf4df: mov    rdi,rbx
    0x2caf4e2: mov    rsi,rbp
    0x2caf4e5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf4ea: mov    edx,0x80d3734
    0x2caf4ef: mov    rdi,rbx
    0x2caf4f2: mov    rsi,r15
    0x2caf4f5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf4fa: mov    edx,0xef09d10b
    0x2caf4ff: mov    rdi,rbx
    0x2caf502: lea    rsi,[rip+0x2ccbaa]        # 2f7c0b3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x843>
    0x2caf509: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf50e: lea    rsi,[rip+0x2e39e4]        # 2f92ef9 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x1b9>
    0x2caf515: mov    edx,0x77d19dc2
    0x2caf51a: mov    rdi,rbx
    0x2caf51d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf522: lea    rsi,[rip+0x28bfdc]        # 2f3b505 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x445>
    0x2caf529: mov    edx,0x9442ce92
    0x2caf52e: mov    rdi,rbx
    0x2caf531: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf536: lea    rsi,[rip+0x2ce3fe]        # 2f7d93b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x20cb>
    0x2caf53d: mov    edx,0x67872549
    0x2caf542: mov    rdi,rbx
    0x2caf545: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf54a: lea    rsi,[rip+0x29a4f0]        # 2f49a41 <typeinfo name for GameCore::Game::GreatPeople+0x3e1>
    0x2caf551: mov    edx,0x124a351f
    0x2caf556: mov    rdi,rbx
    0x2caf559: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf55e: lea    rsi,[rip+0x2ce3dd]        # 2f7d942 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x20d2>
    0x2caf565: mov    edx,0xb164c04c
    0x2caf56a: mov    rdi,rbx
    0x2caf56d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf572: lea    rsi,[rip+0x2ce3d9]        # 2f7d952 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x20e2>
    0x2caf579: mov    edx,0xa2ae6a48
    0x2caf57e: mov    rdi,rbx
    0x2caf581: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf586: lea    rsi,[rip+0x2ce3d3]        # 2f7d960 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x20f0>
    0x2caf58d: mov    edx,0xe74dc69d
    0x2caf592: mov    rdi,rbx
    0x2caf595: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf59a: lea    rsi,[rip+0x2ce3d2]        # 2f7d973 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2103>
    0x2caf5a1: mov    edx,0x5b4aebc1
    0x2caf5a6: mov    rdi,rbx
    0x2caf5a9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf5ae: mov    edx,0x4250ab4f
    0x2caf5b3: mov    rdi,rbx
    0x2caf5b6: lea    rsi,[rip+0x2cd345]        # 2f7c902 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1092>
    0x2caf5bd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf5c2: lea    rsi,[rip+0x2ce3b7]        # 2f7d980 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2110>
    0x2caf5c9: mov    edx,0x70d07fde
    0x2caf5ce: mov    rdi,rbx
    0x2caf5d1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf5d6: lea    rsi,[rip+0x2ce3b5]        # 2f7d992 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2122>
    0x2caf5dd: mov    edx,0x16f63841
    0x2caf5e2: mov    rdi,rbx
    0x2caf5e5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf5ea: lea    rsi,[rip+0x2ce3b3]        # 2f7d9a4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2134>
    0x2caf5f1: mov    edx,0x438e7ea2
    0x2caf5f6: mov    rdi,rbx
    0x2caf5f9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf5fe: mov    edx,0x9308ffc2
    0x2caf603: mov    rdi,rbx
    0x2caf606: lea    rsi,[rip+0x2901ec]        # 2f3f7f9 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x179>
    0x2caf60d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf612: mov    edx,0xa4daffb5
    0x2caf617: mov    rdi,rbx
    0x2caf61a: lea    rsi,[rip+0x29a3f4]        # 2f49a15 <typeinfo name for GameCore::Game::GreatPeople+0x3b5>
    0x2caf621: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf626: lea    rsi,[rip+0x2ce388]        # 2f7d9b5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2145>
    0x2caf62d: mov    edx,0x1134aeb4
    0x2caf632: mov    rdi,rbx
    0x2caf635: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf63a: lea    rsi,[rip+0x2e7a7e]        # 2f970bf <typeinfo name for GameCore::Unit::Operations::RemoveFeature+0x11f>
    0x2caf641: mov    edx,0xcfeda39a
    0x2caf646: mov    rdi,rbx
    0x2caf649: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf64e: mov    edx,0x192bfe75
    0x2caf653: mov    rdi,rbx
    0x2caf656: lea    rsi,[rip+0x2d19b2]        # 2f8100f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x84f>
    0x2caf65d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf662: lea    rsi,[rip+0x2ce35a]        # 2f7d9c3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2153>
    0x2caf669: mov    edx,0x63136d46
    0x2caf66e: mov    rdi,rbx
    0x2caf671: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf676: lea    rsi,[rip+0x2ce359]        # 2f7d9d6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2166>
    0x2caf67d: mov    edx,0x68e80f6c
    0x2caf682: mov    rdi,rbx
    0x2caf685: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf68a: mov    edx,0xed064b75
    0x2caf68f: mov    rdi,rbx
    0x2caf692: lea    rsi,[rip+0x29041c]        # 2f3fab5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x435>
    0x2caf699: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf69e: lea    rsi,[rip+0x2ce344]        # 2f7d9e9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2179>
    0x2caf6a5: mov    edx,0xeebd0d4c
    0x2caf6aa: mov    rdi,rbx
    0x2caf6ad: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf6b2: mov    edx,0xb208f5a8
    0x2caf6b7: mov    rdi,rbx
    0x2caf6ba: lea    rsi,[rip+0x2d190d]        # 2f80fce <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x80e>
    0x2caf6c1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf6c6: mov    edx,0x81e30c58
    0x2caf6cb: mov    rdi,rbx
    0x2caf6ce: lea    rsi,[rip+0x2712bc]        # 2f20991 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x421>
    0x2caf6d5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf6da: lea    rsi,[rip+0x2ce315]        # 2f7d9f6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2186>
    0x2caf6e1: mov    edx,0xfc565fbe
    0x2caf6e6: mov    rdi,rbx
    0x2caf6e9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf6ee: lea    rsi,[rip+0x2ce315]        # 2f7da0a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x219a>
    0x2caf6f5: mov    edx,0x8cda1c06
    0x2caf6fa: mov    rdi,rbx
    0x2caf6fd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf702: lea    rsi,[rip+0x1f4829]        # 2ea3f32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe802>
    0x2caf709: mov    edx,0x47cab1cd
    0x2caf70e: mov    rdi,rbx
    0x2caf711: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf716: mov    rdi,rbx
    0x2caf719: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf71e: lea    rsi,[rip+0x2ce2fb]        # 2f7da20 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21b0>
    0x2caf725: mov    rdi,rbx
    0x2caf728: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf72d: lea    rsi,[rip+0x1ec7cf]        # 2e9bf03 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x67d3>
    0x2caf734: mov    edx,0x971e421c
    0x2caf739: mov    rdi,rbx
    0x2caf73c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf741: lea    rsi,[rip+0x2ce2e8]        # 2f7da30 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21c0>
    0x2caf748: mov    edx,0x7317d546
    0x2caf74d: mov    rdi,rbx
    0x2caf750: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf755: mov    edx,0x76139d0e
    0x2caf75a: mov    rdi,rbx
    0x2caf75d: lea    rsi,[rip+0x254335]        # 2f03a99 <typeinfo name for GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}+0x189>
    0x2caf764: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf769: lea    rsi,[rip+0x1f2a2a]        # 2ea219a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca6a>
    0x2caf770: mov    edx,0x126f942e
    0x2caf775: mov    rdi,rbx
    0x2caf778: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf77d: lea    rsi,[rip+0x2ce2b9]        # 2f7da3d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21cd>
    0x2caf784: mov    edx,0x23eaf00e
    0x2caf789: mov    rdi,rbx
    0x2caf78c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf791: lea    rsi,[rip+0x257bb6]        # 2f0734e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x34e>
    0x2caf798: mov    edx,0xd8ab454
    0x2caf79d: mov    rdi,rbx
    0x2caf7a0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf7a5: lea    rsi,[rip+0x276021]        # 2f257cd <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xcdd>
    0x2caf7ac: mov    edx,0xc311908
    0x2caf7b1: mov    rdi,rbx
    0x2caf7b4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf7b9: lea    rsi,[rip+0x2ce284]        # 2f7da44 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21d4>
    0x2caf7c0: mov    edx,0xb4458076
    0x2caf7c5: mov    rdi,rbx
    0x2caf7c8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf7cd: lea    rsi,[rip+0x28f095]        # 2f3e869 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x37a9>
    0x2caf7d4: mov    edx,0x4fd62259
    0x2caf7d9: mov    rdi,rbx
    0x2caf7dc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf7e1: lea    rsi,[rip+0x2cc851]        # 2f7c039 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x7c9>
    0x2caf7e8: mov    edx,0xd23c514a
    0x2caf7ed: mov    rdi,rbx
    0x2caf7f0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf7f5: lea    rsi,[rip+0x2ce255]        # 2f7da51 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21e1>
    0x2caf7fc: mov    edx,0xfa4ef512
    0x2caf801: mov    rdi,rbx
    0x2caf804: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf809: lea    rsi,[rip+0x2ce249]        # 2f7da59 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21e9>
    0x2caf810: mov    edx,0x876c673a
    0x2caf815: mov    rdi,rbx
    0x2caf818: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf81d: lea    rsi,[rip+0x2763d4]        # 2f25bf8 <GameCore::Configuration::Game::CurrentVersion+0x31c>
    0x2caf824: mov    edx,0x9ce5cf48
    0x2caf829: mov    rdi,rbx
    0x2caf82c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf831: lea    rsi,[rip+0x2ce22b]        # 2f7da63 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21f3>
    0x2caf838: mov    edx,0xced9608f
    0x2caf83d: mov    rdi,rbx
    0x2caf840: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf845: lea    rsi,[rip+0x2cc9fc]        # 2f7c248 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x9d8>
    0x2caf84c: mov    edx,0x855d97a5
    0x2caf851: mov    rdi,rbx
    0x2caf854: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf859: lea    rsi,[rip+0x2ce20e]        # 2f7da6e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x21fe>
    0x2caf860: mov    edx,0xb3220c2d
    0x2caf865: mov    rdi,rbx
    0x2caf868: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf86d: mov    edx,0x15d11e18
    0x2caf872: mov    rdi,rbx
    0x2caf875: mov    rsi,r12
    0x2caf878: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf87d: mov    edx,0xd8a30267
    0x2caf882: mov    rdi,rbx
    0x2caf885: mov    rsi,rbp
    0x2caf888: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf88d: lea    rsi,[rip+0x1e8e57]        # 2e986eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fbb>
    0x2caf894: mov    edx,0xb1ee7844
    0x2caf899: mov    rdi,rbx
    0x2caf89c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf8a1: lea    rsi,[rip+0x2cc716]        # 2f7bfbe <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x74e>
    0x2caf8a8: mov    edx,0xdf6d7483
    0x2caf8ad: mov    rdi,rbx
    0x2caf8b0: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf8b5: lea    rsi,[rip+0x1f593a]        # 2ea51f6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfac6>
    0x2caf8bc: mov    edx,0xa6f1d36
    0x2caf8c1: mov    rdi,rbx
    0x2caf8c4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf8c9: mov    edx,0x8cc5254
    0x2caf8ce: mov    rdi,rbx
    0x2caf8d1: mov    rsi,r13
    0x2caf8d4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf8d9: lea    rsi,[rip+0x2ccd9f]        # 2f7c67f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xe0f>
    0x2caf8e0: mov    edx,0x84e33741
    0x2caf8e5: mov    rdi,rbx
    0x2caf8e8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf8ed: mov    edx,0x80d3734
    0x2caf8f2: mov    rdi,rbx
    0x2caf8f5: mov    rsi,r15
    0x2caf8f8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf8fd: lea    rsi,[rip+0x1f356a]        # 2ea2e6e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd73e>
    0x2caf904: mov    edx,0xff7a3d6f
    0x2caf909: mov    rdi,rbx
    0x2caf90c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf911: lea    rsi,[rip+0x2cc6ba]        # 2f7bfd2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x762>
    0x2caf918: mov    edx,0x5f149060
    0x2caf91d: mov    rdi,rbx
    0x2caf920: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf925: mov    rdi,rbx
    0x2caf928: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2caf92d: lea    rsi,[rip+0x2ce141]        # 2f7da75 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2205>
    0x2caf934: mov    rdi,rbx
    0x2caf937: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2caf93c: lea    rsi,[rip+0x28e9fa]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x2caf943: mov    edx,0xcb8684ca
    0x2caf948: mov    rdi,rbx
    0x2caf94b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf950: mov    edx,0x6819cf98
    0x2caf955: mov    rdi,rbx
    0x2caf958: lea    rsi,[rip+0x2b6757]        # 2f660b6 <typeinfo name for GameCore::Player::Operations::ExecuteScript+0xd6>
    0x2caf95f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf964: lea    rsi,[rip+0x2ce11c]        # 2f7da87 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2217>
    0x2caf96b: mov    edx,0x592df4c8
    0x2caf970: mov    rdi,rbx
    0x2caf973: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf978: lea    rsi,[rip+0x2ce114]        # 2f7da93 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2223>
    0x2caf97f: mov    edx,0x40fb81ed
    0x2caf984: mov    rdi,rbx
    0x2caf987: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf98c: lea    rsi,[rip+0x2ce117]        # 2f7daaa <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x223a>
    0x2caf993: mov    edx,0xe1d3d3ac
    0x2caf998: mov    rdi,rbx
    0x2caf99b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf9a0: lea    rsi,[rip+0x2ce110]        # 2f7dab7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2247>
    0x2caf9a7: mov    edx,0x9efbc217
    0x2caf9ac: mov    rdi,rbx
    0x2caf9af: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf9b4: lea    rsi,[rip+0x2ce116]        # 2f7dad1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2261>
    0x2caf9bb: mov    edx,0x2a43004b
    0x2caf9c0: mov    rdi,rbx
    0x2caf9c3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf9c8: lea    rsi,[rip+0x2ce115]        # 2f7dae4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2274>
    0x2caf9cf: mov    edx,0xe8dc0076
    0x2caf9d4: mov    rdi,rbx
    0x2caf9d7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf9dc: lea    rsi,[rip+0x2ce114]        # 2f7daf7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2287>
    0x2caf9e3: mov    edx,0xf62e7eab
    0x2caf9e8: mov    rdi,rbx
    0x2caf9eb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caf9f0: lea    rsi,[rip+0x2ce10d]        # 2f7db04 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2294>
    0x2caf9f7: mov    edx,0x6aaeb91f
    0x2caf9fc: mov    rdi,rbx
    0x2caf9ff: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa04: lea    rsi,[rip+0x2ce10f]        # 2f7db1a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x22aa>
    0x2cafa0b: mov    edx,0xffad0d16
    0x2cafa10: mov    rdi,rbx
    0x2cafa13: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa18: lea    rsi,[rip+0x2ce10e]        # 2f7db2d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x22bd>
    0x2cafa1f: mov    edx,0xba4af0fb
    0x2cafa24: mov    rdi,rbx
    0x2cafa27: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa2c: lea    rsi,[rip+0x2ce108]        # 2f7db3b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x22cb>
    0x2cafa33: mov    edx,0x9b27fd19
    0x2cafa38: mov    rdi,rbx
    0x2cafa3b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa40: lea    rsi,[rip+0x2ce104]        # 2f7db4b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x22db>
    0x2cafa47: mov    edx,0x8d5c2ec4
    0x2cafa4c: mov    rdi,rbx
    0x2cafa4f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa54: lea    rsi,[rip+0x2ccac4]        # 2f7c51f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xcaf>
    0x2cafa5b: mov    edx,0x6331a2b6
    0x2cafa60: mov    rdi,rbx
    0x2cafa63: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa68: mov    edx,0x579b28d1
    0x2cafa6d: mov    rdi,rbx
    0x2cafa70: lea    rsi,[rip+0x2ccac9]        # 2f7c540 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xcd0>
    0x2cafa77: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa7c: lea    rsi,[rip+0x2ce0e6]        # 2f7db69 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x22f9>
    0x2cafa83: mov    edx,0x276cf66c
    0x2cafa88: mov    rdi,rbx
    0x2cafa8b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafa90: lea    rsi,[rip+0x2ce0e0]        # 2f7db77 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2307>
    0x2cafa97: mov    edx,0x9456ed4a
    0x2cafa9c: mov    rdi,rbx
    0x2cafa9f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafaa4: lea    rsi,[rip+0x2ce0dc]        # 2f7db87 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2317>
    0x2cafaab: mov    edx,0xa6fdd52e
    0x2cafab0: mov    rdi,rbx
    0x2cafab3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafab8: lea    rsi,[rip+0x2cc9c5]        # 2f7c484 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc14>
    0x2cafabf: mov    edx,0xeb9cfe56
    0x2cafac4: mov    rdi,rbx
    0x2cafac7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafacc: lea    rsi,[rip+0x2ce0c4]        # 2f7db97 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2327>
    0x2cafad3: mov    edx,0xfe4d413d
    0x2cafad8: mov    rdi,rbx
    0x2cafadb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafae0: lea    rsi,[rip+0x2cc963]        # 2f7c44a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xbda>
    0x2cafae7: mov    edx,0xb9985c59
    0x2cafaec: mov    rdi,rbx
    0x2cafaef: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafaf4: lea    rsi,[rip+0x2cc9ad]        # 2f7c4a8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc38>
    0x2cafafb: mov    edx,0xb6bfb191
    0x2cafb00: mov    rdi,rbx
    0x2cafb03: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb08: lea    rsi,[rip+0x2cc9c5]        # 2f7c4d4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xc64>
    0x2cafb0f: mov    edx,0xdac0133b
    0x2cafb14: mov    rdi,rbx
    0x2cafb17: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb1c: lea    rsi,[rip+0x2ccaad]        # 2f7c5d0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd60>
    0x2cafb23: mov    edx,0x652183a2
    0x2cafb28: mov    rdi,rbx
    0x2cafb2b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb30: lea    rsi,[rip+0x2ccac6]        # 2f7c5fd <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd8d>
    0x2cafb37: mov    edx,0x23d49db5
    0x2cafb3c: mov    rdi,rbx
    0x2cafb3f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb44: lea    rsi,[rip+0x2ce05a]        # 2f7dba5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2335>
    0x2cafb4b: mov    edx,0x97fde83a
    0x2cafb50: mov    rdi,rbx
    0x2cafb53: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb58: lea    rsi,[rip+0x2ce051]        # 2f7dbb0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2340>
    0x2cafb5f: mov    edx,0x8953b839
    0x2cafb64: mov    rdi,rbx
    0x2cafb67: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb6c: lea    rsi,[rip+0x2ce048]        # 2f7dbbb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x234b>
    0x2cafb73: mov    edx,0x2ba6e111
    0x2cafb78: mov    rdi,rbx
    0x2cafb7b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb80: lea    rsi,[rip+0x2c681f]        # 2f763a6 <typeinfo name for GameCore::Interfaces::ICityReligion1+0x156>
    0x2cafb87: mov    edx,0xd3e96b9d
    0x2cafb8c: mov    rdi,rbx
    0x2cafb8f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafb94: lea    rsi,[rip+0x2c68ab]        # 2f76446 <typeinfo name for GameCore::Interfaces::ICityReligion1+0x1f6>
    0x2cafb9b: mov    edx,0xf089a5f9
    0x2cafba0: mov    rdi,rbx
    0x2cafba3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafba8: lea    rsi,[rip+0x2ce025]        # 2f7dbd4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2364>
    0x2cafbaf: mov    edx,0xe661da67
    0x2cafbb4: mov    rdi,rbx
    0x2cafbb7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafbbc: lea    rsi,[rip+0x2ce023]        # 2f7dbe6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2376>
    0x2cafbc3: mov    edx,0x6de806ec
    0x2cafbc8: mov    rdi,rbx
    0x2cafbcb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafbd0: lea    rsi,[rip+0x2ce021]        # 2f7dbf8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2388>
    0x2cafbd7: mov    edx,0xa2fb7757
    0x2cafbdc: mov    rdi,rbx
    0x2cafbdf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafbe4: lea    rsi,[rip+0x2ce027]        # 2f7dc12 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23a2>
    0x2cafbeb: mov    edx,0xcce487d2
    0x2cafbf0: mov    rdi,rbx
    0x2cafbf3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafbf8: lea    rsi,[rip+0x2ce032]        # 2f7dc31 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23c1>
    0x2cafbff: mov    edx,0xae278cfa
    0x2cafc04: mov    rdi,rbx
    0x2cafc07: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc0c: lea    rsi,[rip+0x2ce02c]        # 2f7dc3f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23cf>
    0x2cafc13: mov    edx,0xf44f1408
    0x2cafc18: mov    rdi,rbx
    0x2cafc1b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc20: lea    rsi,[rip+0x2ce022]        # 2f7dc49 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23d9>
    0x2cafc27: mov    edx,0x85ace716
    0x2cafc2c: mov    rdi,rbx
    0x2cafc2f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc34: lea    rsi,[rip+0x2ce01e]        # 2f7dc59 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23e9>
    0x2cafc3b: mov    edx,0x3ab94ffa
    0x2cafc40: mov    rdi,rbx
    0x2cafc43: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc48: lea    rsi,[rip+0x2ce01c]        # 2f7dc6b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23fb>
    0x2cafc4f: mov    edx,0x1bbd151d
    0x2cafc54: mov    rdi,rbx
    0x2cafc57: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc5c: mov    edx,0xfb13594a
    0x2cafc61: mov    rdi,rbx
    0x2cafc64: lea    rsi,[rip+0x15a3e9]        # 2e0a054 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x124>
    0x2cafc6b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc70: lea    rsi,[rip+0x2ce009]        # 2f7dc80 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2410>
    0x2cafc77: mov    edx,0x85bb9ff0
    0x2cafc7c: mov    rdi,rbx
    0x2cafc7f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc84: lea    rsi,[rip+0x2ce00e]        # 2f7dc99 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2429>
    0x2cafc8b: mov    edx,0x9bb6e2cd
    0x2cafc90: mov    rdi,rbx
    0x2cafc93: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafc98: lea    rsi,[rip+0x2ce00d]        # 2f7dcac <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x243c>
    0x2cafc9f: mov    edx,0x2166460
    0x2cafca4: mov    rdi,rbx
    0x2cafca7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafcac: lea    rsi,[rip+0x2ce00e]        # 2f7dcc1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2451>
    0x2cafcb3: mov    edx,0xf133db78
    0x2cafcb8: mov    rdi,rbx
    0x2cafcbb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafcc0: lea    rsi,[rip+0x2ce011]        # 2f7dcd8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2468>
    0x2cafcc7: mov    edx,0xfb7aadb4
    0x2cafccc: mov    rdi,rbx
    0x2cafccf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafcd4: lea    rsi,[rip+0x28ff49]        # 2f3fc24 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x5a4>
    0x2cafcdb: mov    edx,0xfbfbde2b
    0x2cafce0: mov    rdi,rbx
    0x2cafce3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafce8: lea    rsi,[rip+0x2cdffc]        # 2f7dceb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x247b>
    0x2cafcef: mov    edx,0xc50ce99b
    0x2cafcf4: mov    rdi,rbx
    0x2cafcf7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafcfc: lea    rsi,[rip+0x2cdffc]        # 2f7dcff <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x248f>
    0x2cafd03: mov    edx,0xdd8850e6
    0x2cafd08: mov    rdi,rbx
    0x2cafd0b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd10: lea    rsi,[rip+0x2ce000]        # 2f7dd17 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x24a7>
    0x2cafd17: mov    edx,0xb0314391
    0x2cafd1c: mov    rdi,rbx
    0x2cafd1f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd24: lea    rsi,[rip+0x2ce004]        # 2f7dd2f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x24bf>
    0x2cafd2b: mov    edx,0x18051474
    0x2cafd30: mov    rdi,rbx
    0x2cafd33: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd38: mov    edx,0xb391ca56
    0x2cafd3d: mov    rdi,rbx
    0x2cafd40: lea    rsi,[rip+0x15a2ec]        # 2e0a033 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x103>
    0x2cafd47: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd4c: lea    rsi,[rip+0x2cdff0]        # 2f7dd43 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x24d3>
    0x2cafd53: mov    edx,0xb89fc9cc
    0x2cafd58: mov    rdi,rbx
    0x2cafd5b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd60: mov    edx,0xb8d11e4b
    0x2cafd65: mov    rdi,rbx
    0x2cafd68: lea    rsi,[rip+0x15a394]        # 2e0a103 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x1d3>
    0x2cafd6f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd74: mov    edx,0x898b452a
    0x2cafd79: mov    rdi,rbx
    0x2cafd7c: lea    rsi,[rip+0x15a3a4]        # 2e0a127 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x1f7>
    0x2cafd83: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd88: mov    edx,0x7f306589
    0x2cafd8d: mov    rdi,rbx
    0x2cafd90: lea    rsi,[rip+0x15a3b0]        # 2e0a147 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x217>
    0x2cafd97: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafd9c: lea    rsi,[rip+0x2cdfae]        # 2f7dd51 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x24e1>
    0x2cafda3: mov    edx,0x4d5dfada
    0x2cafda8: mov    rdi,rbx
    0x2cafdab: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafdb0: lea    rsi,[rip+0x2cdfa9]        # 2f7dd60 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x24f0>
    0x2cafdb7: mov    edx,0x8d6c281a
    0x2cafdbc: mov    rdi,rbx
    0x2cafdbf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafdc4: lea    rsi,[rip+0x2cdfb0]        # 2f7dd7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x250b>
    0x2cafdcb: mov    edx,0x65e11dd4
    0x2cafdd0: mov    rdi,rbx
    0x2cafdd3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafdd8: lea    rsi,[rip+0x2cdfb8]        # 2f7dd97 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2527>
    0x2cafddf: mov    edx,0xb59013a5
    0x2cafde4: mov    rdi,rbx
    0x2cafde7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafdec: lea    rsi,[rip+0x2cdfc3]        # 2f7ddb6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2546>
    0x2cafdf3: mov    edx,0x3147265
    0x2cafdf8: mov    rdi,rbx
    0x2cafdfb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe00: lea    rsi,[rip+0x2cdfc8]        # 2f7ddcf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x255f>
    0x2cafe07: mov    edx,0x94c75967
    0x2cafe0c: mov    rdi,rbx
    0x2cafe0f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe14: lea    rsi,[rip+0x2cdfcf]        # 2f7ddea <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x257a>
    0x2cafe1b: mov    edx,0xe61a977f
    0x2cafe20: mov    rdi,rbx
    0x2cafe23: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe28: lea    rsi,[rip+0x2cdfd8]        # 2f7de07 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2597>
    0x2cafe2f: mov    edx,0xfc87bcf9
    0x2cafe34: mov    rdi,rbx
    0x2cafe37: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe3c: lea    rsi,[rip+0x2cdfd7]        # 2f7de1a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x25aa>
    0x2cafe43: mov    edx,0x303db0e1
    0x2cafe48: mov    rdi,rbx
    0x2cafe4b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe50: lea    rsi,[rip+0x2cdfd4]        # 2f7de2b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x25bb>
    0x2cafe57: mov    edx,0x26235ad5
    0x2cafe5c: mov    rdi,rbx
    0x2cafe5f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe64: lea    rsi,[rip+0x2cdfdc]        # 2f7de47 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x25d7>
    0x2cafe6b: mov    edx,0xf93b5168
    0x2cafe70: mov    rdi,rbx
    0x2cafe73: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe78: lea    rsi,[rip+0x2cdfe0]        # 2f7de5f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x25ef>
    0x2cafe7f: mov    edx,0xe143d966
    0x2cafe84: mov    rdi,rbx
    0x2cafe87: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafe8c: lea    rsi,[rip+0x2cdfea]        # 2f7de7d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x260d>
    0x2cafe93: mov    edx,0x5def5a4f
    0x2cafe98: mov    rdi,rbx
    0x2cafe9b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafea0: lea    rsi,[rip+0x2cdfeb]        # 2f7de92 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2622>
    0x2cafea7: mov    edx,0xeeb7c6d5
    0x2cafeac: mov    rdi,rbx
    0x2cafeaf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafeb4: lea    rsi,[rip+0x2cdfe3]        # 2f7de9e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x262e>
    0x2cafebb: mov    edx,0xff110dd1
    0x2cafec0: mov    rdi,rbx
    0x2cafec3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafec8: lea    rsi,[rip+0x2cdfe1]        # 2f7deb0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2640>
    0x2cafecf: mov    edx,0x342afde6
    0x2cafed4: mov    rdi,rbx
    0x2cafed7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafedc: lea    rsi,[rip+0x2cdfe0]        # 2f7dec3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2653>
    0x2cafee3: mov    edx,0x7cacc6ff
    0x2cafee8: mov    rdi,rbx
    0x2cafeeb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafef0: lea    rsi,[rip+0x2cdfdd]        # 2f7ded4 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2664>
    0x2cafef7: mov    edx,0x68a4372
    0x2cafefc: mov    rdi,rbx
    0x2cafeff: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff04: lea    rsi,[rip+0x2cdfd7]        # 2f7dee2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2672>
    0x2caff0b: mov    edx,0x5c608b27
    0x2caff10: mov    rdi,rbx
    0x2caff13: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff18: lea    rsi,[rip+0x2cdfd2]        # 2f7def1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2681>
    0x2caff1f: mov    edx,0xf813f600
    0x2caff24: mov    rdi,rbx
    0x2caff27: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff2c: lea    rsi,[rip+0x2cdfd2]        # 2f7df05 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2695>
    0x2caff33: mov    edx,0x14b5c70d
    0x2caff38: mov    rdi,rbx
    0x2caff3b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff40: lea    rsi,[rip+0x2cdfd5]        # 2f7df1c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x26ac>
    0x2caff47: mov    edx,0xe5c810ca
    0x2caff4c: mov    rdi,rbx
    0x2caff4f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff54: lea    rsi,[rip+0x2cdfd9]        # 2f7df34 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x26c4>
    0x2caff5b: mov    edx,0x63eaf28c
    0x2caff60: mov    rdi,rbx
    0x2caff63: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff68: lea    rsi,[rip+0x2ce6b4]        # 2f7e623 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2db3>
    0x2caff6f: mov    edx,0xc0377c5
    0x2caff74: mov    rdi,rbx
    0x2caff77: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff7c: lea    rsi,[rip+0x2cdfcc]        # 2f7df4f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x26df>
    0x2caff83: mov    edx,0x17ca2d2f
    0x2caff88: mov    rdi,rbx
    0x2caff8b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caff90: lea    rsi,[rip+0x2cde48]        # 2f7dddf <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x256f>
    0x2caff97: mov    edx,0x223fbe46
    0x2caff9c: mov    rdi,rbx
    0x2caff9f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caffa4: lea    rsi,[rip+0x253478]        # 2f03423 <typeinfo name for GameCore::Quests::Manager+0x163>
    0x2caffab: mov    edx,0xf94c970d
    0x2caffb0: mov    rdi,rbx
    0x2caffb3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caffb8: lea    rsi,[rip+0x2cdfae]        # 2f7df6d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x26fd>
    0x2caffbf: mov    edx,0x715a6581
    0x2caffc4: mov    rdi,rbx
    0x2caffc7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caffcc: lea    rsi,[rip+0x2cdfaa]        # 2f7df7d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x270d>
    0x2caffd3: mov    edx,0xb73826b0
    0x2caffd8: mov    rdi,rbx
    0x2caffdb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2caffe0: lea    rsi,[rip+0x2cdfa7]        # 2f7df8e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x271e>
    0x2caffe7: mov    edx,0x9e735c00
    0x2caffec: mov    rdi,rbx
    0x2caffef: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cafff4: lea    rsi,[rip+0x2cdfa2]        # 2f7df9d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x272d>
    0x2cafffb: mov    edx,0x77a0dba
    0x2cb0000: mov    rdi,rbx
    0x2cb0003: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0008: lea    rsi,[rip+0x2cdf9d]        # 2f7dfac <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x273c>
    0x2cb000f: mov    edx,0x707d3d2c
    0x2cb0014: mov    rdi,rbx
    0x2cb0017: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb001c: lea    rsi,[rip+0x2cdf98]        # 2f7dfbb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x274b>
    0x2cb0023: mov    edx,0xee19a88f
    0x2cb0028: mov    rdi,rbx
    0x2cb002b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0030: lea    rsi,[rip+0x2cdf93]        # 2f7dfca <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x275a>
    0x2cb0037: mov    edx,0x991e9819
    0x2cb003c: mov    rdi,rbx
    0x2cb003f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0044: lea    rsi,[rip+0x2cdf8e]        # 2f7dfd9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2769>
    0x2cb004b: mov    edx,0x17c9a3
    0x2cb0050: mov    rdi,rbx
    0x2cb0053: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0058: lea    rsi,[rip+0x2cdf89]        # 2f7dfe8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2778>
    0x2cb005f: mov    edx,0x7710f935
    0x2cb0064: mov    rdi,rbx
    0x2cb0067: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb006c: lea    rsi,[rip+0x2cdf84]        # 2f7dff7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2787>
    0x2cb0073: mov    edx,0xe7afe4a4
    0x2cb0078: mov    rdi,rbx
    0x2cb007b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0080: lea    rsi,[rip+0x2cdf7f]        # 2f7e006 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2796>
    0x2cb0087: mov    edx,0x90a8d432
    0x2cb008c: mov    rdi,rbx
    0x2cb008f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0094: lea    rsi,[rip+0x2cdf7a]        # 2f7e015 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x27a5>
    0x2cb009b: mov    edx,0xc19b649
    0x2cb00a0: mov    rdi,rbx
    0x2cb00a3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb00a8: lea    rsi,[rip+0x2cdf7c]        # 2f7e02b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x27bb>
    0x2cb00af: mov    edx,0x348a9494
    0x2cb00b4: mov    rdi,rbx
    0x2cb00b7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb00bc: lea    rsi,[rip+0x2cdf85]        # 2f7e048 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x27d8>
    0x2cb00c3: mov    edx,0x77af5297
    0x2cb00c8: mov    rdi,rbx
    0x2cb00cb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb00d0: lea    rsi,[rip+0x2cdf90]        # 2f7e067 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x27f7>
    0x2cb00d7: mov    edx,0x66b458a0
    0x2cb00dc: mov    rdi,rbx
    0x2cb00df: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb00e4: lea    rsi,[rip+0x2cdf9b]        # 2f7e086 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2816>
    0x2cb00eb: mov    edx,0xe713cfb6
    0x2cb00f0: mov    rdi,rbx
    0x2cb00f3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb00f8: lea    rsi,[rip+0x2cdfa4]        # 2f7e0a3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2833>
    0x2cb00ff: mov    edx,0xef16ea65
    0x2cb0104: mov    rdi,rbx
    0x2cb0107: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb010c: lea    rsi,[rip+0x2cdfab]        # 2f7e0be <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x284e>
    0x2cb0113: mov    edx,0x8713648f
    0x2cb0118: mov    rdi,rbx
    0x2cb011b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0120: lea    rsi,[rip+0x2cdfb9]        # 2f7e0e0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2870>
    0x2cb0127: mov    edx,0xa29292b2
    0x2cb012c: mov    rdi,rbx
    0x2cb012f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0134: lea    rsi,[rip+0x2cdfbd]        # 2f7e0f8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2888>
    0x2cb013b: mov    edx,0xfd35b59b
    0x2cb0140: mov    rdi,rbx
    0x2cb0143: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0148: lea    rsi,[rip+0x2cc5df]        # 2f7c72e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xebe>
    0x2cb014f: mov    edx,0x291bf084
    0x2cb0154: mov    rdi,rbx
    0x2cb0157: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb015c: lea    rsi,[rip+0x2cdfb3]        # 2f7e116 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x28a6>
    0x2cb0163: mov    edx,0xb5dc4ce3
    0x2cb0168: mov    rdi,rbx
    0x2cb016b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0170: lea    rsi,[rip+0x2cdfb2]        # 2f7e129 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x28b9>
    0x2cb0177: mov    edx,0x72845674
    0x2cb017c: mov    rdi,rbx
    0x2cb017f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0184: lea    rsi,[rip+0x2cdfaf]        # 2f7e13a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x28ca>
    0x2cb018b: mov    edx,0x2ddcd4d1
    0x2cb0190: mov    rdi,rbx
    0x2cb0193: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0198: lea    rsi,[rip+0x2cc5b7]        # 2f7c756 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xee6>
    0x2cb019f: mov    edx,0x7dc3b971
    0x2cb01a4: mov    rdi,rbx
    0x2cb01a7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb01ac: lea    rsi,[rip+0x2cdf9b]        # 2f7e14e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x28de>
    0x2cb01b3: mov    edx,0x8c168dfc
    0x2cb01b8: mov    rdi,rbx
    0x2cb01bb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb01c0: lea    rsi,[rip+0x2cc5ba]        # 2f7c781 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xf11>
    0x2cb01c7: mov    edx,0x403ba153
    0x2cb01cc: mov    rdi,rbx
    0x2cb01cf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb01d4: lea    rsi,[rip+0x2cdf85]        # 2f7e160 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x28f0>
    0x2cb01db: mov    edx,0x23ec7eff
    0x2cb01e0: mov    rdi,rbx
    0x2cb01e3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb01e8: lea    rsi,[rip+0x2cdf8e]        # 2f7e17d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x290d>
    0x2cb01ef: mov    edx,0xb620cc6a
    0x2cb01f4: mov    rdi,rbx
    0x2cb01f7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb01fc: lea    rsi,[rip+0x2cdf89]        # 2f7e18c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x291c>
    0x2cb0203: mov    edx,0x1084acd
    0x2cb0208: mov    rdi,rbx
    0x2cb020b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0210: lea    rsi,[rip+0x2cdf93]        # 2f7e1aa <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x293a>
    0x2cb0217: mov    edx,0x83a55269
    0x2cb021c: mov    rdi,rbx
    0x2cb021f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0224: lea    rsi,[rip+0x2cdf8e]        # 2f7e1b9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2949>
    0x2cb022b: mov    edx,0xd387ec4d
    0x2cb0230: mov    rdi,rbx
    0x2cb0233: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0238: lea    rsi,[rip+0x2cdf8b]        # 2f7e1ca <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x295a>
    0x2cb023f: mov    edx,0xab83acad
    0x2cb0244: mov    rdi,rbx
    0x2cb0247: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb024c: lea    rsi,[rip+0x2cdf8b]        # 2f7e1de <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x296e>
    0x2cb0253: mov    edx,0xdc849c3b
    0x2cb0258: mov    rdi,rbx
    0x2cb025b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0260: lea    rsi,[rip+0x2cdf8b]        # 2f7e1f2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2982>
    0x2cb0267: mov    edx,0x458dcd81
    0x2cb026c: mov    rdi,rbx
    0x2cb026f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0274: lea    rsi,[rip+0x2cdf8b]        # 2f7e206 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2996>
    0x2cb027b: mov    edx,0x25508c39
    0x2cb0280: mov    rdi,rbx
    0x2cb0283: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0288: lea    rsi,[rip+0x2cdf89]        # 2f7e218 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x29a8>
    0x2cb028f: mov    edx,0x5257bcaf
    0x2cb0294: mov    rdi,rbx
    0x2cb0297: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb029c: lea    rsi,[rip+0x2cdf87]        # 2f7e22a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x29ba>
    0x2cb02a3: mov    edx,0xcb5eed15
    0x2cb02a8: mov    rdi,rbx
    0x2cb02ab: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb02b0: lea    rbp,[rip+0x2cdf85]        # 2f7e23c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x29cc>
    0x2cb02b7: mov    edx,0x2dbbe750
    0x2cb02bc: mov    rdi,rbx
    0x2cb02bf: mov    rsi,rbp
    0x2cb02c2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb02c7: lea    rsi,[rip+0x2cdf84]        # 2f7e252 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x29e2>
    0x2cb02ce: mov    edx,0xe90d955a
    0x2cb02d3: mov    rdi,rbx
    0x2cb02d6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb02db: lea    rsi,[rip+0x2cdf7e]        # 2f7e260 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x29f0>
    0x2cb02e2: mov    edx,0x64ef5109
    0x2cb02e7: mov    rdi,rbx
    0x2cb02ea: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb02ef: lea    rsi,[rip+0x2cdf76]        # 2f7e26c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x29fc>
    0x2cb02f6: mov    edx,0x2e409db0
    0x2cb02fb: mov    rdi,rbx
    0x2cb02fe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0303: lea    rsi,[rip+0x2cdf73]        # 2f7e27d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2a0d>
    0x2cb030a: mov    edx,0xeb589825
    0x2cb030f: mov    rdi,rbx
    0x2cb0312: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0317: mov    edx,0x2dbbe750
    0x2cb031c: mov    rdi,rbx
    0x2cb031f: mov    rsi,rbp
    0x2cb0322: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0327: lea    rsi,[rip+0x2cdf5e]        # 2f7e28c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2a1c>
    0x2cb032e: mov    edx,0xaaebfd2a
    0x2cb0333: mov    rdi,rbx
    0x2cb0336: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb033b: lea    rsi,[rip+0x2cdf67]        # 2f7e2a9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2a39>
    0x2cb0342: mov    edx,0x14d54449
    0x2cb0347: mov    rdi,rbx
    0x2cb034a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb034f: lea    rsi,[rip+0x2cdf70]        # 2f7e2c6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2a56>
    0x2cb0356: mov    edx,0x604d1396
    0x2cb035b: mov    rdi,rbx
    0x2cb035e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0363: lea    rsi,[rip+0x2cdf82]        # 2f7e2ec <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2a7c>
    0x2cb036a: mov    edx,0x44e27fc
    0x2cb036f: mov    rdi,rbx
    0x2cb0372: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0377: lea    rsi,[rip+0x2cdf96]        # 2f7e314 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2aa4>
    0x2cb037e: mov    edx,0xcbdbd67b
    0x2cb0383: mov    rdi,rbx
    0x2cb0386: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb038b: lea    rsi,[rip+0x2cdfa6]        # 2f7e338 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ac8>
    0x2cb0392: mov    edx,0x2e06a051
    0x2cb0397: mov    rdi,rbx
    0x2cb039a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb039f: lea    rsi,[rip+0x2cdfbe]        # 2f7e364 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2af4>
    0x2cb03a6: mov    edx,0xacf669bf
    0x2cb03ab: mov    rdi,rbx
    0x2cb03ae: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb03b3: lea    rsi,[rip+0x2cdfd6]        # 2f7e390 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2b20>
    0x2cb03ba: mov    edx,0x3b627e38
    0x2cb03bf: mov    rdi,rbx
    0x2cb03c2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb03c7: lea    rsi,[rip+0x2cdfe7]        # 2f7e3b5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2b45>
    0x2cb03ce: mov    edx,0x35600c64
    0x2cb03d3: mov    rdi,rbx
    0x2cb03d6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb03db: lea    rsi,[rip+0x2ce008]        # 2f7e3ea <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2b7a>
    0x2cb03e2: mov    edx,0x7179594d
    0x2cb03e7: mov    rdi,rbx
    0x2cb03ea: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb03ef: lea    rsi,[rip+0x2ce02d]        # 2f7e423 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2bb3>
    0x2cb03f6: mov    edx,0xe3fdab07
    0x2cb03fb: mov    rdi,rbx
    0x2cb03fe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0403: lea    rsi,[rip+0x2ce053]        # 2f7e45d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2bed>
    0x2cb040a: mov    edx,0x363b8805
    0x2cb040f: mov    rdi,rbx
    0x2cb0412: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0417: lea    rsi,[rip+0x2ce073]        # 2f7e491 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2c21>
    0x2cb041e: mov    edx,0x5c859e1
    0x2cb0423: mov    rdi,rbx
    0x2cb0426: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb042b: lea    rsi,[rip+0x2ce083]        # 2f7e4b5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2c45>
    0x2cb0432: mov    edx,0x68aaa411
    0x2cb0437: mov    rdi,rbx
    0x2cb043a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb043f: lea    rsi,[rip+0x2ce092]        # 2f7e4d8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2c68>
    0x2cb0446: mov    edx,0x1fad9487
    0x2cb044b: mov    rdi,rbx
    0x2cb044e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0453: lea    rsi,[rip+0x2ce0a1]        # 2f7e4fb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2c8b>
    0x2cb045a: mov    edx,0x86a4c53d
    0x2cb045f: mov    rdi,rbx
    0x2cb0462: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0467: lea    rsi,[rip+0x2ce0b0]        # 2f7e51e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2cae>
    0x2cb046e: mov    edx,0x83c34d2a
    0x2cb0473: mov    rdi,rbx
    0x2cb0476: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb047b: lea    rsi,[rip+0x2ce0c0]        # 2f7e542 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2cd2>
    0x2cb0482: mov    edx,0xc9d2ed78
    0x2cb0487: mov    rdi,rbx
    0x2cb048a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb048f: lea    rsi,[rip+0x2ce0c5]        # 2f7e55b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ceb>
    0x2cb0496: mov    edx,0x5edb214e
    0x2cb049b: mov    rdi,rbx
    0x2cb049e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb04a3: lea    rsi,[rip+0x2ce0c6]        # 2f7e570 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d00>
    0x2cb04aa: mov    edx,0x918e668a
    0x2cb04af: mov    rdi,rbx
    0x2cb04b2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb04b7: lea    rsi,[rip+0x2ce0ce]        # 2f7e58c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d1c>
    0x2cb04be: mov    edx,0x4000066
    0x2cb04c3: mov    rdi,rbx
    0x2cb04c6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb04cb: lea    rsi,[rip+0x2ce0d1]        # 2f7e5a3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d33>
    0x2cb04d2: mov    edx,0x6dc4c5fa
    0x2cb04d7: mov    rdi,rbx
    0x2cb04da: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb04df: lea    rsi,[rip+0x2ce0cd]        # 2f7e5b3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d43>
    0x2cb04e6: mov    edx,0x7ac5d0d8
    0x2cb04eb: mov    rdi,rbx
    0x2cb04ee: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb04f3: lea    rsi,[rip+0x2ce0c6]        # 2f7e5c0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d50>
    0x2cb04fa: mov    edx,0xbe951fe9
    0x2cb04ff: mov    rdi,rbx
    0x2cb0502: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0507: lea    rsi,[rip+0x2ce0c0]        # 2f7e5ce <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d5e>
    0x2cb050e: mov    edx,0x5e79b6e
    0x2cb0513: mov    rdi,rbx
    0x2cb0516: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb051b: lea    rsi,[rip+0x2ce0b8]        # 2f7e5da <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d6a>
    0x2cb0522: mov    edx,0xccbd79ee
    0x2cb0527: mov    rdi,rbx
    0x2cb052a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb052f: lea    rsi,[rip+0x2ce0b6]        # 2f7e5ec <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d7c>
    0x2cb0536: mov    edx,0xd1b78a2b
    0x2cb053b: mov    rdi,rbx
    0x2cb053e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0543: lea    rsi,[rip+0x2ce0af]        # 2f7e5f9 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d89>
    0x2cb054a: mov    edx,0x8f25ce4d
    0x2cb054f: mov    rdi,rbx
    0x2cb0552: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0557: lea    rsi,[rip+0x2ce0ae]        # 2f7e60c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2d9c>
    0x2cb055e: mov    edx,0xf5ed3caa
    0x2cb0563: mov    rdi,rbx
    0x2cb0566: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb056b: lea    rsi,[rip+0x2ce0ac]        # 2f7e61e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2dae>
    0x2cb0572: mov    edx,0xd705417a
    0x2cb0577: mov    rdi,rbx
    0x2cb057a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb057f: lea    rsi,[rip+0x2ce0b5]        # 2f7e63b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2dcb>
    0x2cb0586: mov    edx,0x78f4c1d1
    0x2cb058b: mov    rdi,rbx
    0x2cb058e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0593: lea    rsi,[rip+0x2ce0b3]        # 2f7e64d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ddd>
    0x2cb059a: mov    edx,0xa31cad92
    0x2cb059f: mov    rdi,rbx
    0x2cb05a2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb05a7: lea    rsi,[rip+0x2ce0c1]        # 2f7e66f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2dff>
    0x2cb05ae: mov    edx,0x9f2162f6
    0x2cb05b3: mov    rdi,rbx
    0x2cb05b6: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb05bb: lea    rsi,[rip+0x2ce0d2]        # 2f7e694 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2e24>
    0x2cb05c2: mov    edx,0xff1c3ab8
    0x2cb05c7: mov    rdi,rbx
    0x2cb05ca: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb05cf: lea    rsi,[rip+0x2ce0df]        # 2f7e6b5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2e45>
    0x2cb05d6: mov    edx,0x3fa86954
    0x2cb05db: mov    rdi,rbx
    0x2cb05de: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb05e3: lea    rsi,[rip+0x2ce0f4]        # 2f7e6de <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2e6e>
    0x2cb05ea: mov    edx,0x4e8a93d6
    0x2cb05ef: mov    rdi,rbx
    0x2cb05f2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb05f7: lea    rsi,[rip+0x2ce0fe]        # 2f7e6fc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2e8c>
    0x2cb05fe: mov    edx,0xada8bc3f
    0x2cb0603: mov    rdi,rbx
    0x2cb0606: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb060b: lea    rsi,[rip+0x2ce107]        # 2f7e719 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ea9>
    0x2cb0612: mov    edx,0x10117226
    0x2cb0617: mov    rdi,rbx
    0x2cb061a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb061f: lea    rsi,[rip+0x2ce0fe]        # 2f7e724 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2eb4>
    0x2cb0626: mov    edx,0xe8171fbe
    0x2cb062b: mov    rdi,rbx
    0x2cb062e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0633: lea    rsi,[rip+0x2ce0fb]        # 2f7e735 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ec5>
    0x2cb063a: mov    edx,0x8e4b63a9
    0x2cb063f: mov    rdi,rbx
    0x2cb0642: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0647: lea    rsi,[rip+0x2ce0f3]        # 2f7e741 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ed1>
    0x2cb064e: mov    edx,0xe441a24b
    0x2cb0653: mov    rdi,rbx
    0x2cb0656: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb065b: lea    rsi,[rip+0x2ce0f2]        # 2f7e754 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ee4>
    0x2cb0662: mov    edx,0x3168241a
    0x2cb0667: mov    rdi,rbx
    0x2cb066a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb066f: lea    rsi,[rip+0x2ce0eb]        # 2f7e761 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ef1>
    0x2cb0676: mov    edx,0x413b5499
    0x2cb067b: mov    rdi,rbx
    0x2cb067e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0683: mov    rdi,rbx
    0x2cb0686: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb068b: lea    rsi,[rip+0x2ce0de]        # 2f7e770 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f00>
    0x2cb0692: mov    rdi,rbx
    0x2cb0695: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb069a: mov    edx,0xb6fa1284
    0x2cb069f: mov    rdi,rbx
    0x2cb06a2: lea    rbp,[rip+0x1ef619]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x2cb06a9: mov    rsi,rbp
    0x2cb06ac: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb06b1: mov    rdi,rbx
    0x2cb06b4: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb06b9: lea    rsi,[rip+0x2ce0cf]        # 2f7e78f <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f1f>
    0x2cb06c0: mov    rdi,rbx
    0x2cb06c3: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb06c8: mov    edx,0x8c468e3c
    0x2cb06cd: mov    rdi,rbx
    0x2cb06d0: mov    rsi,r14
    0x2cb06d3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb06d8: lea    rsi,[rip+0x2ec6df]        # 2f9cdbe <typeinfo name for GameCore::Map::River::Manager+0x14e>
    0x2cb06df: mov    edx,0xc4d568d1
    0x2cb06e4: mov    rdi,rbx
    0x2cb06e7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb06ec: lea    rsi,[rip+0x2ec6f6]        # 2f9cde9 <typeinfo name for GameCore::Map::River::Manager+0x179>
    0x2cb06f3: mov    edx,0xd0aca1c8
    0x2cb06f8: mov    rdi,rbx
    0x2cb06fb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0700: mov    rdi,rbx
    0x2cb0703: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0708: lea    rsi,[rip+0x2ce074]        # 2f7e783 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f13>
    0x2cb070f: mov    rdi,rbx
    0x2cb0712: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0717: lea    rsi,[rip+0x2d0e70]        # 2f8158e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdce>
    0x2cb071e: mov    edx,0x8f15b501
    0x2cb0723: mov    rdi,rbx
    0x2cb0726: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb072b: mov    rdi,rbx
    0x2cb072e: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0733: lea    rsi,[rip+0x2ce064]        # 2f7e79e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f2e>
    0x2cb073a: mov    rdi,rbx
    0x2cb073d: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0742: lea    r13,[rip+0x275631]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x2cb0749: xor    edx,edx
    0x2cb074b: mov    rdi,rbx
    0x2cb074e: mov    rsi,r13
    0x2cb0751: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0756: mov    edx,0x1
    0x2cb075b: mov    rdi,rbx
    0x2cb075e: mov    rsi,r12
    0x2cb0761: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0766: mov    edx,0x2
    0x2cb076b: mov    rdi,rbx
    0x2cb076e: lea    rsi,[rip+0x17adc2]        # 2e2b537 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x377>
    0x2cb0775: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb077a: mov    edx,0x3
    0x2cb077f: mov    rdi,rbx
    0x2cb0782: mov    rsi,r15
    0x2cb0785: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb078a: lea    rsi,[rip+0x183b08]        # 2e34299 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x4b9>
    0x2cb0791: mov    edx,0x2c
    0x2cb0796: mov    rdi,rbx
    0x2cb0799: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb079e: mov    rdi,rbx
    0x2cb07a1: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb07a6: lea    rsi,[rip+0x2ce006]        # 2f7e7b3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f43>
    0x2cb07ad: mov    rdi,rbx
    0x2cb07b0: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb07b5: lea    r15,[rip+0x14e54f]        # 2dfed0b <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xcb>
    0x2cb07bc: xor    edx,edx
    0x2cb07be: mov    rdi,rbx
    0x2cb07c1: mov    rsi,r15
    0x2cb07c4: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb07c9: lea    rsi,[rip+0x14e53d]        # 2dfed0d <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xcd>
    0x2cb07d0: mov    edx,0x1
    0x2cb07d5: mov    rdi,rbx
    0x2cb07d8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb07dd: lea    rsi,[rip+0x2cdfe4]        # 2f7e7c8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f58>
    0x2cb07e4: mov    edx,0x2
    0x2cb07e9: mov    rdi,rbx
    0x2cb07ec: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb07f1: mov    rdi,rbx
    0x2cb07f4: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb07f9: lea    rsi,[rip+0x2cdfdb]        # 2f7e7db <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f6b>
    0x2cb0800: mov    rdi,rbx
    0x2cb0803: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0808: lea    rsi,[rip+0x14e516]        # 2dfed25 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xe5>
    0x2cb080f: mov    edx,0x1
    0x2cb0814: mov    rdi,rbx
    0x2cb0817: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb081c: lea    rsi,[rip+0x299062]        # 2f49885 <typeinfo name for GameCore::Game::GreatPeople+0x225>
    0x2cb0823: mov    edx,0x2
    0x2cb0828: mov    rdi,rbx
    0x2cb082b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0830: lea    rsi,[rip+0x27fe32]        # 2f30669 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x29>
    0x2cb0837: mov    edx,0x3
    0x2cb083c: mov    rdi,rbx
    0x2cb083f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0844: lea    rsi,[rip+0x27fe30]        # 2f3067b <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x3b>
    0x2cb084b: mov    edx,0x4
    0x2cb0850: mov    rdi,rbx
    0x2cb0853: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0858: lea    rsi,[rip+0x27fe13]        # 2f30672 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x32>
    0x2cb085f: mov    edx,0x5
    0x2cb0864: mov    rdi,rbx
    0x2cb0867: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb086c: lea    rsi,[rip+0x27fe11]        # 2f30684 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x44>
    0x2cb0873: mov    edx,0x6
    0x2cb0878: mov    rdi,rbx
    0x2cb087b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0880: lea    rsi,[rip+0x27fe06]        # 2f3068d <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x4d>
    0x2cb0887: mov    edx,0x7
    0x2cb088c: mov    rdi,rbx
    0x2cb088f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0894: lea    rsi,[rip+0x275636]        # 2f25ed1 <GameCore::Configuration::Game::CurrentVersion+0x5f5>
    0x2cb089b: mov    edx,0x8
    0x2cb08a0: mov    rdi,rbx
    0x2cb08a3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb08a8: lea    rsi,[rip+0x2cdf3f]        # 2f7e7ee <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f7e>
    0x2cb08af: mov    edx,0x9
    0x2cb08b4: mov    rdi,rbx
    0x2cb08b7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb08bc: lea    rsi,[rip+0x2cdf33]        # 2f7e7f6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f86>
    0x2cb08c3: mov    edx,0xa
    0x2cb08c8: mov    rdi,rbx
    0x2cb08cb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb08d0: lea    rsi,[rip+0x2cdf2f]        # 2f7e806 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2f96>
    0x2cb08d7: mov    edx,0xc
    0x2cb08dc: mov    rdi,rbx
    0x2cb08df: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb08e4: mov    rdi,rbx
    0x2cb08e7: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb08ec: lea    rsi,[rip+0x2cdf26]        # 2f7e819 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fa9>
    0x2cb08f3: mov    rdi,rbx
    0x2cb08f6: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb08fb: lea    rsi,[rip+0x2cdf25]        # 2f7e827 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fb7>
    0x2cb0902: mov    edx,0x1
    0x2cb0907: mov    rdi,rbx
    0x2cb090a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb090f: lea    rsi,[rip+0x2cdf1a]        # 2f7e830 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fc0>
    0x2cb0916: xor    edx,edx
    0x2cb0918: mov    rdi,rbx
    0x2cb091b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0920: mov    rdi,rbx
    0x2cb0923: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0928: lea    rsi,[rip+0x2cdf0a]        # 2f7e839 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fc9>
    0x2cb092f: mov    rdi,rbx
    0x2cb0932: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0937: xor    edx,edx
    0x2cb0939: mov    rdi,rbx
    0x2cb093c: mov    rsi,rbp
    0x2cb093f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0944: mov    edx,0xc4facbf2
    0x2cb0949: mov    rdi,rbx
    0x2cb094c: lea    rsi,[rip+0x276786]        # 2f270d9 <GameCore::Configuration::Game::CurrentVersion+0x17fd>
    0x2cb0953: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0958: mov    edx,0x5eb0df7
    0x2cb095d: mov    rdi,rbx
    0x2cb0960: lea    rsi,[rip+0x2a3a0e]        # 2f54375 <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0xb5>
    0x2cb0967: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb096c: mov    edx,0xc03f9783
    0x2cb0971: mov    rdi,rbx
    0x2cb0974: lea    rsi,[rip+0x28ba66]        # 2f3c3e1 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x1321>
    0x2cb097b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0980: mov    edx,0xd384eeb7
    0x2cb0985: mov    rdi,rbx
    0x2cb0988: lea    rsi,[rip+0x2cd762]        # 2f7e0f1 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2881>
    0x2cb098f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0994: mov    edx,0x3f2bffc1
    0x2cb0999: mov    rdi,rbx
    0x2cb099c: lea    rsi,[rip+0x28adb7]        # 2f3b75a <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x69a>
    0x2cb09a3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb09a8: lea    rsi,[rip+0x2cde98]        # 2f7e847 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fd7>
    0x2cb09af: mov    edx,0x8bbf84cc
    0x2cb09b4: mov    rdi,rbx
    0x2cb09b7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb09bc: lea    rsi,[rip+0x2cb796]        # 2f7c159 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x8e9>
    0x2cb09c3: mov    edx,0x58ff9801
    0x2cb09c8: mov    rdi,rbx
    0x2cb09cb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb09d0: lea    rsi,[rip+0x2cde7b]        # 2f7e852 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fe2>
    0x2cb09d7: mov    edx,0x9cadb110
    0x2cb09dc: mov    rdi,rbx
    0x2cb09df: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb09e4: lea    rsi,[rip+0x2cde6f]        # 2f7e85a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2fea>
    0x2cb09eb: mov    edx,0x7b595c2d
    0x2cb09f0: mov    rdi,rbx
    0x2cb09f3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb09f8: lea    rsi,[rip+0x1496b6]        # 2dfa0b5 <_fini+0xe1>
    0x2cb09ff: mov    edx,0x89431d84
    0x2cb0a04: mov    rdi,rbx
    0x2cb0a07: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0a0c: mov    rdi,rbx
    0x2cb0a0f: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0a14: lea    rsi,[rip+0x2cde49]        # 2f7e864 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x2ff4>
    0x2cb0a1b: mov    rdi,rbx
    0x2cb0a1e: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0a23: xor    edx,edx
    0x2cb0a25: mov    rdi,rbx
    0x2cb0a28: mov    rsi,rbp
    0x2cb0a2b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0a30: mov    rdi,rbx
    0x2cb0a33: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0a38: lea    rsi,[rip+0x2cde36]        # 2f7e875 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3005>
    0x2cb0a3f: mov    rdi,rbx
    0x2cb0a42: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0a47: lea    rsi,[rip+0x27fa66]        # 2f304b4 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0x84>
    0x2cb0a4e: mov    edx,0xf18dfd9a
    0x2cb0a53: mov    rdi,rbx
    0x2cb0a56: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0a5b: lea    rsi,[rip+0x27fb0c]        # 2f3056e <typeinfo name for GameCore::Diplomacy::Statement::Greeting+0x2e>
    0x2cb0a62: mov    edx,0x6932036b
    0x2cb0a67: mov    rdi,rbx
    0x2cb0a6a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0a6f: lea    rsi,[rip+0x157626]        # 2e0809c <typeinfo name for GameCore::AI::StateVector+0x1ec>
    0x2cb0a76: mov    edx,0x209afa81
    0x2cb0a7b: mov    rdi,rbx
    0x2cb0a7e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0a83: lea    r14,[rip+0x15758d]        # 2e08017 <typeinfo name for GameCore::AI::StateVector+0x167>
    0x2cb0a8a: mov    edx,0x236dda8a
    0x2cb0a8f: mov    rdi,rbx
    0x2cb0a92: mov    rsi,r14
    0x2cb0a95: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0a9a: lea    rsi,[rip+0x15758c]        # 2e0802d <typeinfo name for GameCore::AI::StateVector+0x17d>
    0x2cb0aa1: mov    edx,0xb4f62da2
    0x2cb0aa6: mov    rdi,rbx
    0x2cb0aa9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0aae: lea    rsi,[rip+0x162b84]        # 2e13639 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b89>
    0x2cb0ab5: mov    edx,0x607fb415
    0x2cb0aba: mov    rdi,rbx
    0x2cb0abd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ac2: mov    rdi,rbx
    0x2cb0ac5: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0aca: lea    rsi,[rip+0x2cddb7]        # 2f7e888 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3018>
    0x2cb0ad1: mov    rdi,rbx
    0x2cb0ad4: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0ad9: lea    rsi,[rip+0x1eb298]        # 2e9bd78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6648>
    0x2cb0ae0: mov    edx,0xadc9e8ba
    0x2cb0ae5: mov    rdi,rbx
    0x2cb0ae8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0aed: lea    rsi,[rip+0x27f220]        # 2f2fd14 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x3f4>
    0x2cb0af4: mov    edx,0x58446a70
    0x2cb0af9: mov    rdi,rbx
    0x2cb0afc: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b01: mov    edx,0xffffffff
    0x2cb0b06: mov    rdi,rbx
    0x2cb0b09: mov    rsi,rbp
    0x2cb0b0c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b11: mov    rdi,rbx
    0x2cb0b14: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0b19: lea    rsi,[rip+0x2cdd80]        # 2f7e8a0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3030>
    0x2cb0b20: mov    rdi,rbx
    0x2cb0b23: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0b28: mov    edx,0xffffffff
    0x2cb0b2d: mov    rdi,rbx
    0x2cb0b30: mov    rsi,r13
    0x2cb0b33: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b38: mov    edx,0xdab4ac1
    0x2cb0b3d: mov    rdi,rbx
    0x2cb0b40: lea    rsi,[rip+0x277c6d]        # 2f287b4 <GameCore::Configuration::Game::CurrentVersion+0x2ed8>
    0x2cb0b47: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b4c: lea    rsi,[rip+0x2cdd62]        # 2f7e8b5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3045>
    0x2cb0b53: mov    edx,0xb646be86
    0x2cb0b58: mov    rdi,rbx
    0x2cb0b5b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b60: lea    r12,[rip+0x28b49a]        # 2f3c001 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0xf41>
    0x2cb0b67: mov    edx,0x649ee415
    0x2cb0b6c: mov    rdi,rbx
    0x2cb0b6f: mov    rsi,r12
    0x2cb0b72: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b77: lea    rsi,[rip+0x2cdd35]        # 2f7e8b3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3043>
    0x2cb0b7e: mov    edx,0xa9b73be9
    0x2cb0b83: mov    rdi,rbx
    0x2cb0b86: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b8b: lea    rsi,[rip+0x2cdd29]        # 2f7e8bb <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x304b>
    0x2cb0b92: mov    edx,0xa9e3173c
    0x2cb0b97: mov    rdi,rbx
    0x2cb0b9a: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0b9f: lea    rsi,[rip+0x2cd0aa]        # 2f7dc50 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x23e0>
    0x2cb0ba6: mov    edx,0xdc890fea
    0x2cb0bab: mov    rdi,rbx
    0x2cb0bae: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0bb3: mov    rdi,rbx
    0x2cb0bb6: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0bbb: lea    rsi,[rip+0x2cdd01]        # 2f7e8c3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3053>
    0x2cb0bc2: mov    rdi,rbx
    0x2cb0bc5: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0bca: lea    rsi,[rip+0x27fac4]        # 2f30695 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x55>
    0x2cb0bd1: mov    edx,0x84e9dc8a
    0x2cb0bd6: mov    rdi,rbx
    0x2cb0bd9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0bde: lea    rsi,[rip+0x27f8e3]        # 2f304c8 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0x98>
    0x2cb0be5: mov    edx,0x95fde458
    0x2cb0bea: mov    rdi,rbx
    0x2cb0bed: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0bf2: lea    rsi,[rip+0x27eb90]        # 2f2f789 <typeinfo name for GameCore::Diplomacy::Action::SetPromise+0xb9>
    0x2cb0bf9: mov    edx,0x44001a67
    0x2cb0bfe: mov    rdi,rbx
    0x2cb0c01: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c06: lea    rsi,[rip+0x27e794]        # 2f2f3a1 <typeinfo name for GameCore::Diplomacy::Action::SetAllied+0x81>
    0x2cb0c0d: mov    edx,0xc08d3473
    0x2cb0c12: mov    rdi,rbx
    0x2cb0c15: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c1a: lea    rsi,[rip+0x27e8a1]        # 2f2f4c2 <typeinfo name for GameCore::Diplomacy::Action::SetDenounced+0x82>
    0x2cb0c21: mov    edx,0xe7bac8f1
    0x2cb0c26: mov    rdi,rbx
    0x2cb0c29: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c2e: lea    rsi,[rip+0x27e9bd]        # 2f2f5f2 <typeinfo name for GameCore::Diplomacy::Action::SetFriend+0x82>
    0x2cb0c35: mov    edx,0xb4f9542d
    0x2cb0c3a: mov    rdi,rbx
    0x2cb0c3d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c42: lea    rsi,[rip+0x27e906]        # 2f2f54f <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x7f>
    0x2cb0c49: mov    edx,0xc0b4a8bf
    0x2cb0c4e: mov    rdi,rbx
    0x2cb0c51: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c56: lea    rsi,[rip+0x2a9b84]        # 2f5a7e1 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0xd51>
    0x2cb0c5d: mov    edx,0xcae88246
    0x2cb0c62: mov    rdi,rbx
    0x2cb0c65: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c6a: mov    rdi,rbx
    0x2cb0c6d: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0c72: lea    rsi,[rip+0x2cdc5f]        # 2f7e8d8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3068>
    0x2cb0c79: mov    rdi,rbx
    0x2cb0c7c: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0c81: xor    edx,edx
    0x2cb0c83: mov    rdi,rbx
    0x2cb0c86: mov    rsi,rbp
    0x2cb0c89: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0c8e: lea    rsi,[rip+0x27f701]        # 2f30396 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x56>
    0x2cb0c95: mov    edx,0x7e9d1c4a
    0x2cb0c9a: mov    rdi,rbx
    0x2cb0c9d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ca2: lea    rsi,[rip+0x27ee30]        # 2f2fad9 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x1b9>
    0x2cb0ca9: mov    edx,0xcaff10c3
    0x2cb0cae: mov    rdi,rbx
    0x2cb0cb1: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0cb6: lea    rsi,[rip+0x1e9921]        # 2e9a5de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4eae>
    0x2cb0cbd: mov    edx,0x7332f7d6
    0x2cb0cc2: mov    rdi,rbx
    0x2cb0cc5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0cca: lea    rsi,[rip+0x1e9942]        # 2e9a613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ee3>
    0x2cb0cd1: mov    edx,0x164480cd
    0x2cb0cd6: mov    rdi,rbx
    0x2cb0cd9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0cde: mov    rdi,rbx
    0x2cb0ce1: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0ce6: lea    rsi,[rip+0x2cdc02]        # 2f7e8ef <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x307f>
    0x2cb0ced: mov    rdi,rbx
    0x2cb0cf0: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0cf5: lea    rbp,[rip+0x157847]        # 2e08543 <typeinfo name for GameCore::AI::StateVector+0x693>
    0x2cb0cfc: mov    edx,0x450c5dde
    0x2cb0d01: mov    rdi,rbx
    0x2cb0d04: mov    rsi,rbp
    0x2cb0d07: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d0c: lea    rsi,[rip+0x28ebc2]        # 2f3f8d5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x255>
    0x2cb0d13: mov    edx,0x8654469f
    0x2cb0d18: mov    rdi,rbx
    0x2cb0d1b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d20: lea    r13,[rip+0x15788b]        # 2e085b2 <typeinfo name for GameCore::AI::StateVector+0x702>
    0x2cb0d27: mov    edx,0x1494a1ab
    0x2cb0d2c: mov    rdi,rbx
    0x2cb0d2f: mov    rsi,r13
    0x2cb0d32: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d37: mov    rdi,rbx
    0x2cb0d3a: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0d3f: lea    rsi,[rip+0x2cdbc4]        # 2f7e90a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x309a>
    0x2cb0d46: mov    rdi,rbx
    0x2cb0d49: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0d4e: lea    rsi,[rip+0x2cdbcc]        # 2f7e921 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30b1>
    0x2cb0d55: mov    edx,0xffffffff
    0x2cb0d5a: mov    rdi,rbx
    0x2cb0d5d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d62: lea    rsi,[rip+0x2cdbce]        # 2f7e937 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30c7>
    0x2cb0d69: mov    edx,0xd959ec24
    0x2cb0d6e: mov    rdi,rbx
    0x2cb0d71: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d76: lea    rsi,[rip+0x274d56]        # 2f25ad3 <GameCore::Configuration::Game::CurrentVersion+0x1f7>
    0x2cb0d7d: mov    edx,0xc2577075
    0x2cb0d82: mov    rdi,rbx
    0x2cb0d85: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d8a: lea    rsi,[rip+0x2cdbbf]        # 2f7e950 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30e0>
    0x2cb0d91: mov    edx,0x253718b0
    0x2cb0d96: mov    rdi,rbx
    0x2cb0d99: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0d9e: lea    rsi,[rip+0x2cdbc7]        # 2f7e96c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x30fc>
    0x2cb0da5: mov    edx,0x4e6b0a0
    0x2cb0daa: mov    rdi,rbx
    0x2cb0dad: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0db2: mov    rdi,rbx
    0x2cb0db5: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0dba: lea    rsi,[rip+0x2cdbca]        # 2f7e98b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x311b>
    0x2cb0dc1: mov    rdi,rbx
    0x2cb0dc4: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0dc9: mov    edx,0x62f90ce
    0x2cb0dce: mov    rdi,rbx
    0x2cb0dd1: lea    rsi,[rip+0x28d565]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x2cb0dd8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ddd: lea    rsi,[rip+0x2cdbbc]        # 2f7e9a0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3130>
    0x2cb0de4: mov    edx,0xdf126abf
    0x2cb0de9: mov    rdi,rbx
    0x2cb0dec: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0df1: mov    rdi,rbx
    0x2cb0df4: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0df9: lea    rsi,[rip+0x2cdba7]        # 2f7e9a7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3137>
    0x2cb0e00: mov    rdi,rbx
    0x2cb0e03: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0e08: lea    rsi,[rip+0x2cc018]        # 2f7ce27 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15b7>
    0x2cb0e0f: xor    edx,edx
    0x2cb0e11: mov    rdi,rbx
    0x2cb0e14: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0e19: lea    rsi,[rip+0x2cbfec]        # 2f7ce0c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x159c>
    0x2cb0e20: mov    edx,0x1
    0x2cb0e25: mov    rdi,rbx
    0x2cb0e28: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0e2d: lea    rsi,[rip+0x2cbfe6]        # 2f7ce1a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x15aa>
    0x2cb0e34: mov    edx,0x2
    0x2cb0e39: mov    rdi,rbx
    0x2cb0e3c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0e41: mov    rdi,rbx
    0x2cb0e44: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0e49: lea    rsi,[rip+0x2cdb67]        # 2f7e9b7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3147>
    0x2cb0e50: mov    rdi,rbx
    0x2cb0e53: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0e58: lea    rsi,[rip+0x2cdb61]        # 2f7e9c0 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3150>
    0x2cb0e5f: mov    edx,0xffffffff
    0x2cb0e64: mov    rdi,rbx
    0x2cb0e67: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0e6c: lea    rsi,[rip+0x1e9555]        # 2e9a3c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c98>
    0x2cb0e73: mov    edx,0x4396d725
    0x2cb0e78: mov    rdi,rbx
    0x2cb0e7b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0e80: lea    rsi,[rip+0x157322]        # 2e081a9 <typeinfo name for GameCore::AI::StateVector+0x2f9>
    0x2cb0e87: mov    edx,0x73b8c966
    0x2cb0e8c: mov    rdi,rbx
    0x2cb0e8f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0e94: lea    rsi,[rip+0x15732d]        # 2e081c8 <typeinfo name for GameCore::AI::StateVector+0x318>
    0x2cb0e9b: mov    edx,0x9e5f2ae
    0x2cb0ea0: mov    rdi,rbx
    0x2cb0ea3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ea8: lea    rsi,[rip+0x157359]        # 2e08208 <typeinfo name for GameCore::AI::StateVector+0x358>
    0x2cb0eaf: mov    edx,0x75729ccc
    0x2cb0eb4: mov    rdi,rbx
    0x2cb0eb7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ebc: lea    rsi,[rip+0x157322]        # 2e081e5 <typeinfo name for GameCore::AI::StateVector+0x335>
    0x2cb0ec3: mov    edx,0xfff75c0e
    0x2cb0ec8: mov    rdi,rbx
    0x2cb0ecb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ed0: lea    rsi,[rip+0x157125]        # 2e07ffc <typeinfo name for GameCore::AI::StateVector+0x14c>
    0x2cb0ed7: mov    edx,0xfb189687
    0x2cb0edc: mov    rdi,rbx
    0x2cb0edf: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ee4: mov    edx,0x1d3fe969
    0x2cb0ee9: mov    rdi,rbx
    0x2cb0eec: mov    rsi,r14
    0x2cb0eef: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0ef4: lea    rsi,[rip+0x29a36d]        # 2f4b268 <Serialization::CurrentVersion+0x344>
    0x2cb0efb: mov    edx,0x5064ce64
    0x2cb0f00: mov    rdi,rbx
    0x2cb0f03: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f08: lea    rsi,[rip+0x15731c]        # 2e0822b <typeinfo name for GameCore::AI::StateVector+0x37b>
    0x2cb0f0f: mov    edx,0x114b1c94
    0x2cb0f14: mov    rdi,rbx
    0x2cb0f17: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f1c: lea    rsi,[rip+0x15732d]        # 2e08250 <typeinfo name for GameCore::AI::StateVector+0x3a0>
    0x2cb0f23: mov    edx,0x21d37fe8
    0x2cb0f28: mov    rdi,rbx
    0x2cb0f2b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f30: lea    rsi,[rip+0x15733a]        # 2e08271 <typeinfo name for GameCore::AI::StateVector+0x3c1>
    0x2cb0f37: mov    edx,0x4599ae3f
    0x2cb0f3c: mov    rdi,rbx
    0x2cb0f3f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f44: lea    rsi,[rip+0x15734a]        # 2e08295 <typeinfo name for GameCore::AI::StateVector+0x3e5>
    0x2cb0f4b: mov    edx,0xd75800ed
    0x2cb0f50: mov    rdi,rbx
    0x2cb0f53: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f58: lea    rsi,[rip+0x157359]        # 2e082b8 <typeinfo name for GameCore::AI::StateVector+0x408>
    0x2cb0f5f: mov    edx,0x38eb3cec
    0x2cb0f64: mov    rdi,rbx
    0x2cb0f67: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f6c: lea    rsi,[rip+0x15736c]        # 2e082df <typeinfo name for GameCore::AI::StateVector+0x42f>
    0x2cb0f73: mov    edx,0xab59e8ec
    0x2cb0f78: mov    rdi,rbx
    0x2cb0f7b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0f80: mov    rdi,rbx
    0x2cb0f83: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb0f88: lea    rsi,[rip+0x1882e7]        # 2e39276 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3656>
    0x2cb0f8f: mov    rdi,rbx
    0x2cb0f92: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb0f97: lea    rdi,[rip+0x157599]        # 2e08537 <typeinfo name for GameCore::AI::StateVector+0x687>
    0x2cb0f9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb0fa3: mov    rdi,rbx
    0x2cb0fa6: mov    rsi,rbp
    0x2cb0fa9: mov    edx,eax
    0x2cb0fab: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0fb0: lea    rdi,[rip+0x157593]        # 2e0854a <typeinfo name for GameCore::AI::StateVector+0x69a>
    0x2cb0fb7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb0fbc: lea    rsi,[rip+0x157593]        # 2e08556 <typeinfo name for GameCore::AI::StateVector+0x6a6>
    0x2cb0fc3: mov    rdi,rbx
    0x2cb0fc6: mov    edx,eax
    0x2cb0fc8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0fcd: lea    rdi,[rip+0x157592]        # 2e08566 <typeinfo name for GameCore::AI::StateVector+0x6b6>
    0x2cb0fd4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb0fd9: lea    rsi,[rip+0x1575bd]        # 2e0859d <typeinfo name for GameCore::AI::StateVector+0x6ed>
    0x2cb0fe0: mov    rdi,rbx
    0x2cb0fe3: mov    edx,eax
    0x2cb0fe5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb0fea: lea    rdi,[rip+0x15758a]        # 2e0857b <typeinfo name for GameCore::AI::StateVector+0x6cb>
    0x2cb0ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb0ff6: mov    rdi,rbx
    0x2cb0ff9: mov    rsi,r12
    0x2cb0ffc: mov    edx,eax
    0x2cb0ffe: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1003: lea    rdi,[rip+0x157585]        # 2e0858f <typeinfo name for GameCore::AI::StateVector+0x6df>
    0x2cb100a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb100f: lea    rsi,[rip+0x157585]        # 2e0859b <typeinfo name for GameCore::AI::StateVector+0x6eb>
    0x2cb1016: mov    rdi,rbx
    0x2cb1019: mov    edx,eax
    0x2cb101b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1020: lea    rdi,[rip+0x15757f]        # 2e085a6 <typeinfo name for GameCore::AI::StateVector+0x6f6>
    0x2cb1027: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb102c: mov    rdi,rbx
    0x2cb102f: mov    rsi,r13
    0x2cb1032: mov    edx,eax
    0x2cb1034: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1039: lea    rdi,[rip+0x15757c]        # 2e085bc <typeinfo name for GameCore::AI::StateVector+0x70c>
    0x2cb1040: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb1045: lea    rsi,[rip+0x2cb135]        # 2f7c181 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x911>
    0x2cb104c: mov    rdi,rbx
    0x2cb104f: mov    edx,eax
    0x2cb1051: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1056: lea    rdi,[rip+0x15756f]        # 2e085cc <typeinfo name for GameCore::AI::StateVector+0x71c>
    0x2cb105d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb1062: lea    rsi,[rip+0x15756f]        # 2e085d8 <typeinfo name for GameCore::AI::StateVector+0x728>
    0x2cb1069: mov    rdi,rbx
    0x2cb106c: mov    edx,eax
    0x2cb106e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1073: lea    rdi,[rip+0x15756b]        # 2e085e5 <typeinfo name for GameCore::AI::StateVector+0x735>
    0x2cb107a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb107f: lea    rsi,[rip+0x15756b]        # 2e085f1 <typeinfo name for GameCore::AI::StateVector+0x741>
    0x2cb1086: mov    rdi,rbx
    0x2cb1089: mov    edx,eax
    0x2cb108b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1090: lea    rdi,[rip+0x157566]        # 2e085fd <typeinfo name for GameCore::AI::StateVector+0x74d>
    0x2cb1097: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb109c: lea    rsi,[rip+0x157566]        # 2e08609 <typeinfo name for GameCore::AI::StateVector+0x759>
    0x2cb10a3: mov    rdi,rbx
    0x2cb10a6: mov    edx,eax
    0x2cb10a8: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb10ad: lea    rdi,[rip+0x157563]        # 2e08617 <typeinfo name for GameCore::AI::StateVector+0x767>
    0x2cb10b4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb10b9: lea    rsi,[rip+0x157563]        # 2e08623 <typeinfo name for GameCore::AI::StateVector+0x773>
    0x2cb10c0: mov    rdi,rbx
    0x2cb10c3: mov    edx,eax
    0x2cb10c5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb10ca: lea    rdi,[rip+0x157561]        # 2e08632 <typeinfo name for GameCore::AI::StateVector+0x782>
    0x2cb10d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb10d6: lea    rsi,[rip+0x157561]        # 2e0863e <typeinfo name for GameCore::AI::StateVector+0x78e>
    0x2cb10dd: mov    rdi,rbx
    0x2cb10e0: mov    edx,eax
    0x2cb10e2: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb10e7: lea    rdi,[rip+0x157556]        # 2e08644 <typeinfo name for GameCore::AI::StateVector+0x794>
    0x2cb10ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb10f3: lea    rsi,[rip+0x157556]        # 2e08650 <typeinfo name for GameCore::AI::StateVector+0x7a0>
    0x2cb10fa: mov    rdi,rbx
    0x2cb10fd: mov    edx,eax
    0x2cb10ff: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1104: lea    rdi,[rip+0x15754c]        # 2e08657 <typeinfo name for GameCore::AI::StateVector+0x7a7>
    0x2cb110b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb1110: lea    rsi,[rip+0x15754c]        # 2e08663 <typeinfo name for GameCore::AI::StateVector+0x7b3>
    0x2cb1117: mov    rdi,rbx
    0x2cb111a: mov    edx,eax
    0x2cb111c: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1121: lea    rdi,[rip+0x157545]        # 2e0866d <typeinfo name for GameCore::AI::StateVector+0x7bd>
    0x2cb1128: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb112d: lea    rsi,[rip+0x157545]        # 2e08679 <typeinfo name for GameCore::AI::StateVector+0x7c9>
    0x2cb1134: mov    rdi,rbx
    0x2cb1137: mov    edx,eax
    0x2cb1139: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb113e: lea    rdi,[rip+0x157543]        # 2e08688 <typeinfo name for GameCore::AI::StateVector+0x7d8>
    0x2cb1145: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb114a: lea    rsi,[rip+0x157543]        # 2e08694 <typeinfo name for GameCore::AI::StateVector+0x7e4>
    0x2cb1151: mov    rdi,rbx
    0x2cb1154: mov    edx,eax
    0x2cb1156: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb115b: lea    rdi,[rip+0x15753e]        # 2e086a0 <typeinfo name for GameCore::AI::StateVector+0x7f0>
    0x2cb1162: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb1167: lea    rsi,[rip+0x15753e]        # 2e086ac <typeinfo name for GameCore::AI::StateVector+0x7fc>
    0x2cb116e: mov    rdi,rbx
    0x2cb1171: mov    edx,eax
    0x2cb1173: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1178: mov    rdi,rbx
    0x2cb117b: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb1180: lea    rsi,[rip+0x2cd840]        # 2f7e9c7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3157>
    0x2cb1187: mov    rdi,rbx
    0x2cb118a: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb118f: lea    rsi,[rip+0x2cd846]        # 2f7e9dc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x316c>
    0x2cb1196: mov    edx,0xffffffff
    0x2cb119b: mov    rdi,rbx
    0x2cb119e: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb11a3: lea    rsi,[rip+0x1ed6f4]        # 2e9e89e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x916e>
    0x2cb11aa: xor    edx,edx
    0x2cb11ac: mov    rdi,rbx
    0x2cb11af: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb11b4: lea    rsi,[rip+0x2a32f4]        # 2f544af <typeinfo name for GameCore::GameSummary::Instance::Initialize()::$_16+0x1ef>
    0x2cb11bb: mov    edx,0x1
    0x2cb11c0: mov    rdi,rbx
    0x2cb11c3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb11c8: lea    rsi,[rip+0x263229]        # 2f143f8 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x278>
    0x2cb11cf: mov    edx,0x2
    0x2cb11d4: mov    rdi,rbx
    0x2cb11d7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb11dc: lea    rsi,[rip+0x263230]        # 2f14413 <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x293>
    0x2cb11e3: mov    edx,0x3
    0x2cb11e8: mov    rdi,rbx
    0x2cb11eb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb11f0: lea    rsi,[rip+0x263236]        # 2f1442d <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x2ad>
    0x2cb11f7: mov    edx,0x4
    0x2cb11fc: mov    rdi,rbx
    0x2cb11ff: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1204: lea    rsi,[rip+0x263240]        # 2f1444b <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x2cb>
    0x2cb120b: mov    edx,0x5
    0x2cb1210: mov    rdi,rbx
    0x2cb1213: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1218: lea    rsi,[rip+0x2cd7c7]        # 2f7e9e6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3176>
    0x2cb121f: mov    edx,0x6
    0x2cb1224: mov    rdi,rbx
    0x2cb1227: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb122c: mov    rdi,rbx
    0x2cb122f: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb1234: lea    rsi,[rip+0x2cd7c1]        # 2f7e9fc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x318c>
    0x2cb123b: mov    rdi,rbx
    0x2cb123e: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb1243: xor    edx,edx
    0x2cb1245: mov    rdi,rbx
    0x2cb1248: mov    rsi,r15
    0x2cb124b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1250: lea    rsi,[rip+0x2cd7b7]        # 2f7ea0e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x319e>
    0x2cb1257: mov    edx,0xb82c341e
    0x2cb125c: mov    rdi,rbx
    0x2cb125f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1264: lea    rsi,[rip+0x2cd7b2]        # 2f7ea1d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x31ad>
    0x2cb126b: mov    edx,0x3d858756
    0x2cb1270: mov    rdi,rbx
    0x2cb1273: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1278: lea    rsi,[rip+0x2cd7ae]        # 2f7ea2d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x31bd>
    0x2cb127f: mov    edx,0xdee33971
    0x2cb1284: mov    rdi,rbx
    0x2cb1287: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb128c: lea    rsi,[rip+0x2cd7a7]        # 2f7ea3a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x31ca>
    0x2cb1293: mov    edx,0x94012dbd
    0x2cb1298: mov    rdi,rbx
    0x2cb129b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb12a0: lea    rsi,[rip+0x2cd7a0]        # 2f7ea47 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x31d7>
    0x2cb12a7: mov    edx,0x61a0ecee
    0x2cb12ac: mov    rdi,rbx
    0x2cb12af: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb12b4: lea    rsi,[rip+0x2cd79d]        # 2f7ea58 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x31e8>
    0x2cb12bb: mov    edx,0xcf37292d
    0x2cb12c0: mov    rdi,rbx
    0x2cb12c3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb12c8: lea    rsi,[rip+0x2cd799]        # 2f7ea68 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x31f8>
    0x2cb12cf: mov    edx,0x3bd3cf1
    0x2cb12d4: mov    rdi,rbx
    0x2cb12d7: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb12dc: lea    rsi,[rip+0x2cd794]        # 2f7ea77 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3207>
    0x2cb12e3: mov    edx,0x51579fa2
    0x2cb12e8: mov    rdi,rbx
    0x2cb12eb: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb12f0: lea    rsi,[rip+0x2cd78e]        # 2f7ea85 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3215>
    0x2cb12f7: mov    edx,0x9477b1d9
    0x2cb12fc: mov    rdi,rbx
    0x2cb12ff: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1304: lea    rsi,[rip+0x2cd78d]        # 2f7ea98 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3228>
    0x2cb130b: mov    edx,0x48b2da5f
    0x2cb1310: mov    rdi,rbx
    0x2cb1313: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1318: lea    rsi,[rip+0x2cd789]        # 2f7eaa8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3238>
    0x2cb131f: mov    edx,0xb0f95d36
    0x2cb1324: mov    rdi,rbx
    0x2cb1327: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb132c: lea    rsi,[rip+0x2cd782]        # 2f7eab5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3245>
    0x2cb1333: mov    edx,0x356b4aa9
    0x2cb1338: mov    rdi,rbx
    0x2cb133b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1340: lea    rsi,[rip+0x2cd77b]        # 2f7eac2 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3252>
    0x2cb1347: mov    edx,0x27bec5ee
    0x2cb134c: mov    rdi,rbx
    0x2cb134f: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1354: lea    rsi,[rip+0x2cd77d]        # 2f7ead8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3268>
    0x2cb135b: mov    edx,0xdc7fdb06
    0x2cb1360: mov    rdi,rbx
    0x2cb1363: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1368: lea    rsi,[rip+0x2cd777]        # 2f7eae6 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3276>
    0x2cb136f: mov    edx,0x9c7db838
    0x2cb1374: mov    rdi,rbx
    0x2cb1377: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb137c: lea    rsi,[rip+0x2cd777]        # 2f7eafa <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x328a>
    0x2cb1383: mov    edx,0x3596074b
    0x2cb1388: mov    rdi,rbx
    0x2cb138b: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1390: mov    rdi,rbx
    0x2cb1393: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb1398: lea    rsi,[rip+0x2cd767]        # 2f7eb06 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3296>
    0x2cb139f: mov    rdi,rbx
    0x2cb13a2: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb13a7: xor    edx,edx
    0x2cb13a9: mov    rdi,rbx
    0x2cb13ac: mov    rsi,r15
    0x2cb13af: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb13b4: lea    rsi,[rip+0x2cd75f]        # 2f7eb1a <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x32aa>
    0x2cb13bb: mov    edx,0xd0e6d90f
    0x2cb13c0: mov    rdi,rbx
    0x2cb13c3: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb13c8: mov    rdi,rbx
    0x2cb13cb: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb13d0: lea    rsi,[rip+0x2cd74f]        # 2f7eb26 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x32b6>
    0x2cb13d7: mov    rdi,rbx
    0x2cb13da: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb13df: mov    edx,0xe926786
    0x2cb13e4: mov    rdi,rbx
    0x2cb13e7: lea    rsi,[rip+0x2eb9fb]        # 2f9cde9 <typeinfo name for GameCore::Map::River::Manager+0x179>
    0x2cb13ee: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb13f3: lea    rsi,[rip+0x2cd739]        # 2f7eb33 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x32c3>
    0x2cb13fa: mov    edx,0xb096d09d
    0x2cb13ff: mov    rdi,rbx
    0x2cb1402: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1407: mov    rdi,rbx
    0x2cb140a: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb140f: lea    rsi,[rip+0x2cd726]        # 2f7eb3c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x32cc>
    0x2cb1416: mov    rdi,rbx
    0x2cb1419: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb141e: lea    rsi,[rip+0x2cd724]        # 2f7eb49 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x32d9>
    0x2cb1425: mov    edx,0xfadf5055
    0x2cb142a: mov    rdi,rbx
    0x2cb142d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1432: lea    rsi,[rip+0x2cd724]        # 2f7eb5d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x32ed>
    0x2cb1439: mov    edx,0x46209c01
    0x2cb143e: mov    rdi,rbx
    0x2cb1441: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1446: lea    rsi,[rip+0x2cd729]        # 2f7eb76 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3306>
    0x2cb144d: mov    edx,0xc298a89c
    0x2cb1452: mov    rdi,rbx
    0x2cb1455: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb145a: lea    rsi,[rip+0x2cd724]        # 2f7eb85 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3315>
    0x2cb1461: mov    edx,0x1347b09f
    0x2cb1466: mov    rdi,rbx
    0x2cb1469: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb146e: lea    rsi,[rip+0x2cd729]        # 2f7eb9e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x332e>
    0x2cb1475: mov    edx,0xef5ea8c1
    0x2cb147a: mov    rdi,rbx
    0x2cb147d: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb1482: mov    rdi,rbx
    0x2cb1485: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb148a: lea    rsi,[rip+0x2cd724]        # 2f7ebb5 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3345>
    0x2cb1491: mov    rdi,rbx
    0x2cb1494: call   1ee31e0 <GameCore::Lua::IEnums::EnumStart(lua_State*, char const*)@plt>
    0x2cb1499: lea    rsi,[rip+0x1e7f8a]        # 2e9942a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3cfa>
    0x2cb14a0: xor    edx,edx
    0x2cb14a2: mov    rdi,rbx
    0x2cb14a5: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb14aa: lea    rsi,[rip+0x2cd712]        # 2f7ebc3 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x3353>
    0x2cb14b1: mov    edx,0x1
    0x2cb14b6: mov    rdi,rbx
    0x2cb14b9: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb14be: lea    rsi,[rip+0x1631f2]        # 2e146b7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c07>
    0x2cb14c5: mov    edx,0x2
    0x2cb14ca: mov    rdi,rbx
    0x2cb14cd: call   1f731e0 <GameCore::Lua::IEnums::pRegisterEnum(lua_State*, char const*, int)@plt>
    0x2cb14d2: mov    rdi,rbx
    0x2cb14d5: call   1ed77f0 <GameCore::Lua::IEnums::EnumEnd(lua_State*)@plt>
    0x2cb14da: xor    eax,eax
    0x2cb14dc: add    rsp,0x8
    0x2cb14e0: pop    rbx
    0x2cb14e1: pop    r12
    0x2cb14e3: pop    r13
    0x2cb14e5: pop    r14
    0x2cb14e7: pop    r15
    0x2cb14e9: pop    rbp
    0x2cb14ea: ret
    */
    throw "TODO: reconstruct 0x2cac3b0";
}
// XP2 pending 0x2cb1560
void GameCore::Lua::IEnums::pRegisterEnum(lua_State * L, const char * enumName, const int enumVal) {
    /* XP2 assembly
    0x2cb1560: push   r14
    0x2cb1562: push   rbx
    0x2cb1563: push   rax
    0x2cb1564: mov    r14,rsi
    0x2cb1567: mov    rbx,rdi
    0x2cb156a: mov    esi,edx
    0x2cb156c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb1571: mov    esi,0xfffffffe
    0x2cb1576: mov    rdi,rbx
    0x2cb1579: mov    rdx,r14
    0x2cb157c: add    rsp,0x8
    0x2cb1580: pop    rbx
    0x2cb1581: pop    r14
    0x2cb1583: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb1560";
}
// XP2 pending 0x2cb1500
void GameCore::Lua::IEnums::EnumStart(lua_State * L, const char * enumType) {
    /* XP2 assembly
    0x2cb1500: push   r14
    0x2cb1502: push   rbx
    0x2cb1503: push   rax
    0x2cb1504: mov    r14,rsi
    0x2cb1507: mov    rbx,rdi
    0x2cb150a: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb150f: mov    esi,0xffffffff
    0x2cb1514: mov    rdi,rbx
    0x2cb1517: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb151c: test   eax,eax
    0x2cb151e: je     2cb1558
    0x2cb1520: mov    esi,0x1
    0x2cb1525: mov    rdi,rbx
    0x2cb1528: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb152d: xor    esi,esi
    0x2cb152f: xor    edx,edx
    0x2cb1531: mov    rdi,rbx
    0x2cb1534: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb1539: mov    esi,0xffffffff
    0x2cb153e: mov    rdi,rbx
    0x2cb1541: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb1546: mov    rdi,rbx
    0x2cb1549: mov    rsi,r14
    0x2cb154c: add    rsp,0x8
    0x2cb1550: pop    rbx
    0x2cb1551: pop    r14
    0x2cb1553: jmp    1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb1558: add    rsp,0x8
    0x2cb155c: pop    rbx
    0x2cb155d: pop    r14
    0x2cb155f: ret
    */
    throw "TODO: reconstruct 0x2cb1500";
}
// XP2 pending 0x2cb1590
void GameCore::Lua::IEnums::EnumEnd(lua_State * L) {
    /* XP2 assembly
    0x2cb1590: push   rbx
    0x2cb1591: mov    rbx,rdi
    0x2cb1594: mov    rax,QWORD PTR [rbx+0x48]
    0x2cb1598: add    rax,0x10
    0x2cb159c: cmp    rax,QWORD PTR [rbx+0x58]
    0x2cb15a0: jbe    2cb15b3
    0x2cb15a2: lea    rdi,[rbx+0x18]
    0x2cb15a6: mov    edx,0x1
    0x2cb15ab: mov    rsi,rbx
    0x2cb15ae: call   1f90610 <hks::CallStack::growApiStack(lua_State*, int)@plt>
    0x2cb15b3: mov    esi,0x1
    0x2cb15b8: mov    rdi,rbx
    0x2cb15bb: pop    rbx
    0x2cb15bc: jmp    1f9f1e0 <lua_pop(lua_State*, int)@plt>
    */
    throw "TODO: reconstruct 0x2cb1590";
}
#endif // XP2 scaffold
