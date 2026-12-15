#include "GameCore/Cache/Lua/IPlayerDiplomacy.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a1c30
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x27a1cb0
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsAtWarWithHumans", lIsAtWarWithHumans);
    GameCore::Lua::detail::setMethod(L, t, "IsAtWarWith", lIsAtWarWith);
    GameCore::Lua::detail::setMethod(L, t, "CanDeclareWarOn", lCanDeclareWarOn);
    GameCore::Lua::detail::setMethod(L, t, "CanLiberateCityTo", lCanLiberateCityTo);
    GameCore::Lua::detail::setMethod(L, t, "CanMakePeaceWith", lCanMakePeaceWith);
    GameCore::Lua::detail::setMethod(L, t, "GetAtWarChangeTurn", lGetAtWarChangeTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetDenounceTurn", lGetDenounceTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetDeclaredFriendshipTurn", lGetDeclaredFriendshipTurn);
    GameCore::Lua::detail::setMethod(L, t, "HasMet", lHasMet);
    GameCore::Lua::detail::setMethod(L, t, "GetMetTurn", lGetMetTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetNumPlayersMet", lGetNumPlayersMet);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayersMet", lGetPlayersMet);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayersMetIDs", lGetPlayersMetIDs);
    GameCore::Lua::detail::setMethod(L, t, "GetVisibilityOn", lGetVisibilityOn);
    GameCore::Lua::detail::setMethod(L, t, "IsVisibilitySourceActive", lIsVisibilitySourceActive);
    GameCore::Lua::detail::setMethod(L, t, "IsDiplomaticActionValid", lIsDiplomaticActionValid);
    GameCore::Lua::detail::setMethod(L, t, "HasDelegationAt", lHasDelegationAt);
    GameCore::Lua::detail::setMethod(L, t, "HasEmbassyAt", lHasEmbassyAt);
    GameCore::Lua::detail::setMethod(L, t, "HasDefensivePact", lHasDefensivePact);
    GameCore::Lua::detail::setMethod(L, t, "IsFightingJointWarAgainst", lIsFightingJointWarAgainst);
    GameCore::Lua::detail::setMethod(L, t, "IsFightingAnyJointWarWith", lIsFightingAnyJointWarWith);
    GameCore::Lua::detail::setMethod(L, t, "HasOpenBordersFrom", lHasOpenBordersFrom);
    GameCore::Lua::detail::setMethod(L, t, "GetNextEscapingSpyID", lGetNextEscapingSpyID);
    GameCore::Lua::detail::setMethod(L, t, "GetNextPursuedSpyID", lGetNextPursuedSpyID);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchAgreementTech", lGetResearchAgreementTech);
    GameCore::Lua::detail::setMethod(L, t, "ComputeResearchAgreementTurns", lComputeResearchAgreementTurns);
    GameCore::Lua::detail::setMethod(L, t, "ComputeCityWarmongerPoints", lComputeCityWarmongerPoints);
    GameCore::Lua::detail::setMethod(L, t, "ComputeDOWWarmongerPoints", lComputeDOWWarmongerPoints);
    GameCore::Lua::detail::setMethod(L, t, "GetNumSpiesCaptured", lGetNumSpiesCaptured);
    GameCore::Lua::detail::setMethod(L, t, "GetNthCapturedSpy", lGetNthCapturedSpy);
    GameCore::Lua::detail::setMethod(L, t, "GetNumSpiesOffMap", lGetNumSpiesOffMap);
    GameCore::Lua::detail::setMethod(L, t, "GetNthOffMapSpy", lGetNthOffMapSpy);
    GameCore::Lua::detail::setMethod(L, t, "GetSourceTurnsRemaining", lGetSourceTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetSpyCapacity", lGetSpyCapacity);
    GameCore::Lua::detail::setMethod(L, t, "GetWarmongerLevel", lGetWarmongerLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticActionCost", lGetDiplomaticActionCost);
    GameCore::Lua::detail::setMethod(L, t, "GetRecentMissions", lGetRecentMissions);
    GameCore::Lua::detail::setMethod(L, t, "GetMission", lGetMission);
    GameCore::Lua::detail::setMethod(L, t, "IsPromiseMade", lIsPromiseMade);
}

// XP2 pending 0x27a2380
int32_t IPlayerDiplomacy::lGetPlayersMet(lua_State * L) {
    /* XP2 assembly
    0x27a2380: push   rbp
    0x27a2381: push   r15
    0x27a2383: push   r14
    0x27a2385: push   r13
    0x27a2387: push   r12
    0x27a2389: push   rbx
    0x27a238a: push   rax
    0x27a238b: mov    r14,rdi
    0x27a238e: mov    r12d,0x1
    0x27a2394: mov    esi,0x1
    0x27a2399: mov    edx,0x1
    0x27a239e: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a23a3: mov    r15,rax
    0x27a23a6: mov    rdi,r15
    0x27a23a9: call   1fb8a08 <GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const@plt>
    0x27a23ae: xor    edx,edx
    0x27a23b0: mov    rdi,r14
    0x27a23b3: mov    esi,eax
    0x27a23b5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a23ba: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a23bf: mov    rdi,rax
    0x27a23c2: call   1e73830 <GameCore::Cache::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27a23c7: mov    rbp,rax
    0x27a23ca: mov    rdi,rbp
    0x27a23cd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a23d2: mov    rbx,rax
    0x27a23d5: mov    rdi,rbp
    0x27a23d8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a23dd: mov    r13,rax
    0x27a23e0: cmp    rbx,r13
    0x27a23e3: je     27a242b
    0x27a23e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a23f0: mov    ebp,DWORD PTR [rbx]
    0x27a23f2: mov    rdi,r15
    0x27a23f5: mov    esi,ebp
    0x27a23f7: call   1fb9190 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x27a23fc: test   al,al
    0x27a23fe: je     27a2422
    0x27a2400: mov    rdi,r14
    0x27a2403: mov    esi,ebp
    0x27a2405: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a240a: lea    ebp,[r12+0x1]
    0x27a240f: mov    esi,0xfffffffe
    0x27a2414: mov    rdi,r14
    0x27a2417: mov    edx,r12d
    0x27a241a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a241f: mov    r12d,ebp
    0x27a2422: add    rbx,0x4
    0x27a2426: cmp    r13,rbx
    0x27a2429: jne    27a23f0
    0x27a242b: mov    eax,0x1
    0x27a2430: add    rsp,0x8
    0x27a2434: pop    rbx
    0x27a2435: pop    r12
    0x27a2437: pop    r13
    0x27a2439: pop    r14
    0x27a243b: pop    r15
    0x27a243d: pop    rbp
    0x27a243e: ret
    */
    xp2::unimplemented(0x27a2380);
}

// XP2 pending 0x27a2440
int32_t IPlayerDiplomacy::lGetPlayersMetIDs(lua_State * L) {
    /* XP2 assembly
    0x27a2440: push   rbp
    0x27a2441: push   r15
    0x27a2443: push   r14
    0x27a2445: push   r13
    0x27a2447: push   r12
    0x27a2449: push   rbx
    0x27a244a: push   rax
    0x27a244b: mov    r14,rdi
    0x27a244e: mov    r12d,0x1
    0x27a2454: mov    esi,0x1
    0x27a2459: mov    edx,0x1
    0x27a245e: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2463: mov    r15,rax
    0x27a2466: mov    rdi,r15
    0x27a2469: call   1fb8a08 <GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const@plt>
    0x27a246e: xor    edx,edx
    0x27a2470: mov    rdi,r14
    0x27a2473: mov    esi,eax
    0x27a2475: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a247a: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a247f: mov    rdi,rax
    0x27a2482: call   1e73830 <GameCore::Cache::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27a2487: mov    rbp,rax
    0x27a248a: mov    rdi,rbp
    0x27a248d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a2492: mov    rbx,rax
    0x27a2495: mov    rdi,rbp
    0x27a2498: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a249d: mov    r13,rax
    0x27a24a0: cmp    rbx,r13
    0x27a24a3: je     27a24eb
    0x27a24a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a24b0: mov    ebp,DWORD PTR [rbx]
    0x27a24b2: mov    rdi,r15
    0x27a24b5: mov    esi,ebp
    0x27a24b7: call   1fb9190 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x27a24bc: test   al,al
    0x27a24be: je     27a24e2
    0x27a24c0: mov    rdi,r14
    0x27a24c3: mov    esi,ebp
    0x27a24c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a24ca: lea    ebp,[r12+0x1]
    0x27a24cf: mov    esi,0xfffffffe
    0x27a24d4: mov    rdi,r14
    0x27a24d7: mov    edx,r12d
    0x27a24da: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a24df: mov    r12d,ebp
    0x27a24e2: add    rbx,0x4
    0x27a24e6: cmp    r13,rbx
    0x27a24e9: jne    27a24b0
    0x27a24eb: mov    eax,0x1
    0x27a24f0: add    rsp,0x8
    0x27a24f4: pop    rbx
    0x27a24f5: pop    r12
    0x27a24f7: pop    r13
    0x27a24f9: pop    r14
    0x27a24fb: pop    r15
    0x27a24fd: pop    rbp
    0x27a24fe: ret
    */
    xp2::unimplemented(0x27a2440);
}

// XP2 pending 0x27a2500
int32_t IPlayerDiplomacy::lIsDiplomaticActionValid(lua_State * L) {
    /* XP2 assembly
    0x27a2500: push   rbp
    0x27a2501: push   r15
    0x27a2503: push   r14
    0x27a2505: push   r13
    0x27a2507: push   r12
    0x27a2509: push   rbx
    0x27a250a: sub    rsp,0x58
    0x27a250e: mov    rbx,rdi
    0x27a2511: mov    esi,0x1
    0x27a2516: mov    edx,0x1
    0x27a251b: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2520: mov    r14,rax
    0x27a2523: mov    rdi,rbx
    0x27a2526: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a252b: mov    ebp,eax
    0x27a252d: mov    esi,0x2
    0x27a2532: mov    rdi,rbx
    0x27a2535: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a253a: mov    r15d,eax
    0x27a253d: mov    esi,0x3
    0x27a2542: mov    rdi,rbx
    0x27a2545: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a254a: mov    r12d,eax
    0x27a254d: cmp    ebp,0x4
    0x27a2550: jl     27a2575
    0x27a2552: mov    esi,0x4
    0x27a2557: mov    rdi,rbx
    0x27a255a: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27a255f: test   eax,eax
    0x27a2561: je     27a2575
    0x27a2563: mov    esi,0x4
    0x27a2568: mov    rdi,rbx
    0x27a256b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27a2570: mov    r13d,eax
    0x27a2573: jmp    27a2578
    0x27a2575: xor    r13d,r13d
    0x27a2578: call   1efcc60 <GameCore::Diplomacy::Action::Instance::GetVariantManager()@plt>
    0x27a257d: mov    rbp,rsp
    0x27a2580: mov    rdi,rbp
    0x27a2583: mov    rsi,rax
    0x27a2586: call   1f2be10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantManager*)@plt>
    0x27a258b: xor    ecx,ecx
    0x27a258d: test   r13b,r13b
    0x27a2590: cmovne rcx,rbp
    0x27a2594: mov    rdi,r14
    0x27a2597: mov    esi,r15d
    0x27a259a: mov    edx,r12d
    0x27a259d: call   1ef4570 <GameCore::Cache::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, Data::TypedVariantMap*)@plt>
    0x27a25a2: movzx  esi,al
    0x27a25a5: mov    rdi,rbx
    0x27a25a8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a25ad: test   r13b,r13b
    0x27a25b0: je     27a25ce
    0x27a25b2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27a25b7: mov    rbp,QWORD PTR [rax]
    0x27a25ba: mov    rdx,rsp
    0x27a25bd: mov    ecx,0x1
    0x27a25c2: mov    rdi,rax
    0x27a25c5: mov    rsi,rbx
    0x27a25c8: call   QWORD PTR [rbp+0xb0]
    0x27a25ce: movzx  ebx,r13b
    0x27a25d2: add    ebx,0x1
    0x27a25d5: mov    rdi,rsp
    0x27a25d8: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a25dd: mov    eax,ebx
    0x27a25df: add    rsp,0x58
    0x27a25e3: pop    rbx
    0x27a25e4: pop    r12
    0x27a25e6: pop    r13
    0x27a25e8: pop    r14
    0x27a25ea: pop    r15
    0x27a25ec: pop    rbp
    0x27a25ed: ret
    0x27a25ee: mov    rbx,rax
    0x27a25f1: mov    rdi,rsp
    0x27a25f4: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a25f9: mov    rdi,rbx
    0x27a25fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a2500);
}

// XP2 pending 0x27a2610
int32_t IPlayerDiplomacy::lComputeCityWarmongerPoints(lua_State * L) {
    /* XP2 assembly
    0x27a2610: push   rbp
    0x27a2611: push   r15
    0x27a2613: push   r14
    0x27a2615: push   r13
    0x27a2617: push   r12
    0x27a2619: push   rbx
    0x27a261a: sub    rsp,0x18
    0x27a261e: mov    rbx,rdi
    0x27a2621: mov    esi,0x1
    0x27a2626: mov    edx,0x1
    0x27a262b: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2630: mov    r14,rax
    0x27a2633: mov    esi,0x2
    0x27a2638: xor    edx,edx
    0x27a263a: mov    rdi,rbx
    0x27a263d: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2642: mov    r15,rax
    0x27a2645: mov    esi,0x3
    0x27a264a: mov    rdi,rbx
    0x27a264d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2652: mov    r13d,eax
    0x27a2655: mov    esi,0x4
    0x27a265a: mov    rdi,rbx
    0x27a265d: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27a2662: mov    r12d,eax
    0x27a2665: lea    rbp,[rsp+0x8]
    0x27a266a: mov    rdi,rbp
    0x27a266d: mov    rsi,r15
    0x27a2670: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27a2675: lea    r15,[rsp+0x10]
    0x27a267a: mov    rdi,r15
    0x27a267d: mov    rsi,rbp
    0x27a2680: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27a2685: movzx  ecx,r12b
    0x27a2689: mov    rdi,r14
    0x27a268c: mov    rsi,r15
    0x27a268f: mov    edx,r13d
    0x27a2692: call   1ef7d90 <GameCore::Cache::Player::Diplomacy::ComputeCityWarmongerPoints(GameCore::Player::ComponentID, GameCore::PlayerTypes, bool)@plt>
    0x27a2697: mov    rdi,rbx
    0x27a269a: mov    esi,eax
    0x27a269c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a26a1: mov    eax,0x1
    0x27a26a6: add    rsp,0x18
    0x27a26aa: pop    rbx
    0x27a26ab: pop    r12
    0x27a26ad: pop    r13
    0x27a26af: pop    r14
    0x27a26b1: pop    r15
    0x27a26b3: pop    rbp
    0x27a26b4: ret
    */
    xp2::unimplemented(0x27a2610);
}

// XP2 pending 0x27a26c0
int32_t IPlayerDiplomacy::lComputeDOWWarmongerPoints(lua_State * L) {
    /* XP2 assembly
    0x27a26c0: push   rbp
    0x27a26c1: push   r14
    0x27a26c3: push   rbx
    0x27a26c4: mov    rbx,rdi
    0x27a26c7: mov    esi,0x1
    0x27a26cc: mov    edx,0x1
    0x27a26d1: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a26d6: mov    r14,rax
    0x27a26d9: mov    esi,0x2
    0x27a26de: mov    rdi,rbx
    0x27a26e1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a26e6: mov    ebp,eax
    0x27a26e8: mov    esi,0x3
    0x27a26ed: mov    rdi,rbx
    0x27a26f0: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a26f5: mov    rdi,r14
    0x27a26f8: mov    esi,ebp
    0x27a26fa: mov    edx,eax
    0x27a26fc: call   1f358f0 <GameCore::Cache::Player::Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes, GameCore::WarTypes)@plt>
    0x27a2701: mov    rdi,rbx
    0x27a2704: mov    esi,eax
    0x27a2706: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a270b: mov    eax,0x1
    0x27a2710: pop    rbx
    0x27a2711: pop    r14
    0x27a2713: pop    rbp
    0x27a2714: ret
    */
    xp2::unimplemented(0x27a26c0);
}

// XP2 pending 0x27a2720
int32_t IPlayerDiplomacy::lGetNthCapturedSpy(lua_State * L) {
    /* XP2 assembly
    0x27a2720: push   rbp
    0x27a2721: push   r14
    0x27a2723: push   rbx
    0x27a2724: mov    rbx,rdi
    0x27a2727: mov    r14d,0x1
    0x27a272d: mov    esi,0x1
    0x27a2732: mov    edx,0x1
    0x27a2737: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a273c: mov    rbp,rax
    0x27a273f: mov    esi,0x2
    0x27a2744: mov    rdi,rbx
    0x27a2747: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a274c: mov    esi,0x3
    0x27a2751: mov    rdi,rbx
    0x27a2754: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2759: mov    rdi,rbp
    0x27a275c: mov    esi,eax
    0x27a275e: call   1e4b260 <GameCore::Cache::Player::Diplomacy::GetNthCapturedSpy(int)@plt>
    0x27a2763: mov    rbp,rax
    0x27a2766: test   rbp,rbp
    0x27a2769: je     27a2817
    0x27a276f: mov    esi,0x1
    0x27a2774: xor    edx,edx
    0x27a2776: mov    rdi,rbx
    0x27a2779: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a277e: mov    esi,DWORD PTR [rbp+0x0]
    0x27a2781: mov    rdi,rbx
    0x27a2784: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2789: lea    rdx,[rip+0x76e796]        # 2f10f26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3b6>
    0x27a2790: mov    esi,0xfffffffe
    0x27a2795: mov    rdi,rbx
    0x27a2798: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a279d: mov    edi,DWORD PTR [rbp+0x0]
    0x27a27a0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a27a5: mov    rdi,rax
    0x27a27a8: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x27a27ad: mov    esi,DWORD PTR [rbp+0x8]
    0x27a27b0: mov    rdi,rax
    0x27a27b3: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x27a27b8: mov    rdi,rbx
    0x27a27bb: mov    rsi,rax
    0x27a27be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a27c3: lea    rdx,[rip+0x7c36e5]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27a27ca: mov    esi,0xfffffffe
    0x27a27cf: mov    rdi,rbx
    0x27a27d2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a27d7: mov    esi,DWORD PTR [rbp+0xc]
    0x27a27da: mov    rdi,rbx
    0x27a27dd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a27e2: lea    rdx,[rip+0x771d32]        # 2f1451b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x5b>
    0x27a27e9: mov    esi,0xfffffffe
    0x27a27ee: mov    rdi,rbx
    0x27a27f1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a27f6: mov    esi,DWORD PTR [rbp+0x8]
    0x27a27f9: mov    rdi,rbx
    0x27a27fc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2801: lea    rdx,[rip+0x76e72b]        # 2f10f33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3c3>
    0x27a2808: mov    esi,0xfffffffe
    0x27a280d: mov    rdi,rbx
    0x27a2810: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2815: jmp    27a281a
    0x27a2817: xor    r14d,r14d
    0x27a281a: mov    eax,r14d
    0x27a281d: pop    rbx
    0x27a281e: pop    r14
    0x27a2820: pop    rbp
    0x27a2821: ret
    */
    xp2::unimplemented(0x27a2720);
}

// XP2 pending 0x27a2830
int32_t IPlayerDiplomacy::lGetNthOffMapSpy(lua_State * L) {
    /* XP2 assembly
    0x27a2830: push   rbp
    0x27a2831: push   r14
    0x27a2833: push   rbx
    0x27a2834: mov    rbx,rdi
    0x27a2837: mov    esi,0x1
    0x27a283c: mov    edx,0x1
    0x27a2841: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2846: mov    r14,rax
    0x27a2849: mov    esi,0x2
    0x27a284e: mov    rdi,rbx
    0x27a2851: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2856: mov    ebp,eax
    0x27a2858: mov    esi,0x3
    0x27a285d: mov    rdi,rbx
    0x27a2860: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2865: mov    rdi,r14
    0x27a2868: mov    esi,eax
    0x27a286a: call   1e90960 <GameCore::Cache::Player::Diplomacy::GetNthOffMapSpy(int)@plt>
    0x27a286f: mov    r14,rax
    0x27a2872: mov    esi,0x1
    0x27a2877: xor    edx,edx
    0x27a2879: mov    rdi,rbx
    0x27a287c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a2881: mov    edi,ebp
    0x27a2883: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a2888: mov    rdi,rax
    0x27a288b: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x27a2890: mov    esi,DWORD PTR [r14+0x4]
    0x27a2894: mov    rdi,rax
    0x27a2897: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x27a289c: mov    rdi,rbx
    0x27a289f: mov    rsi,rax
    0x27a28a2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a28a7: lea    rdx,[rip+0x7c3601]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27a28ae: mov    esi,0xfffffffe
    0x27a28b3: mov    rdi,rbx
    0x27a28b6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a28bb: mov    esi,DWORD PTR [r14+0x8]
    0x27a28bf: mov    rdi,rbx
    0x27a28c2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a28c7: lea    rdx,[rip+0x771c4d]        # 2f1451b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x5b>
    0x27a28ce: mov    esi,0xfffffffe
    0x27a28d3: mov    rdi,rbx
    0x27a28d6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a28db: mov    esi,DWORD PTR [r14+0x4]
    0x27a28df: mov    rdi,rbx
    0x27a28e2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a28e7: lea    rdx,[rip+0x76e645]        # 2f10f33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3c3>
    0x27a28ee: mov    esi,0xfffffffe
    0x27a28f3: mov    rdi,rbx
    0x27a28f6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a28fb: mov    esi,DWORD PTR [r14+0x10]
    0x27a28ff: mov    rdi,rbx
    0x27a2902: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2907: lea    rdx,[rip+0x76e62f]        # 2f10f3d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3cd>
    0x27a290e: mov    esi,0xfffffffe
    0x27a2913: mov    rdi,rbx
    0x27a2916: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a291b: mov    esi,DWORD PTR [r14+0x18]
    0x27a291f: mov    rdi,rbx
    0x27a2922: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2927: lea    rdx,[rip+0x76e61a]        # 2f10f48 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3d8>
    0x27a292e: mov    esi,0xfffffffe
    0x27a2933: mov    rdi,rbx
    0x27a2936: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a293b: mov    esi,DWORD PTR [r14+0x1c]
    0x27a293f: mov    rdi,rbx
    0x27a2942: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2947: lea    rdx,[rip+0x76e604]        # 2f10f52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3e2>
    0x27a294e: mov    esi,0xfffffffe
    0x27a2953: mov    rdi,rbx
    0x27a2956: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a295b: mov    eax,0x1
    0x27a2960: pop    rbx
    0x27a2961: pop    r14
    0x27a2963: pop    rbp
    0x27a2964: ret
    */
    xp2::unimplemented(0x27a2830);
}

// XP2 pending 0x27a2970
int32_t IPlayerDiplomacy::lGetSourceTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x27a2970: push   r15
    0x27a2972: push   r14
    0x27a2974: push   rbx
    0x27a2975: sub    rsp,0x10
    0x27a2979: mov    rbx,rdi
    0x27a297c: mov    esi,0x1
    0x27a2981: mov    edx,0x1
    0x27a2986: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a298b: mov    r14,rax
    0x27a298e: mov    esi,0x2
    0x27a2993: xor    edx,edx
    0x27a2995: mov    rdi,rbx
    0x27a2998: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a299d: lea    r15,[rsp+0x8]
    0x27a29a2: mov    rdi,r15
    0x27a29a5: mov    rsi,rax
    0x27a29a8: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27a29ad: mov    rdi,r15
    0x27a29b0: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x27a29b5: mov    rdi,r14
    0x27a29b8: mov    rsi,rax
    0x27a29bb: call   1e84290 <GameCore::Cache::Player::Diplomacy::GetSourceTurnsRemaining(GameCore::City::Instance*)@plt>
    0x27a29c0: mov    rdi,rbx
    0x27a29c3: mov    esi,eax
    0x27a29c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a29ca: mov    eax,0x1
    0x27a29cf: add    rsp,0x10
    0x27a29d3: pop    rbx
    0x27a29d4: pop    r14
    0x27a29d6: pop    r15
    0x27a29d8: ret
    */
    xp2::unimplemented(0x27a2970);
}

// XP2 pending 0x27a29e0
int32_t IPlayerDiplomacy::lGetWarmongerLevel(lua_State * L) {
    /* XP2 assembly
    0x27a29e0: push   rbp
    0x27a29e1: push   r14
    0x27a29e3: push   rbx
    0x27a29e4: sub    rsp,0x80
    0x27a29eb: mov    rbx,rdi
    0x27a29ee: mov    esi,0x1
    0x27a29f3: mov    edx,0x1
    0x27a29f8: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a29fd: mov    esi,0x2
    0x27a2a02: mov    rdi,rbx
    0x27a2a05: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2a0a: mov    ebp,eax
    0x27a2a0c: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x27a2a11: mov    r14,rsp
    0x27a2a14: mov    rdi,r14
    0x27a2a17: mov    rsi,rax
    0x27a2a1a: mov    edx,ebp
    0x27a2a1c: call   1e3c1f0 <GameCore::Rules::Players::Instance::GetWarmongerLevel(int)@plt>
    0x27a2a21: mov    rdi,r14
    0x27a2a24: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27a2a29: mov    rdi,rbx
    0x27a2a2c: mov    rsi,rax
    0x27a2a2f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a2a34: mov    rdi,rsp
    0x27a2a37: call   1e2f960 <Localization::String::~String()@plt>
    0x27a2a3c: mov    eax,0x1
    0x27a2a41: add    rsp,0x80
    0x27a2a48: pop    rbx
    0x27a2a49: pop    r14
    0x27a2a4b: pop    rbp
    0x27a2a4c: ret
    0x27a2a4d: mov    rbx,rax
    0x27a2a50: mov    rdi,rsp
    0x27a2a53: call   1e2f960 <Localization::String::~String()@plt>
    0x27a2a58: mov    rdi,rbx
    0x27a2a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a29e0);
}

// XP2 pending 0x27a2a60
int32_t IPlayerDiplomacy::lGetDiplomaticActionCost(lua_State * L) {
    /* XP2 assembly
    0x27a2a60: push   rbp
    0x27a2a61: push   rbx
    0x27a2a62: push   rax
    0x27a2a63: mov    rbx,rdi
    0x27a2a66: mov    esi,0x1
    0x27a2a6b: mov    edx,0x1
    0x27a2a70: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2a75: mov    esi,0x2
    0x27a2a7a: mov    rdi,rbx
    0x27a2a7d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a2a82: mov    ebp,eax
    0x27a2a84: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27a2a89: mov    rdi,rax
    0x27a2a8c: mov    esi,ebp
    0x27a2a8e: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x27a2a93: mov    rdi,rbx
    0x27a2a96: mov    esi,eax
    0x27a2a98: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2a9d: mov    eax,0x1
    0x27a2aa2: add    rsp,0x8
    0x27a2aa6: pop    rbx
    0x27a2aa7: pop    rbp
    0x27a2aa8: ret
    */
    xp2::unimplemented(0x27a2a60);
}

// XP2 pending 0x27a2ab0
int32_t IPlayerDiplomacy::lGetRecentMissions(lua_State * L) {
    /* XP2 assembly
    0x27a2ab0: push   rbp
    0x27a2ab1: push   r15
    0x27a2ab3: push   r14
    0x27a2ab5: push   r13
    0x27a2ab7: push   r12
    0x27a2ab9: push   rbx
    0x27a2aba: push   rax
    0x27a2abb: mov    r13,rdi
    0x27a2abe: mov    esi,0x1
    0x27a2ac3: mov    edx,0x1
    0x27a2ac8: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2acd: mov    r14,rax
    0x27a2ad0: mov    esi,0x2
    0x27a2ad5: mov    rdi,r13
    0x27a2ad8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2add: mov    r15d,eax
    0x27a2ae0: mov    esi,0x3
    0x27a2ae5: mov    rdi,r13
    0x27a2ae8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2aed: mov    r12d,eax
    0x27a2af0: mov    esi,0x4
    0x27a2af5: mov    rdi,r13
    0x27a2af8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2afd: mov    ebx,eax
    0x27a2aff: mov    rdi,r14
    0x27a2b02: call   1efdd10 <GameCore::Cache::Player::Diplomacy::GetCountSpyMissions() const@plt>
    0x27a2b07: mov    ebp,eax
    0x27a2b09: xor    eax,eax
    0x27a2b0b: sub    ebp,ebx
    0x27a2b0d: jle    27a2b67
    0x27a2b0f: cmp    r12d,ebp
    0x27a2b12: cmovg  r12d,ebp
    0x27a2b16: xor    ebx,ebx
    0x27a2b18: xor    edx,edx
    0x27a2b1a: mov    rdi,r13
    0x27a2b1d: mov    esi,r12d
    0x27a2b20: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a2b25: test   r12d,r12d
    0x27a2b28: jle    27a2b62
    0x27a2b2a: add    ebp,0xffffffff
    0x27a2b2d: nop    DWORD PTR [rax]
    0x27a2b30: add    ebx,0x1
    0x27a2b33: mov    rdi,r14
    0x27a2b36: mov    esi,ebp
    0x27a2b38: call   1e97b50 <GameCore::Cache::Player::Diplomacy::GetNthSpyMission(int) const@plt>
    0x27a2b3d: mov    rdi,r13
    0x27a2b40: mov    esi,r15d
    0x27a2b43: mov    rdx,rax
    0x27a2b46: call   1e01740 <GameCore::Cache::Lua::IPlayerDiplomacy::PushMissionToLua(lua_State*, GameCore::PlayerTypes, GameCore::Player::MissionHistoryRecord const*)@plt>
    0x27a2b4b: mov    esi,0xfffffffe
    0x27a2b50: mov    rdi,r13
    0x27a2b53: mov    edx,ebx
    0x27a2b55: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a2b5a: add    ebp,0xffffffff
    0x27a2b5d: cmp    ebx,r12d
    0x27a2b60: jl     27a2b30
    0x27a2b62: mov    eax,0x1
    0x27a2b67: add    rsp,0x8
    0x27a2b6b: pop    rbx
    0x27a2b6c: pop    r12
    0x27a2b6e: pop    r13
    0x27a2b70: pop    r14
    0x27a2b72: pop    r15
    0x27a2b74: pop    rbp
    0x27a2b75: ret
    */
    xp2::unimplemented(0x27a2ab0);
}

// XP2 pending 0x27a2b80
int32_t IPlayerDiplomacy::lGetMission(lua_State * L) {
    /* XP2 assembly
    0x27a2b80: push   rbp
    0x27a2b81: push   r15
    0x27a2b83: push   r14
    0x27a2b85: push   rbx
    0x27a2b86: push   rax
    0x27a2b87: mov    rbx,rdi
    0x27a2b8a: mov    r14d,0x1
    0x27a2b90: mov    esi,0x1
    0x27a2b95: mov    edx,0x1
    0x27a2b9a: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2b9f: mov    rbp,rax
    0x27a2ba2: mov    esi,0x2
    0x27a2ba7: mov    rdi,rbx
    0x27a2baa: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2baf: mov    r15d,eax
    0x27a2bb2: mov    esi,0x3
    0x27a2bb7: mov    rdi,rbx
    0x27a2bba: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2bbf: mov    rdi,rbp
    0x27a2bc2: mov    esi,eax
    0x27a2bc4: call   1e97b50 <GameCore::Cache::Player::Diplomacy::GetNthSpyMission(int) const@plt>
    0x27a2bc9: test   rax,rax
    0x27a2bcc: je     27a2bde
    0x27a2bce: mov    rdi,rbx
    0x27a2bd1: mov    esi,r15d
    0x27a2bd4: mov    rdx,rax
    0x27a2bd7: call   1e01740 <GameCore::Cache::Lua::IPlayerDiplomacy::PushMissionToLua(lua_State*, GameCore::PlayerTypes, GameCore::Player::MissionHistoryRecord const*)@plt>
    0x27a2bdc: jmp    27a2be1
    0x27a2bde: xor    r14d,r14d
    0x27a2be1: mov    eax,r14d
    0x27a2be4: add    rsp,0x8
    0x27a2be8: pop    rbx
    0x27a2be9: pop    r14
    0x27a2beb: pop    r15
    0x27a2bed: pop    rbp
    0x27a2bee: ret
    */
    xp2::unimplemented(0x27a2b80);
}

// XP2 pending 0x27a2bf0
int32_t IPlayerDiplomacy::lIsPromiseMade(lua_State * L) {
    /* XP2 assembly
    0x27a2bf0: push   rbp
    0x27a2bf1: push   r14
    0x27a2bf3: push   rbx
    0x27a2bf4: mov    rbx,rdi
    0x27a2bf7: mov    esi,0x1
    0x27a2bfc: mov    edx,0x1
    0x27a2c01: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2c06: mov    r14,rax
    0x27a2c09: mov    esi,0x2
    0x27a2c0e: mov    rdi,rbx
    0x27a2c11: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2c16: mov    ebp,eax
    0x27a2c18: mov    esi,0x3
    0x27a2c1d: mov    rdi,rbx
    0x27a2c20: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a2c25: mov    rdi,r14
    0x27a2c28: mov    esi,ebp
    0x27a2c2a: mov    edx,eax
    0x27a2c2c: call   1f07190 <GameCore::Cache::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes)@plt>
    0x27a2c31: movzx  esi,al
    0x27a2c34: mov    rdi,rbx
    0x27a2c37: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a2c3c: mov    eax,0x1
    0x27a2c41: pop    rbx
    0x27a2c42: pop    r14
    0x27a2c44: pop    rbp
    0x27a2c45: ret
    */
    xp2::unimplemented(0x27a2bf0);
}

// XP2 pending 0x27a2c50
void IPlayerDiplomacy::PushMissionToLua(lua_State * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord) {
    /* XP2 assembly
    0x27a2c50: push   rbp
    0x27a2c51: push   r14
    0x27a2c53: push   rbx
    0x27a2c54: sub    rsp,0x10
    0x27a2c58: mov    r14,rdx
    0x27a2c5b: mov    ebp,esi
    0x27a2c5d: mov    rbx,rdi
    0x27a2c60: xor    esi,esi
    0x27a2c62: mov    edx,0x8
    0x27a2c67: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a2c6c: mov    edi,ebp
    0x27a2c6e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a2c73: mov    rdi,rax
    0x27a2c76: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x27a2c7b: mov    esi,DWORD PTR [r14]
    0x27a2c7e: mov    rdi,rax
    0x27a2c81: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x27a2c86: mov    rdi,rbx
    0x27a2c89: mov    rsi,rax
    0x27a2c8c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a2c91: lea    rdx,[rip+0x7c3217]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27a2c98: mov    esi,0xfffffffe
    0x27a2c9d: mov    rdi,rbx
    0x27a2ca0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2ca5: mov    esi,DWORD PTR [r14+0x4]
    0x27a2ca9: mov    rdi,rbx
    0x27a2cac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2cb1: lea    rdx,[rip+0x7f39c2]        # 2f9667a <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0xda>
    0x27a2cb8: mov    esi,0xfffffffe
    0x27a2cbd: mov    rdi,rbx
    0x27a2cc0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2cc5: mov    edx,DWORD PTR [r14+0x8]
    0x27a2cc9: mov    esi,DWORD PTR [r14+0xc]
    0x27a2ccd: lea    rbp,[rsp+0x8]
    0x27a2cd2: mov    ecx,0x2
    0x27a2cd7: mov    rdi,rbp
    0x27a2cda: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x27a2cdf: mov    rdi,rbp
    0x27a2ce2: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x27a2ce7: test   rax,rax
    0x27a2cea: je     27a2cfd
    0x27a2cec: mov    rcx,QWORD PTR [rax]
    0x27a2cef: mov    rdi,rax
    0x27a2cf2: call   QWORD PTR [rcx+0x30]
    0x27a2cf5: mov    rdi,rbx
    0x27a2cf8: mov    rsi,rax
    0x27a2cfb: jmp    27a2d07
    0x27a2cfd: lea    rsi,[rip+0x76e258]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x27a2d04: mov    rdi,rbx
    0x27a2d07: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a2d0c: lea    rdx,[rip+0x7654dc]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x27a2d13: mov    esi,0xfffffffe
    0x27a2d18: mov    rdi,rbx
    0x27a2d1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d20: mov    esi,DWORD PTR [r14+0x14]
    0x27a2d24: mov    rdi,rbx
    0x27a2d27: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d2c: lea    rdx,[rip+0x76e23e]        # 2f10f71 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x401>
    0x27a2d33: mov    esi,0xfffffffe
    0x27a2d38: mov    rdi,rbx
    0x27a2d3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d40: mov    esi,DWORD PTR [r14+0x10]
    0x27a2d44: mov    rdi,rbx
    0x27a2d47: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d4c: lea    rdx,[rip+0x7de2d9]        # 2f8102c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x86c>
    0x27a2d53: mov    esi,0xfffffffe
    0x27a2d58: mov    rdi,rbx
    0x27a2d5b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d60: mov    esi,DWORD PTR [r14+0x18]
    0x27a2d64: mov    rdi,rbx
    0x27a2d67: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d6c: lea    rdx,[rip+0x76e20d]        # 2f10f80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x410>
    0x27a2d73: mov    esi,0xfffffffe
    0x27a2d78: mov    rdi,rbx
    0x27a2d7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d80: mov    esi,DWORD PTR [r14+0x1c]
    0x27a2d84: mov    rdi,rbx
    0x27a2d87: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d8c: lea    rdx,[rip+0x76e1fb]        # 2f10f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x41e>
    0x27a2d93: mov    esi,0xfffffffe
    0x27a2d98: mov    rdi,rbx
    0x27a2d9b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2da0: mov    esi,DWORD PTR [r14+0x20]
    0x27a2da4: mov    rdi,rbx
    0x27a2da7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2dac: lea    rdx,[rip+0x76e1e8]        # 2f10f9b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x42b>
    0x27a2db3: mov    esi,0xfffffffe
    0x27a2db8: mov    rdi,rbx
    0x27a2dbb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2dc0: mov    esi,DWORD PTR [r14+0x24]
    0x27a2dc4: mov    rdi,rbx
    0x27a2dc7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2dcc: lea    rdx,[rip+0x76e1d3]        # 2f10fa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x436>
    0x27a2dd3: mov    esi,0xfffffffe
    0x27a2dd8: mov    rdi,rbx
    0x27a2ddb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2de0: add    rsp,0x10
    0x27a2de4: pop    rbx
    0x27a2de5: pop    r14
    0x27a2de7: pop    rbp
    0x27a2de8: ret
    */
    xp2::unimplemented(0x27a2c50);
}

// Linux XP2 RVA 0x27a2df0
IPlayerDiplomacy::IPlayerDiplomacy() = default;

// XP2 pending 0x27a2e10
int32_t IPlayerDiplomacy::lIsAtWarWithHumans(lua_State * L) {
    /* XP2 assembly
    0x27a2e10: mov    rsi,QWORD PTR [rip+0x136c9d1]        # 3b0f7e8 <GameCore::Cache::Player::Diplomacy::IsAtWarWithHumans() const+0x13411a8>
    0x27a2e17: xor    edx,edx
    0x27a2e19: jmp    1f05500 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x27a2e10);
}

// XP2 pending 0x27a2e20
int32_t IPlayerDiplomacy::lIsAtWarWith(lua_State * L) {
    /* XP2 assembly
    0x27a2e20: mov    rsi,QWORD PTR [rip+0x136fb99]        # 3b129c0 <GameCore::Cache::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const+0x13442e0>
    0x27a2e27: xor    edx,edx
    0x27a2e29: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e20);
}

// XP2 pending 0x27a2e30
int32_t IPlayerDiplomacy::lCanDeclareWarOn(lua_State * L) {
    /* XP2 assembly
    0x27a2e30: mov    rsi,QWORD PTR [rip+0x136b721]        # 3b0e558 <GameCore::Cache::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes) const+0x133fe38>
    0x27a2e37: xor    edx,edx
    0x27a2e39: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e30);
}

// XP2 pending 0x27a2e40
int32_t IPlayerDiplomacy::lCanLiberateCityTo(lua_State * L) {
    /* XP2 assembly
    0x27a2e40: mov    rsi,QWORD PTR [rip+0x1370b19]        # 3b13960 <GameCore::Cache::Player::Diplomacy::CanLiberateCityTo(GameCore::PlayerTypes) const+0x1345200>
    0x27a2e47: xor    edx,edx
    0x27a2e49: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e40);
}

// XP2 pending 0x27a2e50
int32_t IPlayerDiplomacy::lCanMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x27a2e50: mov    rsi,QWORD PTR [rip+0x1365771]        # 3b085c8 <GameCore::Cache::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes) const+0x1339e28>
    0x27a2e57: xor    edx,edx
    0x27a2e59: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e50);
}

// XP2 pending 0x27a2e60
int32_t IPlayerDiplomacy::lGetAtWarChangeTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2e60: mov    rsi,QWORD PTR [rip+0x1363cc1]        # 3b06b28 <GameCore::Cache::Player::Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes) const+0x1338188>
    0x27a2e67: xor    edx,edx
    0x27a2e69: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e60);
}

// XP2 pending 0x27a2e70
int32_t IPlayerDiplomacy::lGetDenounceTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2e70: mov    rsi,QWORD PTR [rip+0x13673e9]        # 3b0a260 <GameCore::Cache::Player::Diplomacy::GetDenounceTurn(GameCore::PlayerTypes) const+0x133b880>
    0x27a2e77: xor    edx,edx
    0x27a2e79: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e70);
}

// XP2 pending 0x27a2e80
int32_t IPlayerDiplomacy::lGetDeclaredFriendshipTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2e80: mov    rsi,QWORD PTR [rip+0x1371da9]        # 3b14c30 <GameCore::Cache::Player::Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes) const+0x1346220>
    0x27a2e87: xor    edx,edx
    0x27a2e89: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e80);
}

// XP2 pending 0x27a2e90
int32_t IPlayerDiplomacy::lHasMet(lua_State * L) {
    /* XP2 assembly
    0x27a2e90: mov    rsi,QWORD PTR [rip+0x1374221]        # 3b170b8 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const+0x1348678>
    0x27a2e97: xor    edx,edx
    0x27a2e99: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2e90);
}

// XP2 pending 0x27a2ea0
int32_t IPlayerDiplomacy::lGetMetTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2ea0: mov    rsi,QWORD PTR [rip+0x1379c11]        # 3b1cab8 <GameCore::Cache::Player::Diplomacy::GetMetTurn(GameCore::PlayerTypes) const+0x134e038>
    0x27a2ea7: xor    edx,edx
    0x27a2ea9: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2ea0);
}

// XP2 pending 0x27a2eb0
int32_t IPlayerDiplomacy::lGetNumPlayersMet(lua_State * L) {
    /* XP2 assembly
    0x27a2eb0: mov    rsi,QWORD PTR [rip+0x1366f21]        # 3b09dd8 <GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const+0x133b318>
    0x27a2eb7: xor    edx,edx
    0x27a2eb9: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x27a2eb0);
}

// XP2 pending 0x27a2ec0
int32_t IPlayerDiplomacy::lGetVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x27a2ec0: mov    rsi,QWORD PTR [rip+0x137ecb1]        # 3b21b78 <GameCore::Cache::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const+0x1352e08>
    0x27a2ec7: xor    edx,edx
    0x27a2ec9: jmp    1e27530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State*, GameCore::DiplomaticVisibilityTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2ec0);
}

// XP2 pending 0x27a2ed0
int32_t IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    /* XP2 assembly
    0x27a2ed0: mov    rsi,QWORD PTR [rip+0x1370581]        # 3b13458 <GameCore::Cache::Player::Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources)+0x13446a8>
    0x27a2ed7: xor    edx,edx
    0x27a2ed9: jmp    1e549f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources))@plt>
    */
    xp2::unimplemented(0x27a2ed0);
}

// XP2 pending 0x27a2ee0
int32_t IPlayerDiplomacy::lHasDelegationAt(lua_State * L) {
    /* XP2 assembly
    0x27a2ee0: mov    rsi,QWORD PTR [rip+0x137b031]        # 3b1df18 <GameCore::Cache::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const+0x134f6a8>
    0x27a2ee7: xor    edx,edx
    0x27a2ee9: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2ee0);
}

// XP2 pending 0x27a2ef0
int32_t IPlayerDiplomacy::lHasEmbassyAt(lua_State * L) {
    /* XP2 assembly
    0x27a2ef0: mov    rsi,QWORD PTR [rip+0x136e721]        # 3b11618 <GameCore::Cache::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const+0x1342d78>
    0x27a2ef7: xor    edx,edx
    0x27a2ef9: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2ef0);
}

// XP2 pending 0x27a2f00
int32_t IPlayerDiplomacy::lHasDefensivePact(lua_State * L) {
    /* XP2 assembly
    0x27a2f00: mov    rsi,QWORD PTR [rip+0x1367e39]        # 3b0ad40 <GameCore::Cache::Player::Diplomacy::HasDefensivePact(GameCore::PlayerTypes) const+0x133c470>
    0x27a2f07: xor    edx,edx
    0x27a2f09: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2f00);
}

// XP2 pending 0x27a2f10
int32_t IPlayerDiplomacy::lIsFightingJointWarAgainst(lua_State * L) {
    /* XP2 assembly
    0x27a2f10: mov    rsi,QWORD PTR [rip+0x1369d49]        # 3b0cc60 <GameCore::Cache::Player::Diplomacy::IsFightingJointWarAgainst(GameCore::PlayerTypes, GameCore::PlayerTypes) const+0x133e360>
    0x27a2f17: xor    edx,edx
    0x27a2f19: jmp    1e913d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2f10);
}

// XP2 pending 0x27a2f20
int32_t IPlayerDiplomacy::lIsFightingAnyJointWarWith(lua_State * L) {
    /* XP2 assembly
    0x27a2f20: mov    rsi,QWORD PTR [rip+0x1366999]        # 3b098c0 <GameCore::Cache::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes) const+0x133af80>
    0x27a2f27: xor    edx,edx
    0x27a2f29: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2f20);
}

// XP2 pending 0x27a2f30
int32_t IPlayerDiplomacy::lHasOpenBordersFrom(lua_State * L) {
    /* XP2 assembly
    0x27a2f30: mov    rsi,QWORD PTR [rip+0x13698e1]        # 3b0c818 <GameCore::Cache::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const+0x133dea8>
    0x27a2f37: xor    edx,edx
    0x27a2f39: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a2f30);
}

// XP2 pending 0x27a2f40
int32_t IPlayerDiplomacy::lGetNextEscapingSpyID(lua_State * L) {
    /* XP2 assembly
    0x27a2f40: mov    rsi,QWORD PTR [rip+0x1373ed1]        # 3b16e18 <GameCore::Cache::Player::Diplomacy::GetNextEscapingSpyID()+0x1348038>
    0x27a2f47: xor    edx,edx
    0x27a2f49: jmp    1f6a260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Player::Diplomacy::*)())@plt>
    */
    xp2::unimplemented(0x27a2f40);
}

// XP2 pending 0x27a2f50
int32_t IPlayerDiplomacy::lGetNextPursuedSpyID(lua_State * L) {
    /* XP2 assembly
    0x27a2f50: mov    rsi,QWORD PTR [rip+0x137c061]        # 3b1efb8 <GameCore::Cache::Player::Diplomacy::GetNextPursuedSpyID()+0x13501a8>
    0x27a2f57: xor    edx,edx
    0x27a2f59: jmp    1f6a260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Player::Diplomacy::*)())@plt>
    */
    xp2::unimplemented(0x27a2f50);
}

// XP2 pending 0x27a2f60
int32_t IPlayerDiplomacy::lGetResearchAgreementTech(lua_State * L) {
    /* XP2 assembly
    0x27a2f60: mov    rsi,QWORD PTR [rip+0x1370781]        # 3b136e8 <GameCore::Cache::Player::Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes)+0x1344728>
    0x27a2f67: xor    edx,edx
    0x27a2f69: jmp    1eec470 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<GameCore::TechTypes, GameCore::PlayerTypes>(lua_State*, GameCore::TechTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x27a2f60);
}

// XP2 pending 0x27a2f70
int32_t IPlayerDiplomacy::lComputeResearchAgreementTurns(lua_State * L) {
    /* XP2 assembly
    0x27a2f70: mov    rsi,QWORD PTR [rip+0x137ac71]        # 3b1dbe8 <GameCore::Cache::Player::Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes, GameCore::TechTypes)+0x134ebf8>
    0x27a2f77: xor    edx,edx
    0x27a2f79: jmp    1e65f90 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::TechTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::TechTypes))@plt>
    */
    xp2::unimplemented(0x27a2f70);
}

// XP2 pending 0x27a2f80
int32_t IPlayerDiplomacy::lGetNumSpiesCaptured(lua_State * L) {
    /* XP2 assembly
    0x27a2f80: mov    rsi,QWORD PTR [rip+0x137dff1]        # 3b20f78 <GameCore::Cache::Player::Diplomacy::GetNumSpiesCaptured() const+0x1352138>
    0x27a2f87: xor    edx,edx
    0x27a2f89: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x27a2f80);
}

// XP2 pending 0x27a2f90
int32_t IPlayerDiplomacy::lGetNumSpiesOffMap(lua_State * L) {
    /* XP2 assembly
    0x27a2f90: mov    rsi,QWORD PTR [rip+0x1366e89]        # 3b09e20 <GameCore::Cache::Player::Diplomacy::GetNumSpiesOffMap() const+0x133af80>
    0x27a2f97: xor    edx,edx
    0x27a2f99: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x27a2f90);
}

// XP2 pending 0x27a2fa0
int32_t IPlayerDiplomacy::lGetSpyCapacity(lua_State * L) {
    /* XP2 assembly
    0x27a2fa0: mov    rsi,QWORD PTR [rip+0x136fa39]        # 3b129e0 <GameCore::Cache::Player::Diplomacy::GetSpyCapacity() const+0x1343ab0>
    0x27a2fa7: xor    edx,edx
    0x27a2fa9: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x27a2fa0);
}

// Linux XP2 RVA 0x279e940
const char* IPlayerDiplomacy::GetTypeName() { return "CacheTeamDiplomacy"; }

// Linux XP2 RVA 0x27a1ca0
void IPlayerDiplomacy::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
