#include "GameCore/Cache/Lua/ICity.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2770fd0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICity>();
}

// Linux XP2 RVA 0x2771050
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrictID", lGetDistrictID);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetOriginalOwner", lGetOriginalOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetOwnerBeforeOccupation", lGetOwnerBeforeOccupation);
    GameCore::Lua::detail::setMethod(L, t, "GetPopulation", lGetPopulation);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetProperties", lGetProperties);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildings", lGetBuildings);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildQueue", lGetBuildQueue);
    GameCore::Lua::detail::setMethod(L, t, "GetCitizens", lGetCitizens);
    GameCore::Lua::detail::setMethod(L, t, "GetDistricts", lGetDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetGold", lGetGold);
    GameCore::Lua::detail::setMethod(L, t, "GetGrowth", lGetGrowth);
    GameCore::Lua::detail::setMethod(L, t, "GetCulture", lGetCulture);
    GameCore::Lua::detail::setMethod(L, t, "GetReligion", lGetReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetTrade", lGetTrade);
    GameCore::Lua::detail::setMethod(L, t, "GetCityAI", lGetCityAI);
    GameCore::Lua::detail::setMethod(L, t, "IsCapital", lIsCapital);
    GameCore::Lua::detail::setMethod(L, t, "IsOriginalCapital", lIsOriginalCapital);
    GameCore::Lua::detail::setMethod(L, t, "IsOccupied", lIsOccupied);
    GameCore::Lua::detail::setMethod(L, t, "CanRaze", lCanRaze);
    GameCore::Lua::detail::setMethod(L, t, "GetLastTransferType", lGetLastTransferType);
    GameCore::Lua::detail::setMethod(L, t, "GetJustConqueredFrom", lGetJustConqueredFrom);
    GameCore::Lua::detail::setMethod(L, t, "GetYield", lGetYield);
    GameCore::Lua::detail::setMethod(L, t, "GetYieldToolTip", lGetYieldToolTip);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingYield", lGetBuildingYield);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingPotentialYield", lGetBuildingPotentialYield);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenityAdvice", lGetAmenityAdvice);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingAdvice", lGetHousingAdvice);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
}

// XP2 pending 0x2771670
int32_t ICity::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2771670: push   r14
    0x2771672: push   rbx
    0x2771673: push   rax
    0x2771674: mov    rbx,rdi
    0x2771677: mov    esi,0x1
    0x277167c: mov    edx,0x1
    0x2771681: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771686: mov    r14,rsp
    0x2771689: mov    rdi,r14
    0x277168c: mov    rsi,rax
    0x277168f: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x2771694: mov    rdi,rbx
    0x2771697: mov    rsi,r14
    0x277169a: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x277169f: mov    eax,0x1
    0x27716a4: add    rsp,0x8
    0x27716a8: pop    rbx
    0x27716a9: pop    r14
    0x27716ab: ret
    */
    xp2::unimplemented(0x2771670);
}

// XP2 pending 0x27716b0
int32_t ICity::lGetName(lua_State * L) {
    /* XP2 assembly
    0x27716b0: push   rbx
    0x27716b1: mov    rbx,rdi
    0x27716b4: mov    esi,0x1
    0x27716b9: mov    edx,0x1
    0x27716be: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27716c3: mov    rdi,rax
    0x27716c6: call   1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    0x27716cb: mov    rdi,rbx
    0x27716ce: mov    rsi,rax
    0x27716d1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27716d6: mov    eax,0x1
    0x27716db: pop    rbx
    0x27716dc: ret
    */
    xp2::unimplemented(0x27716b0);
}

// XP2 pending 0x27716e0
int32_t ICity::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x27716e0: push   r15
    0x27716e2: push   r14
    0x27716e4: push   r12
    0x27716e6: push   rbx
    0x27716e7: push   rax
    0x27716e8: mov    r12,rdi
    0x27716eb: mov    esi,0x1
    0x27716f0: mov    edx,0x1
    0x27716f5: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27716fa: mov    rdi,rax
    0x27716fd: call   1f7b3b0 <GameCore::Cache::City::Instance::GetProperties() const@plt>
    0x2771702: mov    r14,rax
    0x2771705: mov    esi,0x2
    0x277170a: mov    rdi,r12
    0x277170d: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2771712: mov    esi,0x2
    0x2771717: mov    rdi,r12
    0x277171a: test   eax,eax
    0x277171c: je     2771754
    0x277171e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2771723: mov    esi,eax
    0x2771725: mov    rax,QWORD PTR [r14]
    0x2771728: mov    rdi,r14
    0x277172b: call   QWORD PTR [rax+0x60]
    0x277172e: mov    rbx,rax
    0x2771731: test   rbx,rbx
    0x2771734: je     277178a
    0x2771736: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x277173b: mov    rcx,QWORD PTR [rax]
    0x277173e: mov    rdi,rax
    0x2771741: mov    rsi,r12
    0x2771744: mov    rdx,rbx
    0x2771747: call   QWORD PTR [rcx+0xa0]
    0x277174d: mov    eax,0x1
    0x2771752: jmp    277178c
    0x2771754: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2771759: test   eax,eax
    0x277175b: je     2771798
    0x277175d: mov    esi,0x2
    0x2771762: mov    rdi,r12
    0x2771765: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x277176a: mov    r15,rax
    0x277176d: cmp    BYTE PTR [r15],0x0
    0x2771771: je     277178a
    0x2771773: mov    rax,QWORD PTR [r14]
    0x2771776: mov    rdi,r14
    0x2771779: call   QWORD PTR [rax+0x28]
    0x277177c: mov    rcx,QWORD PTR [rax]
    0x277177f: mov    rdi,rax
    0x2771782: mov    rsi,r15
    0x2771785: call   QWORD PTR [rcx+0x10]
    0x2771788: jmp    2771723
    0x277178a: xor    eax,eax
    0x277178c: add    rsp,0x8
    0x2771790: pop    rbx
    0x2771791: pop    r12
    0x2771793: pop    r14
    0x2771795: pop    r15
    0x2771797: ret
    0x2771798: xor    esi,esi
    0x277179a: jmp    2771725
    */
    xp2::unimplemented(0x27716e0);
}

// XP2 pending 0x27717a0
int32_t ICity::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x27717a0: push   r15
    0x27717a2: push   r14
    0x27717a4: push   rbx
    0x27717a5: mov    r15,rdi
    0x27717a8: mov    esi,0x1
    0x27717ad: mov    edx,0x1
    0x27717b2: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27717b7: mov    rdi,rax
    0x27717ba: call   1f7b3b0 <GameCore::Cache::City::Instance::GetProperties() const@plt>
    0x27717bf: mov    r14,rax
    0x27717c2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27717c7: mov    rbx,QWORD PTR [rax]
    0x27717ca: mov    ecx,0x1
    0x27717cf: mov    rdi,rax
    0x27717d2: mov    rsi,r15
    0x27717d5: mov    rdx,r14
    0x27717d8: call   QWORD PTR [rbx+0xa8]
    0x27717de: mov    eax,0x1
    0x27717e3: pop    rbx
    0x27717e4: pop    r14
    0x27717e6: pop    r15
    0x27717e8: ret
    */
    xp2::unimplemented(0x27717a0);
}

// XP2 pending 0x27717f0
int32_t ICity::lGetBuildings(lua_State * L) {
    /* XP2 assembly
    0x27717f0: push   rbx
    0x27717f1: mov    rbx,rdi
    0x27717f4: mov    esi,0x1
    0x27717f9: mov    edx,0x1
    0x27717fe: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771803: mov    rdi,rax
    0x2771806: call   1fb45f0 <GameCore::Cache::City::Instance::EditBuildings()@plt>
    0x277180b: mov    rdi,rbx
    0x277180e: mov    rsi,rax
    0x2771811: call   1efd6c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::Push(lua_State*, GameCore::Cache::City::Buildings*)@plt>
    0x2771816: mov    eax,0x1
    0x277181b: pop    rbx
    0x277181c: ret
    */
    xp2::unimplemented(0x27717f0);
}

// XP2 pending 0x2771820
int32_t ICity::lGetBuildQueue(lua_State * L) {
    /* XP2 assembly
    0x2771820: push   rbx
    0x2771821: mov    rbx,rdi
    0x2771824: mov    esi,0x1
    0x2771829: mov    edx,0x1
    0x277182e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771833: mov    rdi,rax
    0x2771836: call   1e02a90 <GameCore::Cache::City::Instance::EditBuildQueue()@plt>
    0x277183b: mov    rdi,rbx
    0x277183e: mov    rsi,rax
    0x2771841: call   1f80450 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::Push(lua_State*, GameCore::Cache::City::BuildQueue*)@plt>
    0x2771846: mov    eax,0x1
    0x277184b: pop    rbx
    0x277184c: ret
    */
    xp2::unimplemented(0x2771820);
}

// XP2 pending 0x2771850
int32_t ICity::lGetCitizens(lua_State * L) {
    /* XP2 assembly
    0x2771850: push   rbx
    0x2771851: mov    rbx,rdi
    0x2771854: mov    esi,0x1
    0x2771859: mov    edx,0x1
    0x277185e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771863: mov    rdi,rax
    0x2771866: call   1fa50b0 <GameCore::Cache::City::Instance::EditCitizens()@plt>
    0x277186b: mov    rdi,rbx
    0x277186e: mov    rsi,rax
    0x2771871: call   1e5d880 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::Push(lua_State*, GameCore::Cache::City::Citizens*)@plt>
    0x2771876: mov    eax,0x1
    0x277187b: pop    rbx
    0x277187c: ret
    */
    xp2::unimplemented(0x2771850);
}

// XP2 pending 0x2771880
int32_t ICity::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x2771880: push   rbx
    0x2771881: mov    rbx,rdi
    0x2771884: mov    esi,0x1
    0x2771889: mov    edx,0x1
    0x277188e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771893: mov    rdi,rax
    0x2771896: call   1fa7590 <GameCore::Cache::City::Instance::EditDistricts()@plt>
    0x277189b: mov    rdi,rbx
    0x277189e: mov    rsi,rax
    0x27718a1: call   1e996c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::Push(lua_State*, GameCore::Cache::City::Districts*)@plt>
    0x27718a6: mov    eax,0x1
    0x27718ab: pop    rbx
    0x27718ac: ret
    */
    xp2::unimplemented(0x2771880);
}

// XP2 pending 0x27718b0
int32_t ICity::lGetGold(lua_State * L) {
    /* XP2 assembly
    0x27718b0: push   rbx
    0x27718b1: mov    rbx,rdi
    0x27718b4: mov    esi,0x1
    0x27718b9: mov    edx,0x1
    0x27718be: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27718c3: mov    rdi,rax
    0x27718c6: call   1f47500 <GameCore::Cache::City::Instance::EditGold()@plt>
    0x27718cb: mov    rdi,rbx
    0x27718ce: mov    rsi,rax
    0x27718d1: call   1fa5200 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::Push(lua_State*, GameCore::Cache::City::Gold*)@plt>
    0x27718d6: mov    eax,0x1
    0x27718db: pop    rbx
    0x27718dc: ret
    */
    xp2::unimplemented(0x27718b0);
}

// XP2 pending 0x27718e0
int32_t ICity::lGetGrowth(lua_State * L) {
    /* XP2 assembly
    0x27718e0: push   rbx
    0x27718e1: mov    rbx,rdi
    0x27718e4: mov    esi,0x1
    0x27718e9: mov    edx,0x1
    0x27718ee: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27718f3: mov    rdi,rax
    0x27718f6: call   1f3c580 <GameCore::Cache::City::Instance::EditGrowth()@plt>
    0x27718fb: mov    rdi,rbx
    0x27718fe: mov    rsi,rax
    0x2771901: call   1e02460 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::Push(lua_State*, GameCore::Cache::City::Growth*)@plt>
    0x2771906: mov    eax,0x1
    0x277190b: pop    rbx
    0x277190c: ret
    */
    xp2::unimplemented(0x27718e0);
}

// XP2 pending 0x2771910
int32_t ICity::lGetCulture(lua_State * L) {
    /* XP2 assembly
    0x2771910: push   rbx
    0x2771911: mov    rbx,rdi
    0x2771914: mov    esi,0x1
    0x2771919: mov    edx,0x1
    0x277191e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771923: mov    rdi,rax
    0x2771926: call   1edc4d0 <GameCore::Cache::City::Instance::EditCulture()@plt>
    0x277192b: mov    rdi,rbx
    0x277192e: mov    rsi,rax
    0x2771931: call   1f2c5f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::Push(lua_State*, GameCore::Cache::City::Culture*)@plt>
    0x2771936: mov    eax,0x1
    0x277193b: pop    rbx
    0x277193c: ret
    */
    xp2::unimplemented(0x2771910);
}

// XP2 pending 0x2771940
int32_t ICity::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2771940: push   rbx
    0x2771941: mov    rbx,rdi
    0x2771944: mov    esi,0x1
    0x2771949: mov    edx,0x1
    0x277194e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771953: mov    rdi,rax
    0x2771956: call   1eb3020 <GameCore::Cache::City::Instance::EditReligion()@plt>
    0x277195b: mov    rdi,rbx
    0x277195e: mov    rsi,rax
    0x2771961: call   1e296f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::Push(lua_State*, GameCore::Cache::City::Religion*)@plt>
    0x2771966: mov    eax,0x1
    0x277196b: pop    rbx
    0x277196c: ret
    */
    xp2::unimplemented(0x2771940);
}

// XP2 pending 0x2771970
int32_t ICity::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x2771970: push   rbx
    0x2771971: mov    rbx,rdi
    0x2771974: mov    esi,0x1
    0x2771979: mov    edx,0x1
    0x277197e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771983: mov    rdi,rax
    0x2771986: call   1f11c70 <GameCore::Cache::City::Instance::EditTrade()@plt>
    0x277198b: mov    rdi,rbx
    0x277198e: mov    rsi,rax
    0x2771991: call   1ef1030 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::Push(lua_State*, GameCore::Cache::City::Trade*)@plt>
    0x2771996: mov    eax,0x1
    0x277199b: pop    rbx
    0x277199c: ret
    */
    xp2::unimplemented(0x2771970);
}

// XP2 pending 0x27719a0
int32_t ICity::lGetCityAI(lua_State * L) {
    /* XP2 assembly
    0x27719a0: push   rbx
    0x27719a1: mov    rbx,rdi
    0x27719a4: mov    esi,0x1
    0x27719a9: mov    edx,0x1
    0x27719ae: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27719b3: mov    rdi,rax
    0x27719b6: call   1f00e90 <GameCore::Cache::City::Instance::EditCityAi()@plt>
    0x27719bb: mov    rdi,rbx
    0x27719be: mov    rsi,rax
    0x27719c1: call   1e1d920 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::Push(lua_State*, GameCore::Cache::AI::CityBuild*)@plt>
    0x27719c6: mov    eax,0x1
    0x27719cb: pop    rbx
    0x27719cc: ret
    */
    xp2::unimplemented(0x27719a0);
}

// XP2 pending 0x27719d0
int32_t ICity::lGetLastTransferType(lua_State * L) {
    /* XP2 assembly
    0x27719d0: push   rbx
    0x27719d1: mov    rbx,rdi
    0x27719d4: mov    esi,0x1
    0x27719d9: mov    edx,0x1
    0x27719de: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27719e3: mov    rdi,rax
    0x27719e6: call   1eafe80 <GameCore::Cache::City::Instance::GetLastTransferType() const@plt>
    0x27719eb: mov    rdi,rbx
    0x27719ee: mov    esi,eax
    0x27719f0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27719f5: mov    eax,0x1
    0x27719fa: pop    rbx
    0x27719fb: ret
    */
    xp2::unimplemented(0x27719d0);
}

// XP2 pending 0x2771a00
int32_t ICity::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2771a00: push   r15
    0x2771a02: push   r14
    0x2771a04: push   rbx
    0x2771a05: sub    rsp,0x10
    0x2771a09: mov    rbx,rdi
    0x2771a0c: mov    esi,0x1
    0x2771a11: mov    edx,0x1
    0x2771a16: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771a1b: mov    r14,rax
    0x2771a1e: mov    esi,0x2
    0x2771a23: mov    rdi,rbx
    0x2771a26: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771a2b: lea    r15,[rsp+0x8]
    0x2771a30: mov    rdi,r15
    0x2771a33: mov    rsi,r14
    0x2771a36: mov    edx,eax
    0x2771a38: call   1e951a0 <GameCore::Cache::City::Instance::GetYield(unsigned int) const@plt>
    0x2771a3d: mov    rdi,r15
    0x2771a40: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2771a45: cvtss2sd xmm0,xmm0
    0x2771a49: mov    rdi,rbx
    0x2771a4c: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2771a51: mov    eax,0x1
    0x2771a56: add    rsp,0x10
    0x2771a5a: pop    rbx
    0x2771a5b: pop    r14
    0x2771a5d: pop    r15
    0x2771a5f: ret
    */
    xp2::unimplemented(0x2771a00);
}

// XP2 pending 0x2771a60
int32_t ICity::lGetYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x2771a60: push   r14
    0x2771a62: push   rbx
    0x2771a63: sub    rsp,0x18
    0x2771a67: mov    r14,rdi
    0x2771a6a: mov    esi,0x1
    0x2771a6f: mov    edx,0x1
    0x2771a74: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771a79: mov    rbx,rax
    0x2771a7c: test   rbx,rbx
    0x2771a7f: je     2771ac1
    0x2771a81: mov    esi,0x2
    0x2771a86: mov    rdi,r14
    0x2771a89: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771a8e: mov    rdi,rsp
    0x2771a91: mov    rsi,rbx
    0x2771a94: mov    edx,eax
    0x2771a96: call   1fb73f0 <GameCore::Cache::City::Instance::GetYieldToolTip(unsigned int) const@plt>
    0x2771a9b: test   BYTE PTR [rsp],0x1
    0x2771a9f: lea    rsi,[rsp+0x1]
    0x2771aa4: cmovne rsi,QWORD PTR [rsp+0x10]
    0x2771aaa: mov    rdi,r14
    0x2771aad: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771ab2: mov    rdi,rsp
    0x2771ab5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771aba: mov    eax,0x1
    0x2771abf: jmp    2771ac3
    0x2771ac1: xor    eax,eax
    0x2771ac3: add    rsp,0x18
    0x2771ac7: pop    rbx
    0x2771ac8: pop    r14
    0x2771aca: ret
    0x2771acb: mov    rbx,rax
    0x2771ace: mov    rdi,rsp
    0x2771ad1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771ad6: mov    rdi,rbx
    0x2771ad9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2771a60);
}

// XP2 pending 0x2771ae0
int32_t ICity::lGetBuildingYield(lua_State * L) {
    /* XP2 assembly
    0x2771ae0: push   rbp
    0x2771ae1: push   r15
    0x2771ae3: push   r14
    0x2771ae5: push   r12
    0x2771ae7: push   rbx
    0x2771ae8: sub    rsp,0x10
    0x2771aec: mov    rbx,rdi
    0x2771aef: mov    r14d,0x1
    0x2771af5: mov    esi,0x1
    0x2771afa: mov    edx,0x1
    0x2771aff: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771b04: mov    rbp,rax
    0x2771b07: test   rbp,rbp
    0x2771b0a: je     2771b54
    0x2771b0c: mov    esi,0x2
    0x2771b11: mov    rdi,rbx
    0x2771b14: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771b19: mov    r15d,eax
    0x2771b1c: mov    esi,0x3
    0x2771b21: mov    rdi,rbx
    0x2771b24: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771b29: lea    r12,[rsp+0x8]
    0x2771b2e: mov    rdi,r12
    0x2771b31: mov    rsi,rbp
    0x2771b34: mov    edx,r15d
    0x2771b37: mov    ecx,eax
    0x2771b39: call   1e17e20 <GameCore::Cache::City::Instance::GetBuildingYield(unsigned int, unsigned int) const@plt>
    0x2771b3e: mov    rdi,r12
    0x2771b41: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2771b46: cvtss2sd xmm0,xmm0
    0x2771b4a: mov    rdi,rbx
    0x2771b4d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2771b52: jmp    2771b57
    0x2771b54: xor    r14d,r14d
    0x2771b57: mov    eax,r14d
    0x2771b5a: add    rsp,0x10
    0x2771b5e: pop    rbx
    0x2771b5f: pop    r12
    0x2771b61: pop    r14
    0x2771b63: pop    r15
    0x2771b65: pop    rbp
    0x2771b66: ret
    */
    xp2::unimplemented(0x2771ae0);
}

// XP2 pending 0x2771b70
int32_t ICity::lGetBuildingPotentialYield(lua_State * L) {
    /* XP2 assembly
    0x2771b70: push   rbp
    0x2771b71: push   r15
    0x2771b73: push   r14
    0x2771b75: push   r13
    0x2771b77: push   r12
    0x2771b79: push   rbx
    0x2771b7a: push   rax
    0x2771b7b: mov    rbx,rdi
    0x2771b7e: mov    r14d,0x1
    0x2771b84: mov    esi,0x1
    0x2771b89: mov    edx,0x1
    0x2771b8e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771b93: mov    rbp,rax
    0x2771b96: test   rbp,rbp
    0x2771b99: je     2771bf6
    0x2771b9b: mov    esi,0x2
    0x2771ba0: mov    rdi,rbx
    0x2771ba3: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771ba8: mov    r15d,eax
    0x2771bab: mov    esi,0x3
    0x2771bb0: mov    rdi,rbx
    0x2771bb3: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771bb8: mov    r12d,eax
    0x2771bbb: mov    esi,0x4
    0x2771bc0: mov    rdi,rbx
    0x2771bc3: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2771bc8: movzx  r8d,al
    0x2771bcc: mov    r13,rsp
    0x2771bcf: mov    rdi,r13
    0x2771bd2: mov    rsi,rbp
    0x2771bd5: mov    edx,r15d
    0x2771bd8: mov    ecx,r12d
    0x2771bdb: call   1e28a20 <GameCore::Cache::City::Instance::GetBuildingPotentialYield(unsigned int, unsigned int, bool) const@plt>
    0x2771be0: mov    rdi,r13
    0x2771be3: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2771be8: cvtss2sd xmm0,xmm0
    0x2771bec: mov    rdi,rbx
    0x2771bef: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2771bf4: jmp    2771bf9
    0x2771bf6: xor    r14d,r14d
    0x2771bf9: mov    eax,r14d
    0x2771bfc: add    rsp,0x8
    0x2771c00: pop    rbx
    0x2771c01: pop    r12
    0x2771c03: pop    r13
    0x2771c05: pop    r14
    0x2771c07: pop    r15
    0x2771c09: pop    rbp
    0x2771c0a: ret
    */
    xp2::unimplemented(0x2771b70);
}

// XP2 pending 0x2771c10
int32_t ICity::lGetAmenityAdvice(lua_State * L) {
    /* XP2 assembly
    0x2771c10: push   rbx
    0x2771c11: sub    rsp,0x20
    0x2771c15: mov    rbx,rdi
    0x2771c18: mov    esi,0x1
    0x2771c1d: mov    edx,0x1
    0x2771c22: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771c27: lea    rdi,[rsp+0x8]
    0x2771c2c: mov    rsi,rax
    0x2771c2f: call   1f949c0 <GameCore::Cache::City::Instance::GetAmenityAdvice() const@plt>
    0x2771c34: test   BYTE PTR [rsp+0x8],0x1
    0x2771c39: lea    rsi,[rsp+0x9]
    0x2771c3e: cmovne rsi,QWORD PTR [rsp+0x18]
    0x2771c44: mov    rdi,rbx
    0x2771c47: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771c4c: lea    rdi,[rsp+0x8]
    0x2771c51: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771c56: mov    eax,0x1
    0x2771c5b: add    rsp,0x20
    0x2771c5f: pop    rbx
    0x2771c60: ret
    0x2771c61: mov    rbx,rax
    0x2771c64: lea    rdi,[rsp+0x8]
    0x2771c69: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771c6e: mov    rdi,rbx
    0x2771c71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2771c10);
}

// XP2 pending 0x2771c80
int32_t ICity::lGetHousingAdvice(lua_State * L) {
    /* XP2 assembly
    0x2771c80: push   rbx
    0x2771c81: sub    rsp,0x20
    0x2771c85: mov    rbx,rdi
    0x2771c88: mov    esi,0x1
    0x2771c8d: mov    edx,0x1
    0x2771c92: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771c97: lea    rdi,[rsp+0x8]
    0x2771c9c: mov    rsi,rax
    0x2771c9f: call   1f61e70 <GameCore::Cache::City::Instance::GetHousingAdvice() const@plt>
    0x2771ca4: test   BYTE PTR [rsp+0x8],0x1
    0x2771ca9: lea    rsi,[rsp+0x9]
    0x2771cae: cmovne rsi,QWORD PTR [rsp+0x18]
    0x2771cb4: mov    rdi,rbx
    0x2771cb7: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771cbc: lea    rdi,[rsp+0x8]
    0x2771cc1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771cc6: mov    eax,0x1
    0x2771ccb: add    rsp,0x20
    0x2771ccf: pop    rbx
    0x2771cd0: ret
    0x2771cd1: mov    rbx,rax
    0x2771cd4: lea    rdi,[rsp+0x8]
    0x2771cd9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771cde: mov    rdi,rbx
    0x2771ce1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2771c80);
}

// XP2 pending 0x2771cf0
int32_t ICity::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2771cf0: push   r14
    0x2771cf2: push   rbx
    0x2771cf3: push   rax
    0x2771cf4: mov    rbx,rdi
    0x2771cf7: mov    esi,0x1
    0x2771cfc: mov    edx,0x1
    0x2771d01: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771d06: mov    r14,rsp
    0x2771d09: mov    rdi,r14
    0x2771d0c: mov    rsi,rax
    0x2771d0f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2771d14: mov    rdi,rbx
    0x2771d17: mov    rsi,r14
    0x2771d1a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2771d1f: mov    eax,0x1
    0x2771d24: add    rsp,0x8
    0x2771d28: pop    rbx
    0x2771d29: pop    r14
    0x2771d2b: ret
    */
    xp2::unimplemented(0x2771cf0);
}

// Linux XP2 RVA 0x2771d30
ICity::ICity() = default;

// XP2 pending 0x2771d50
int32_t ICity::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2771d50: mov    rsi,QWORD PTR [rip+0x13aaf81]        # 3b1ccd8 <GameCore::Cache::City::Instance::GetX() const+0x13a9318>
    0x2771d57: xor    edx,edx
    0x2771d59: jmp    1f4f920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771d50);
}

// XP2 pending 0x2771d60
int32_t ICity::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2771d60: mov    rsi,QWORD PTR [rip+0x139c8f9]        # 3b0e660 <GameCore::Cache::City::Instance::GetY() const+0x139ac90>
    0x2771d67: xor    edx,edx
    0x2771d69: jmp    1f4f920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771d60);
}

// XP2 pending 0x2771d70
int32_t ICity::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2771d70: mov    rsi,QWORD PTR [rip+0x1395d29]        # 3b07aa0 <GameCore::Cache::City::Instance::GetID() const+0x1394070>
    0x2771d77: xor    edx,edx
    0x2771d79: jmp    1fb77e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771d70);
}

// XP2 pending 0x2771d80
int32_t ICity::lGetDistrictID(lua_State * L) {
    /* XP2 assembly
    0x2771d80: mov    rsi,QWORD PTR [rip+0x13aa919]        # 3b1c6a0 <GameCore::Cache::City::Instance::GetDistrictID() const+0x1401a50>
    0x2771d87: xor    edx,edx
    0x2771d89: jmp    1fb77e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771d80);
}

// XP2 pending 0x2771d90
int32_t ICity::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2771d90: mov    rsi,QWORD PTR [rip+0x13ab829]        # 3b1d5c0 <GameCore::Cache::City::Instance::GetOwner() const+0x140f060>
    0x2771d97: xor    edx,edx
    0x2771d99: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771d90);
}

// XP2 pending 0x2771da0
int32_t ICity::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x2771da0: mov    rsi,QWORD PTR [rip+0x1396889]        # 3b08630 <GameCore::Cache::City::Instance::GetOriginalOwner() const+0x1394b90>
    0x2771da7: xor    edx,edx
    0x2771da9: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771da0);
}

// XP2 pending 0x2771db0
int32_t ICity::lGetOwnerBeforeOccupation(lua_State * L) {
    /* XP2 assembly
    0x2771db0: mov    rsi,QWORD PTR [rip+0x139b409]        # 3b0d1c0 <GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const+0x1399710>
    0x2771db7: xor    edx,edx
    0x2771db9: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771db0);
}

// XP2 pending 0x2771dc0
int32_t ICity::lGetPopulation(lua_State * L) {
    /* XP2 assembly
    0x2771dc0: mov    rsi,QWORD PTR [rip+0x13a5891]        # 3b17658 <GameCore::Cache::City::Instance::GetPopulation() const+0x13a3b98>
    0x2771dc7: xor    edx,edx
    0x2771dc9: jmp    1f4f920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771dc0);
}

// XP2 pending 0x2771dd0
int32_t ICity::lIsCapital(lua_State * L) {
    /* XP2 assembly
    0x2771dd0: mov    rsi,QWORD PTR [rip+0x1394d69]        # 3b06b40 <GameCore::Cache::City::Instance::IsCapital() const+0x1393020>
    0x2771dd7: xor    edx,edx
    0x2771dd9: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771dd0);
}

// XP2 pending 0x2771de0
int32_t ICity::lIsOriginalCapital(lua_State * L) {
    /* XP2 assembly
    0x2771de0: mov    rsi,QWORD PTR [rip+0x13a54a1]        # 3b17288 <GameCore::Cache::City::Instance::IsOriginalCapital() const+0x13a3758>
    0x2771de7: xor    edx,edx
    0x2771de9: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771de0);
}

// XP2 pending 0x2771df0
int32_t ICity::lIsOccupied(lua_State * L) {
    /* XP2 assembly
    0x2771df0: mov    rsi,QWORD PTR [rip+0x1398391]        # 3b0a188 <GameCore::Cache::City::Instance::IsOccupied() const+0x1396648>
    0x2771df7: xor    edx,edx
    0x2771df9: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771df0);
}

// XP2 pending 0x2771e00
int32_t ICity::lCanRaze(lua_State * L) {
    /* XP2 assembly
    0x2771e00: mov    rsi,QWORD PTR [rip+0x13a47b1]        # 3b165b8 <GameCore::Cache::City::Instance::CanRaze() const+0x13fb458>
    0x2771e07: xor    edx,edx
    0x2771e09: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771e00);
}

// XP2 pending 0x2771e10
int32_t ICity::lGetJustConqueredFrom(lua_State * L) {
    /* XP2 assembly
    0x2771e10: mov    rsi,QWORD PTR [rip+0x1399251]        # 3b0b068 <GameCore::Cache::City::Instance::GetJustConqueredFrom() const+0x13efe78>
    0x2771e17: xor    edx,edx
    0x2771e19: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2771e10);
}

// Linux XP2 RVA 0x2770fc0
const char* ICity::GetTypeName() { return "CacheCity"; }

// Linux XP2 RVA 0x2771040
void ICity::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
