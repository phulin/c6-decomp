#include "GameCore/Cache/Lua/IPlayerCulture.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279f370
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCulture>();
}

// Linux XP2 RVA 0x279f3f0
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCultureYield", lGetCultureYield);
    GameCore::Lua::detail::setMethod(L, t, "GetCultureYieldToolTip", lGetCultureYieldToolTip);
    GameCore::Lua::detail::setMethod(L, t, "GetLifetimeCulture", lGetLifetimeCulture);
    GameCore::Lua::detail::setMethod(L, t, "GetStaycationers", lGetStaycationers);
    GameCore::Lua::detail::setMethod(L, t, "GetTouristsTo", lGetTouristsTo);
    GameCore::Lua::detail::setMethod(L, t, "GetTouristsFrom", lGetTouristsFrom);
    GameCore::Lua::detail::setMethod(L, t, "GetTouristsFromTooltip", lGetTouristsFromTooltip);
    GameCore::Lua::detail::setMethod(L, t, "GetCurrentGovernment", lGetCurrentGovernment);
    GameCore::Lua::detail::setMethod(L, t, "IsInAnarchy", lIsInAnarchy);
    GameCore::Lua::detail::setMethod(L, t, "GetNumPolicySlots", lGetNumPolicySlots);
    GameCore::Lua::detail::setMethod(L, t, "GetNumPolicySlotsOpen", lGetNumPolicySlotsOpen);
    GameCore::Lua::detail::setMethod(L, t, "GetNumPoliciesUnlocked", lGetNumPoliciesUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "GetExtraTradeRouteTourismModifier", lGetExtraTradeRouteTourismModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotType", lGetSlotType);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotPolicy", lGetSlotPolicy);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyUnlocked", lIsPolicyUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyObsolete", lIsPolicyObsolete);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyActive", lIsPolicyActive);
    GameCore::Lua::detail::setMethod(L, t, "RequestEnactPolicy", lRequestEnactPolicy);
    GameCore::Lua::detail::setMethod(L, t, "RequestPolicyChanges", lRequestPolicyChanges);
    GameCore::Lua::detail::setMethod(L, t, "RequestClearSlot", lRequestClearSlot);
    GameCore::Lua::detail::setMethod(L, t, "GetEnactPolicyCost", lGetEnactPolicyCost);
    GameCore::Lua::detail::setMethod(L, t, "CanSlotPolicy", lCanSlotPolicy);
    GameCore::Lua::detail::setMethod(L, t, "IsGovernmentUnlocked", lIsGovernmentUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "GetAnarchyTurns", lGetAnarchyTurns);
    GameCore::Lua::detail::setMethod(L, t, "GetAnarchyEndTurn", lGetAnarchyEndTurn);
    GameCore::Lua::detail::setMethod(L, t, "CanChangeGovernment", lCanChangeGovernment);
    GameCore::Lua::detail::setMethod(L, t, "CanChangeGovernmentAtAll", lCanChangeGovernmentAtAll);
    GameCore::Lua::detail::setMethod(L, t, "RequestChangeGovernment", lRequestChangeGovernment);
    GameCore::Lua::detail::setMethod(L, t, "GetProgressingCivic", lGetProgressingCivic);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsLeft", lGetTurnsLeft);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsToProgressCivic", lGetTurnsToProgressCivic);
    GameCore::Lua::detail::setMethod(L, t, "HasCivic", lHasCivic);
    GameCore::Lua::detail::setMethod(L, t, "GetCulturalProgress", lGetCulturalProgress);
    GameCore::Lua::detail::setMethod(L, t, "GetCultureCost", lGetCultureCost);
    GameCore::Lua::detail::setMethod(L, t, "GetCivicPath", lGetCivicPath);
    GameCore::Lua::detail::setMethod(L, t, "GetCivicQueue", lGetCivicQueue);
    GameCore::Lua::detail::setMethod(L, t, "CanProgress", lCanProgress);
    GameCore::Lua::detail::setMethod(L, t, "CanTriggerBoost", lCanTriggerBoost);
    GameCore::Lua::detail::setMethod(L, t, "HasBoostBeenTriggered", lHasBoostBeenTriggered);
    GameCore::Lua::detail::setMethod(L, t, "CivicCompletedThisTurn", lCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetCivicCompletedThisTurn", lGetCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "CivicUnlocksGovernment", lCivicUnlocksGovernment);
    GameCore::Lua::detail::setMethod(L, t, "PolicyChangeMade", lPolicyChangeMade);
    GameCore::Lua::detail::setMethod(L, t, "GovernmentChangeMade", lGovernmentChangeMade);
    GameCore::Lua::detail::setMethod(L, t, "GovernmentChangeConsidered", lGovernmentChangeConsidered);
    GameCore::Lua::detail::setMethod(L, t, "SetGovernmentChangeConsidered", lSetGovernmentChangeConsidered);
    GameCore::Lua::detail::setMethod(L, t, "GetCostToUnlockPolicies", lGetCostToUnlockPolicies);
    GameCore::Lua::detail::setMethod(L, t, "GetFlatBonus", lGetFlatBonus);
    GameCore::Lua::detail::setMethod(L, t, "GetIncrementingBonus", lGetIncrementingBonus);
    GameCore::Lua::detail::setMethod(L, t, "GetIncrementingBonusInterval", lGetIncrementingBonusInterval);
    GameCore::Lua::detail::setMethod(L, t, "GetIncrementingBonusIncrement", lGetIncrementingBonusIncrement);
    GameCore::Lua::detail::setMethod(L, t, "GetIncrementingBonusTurnsUntilNext", lGetIncrementingBonusTurnsUntilNext);
    GameCore::Lua::detail::setMethod(L, t, "GetTouristsAt", lGetTouristsAt);
    GameCore::Lua::detail::setMethod(L, t, "GetTourismTooltipAt", lGetTourismTooltipAt);
    GameCore::Lua::detail::setMethod(L, t, "GetTourismAt", lGetTourismAt);
    GameCore::Lua::detail::setMethod(L, t, "IsDominantOver", lIsDominantOver);
    GameCore::Lua::detail::setMethod(L, t, "GetAutoThemedBuilding", lGetAutoThemedBuilding);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatWorksInCity", lGetGreatWorksInCity);
    GameCore::Lua::detail::setMethod(L, t, "IsCivicRevealed", lIsCivicRevealed);
}

// XP2 pending 0x279fe50
int32_t IPlayerCulture::lGetTouristsFromTooltip(lua_State * L) {
    /* XP2 assembly
    0x279fe50: push   rbp
    0x279fe51: push   r14
    0x279fe53: push   rbx
    0x279fe54: sub    rsp,0x100
    0x279fe5b: mov    r14,rdi
    0x279fe5e: mov    esi,0x1
    0x279fe63: mov    edx,0x1
    0x279fe68: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279fe6d: mov    rbx,rax
    0x279fe70: mov    esi,0x2
    0x279fe75: mov    rdi,r14
    0x279fe78: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279fe7d: mov    ebp,eax
    0x279fe7f: mov    rdi,rsp
    0x279fe82: call   1eeb740 <Localization::String::String()@plt>
    0x279fe87: lea    rdi,[rsp+0x80]
    0x279fe8f: mov    rsi,rbx
    0x279fe92: mov    edx,ebp
    0x279fe94: call   1e85f50 <GameCore::Cache::Player::Culture::GetTouristsFromTooltip(GameCore::PlayerTypes) const@plt>
    0x279fe99: mov    rdi,rsp
    0x279fe9c: lea    rsi,[rsp+0x80]
    0x279fea4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x279fea9: lea    rdi,[rsp+0x80]
    0x279feb1: call   1e2f960 <Localization::String::~String()@plt>
    0x279feb6: mov    rdi,rsp
    0x279feb9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x279febe: mov    rdi,r14
    0x279fec1: mov    rsi,rax
    0x279fec4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x279fec9: mov    rdi,rsp
    0x279fecc: call   1e2f960 <Localization::String::~String()@plt>
    0x279fed1: mov    eax,0x1
    0x279fed6: add    rsp,0x100
    0x279fedd: pop    rbx
    0x279fede: pop    r14
    0x279fee0: pop    rbp
    0x279fee1: ret
    0x279fee2: mov    rbx,rax
    0x279fee5: lea    rdi,[rsp+0x80]
    0x279feed: call   1e2f960 <Localization::String::~String()@plt>
    0x279fef2: jmp    279fef9
    0x279fef4: jmp    279fef6
    0x279fef6: mov    rbx,rax
    0x279fef9: mov    rdi,rsp
    0x279fefc: call   1e2f960 <Localization::String::~String()@plt>
    0x279ff01: mov    rdi,rbx
    0x279ff04: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x279fe50);
}

// XP2 pending 0x279ff10
int32_t IPlayerCulture::lGetSlotType(lua_State * L) {
    /* XP2 assembly
    0x279ff10: push   r14
    0x279ff12: push   rbx
    0x279ff13: push   rax
    0x279ff14: mov    rbx,rdi
    0x279ff17: mov    esi,0x1
    0x279ff1c: mov    edx,0x1
    0x279ff21: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279ff26: mov    r14,rax
    0x279ff29: mov    esi,0x2
    0x279ff2e: mov    rdi,rbx
    0x279ff31: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ff36: mov    rdi,r14
    0x279ff39: mov    esi,eax
    0x279ff3b: call   1e58750 <GameCore::Cache::Player::Culture::GetSlotType(int) const@plt>
    0x279ff40: mov    rdi,rbx
    0x279ff43: mov    esi,eax
    0x279ff45: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ff4a: mov    eax,0x1
    0x279ff4f: add    rsp,0x8
    0x279ff53: pop    rbx
    0x279ff54: pop    r14
    0x279ff56: ret
    */
    xp2::unimplemented(0x279ff10);
}

// XP2 pending 0x279ff60
int32_t IPlayerCulture::lGetSlotPolicy(lua_State * L) {
    /* XP2 assembly
    0x279ff60: push   r14
    0x279ff62: push   rbx
    0x279ff63: push   rax
    0x279ff64: mov    rbx,rdi
    0x279ff67: mov    esi,0x1
    0x279ff6c: mov    edx,0x1
    0x279ff71: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279ff76: mov    r14,rax
    0x279ff79: mov    esi,0x2
    0x279ff7e: mov    rdi,rbx
    0x279ff81: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ff86: mov    rdi,r14
    0x279ff89: mov    esi,eax
    0x279ff8b: call   1f112e0 <GameCore::Cache::Player::Culture::GetSlotPolicy(int) const@plt>
    0x279ff90: mov    rdi,rbx
    0x279ff93: mov    esi,eax
    0x279ff95: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ff9a: mov    eax,0x1
    0x279ff9f: add    rsp,0x8
    0x279ffa3: pop    rbx
    0x279ffa4: pop    r14
    0x279ffa6: ret
    */
    xp2::unimplemented(0x279ff60);
}

// XP2 pending 0x279ffb0
int32_t IPlayerCulture::lIsPolicyUnlocked(lua_State * L) {
    /* XP2 assembly
    0x279ffb0: push   r14
    0x279ffb2: push   rbx
    0x279ffb3: push   rax
    0x279ffb4: mov    rbx,rdi
    0x279ffb7: mov    esi,0x1
    0x279ffbc: mov    edx,0x1
    0x279ffc1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x279ffc6: mov    r14,rax
    0x279ffc9: mov    esi,0x2
    0x279ffce: mov    rdi,rbx
    0x279ffd1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x279ffd6: mov    rdi,rsp
    0x279ffd9: mov    esi,eax
    0x279ffdb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x279ffe0: mov    esi,DWORD PTR [rsp]
    0x279ffe3: mov    rdi,r14
    0x279ffe6: call   1e6b2f0 <GameCore::Cache::Player::Culture::IsPolicyUnlocked(GameCore::HashID) const@plt>
    0x279ffeb: movzx  esi,al
    0x279ffee: mov    rdi,rbx
    0x279fff1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279fff6: mov    eax,0x1
    0x279fffb: add    rsp,0x8
    0x279ffff: pop    rbx
    0x27a0000: pop    r14
    0x27a0002: ret
    */
    xp2::unimplemented(0x279ffb0);
}

// XP2 pending 0x27a0010
int32_t IPlayerCulture::lIsPolicyObsolete(lua_State * L) {
    /* XP2 assembly
    0x27a0010: push   r14
    0x27a0012: push   rbx
    0x27a0013: push   rax
    0x27a0014: mov    rbx,rdi
    0x27a0017: mov    esi,0x1
    0x27a001c: mov    edx,0x1
    0x27a0021: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0026: mov    r14,rax
    0x27a0029: mov    esi,0x2
    0x27a002e: mov    rdi,rbx
    0x27a0031: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0036: mov    rdi,rsp
    0x27a0039: mov    esi,eax
    0x27a003b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0040: mov    esi,DWORD PTR [rsp]
    0x27a0043: mov    rdi,r14
    0x27a0046: call   1e198a0 <GameCore::Cache::Player::Culture::IsPolicyObsolete(GameCore::HashID) const@plt>
    0x27a004b: movzx  esi,al
    0x27a004e: mov    rdi,rbx
    0x27a0051: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0056: mov    eax,0x1
    0x27a005b: add    rsp,0x8
    0x27a005f: pop    rbx
    0x27a0060: pop    r14
    0x27a0062: ret
    */
    xp2::unimplemented(0x27a0010);
}

// XP2 pending 0x27a0070
int32_t IPlayerCulture::lIsPolicyActive(lua_State * L) {
    /* XP2 assembly
    0x27a0070: push   r14
    0x27a0072: push   rbx
    0x27a0073: push   rax
    0x27a0074: mov    rbx,rdi
    0x27a0077: mov    esi,0x1
    0x27a007c: mov    edx,0x1
    0x27a0081: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0086: mov    r14,rax
    0x27a0089: mov    esi,0x2
    0x27a008e: mov    rdi,rbx
    0x27a0091: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0096: mov    rdi,rsp
    0x27a0099: mov    esi,eax
    0x27a009b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a00a0: mov    esi,DWORD PTR [rsp]
    0x27a00a3: mov    rdi,r14
    0x27a00a6: call   1e2ef70 <GameCore::Cache::Player::Culture::IsPolicyActive(GameCore::HashID) const@plt>
    0x27a00ab: movzx  esi,al
    0x27a00ae: mov    rdi,rbx
    0x27a00b1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a00b6: mov    eax,0x1
    0x27a00bb: add    rsp,0x8
    0x27a00bf: pop    rbx
    0x27a00c0: pop    r14
    0x27a00c2: ret
    */
    xp2::unimplemented(0x27a0070);
}

// XP2 pending 0x27a00d0
int32_t IPlayerCulture::lRequestEnactPolicy(lua_State * L) {
    /* XP2 assembly
    0x27a00d0: push   rbp
    0x27a00d1: push   r15
    0x27a00d3: push   r14
    0x27a00d5: push   rbx
    0x27a00d6: push   rax
    0x27a00d7: mov    rbx,rdi
    0x27a00da: mov    esi,0x1
    0x27a00df: mov    edx,0x1
    0x27a00e4: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a00e9: mov    r14,rax
    0x27a00ec: mov    esi,0x2
    0x27a00f1: mov    rdi,rbx
    0x27a00f4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a00f9: mov    ebp,eax
    0x27a00fb: mov    esi,0x3
    0x27a0100: mov    rdi,rbx
    0x27a0103: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0108: mov    r15d,eax
    0x27a010b: mov    rdi,rsp
    0x27a010e: mov    esi,ebp
    0x27a0110: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0115: mov    esi,DWORD PTR [rsp]
    0x27a0118: mov    rdi,r14
    0x27a011b: mov    edx,r15d
    0x27a011e: call   1e9c950 <GameCore::Cache::Player::Culture::RequestEnactPolicy(GameCore::HashID, int) const@plt>
    0x27a0123: movzx  esi,al
    0x27a0126: mov    rdi,rbx
    0x27a0129: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a012e: mov    eax,0x1
    0x27a0133: add    rsp,0x8
    0x27a0137: pop    rbx
    0x27a0138: pop    r14
    0x27a013a: pop    r15
    0x27a013c: pop    rbp
    0x27a013d: ret
    */
    xp2::unimplemented(0x27a00d0);
}

// XP2 pending 0x27a0140
int32_t IPlayerCulture::lRequestPolicyChanges(lua_State * L) {
    /* XP2 assembly
    0x27a0140: push   rbp
    0x27a0141: push   r15
    0x27a0143: push   r14
    0x27a0145: push   r13
    0x27a0147: push   r12
    0x27a0149: push   rbx
    0x27a014a: sub    rsp,0xa8
    0x27a0151: mov    r15,rdi
    0x27a0154: mov    esi,0x1
    0x27a0159: mov    edx,0x1
    0x27a015e: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0163: mov    rbx,rax
    0x27a0166: test   rbx,rbx
    0x27a0169: je     27a0233
    0x27a016f: lea    rdi,[rsp+0x40]
    0x27a0174: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a0179: lea    rdi,[rsp+0x28]
    0x27a017e: call   1f2efe0 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a0183: mov    esi,0x2
    0x27a0188: mov    rdi,r15
    0x27a018b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27a0190: test   eax,eax
    0x27a0192: mov    QWORD PTR [rsp+0x20],rbx
    0x27a0197: je     27a0253
    0x27a019d: lea    rdi,[rsp+0x8]
    0x27a01a2: mov    edx,0x2
    0x27a01a7: mov    rsi,r15
    0x27a01aa: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27a01af: lea    rdi,[rsp+0x58]
    0x27a01b4: lea    rsi,[rsp+0x8]
    0x27a01b9: call   1f58390 <Lua::Table::begin() const@plt>
    0x27a01be: lea    rbx,[rsp+0x80]
    0x27a01c6: lea    r12,[rsp+0x8]
    0x27a01cb: lea    rbp,[rsp+0x58]
    0x27a01d0: lea    r13,[rsp+0x40]
    0x27a01d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a01e0: mov    rdi,rbx
    0x27a01e3: mov    rsi,r12
    0x27a01e6: call   1eb4df0 <Lua::Table::end() const@plt>
    0x27a01eb: mov    rdi,rbp
    0x27a01ee: mov    rsi,rbx
    0x27a01f1: call   1e1e710 <Lua::Table::iterator::operator!=(Lua::Table::iterator const&) const@plt>
    0x27a01f6: mov    r14d,eax
    0x27a01f9: mov    rdi,rbx
    0x27a01fc: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a0201: test   r14b,r14b
    0x27a0204: je     27a023a
    0x27a0206: mov    rdi,rbp
    0x27a0209: call   1f79bc0 <Lua::Table::iterator::operator->() const@plt>
    0x27a020e: lea    rdi,[rax+0x10]
    0x27a0212: call   1fa6c90 <Lua::Value::operator int() const@plt>
    0x27a0217: mov    DWORD PTR [rsp+0x80],eax
    0x27a021e: mov    rdi,r13
    0x27a0221: mov    rsi,rbx
    0x27a0224: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x27a0229: mov    rdi,rbp
    0x27a022c: call   1e0c790 <Lua::Table::iterator::operator++()@plt>
    0x27a0231: jmp    27a01e0
    0x27a0233: xor    ebx,ebx
    0x27a0235: jmp    27a0379
    0x27a023a: lea    rdi,[rsp+0x58]
    0x27a023f: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a0244: lea    rdi,[rsp+0x8]
    0x27a0249: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27a024e: mov    rbx,QWORD PTR [rsp+0x20]
    0x27a0253: mov    esi,0x3
    0x27a0258: mov    rdi,r15
    0x27a025b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x27a0260: test   eax,eax
    0x27a0262: je     27a0331
    0x27a0268: lea    rdi,[rsp+0x8]
    0x27a026d: mov    edx,0x3
    0x27a0272: mov    rsi,r15
    0x27a0275: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27a027a: lea    rdi,[rsp+0x58]
    0x27a027f: lea    rsi,[rsp+0x8]
    0x27a0284: call   1f58390 <Lua::Table::begin() const@plt>
    0x27a0289: lea    r14,[rsp+0x80]
    0x27a0291: lea    r12,[rsp+0x8]
    0x27a0296: lea    r13,[rsp+0x58]
    0x27a029b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a02a0: mov    rdi,r14
    0x27a02a3: mov    rsi,r12
    0x27a02a6: call   1eb4df0 <Lua::Table::end() const@plt>
    0x27a02ab: mov    rdi,r13
    0x27a02ae: mov    rsi,r14
    0x27a02b1: call   1e1e710 <Lua::Table::iterator::operator!=(Lua::Table::iterator const&) const@plt>
    0x27a02b6: mov    ebx,eax
    0x27a02b8: mov    rdi,r14
    0x27a02bb: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a02c0: test   bl,bl
    0x27a02c2: je     27a0318
    0x27a02c4: mov    rdi,r13
    0x27a02c7: call   1f79bc0 <Lua::Table::iterator::operator->() const@plt>
    0x27a02cc: mov    rdi,rax
    0x27a02cf: call   1fa6c90 <Lua::Value::operator int() const@plt>
    0x27a02d4: mov    ebp,eax
    0x27a02d6: mov    rdi,r13
    0x27a02d9: call   1f79bc0 <Lua::Table::iterator::operator->() const@plt>
    0x27a02de: lea    rdi,[rax+0x10]
    0x27a02e2: call   1fa6c90 <Lua::Value::operator int() const@plt>
    0x27a02e7: lea    rdi,[rsp+0x18]
    0x27a02ec: mov    esi,eax
    0x27a02ee: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x27a02f3: mov    esi,DWORD PTR [rsp+0x18]
    0x27a02f7: mov    rdi,r14
    0x27a02fa: mov    edx,ebp
    0x27a02fc: call   1ee1e70 <GameCore::PlayerCulture::Reflection::SlotValuePair::SlotValuePair(GameCore::HashID, int)@plt>
    0x27a0301: lea    rdi,[rsp+0x28]
    0x27a0306: mov    rsi,r14
    0x27a0309: call   1f4f650 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerCulture::Reflection::SlotValuePair&&)@plt>
    0x27a030e: mov    rdi,r13
    0x27a0311: call   1e0c790 <Lua::Table::iterator::operator++()@plt>
    0x27a0316: jmp    27a02a0
    0x27a0318: lea    rdi,[rsp+0x58]
    0x27a031d: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a0322: lea    rdi,[rsp+0x8]
    0x27a0327: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27a032c: mov    rbx,QWORD PTR [rsp+0x20]
    0x27a0331: lea    rdi,[rsp+0x28]
    0x27a0336: call   1f87c00 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a033b: test   eax,eax
    0x27a033d: je     27a0363
    0x27a033f: lea    rdi,[rsp+0x40]
    0x27a0344: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a0349: test   eax,eax
    0x27a034b: je     27a0363
    0x27a034d: lea    rsi,[rsp+0x40]
    0x27a0352: lea    rdx,[rsp+0x28]
    0x27a0357: mov    rdi,rbx
    0x27a035a: call   1ed6c30 <GameCore::Cache::Player::Culture::RequestPolicyChanges(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> > const&) const@plt>
    0x27a035f: mov    ebx,eax
    0x27a0361: jmp    27a0365
    0x27a0363: xor    ebx,ebx
    0x27a0365: lea    rdi,[rsp+0x28]
    0x27a036a: call   1ef0100 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a036f: lea    rdi,[rsp+0x40]
    0x27a0374: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a0379: movzx  esi,bl
    0x27a037c: mov    rdi,r15
    0x27a037f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0384: mov    eax,0x1
    0x27a0389: add    rsp,0xa8
    0x27a0390: pop    rbx
    0x27a0391: pop    r12
    0x27a0393: pop    r13
    0x27a0395: pop    r14
    0x27a0397: pop    r15
    0x27a0399: pop    rbp
    0x27a039a: ret
    0x27a039b: mov    rbx,rax
    0x27a039e: jmp    27a03de
    0x27a03a0: jmp    27a03ae
    0x27a03a2: mov    rbx,rax
    0x27a03a5: jmp    27a03de
    0x27a03a7: jmp    27a03ae
    0x27a03a9: mov    rbx,rax
    0x27a03ac: jmp    27a03f2
    0x27a03ae: mov    rbx,rax
    0x27a03b1: jmp    27a03e8
    0x27a03b3: jmp    27a03d1
    0x27a03b5: jmp    27a03d1
    0x27a03b7: jmp    27a03bd
    0x27a03b9: jmp    27a03d1
    0x27a03bb: jmp    27a03d1
    0x27a03bd: mov    rbx,rax
    0x27a03c0: lea    rdi,[rsp+0x80]
    0x27a03c8: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a03cd: jmp    27a03d4
    0x27a03cf: jmp    27a03d1
    0x27a03d1: mov    rbx,rax
    0x27a03d4: lea    rdi,[rsp+0x58]
    0x27a03d9: call   1f840a0 <Lua::Table::iterator::~iterator()@plt>
    0x27a03de: lea    rdi,[rsp+0x8]
    0x27a03e3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27a03e8: lea    rdi,[rsp+0x28]
    0x27a03ed: call   1ef0100 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a03f2: lea    rdi,[rsp+0x40]
    0x27a03f7: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a03fc: mov    rdi,rbx
    0x27a03ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a0140);
}

// XP2 pending 0x27a0410
int32_t IPlayerCulture::lRequestClearSlot(lua_State * L) {
    /* XP2 assembly
    0x27a0410: push   r14
    0x27a0412: push   rbx
    0x27a0413: push   rax
    0x27a0414: mov    rbx,rdi
    0x27a0417: mov    esi,0x1
    0x27a041c: mov    edx,0x1
    0x27a0421: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0426: mov    r14,rax
    0x27a0429: mov    esi,0x2
    0x27a042e: mov    rdi,rbx
    0x27a0431: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0436: mov    rdi,r14
    0x27a0439: mov    esi,eax
    0x27a043b: call   1f792b0 <GameCore::Cache::Player::Culture::RequestClearSlot(int) const@plt>
    0x27a0440: movzx  esi,al
    0x27a0443: mov    rdi,rbx
    0x27a0446: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a044b: mov    eax,0x1
    0x27a0450: add    rsp,0x8
    0x27a0454: pop    rbx
    0x27a0455: pop    r14
    0x27a0457: ret
    */
    xp2::unimplemented(0x27a0410);
}

// XP2 pending 0x27a0460
int32_t IPlayerCulture::lGetEnactPolicyCost(lua_State * L) {
    /* XP2 assembly
    0x27a0460: push   r14
    0x27a0462: push   rbx
    0x27a0463: push   rax
    0x27a0464: mov    rbx,rdi
    0x27a0467: mov    esi,0x1
    0x27a046c: mov    edx,0x1
    0x27a0471: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0476: mov    r14,rax
    0x27a0479: mov    esi,0x2
    0x27a047e: mov    rdi,rbx
    0x27a0481: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0486: mov    rdi,rsp
    0x27a0489: mov    esi,eax
    0x27a048b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0490: mov    esi,DWORD PTR [rsp]
    0x27a0493: mov    rdi,r14
    0x27a0496: call   1f84ed0 <GameCore::Cache::Player::Culture::GetEnactPolicyCost(GameCore::HashID) const@plt>
    0x27a049b: mov    rdi,rbx
    0x27a049e: mov    esi,eax
    0x27a04a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a04a5: mov    eax,0x1
    0x27a04aa: add    rsp,0x8
    0x27a04ae: pop    rbx
    0x27a04af: pop    r14
    0x27a04b1: ret
    */
    xp2::unimplemented(0x27a0460);
}

// XP2 pending 0x27a04c0
int32_t IPlayerCulture::lCanSlotPolicy(lua_State * L) {
    /* XP2 assembly
    0x27a04c0: push   rbp
    0x27a04c1: push   r15
    0x27a04c3: push   r14
    0x27a04c5: push   rbx
    0x27a04c6: push   rax
    0x27a04c7: mov    rbx,rdi
    0x27a04ca: mov    esi,0x1
    0x27a04cf: mov    edx,0x1
    0x27a04d4: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a04d9: mov    r14,rax
    0x27a04dc: mov    esi,0x2
    0x27a04e1: mov    rdi,rbx
    0x27a04e4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a04e9: mov    ebp,eax
    0x27a04eb: mov    esi,0x3
    0x27a04f0: mov    rdi,rbx
    0x27a04f3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a04f8: mov    r15d,eax
    0x27a04fb: mov    rdi,rsp
    0x27a04fe: mov    esi,ebp
    0x27a0500: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0505: mov    esi,DWORD PTR [rsp]
    0x27a0508: mov    rdi,r14
    0x27a050b: mov    edx,r15d
    0x27a050e: call   1ec8cf0 <GameCore::Cache::Player::Culture::CanSlotPolicy(GameCore::HashID, int) const@plt>
    0x27a0513: movzx  esi,al
    0x27a0516: mov    rdi,rbx
    0x27a0519: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a051e: mov    eax,0x1
    0x27a0523: add    rsp,0x8
    0x27a0527: pop    rbx
    0x27a0528: pop    r14
    0x27a052a: pop    r15
    0x27a052c: pop    rbp
    0x27a052d: ret
    */
    xp2::unimplemented(0x27a04c0);
}

// XP2 pending 0x27a0530
int32_t IPlayerCulture::lIsGovernmentUnlocked(lua_State * L) {
    /* XP2 assembly
    0x27a0530: push   r14
    0x27a0532: push   rbx
    0x27a0533: push   rax
    0x27a0534: mov    rbx,rdi
    0x27a0537: mov    esi,0x1
    0x27a053c: mov    edx,0x1
    0x27a0541: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0546: mov    r14,rax
    0x27a0549: mov    esi,0x2
    0x27a054e: mov    rdi,rbx
    0x27a0551: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0556: mov    rdi,rsp
    0x27a0559: mov    esi,eax
    0x27a055b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0560: mov    esi,DWORD PTR [rsp]
    0x27a0563: mov    rdi,r14
    0x27a0566: call   1fb20b0 <GameCore::Cache::Player::Culture::IsGovernmentUnlocked(GameCore::HashID) const@plt>
    0x27a056b: movzx  esi,al
    0x27a056e: mov    rdi,rbx
    0x27a0571: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0576: mov    eax,0x1
    0x27a057b: add    rsp,0x8
    0x27a057f: pop    rbx
    0x27a0580: pop    r14
    0x27a0582: ret
    */
    xp2::unimplemented(0x27a0530);
}

// XP2 pending 0x27a0590
int32_t IPlayerCulture::lCanChangeGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0590: push   r14
    0x27a0592: push   rbx
    0x27a0593: push   rax
    0x27a0594: mov    rbx,rdi
    0x27a0597: mov    esi,0x1
    0x27a059c: mov    edx,0x1
    0x27a05a1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a05a6: mov    r14,rax
    0x27a05a9: mov    esi,0x2
    0x27a05ae: mov    rdi,rbx
    0x27a05b1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a05b6: mov    rdi,rsp
    0x27a05b9: mov    esi,eax
    0x27a05bb: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a05c0: mov    esi,DWORD PTR [rsp]
    0x27a05c3: mov    rdi,r14
    0x27a05c6: call   1f828f0 <GameCore::Cache::Player::Culture::CanChangeGovernment(GameCore::HashID) const@plt>
    0x27a05cb: movzx  esi,al
    0x27a05ce: mov    rdi,rbx
    0x27a05d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a05d6: mov    eax,0x1
    0x27a05db: add    rsp,0x8
    0x27a05df: pop    rbx
    0x27a05e0: pop    r14
    0x27a05e2: ret
    */
    xp2::unimplemented(0x27a0590);
}

// XP2 pending 0x27a05f0
int32_t IPlayerCulture::lCanChangeGovernmentAtAll(lua_State * L) {
    /* XP2 assembly
    0x27a05f0: push   rbx
    0x27a05f1: mov    rbx,rdi
    0x27a05f4: mov    esi,0x1
    0x27a05f9: mov    edx,0x1
    0x27a05fe: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0603: mov    rdi,rax
    0x27a0606: call   1f36d80 <GameCore::Cache::Player::Culture::CanChangeGovernmentAtAll() const@plt>
    0x27a060b: movzx  esi,al
    0x27a060e: mov    rdi,rbx
    0x27a0611: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0616: mov    eax,0x1
    0x27a061b: pop    rbx
    0x27a061c: ret
    */
    xp2::unimplemented(0x27a05f0);
}

// XP2 pending 0x27a0620
int32_t IPlayerCulture::lRequestChangeGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0620: push   r14
    0x27a0622: push   rbx
    0x27a0623: push   rax
    0x27a0624: mov    rbx,rdi
    0x27a0627: mov    esi,0x1
    0x27a062c: mov    edx,0x1
    0x27a0631: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0636: mov    r14,rax
    0x27a0639: mov    esi,0x2
    0x27a063e: mov    rdi,rbx
    0x27a0641: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a0646: mov    rdi,rsp
    0x27a0649: mov    esi,eax
    0x27a064b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a0650: mov    esi,DWORD PTR [rsp]
    0x27a0653: mov    rdi,r14
    0x27a0656: call   1e6dbe0 <GameCore::Cache::Player::Culture::RequestChangeGovernment(GameCore::HashID) const@plt>
    0x27a065b: movzx  esi,al
    0x27a065e: mov    rdi,rbx
    0x27a0661: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a0666: mov    eax,0x1
    0x27a066b: add    rsp,0x8
    0x27a066f: pop    rbx
    0x27a0670: pop    r14
    0x27a0672: ret
    */
    xp2::unimplemented(0x27a0620);
}

// XP2 pending 0x27a0680
int32_t IPlayerCulture::lGetProgressingCivic(lua_State * L) {
    /* XP2 assembly
    0x27a0680: push   rbx
    0x27a0681: mov    rbx,rdi
    0x27a0684: mov    esi,0x1
    0x27a0689: mov    edx,0x1
    0x27a068e: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0693: mov    rdi,rax
    0x27a0696: call   1e4aad0 <GameCore::Cache::Player::Culture::GetProgressingCivic() const@plt>
    0x27a069b: mov    rdi,rbx
    0x27a069e: mov    esi,eax
    0x27a06a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a06a5: mov    eax,0x1
    0x27a06aa: pop    rbx
    0x27a06ab: ret
    */
    xp2::unimplemented(0x27a0680);
}

// XP2 pending 0x27a06b0
int32_t IPlayerCulture::lGetTurnsLeft(lua_State * L) {
    /* XP2 assembly
    0x27a06b0: push   rbx
    0x27a06b1: mov    rbx,rdi
    0x27a06b4: mov    esi,0x1
    0x27a06b9: mov    edx,0x1
    0x27a06be: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a06c3: mov    rdi,rax
    0x27a06c6: call   1f04750 <GameCore::Cache::Player::Culture::GetTurnsLeft() const@plt>
    0x27a06cb: mov    rdi,rbx
    0x27a06ce: mov    esi,eax
    0x27a06d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a06d5: mov    eax,0x1
    0x27a06da: pop    rbx
    0x27a06db: ret
    */
    xp2::unimplemented(0x27a06b0);
}

// XP2 pending 0x27a06e0
int32_t IPlayerCulture::lGetTurnsToProgressCivic(lua_State * L) {
    /* XP2 assembly
    0x27a06e0: push   r14
    0x27a06e2: push   rbx
    0x27a06e3: push   rax
    0x27a06e4: mov    rbx,rdi
    0x27a06e7: mov    esi,0x1
    0x27a06ec: mov    edx,0x1
    0x27a06f1: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a06f6: mov    r14,rax
    0x27a06f9: mov    esi,0x2
    0x27a06fe: mov    rdi,rbx
    0x27a0701: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0706: mov    rdi,r14
    0x27a0709: mov    esi,eax
    0x27a070b: call   1e00bf0 <GameCore::Cache::Player::Culture::GetTurnsLeft(GameCore::CivicTypes) const@plt>
    0x27a0710: mov    rdi,rbx
    0x27a0713: mov    esi,eax
    0x27a0715: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a071a: mov    eax,0x1
    0x27a071f: add    rsp,0x8
    0x27a0723: pop    rbx
    0x27a0724: pop    r14
    0x27a0726: ret
    */
    xp2::unimplemented(0x27a06e0);
}

// XP2 pending 0x27a0730
int32_t IPlayerCulture::lGetCivicPath(lua_State * L) {
    /* XP2 assembly
    0x27a0730: push   rbp
    0x27a0731: push   r15
    0x27a0733: push   r14
    0x27a0735: push   r12
    0x27a0737: push   rbx
    0x27a0738: sub    rsp,0x20
    0x27a073c: mov    r15,rdi
    0x27a073f: mov    esi,0x1
    0x27a0744: mov    edx,0x1
    0x27a0749: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a074e: mov    r12,rax
    0x27a0751: mov    rdi,r15
    0x27a0754: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a0759: xor    r14d,r14d
    0x27a075c: cmp    eax,0x2
    0x27a075f: jl     27a087a
    0x27a0765: mov    esi,0x2
    0x27a076a: mov    rdi,r15
    0x27a076d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a0772: mov    ebx,eax
    0x27a0774: mov    rbp,rsp
    0x27a0777: mov    rdi,rbp
    0x27a077a: call   1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    0x27a077f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x27a0784: mov    rdi,rax
    0x27a0787: call   1ebcf00 <GameCore::Game::Instance::GetAnalysisManager() const@plt>
    0x27a078c: mov    rdi,rax
    0x27a078f: call   1f83ac0 <GameCore::Analysis::Manager::GetCivic() const@plt>
    0x27a0794: mov    rdi,rax
    0x27a0797: mov    esi,ebx
    0x27a0799: mov    rdx,rbp
    0x27a079c: call   1f4eb20 <GameCore::Analysis::Civic::FindFullCulturePath(GameCore::CivicTypes, eastl::vector<GameCore::CivicTypes, eastl::allocator>&) const@plt>
    0x27a07a1: mov    rbp,rsp
    0x27a07a4: mov    rdi,rbp
    0x27a07a7: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x27a07ac: mov    rbx,rax
    0x27a07af: mov    rdi,rbp
    0x27a07b2: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a07b7: cmp    rbx,rax
    0x27a07ba: je     27a07f1
    0x27a07bc: mov    rbp,rsp
    0x27a07bf: nop
    0x27a07c0: mov    esi,DWORD PTR [rbx]
    0x27a07c2: mov    rdi,r12
    0x27a07c5: call   1fb8be8 <GameCore::Cache::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x27a07ca: test   al,al
    0x27a07cc: je     27a07e0
    0x27a07ce: mov    rdi,rbp
    0x27a07d1: mov    rsi,rbx
    0x27a07d4: call   1ef8870 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::erase(GameCore::CivicTypes*)@plt>
    0x27a07d9: mov    rbx,rax
    0x27a07dc: jmp    27a07e4
    0x27a07de: xchg   ax,ax
    0x27a07e0: add    rbx,0x4
    0x27a07e4: mov    rdi,rbp
    0x27a07e7: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a07ec: cmp    rbx,rax
    0x27a07ef: jne    27a07c0
    0x27a07f1: mov    rdi,rsp
    0x27a07f4: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x27a07f9: mov    rdi,rsp
    0x27a07fc: test   eax,eax
    0x27a07fe: je     27a0875
    0x27a0800: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x27a0805: xor    edx,edx
    0x27a0807: mov    rdi,r15
    0x27a080a: mov    esi,eax
    0x27a080c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a0811: mov    rbp,rsp
    0x27a0814: mov    rdi,rbp
    0x27a0817: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x27a081c: mov    rbx,rax
    0x27a081f: mov    rdi,rbp
    0x27a0822: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a0827: mov    r14,rax
    0x27a082a: cmp    rbx,r14
    0x27a082d: je     27a0865
    0x27a082f: mov    ebp,0x1
    0x27a0834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a0840: mov    esi,DWORD PTR [rbx]
    0x27a0842: mov    rdi,r15
    0x27a0845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a084a: mov    esi,0xfffffffe
    0x27a084f: mov    rdi,r15
    0x27a0852: mov    edx,ebp
    0x27a0854: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a0859: add    ebp,0x1
    0x27a085c: add    rbx,0x4
    0x27a0860: cmp    r14,rbx
    0x27a0863: jne    27a0840
    0x27a0865: mov    rdi,rsp
    0x27a0868: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a086d: mov    r14d,0x1
    0x27a0873: jmp    27a087a
    0x27a0875: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a087a: mov    eax,r14d
    0x27a087d: add    rsp,0x20
    0x27a0881: pop    rbx
    0x27a0882: pop    r12
    0x27a0884: pop    r14
    0x27a0886: pop    r15
    0x27a0888: pop    rbp
    0x27a0889: ret
    0x27a088a: jmp    27a088e
    0x27a088c: jmp    27a088e
    0x27a088e: mov    rbx,rax
    0x27a0891: mov    rdi,rsp
    0x27a0894: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a0899: mov    rdi,rbx
    0x27a089c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a0730);
}

// XP2 pending 0x27a08b0
int32_t IPlayerCulture::lGetCivicQueue(lua_State * L) {
    /* XP2 assembly
    0x27a08b0: push   rbp
    0x27a08b1: push   r15
    0x27a08b3: push   r14
    0x27a08b5: push   rbx
    0x27a08b6: sub    rsp,0x28
    0x27a08ba: mov    r14,rdi
    0x27a08bd: mov    esi,0x1
    0x27a08c2: mov    edx,0x1
    0x27a08c7: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a08cc: mov    rdi,rax
    0x27a08cf: call   1ee0c40 <GameCore::Cache::Player::Culture::GetResearchQueue() const@plt>
    0x27a08d4: lea    rbx,[rsp+0x8]
    0x27a08d9: mov    rdi,rbx
    0x27a08dc: mov    rsi,rax
    0x27a08df: call   1e3a570 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x27a08e4: mov    rdi,rbx
    0x27a08e7: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x27a08ec: xor    edx,edx
    0x27a08ee: mov    rdi,r14
    0x27a08f1: mov    esi,eax
    0x27a08f3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a08f8: lea    rbp,[rsp+0x8]
    0x27a08fd: mov    rdi,rbp
    0x27a0900: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x27a0905: mov    rbx,rax
    0x27a0908: mov    rdi,rbp
    0x27a090b: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x27a0910: mov    r15,rax
    0x27a0913: cmp    rbx,r15
    0x27a0916: je     27a0945
    0x27a0918: mov    ebp,0x1
    0x27a091d: nop    DWORD PTR [rax]
    0x27a0920: mov    esi,DWORD PTR [rbx]
    0x27a0922: mov    rdi,r14
    0x27a0925: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a092a: mov    esi,0xfffffffe
    0x27a092f: mov    rdi,r14
    0x27a0932: mov    edx,ebp
    0x27a0934: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a0939: add    ebp,0x1
    0x27a093c: add    rbx,0x4
    0x27a0940: cmp    r15,rbx
    0x27a0943: jne    27a0920
    0x27a0945: lea    rdi,[rsp+0x8]
    0x27a094a: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a094f: mov    eax,0x1
    0x27a0954: add    rsp,0x28
    0x27a0958: pop    rbx
    0x27a0959: pop    r14
    0x27a095b: pop    r15
    0x27a095d: pop    rbp
    0x27a095e: ret
    0x27a095f: jmp    27a0961
    0x27a0961: mov    rbx,rax
    0x27a0964: lea    rdi,[rsp+0x8]
    0x27a0969: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27a096e: mov    rdi,rbx
    0x27a0971: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a08b0);
}

// XP2 pending 0x27a0980
int32_t IPlayerCulture::lGetTourismTooltipAt(lua_State * L) {
    /* XP2 assembly
    0x27a0980: push   rbp
    0x27a0981: push   r14
    0x27a0983: push   rbx
    0x27a0984: sub    rsp,0x100
    0x27a098b: mov    r14,rdi
    0x27a098e: mov    esi,0x1
    0x27a0993: mov    edx,0x1
    0x27a0998: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a099d: mov    rbx,rax
    0x27a09a0: mov    esi,0x2
    0x27a09a5: mov    rdi,r14
    0x27a09a8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a09ad: mov    ebp,eax
    0x27a09af: mov    rdi,rsp
    0x27a09b2: call   1eeb740 <Localization::String::String()@plt>
    0x27a09b7: lea    rdi,[rsp+0x80]
    0x27a09bf: mov    rsi,rbx
    0x27a09c2: mov    edx,ebp
    0x27a09c4: call   1e04bc0 <GameCore::Cache::Player::Culture::GetTourismTooltipAt(int) const@plt>
    0x27a09c9: mov    rdi,rsp
    0x27a09cc: lea    rsi,[rsp+0x80]
    0x27a09d4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x27a09d9: lea    rdi,[rsp+0x80]
    0x27a09e1: call   1e2f960 <Localization::String::~String()@plt>
    0x27a09e6: mov    rdi,rsp
    0x27a09e9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27a09ee: mov    rdi,r14
    0x27a09f1: mov    rsi,rax
    0x27a09f4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a09f9: mov    rdi,rsp
    0x27a09fc: call   1e2f960 <Localization::String::~String()@plt>
    0x27a0a01: mov    eax,0x1
    0x27a0a06: add    rsp,0x100
    0x27a0a0d: pop    rbx
    0x27a0a0e: pop    r14
    0x27a0a10: pop    rbp
    0x27a0a11: ret
    0x27a0a12: mov    rbx,rax
    0x27a0a15: lea    rdi,[rsp+0x80]
    0x27a0a1d: call   1e2f960 <Localization::String::~String()@plt>
    0x27a0a22: jmp    27a0a29
    0x27a0a24: jmp    27a0a26
    0x27a0a26: mov    rbx,rax
    0x27a0a29: mov    rdi,rsp
    0x27a0a2c: call   1e2f960 <Localization::String::~String()@plt>
    0x27a0a31: mov    rdi,rbx
    0x27a0a34: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a0980);
}

// XP2 pending 0x27a0a40
int32_t IPlayerCulture::lGetGreatWorksInCity(lua_State * L) {
    /* XP2 assembly
    0x27a0a40: push   rbp
    0x27a0a41: push   r15
    0x27a0a43: push   r14
    0x27a0a45: push   r13
    0x27a0a47: push   r12
    0x27a0a49: push   rbx
    0x27a0a4a: sub    rsp,0x28
    0x27a0a4e: mov    r14,rdi
    0x27a0a51: mov    esi,0x1
    0x27a0a56: mov    edx,0x1
    0x27a0a5b: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a0a60: mov    rbx,rax
    0x27a0a63: mov    esi,0x2
    0x27a0a68: mov    rdi,r14
    0x27a0a6b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a0a70: mov    ebp,eax
    0x27a0a72: lea    r15,[rsp+0x10]
    0x27a0a77: mov    rdi,r15
    0x27a0a7a: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a0a7f: mov    rdi,rbx
    0x27a0a82: mov    esi,ebp
    0x27a0a84: mov    rdx,r15
    0x27a0a87: call   1ea4d50 <GameCore::Cache::Player::Culture::GetGreatWorksInCity(unsigned int, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x27a0a8c: lea    rdi,[rsp+0x10]
    0x27a0a91: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a0a96: test   eax,eax
    0x27a0a98: je     27a0ba4
    0x27a0a9e: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27a0aa3: mov    rdi,rax
    0x27a0aa6: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x27a0aab: mov    r15,rax
    0x27a0aae: lea    rdi,[rsp+0x10]
    0x27a0ab3: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a0ab8: xor    edx,edx
    0x27a0aba: mov    rdi,r14
    0x27a0abd: mov    esi,eax
    0x27a0abf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a0ac4: lea    rbp,[rsp+0x10]
    0x27a0ac9: mov    rdi,rbp
    0x27a0acc: call   1ed5320 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a0ad1: mov    rbx,rax
    0x27a0ad4: mov    rdi,rbp
    0x27a0ad7: call   1f50b30 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a0adc: mov    r12,rax
    0x27a0adf: cmp    rbx,r12
    0x27a0ae2: je     27a0b9d
    0x27a0ae8: mov    DWORD PTR [rsp+0xc],0x1
    0x27a0af0: mov    ebp,DWORD PTR [rbx]
    0x27a0af2: mov    rdi,r15
    0x27a0af5: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x27a0afa: cmp    ebp,eax
    0x27a0afc: jge    27a0b90
    0x27a0b02: mov    esi,DWORD PTR [rbx]
    0x27a0b04: mov    rdi,r15
    0x27a0b07: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27a0b0c: mov    r13d,DWORD PTR [rax]
    0x27a0b0f: cmp    r13d,0xffffffff
    0x27a0b13: je     27a0b90
    0x27a0b15: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x27a0b1a: mov    rdi,rax
    0x27a0b1d: mov    esi,r13d
    0x27a0b20: call   1f08df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::Find(unsigned int) const@plt>
    0x27a0b25: test   rax,rax
    0x27a0b28: je     27a0b90
    0x27a0b2a: xor    esi,esi
    0x27a0b2c: mov    edx,0x2
    0x27a0b31: mov    rdi,r14
    0x27a0b34: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a0b39: mov    esi,DWORD PTR [rbx]
    0x27a0b3b: mov    rdi,r14
    0x27a0b3e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a0b43: mov    esi,0xfffffffe
    0x27a0b48: mov    rdi,r14
    0x27a0b4b: lea    rdx,[rip+0x76ff62]        # 2f10ab4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x564>
    0x27a0b52: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a0b57: mov    rdi,r14
    0x27a0b5a: mov    esi,r13d
    0x27a0b5d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a0b62: mov    esi,0xfffffffe
    0x27a0b67: mov    rdi,r14
    0x27a0b6a: lea    rdx,[rip+0x76ff53]        # 2f10ac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x574>
    0x27a0b71: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a0b76: mov    esi,0xfffffffe
    0x27a0b7b: mov    rdi,r14
    0x27a0b7e: mov    edx,DWORD PTR [rsp+0xc]
    0x27a0b82: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a0b87: add    DWORD PTR [rsp+0xc],0x1
    0x27a0b8c: nop    DWORD PTR [rax+0x0]
    0x27a0b90: add    rbx,0x4
    0x27a0b94: cmp    r12,rbx
    0x27a0b97: jne    27a0af0
    0x27a0b9d: mov    ebx,0x1
    0x27a0ba2: jmp    27a0ba6
    0x27a0ba4: xor    ebx,ebx
    0x27a0ba6: lea    rdi,[rsp+0x10]
    0x27a0bab: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a0bb0: mov    eax,ebx
    0x27a0bb2: add    rsp,0x28
    0x27a0bb6: pop    rbx
    0x27a0bb7: pop    r12
    0x27a0bb9: pop    r13
    0x27a0bbb: pop    r14
    0x27a0bbd: pop    r15
    0x27a0bbf: pop    rbp
    0x27a0bc0: ret
    0x27a0bc1: jmp    27a0bc5
    0x27a0bc3: jmp    27a0bc5
    0x27a0bc5: mov    rbx,rax
    0x27a0bc8: lea    rdi,[rsp+0x10]
    0x27a0bcd: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a0bd2: mov    rdi,rbx
    0x27a0bd5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a0a40);
}

// Linux XP2 RVA 0x27a0c00
IPlayerCulture::IPlayerCulture() = default;

// XP2 pending 0x27a0c20
int32_t IPlayerCulture::lGetCultureYield(lua_State * L) {
    /* XP2 assembly
    0x27a0c20: mov    rsi,QWORD PTR [rip+0x136ba61]        # 3b0c688 <GameCore::Cache::Player::Culture::GetCultureYield() const+0x1342108>
    0x27a0c27: xor    edx,edx
    0x27a0c29: jmp    1fb01c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c20);
}

// XP2 pending 0x27a0c30
int32_t IPlayerCulture::lGetCultureYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a0c30: mov    rsi,QWORD PTR [rip+0x136dfd9]        # 3b0ec10 <GameCore::Cache::Player::Culture::GetCultureYieldToolTip() const+0x1344670>
    0x27a0c37: xor    edx,edx
    0x27a0c39: jmp    1e1aaf0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c30);
}

// XP2 pending 0x27a0c40
int32_t IPlayerCulture::lGetLifetimeCulture(lua_State * L) {
    /* XP2 assembly
    0x27a0c40: mov    rsi,QWORD PTR [rip+0x1370c41]        # 3b11888 <GameCore::Cache::Player::Culture::GetLifetimeCulture() const+0x13472c8>
    0x27a0c47: xor    edx,edx
    0x27a0c49: jmp    1fb01c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c40);
}

// XP2 pending 0x27a0c50
int32_t IPlayerCulture::lGetStaycationers(lua_State * L) {
    /* XP2 assembly
    0x27a0c50: mov    rsi,QWORD PTR [rip+0x137fa59]        # 3b206b0 <GameCore::Cache::Player::Culture::GetStaycationers() const+0x13560d0>
    0x27a0c57: xor    edx,edx
    0x27a0c59: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c50);
}

// XP2 pending 0x27a0c60
int32_t IPlayerCulture::lGetTouristsTo(lua_State * L) {
    /* XP2 assembly
    0x27a0c60: mov    rsi,QWORD PTR [rip+0x1379d31]        # 3b1a998 <GameCore::Cache::Player::Culture::GetTouristsTo() const+0x13503a8>
    0x27a0c67: xor    edx,edx
    0x27a0c69: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c60);
}

// XP2 pending 0x27a0c70
int32_t IPlayerCulture::lGetTouristsFrom(lua_State * L) {
    /* XP2 assembly
    0x27a0c70: mov    rsi,QWORD PTR [rip+0x1366891]        # 3b07508 <GameCore::Cache::Player::Culture::GetTouristsFrom(GameCore::PlayerTypes) const+0x133cf08>
    0x27a0c77: xor    edx,edx
    0x27a0c79: jmp    1fb4380 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0c70);
}

// XP2 pending 0x27a0c80
int32_t IPlayerCulture::lGetCurrentGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0c80: mov    rsi,QWORD PTR [rip+0x1372ac1]        # 3b13748 <GameCore::Cache::Player::Culture::GetCurrentGovernment() const+0x1349078>
    0x27a0c87: xor    edx,edx
    0x27a0c89: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c80);
}

// XP2 pending 0x27a0c90
int32_t IPlayerCulture::lIsInAnarchy(lua_State * L) {
    /* XP2 assembly
    0x27a0c90: mov    rsi,QWORD PTR [rip+0x137f261]        # 3b1fef8 <GameCore::Cache::Player::Culture::IsInAnarchy() const+0x1355818>
    0x27a0c97: xor    edx,edx
    0x27a0c99: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0c90);
}

// XP2 pending 0x27a0ca0
int32_t IPlayerCulture::lGetNumPolicySlots(lua_State * L) {
    /* XP2 assembly
    0x27a0ca0: mov    rsi,QWORD PTR [rip+0x1378cc1]        # 3b19968 <GameCore::Cache::Player::Culture::GetNumPolicySlots() const+0x134f278>
    0x27a0ca7: xor    edx,edx
    0x27a0ca9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0ca0);
}

// XP2 pending 0x27a0cb0
int32_t IPlayerCulture::lGetNumPolicySlotsOpen(lua_State * L) {
    /* XP2 assembly
    0x27a0cb0: mov    rsi,QWORD PTR [rip+0x13794f1]        # 3b1a1a8 <GameCore::Cache::Player::Culture::GetNumPolicySlotsOpen() const+0x134faa8>
    0x27a0cb7: xor    edx,edx
    0x27a0cb9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0cb0);
}

// XP2 pending 0x27a0cc0
int32_t IPlayerCulture::lGetNumPoliciesUnlocked(lua_State * L) {
    /* XP2 assembly
    0x27a0cc0: mov    rsi,QWORD PTR [rip+0x137aa19]        # 3b1b6e0 <GameCore::Cache::Player::Culture::GetNumPoliciesUnlocked() const+0x1350fd0>
    0x27a0cc7: xor    edx,edx
    0x27a0cc9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0cc0);
}

// XP2 pending 0x27a0cd0
int32_t IPlayerCulture::lGetExtraTradeRouteTourismModifier(lua_State * L) {
    /* XP2 assembly
    0x27a0cd0: mov    rsi,QWORD PTR [rip+0x137efb9]        # 3b1fc90 <GameCore::Cache::Player::Culture::GetExtraTradeRouteTourismModifier() const+0x137e9b0>
    0x27a0cd7: xor    edx,edx
    0x27a0cd9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0cd0);
}

// XP2 pending 0x27a0ce0
int32_t IPlayerCulture::lGetAnarchyTurns(lua_State * L) {
    /* XP2 assembly
    0x27a0ce0: mov    rsi,QWORD PTR [rip+0x13725a9]        # 3b13290 <GameCore::Cache::Player::Culture::GetAnarchyTurns(GameCore::GovernmentTypes) const+0x13486a0>
    0x27a0ce7: xor    edx,edx
    0x27a0ce9: jmp    1e1af40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0ce0);
}

// XP2 pending 0x27a0cf0
int32_t IPlayerCulture::lGetAnarchyEndTurn(lua_State * L) {
    /* XP2 assembly
    0x27a0cf0: mov    rsi,QWORD PTR [rip+0x1380271]        # 3b20f68 <GameCore::Cache::Player::Culture::GetAnarchyEndTurn() const+0x1356348>
    0x27a0cf7: xor    edx,edx
    0x27a0cf9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0cf0);
}

// XP2 pending 0x27a0d00
int32_t IPlayerCulture::lHasCivic(lua_State * L) {
    /* XP2 assembly
    0x27a0d00: mov    rsi,QWORD PTR [rip+0x136c611]        # 3b0d318 <GameCore::Cache::Player::Culture::HasCivic(GameCore::CivicTypes) const+0x136c2a8>
    0x27a0d07: xor    edx,edx
    0x27a0d09: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d00);
}

// XP2 pending 0x27a0d10
int32_t IPlayerCulture::lGetCulturalProgress(lua_State * L) {
    /* XP2 assembly
    0x27a0d10: mov    rsi,QWORD PTR [rip+0x13654a9]        # 3b061c0 <GameCore::Cache::Player::Culture::GetCulturalProgress(GameCore::CivicTypes) const+0x1364d50>
    0x27a0d17: xor    edx,edx
    0x27a0d19: jmp    1f64570 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<FixedPointT<8u>, GameCore::CivicTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d10);
}

// XP2 pending 0x27a0d20
int32_t IPlayerCulture::lGetCultureCost(lua_State * L) {
    /* XP2 assembly
    0x27a0d20: mov    rsi,QWORD PTR [rip+0x1374c71]        # 3b15998 <GameCore::Cache::Player::Culture::GetCultureCost(GameCore::CivicTypes) const+0x134abb8>
    0x27a0d27: xor    edx,edx
    0x27a0d29: jmp    1f1af50 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::CivicTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d20);
}

// XP2 pending 0x27a0d30
int32_t IPlayerCulture::lCanProgress(lua_State * L) {
    /* XP2 assembly
    0x27a0d30: mov    rsi,QWORD PTR [rip+0x13793c9]        # 3b1a100 <GameCore::Cache::Player::Culture::CanProgress(GameCore::CivicTypes) const+0x134f2e0>
    0x27a0d37: xor    edx,edx
    0x27a0d39: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d30);
}

// XP2 pending 0x27a0d40
int32_t IPlayerCulture::lCanTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x27a0d40: mov    rsi,QWORD PTR [rip+0x136d399]        # 3b0e0e0 <GameCore::Cache::Player::Culture::CanTriggerBoost(GameCore::CivicTypes) const+0x136cbb0>
    0x27a0d47: xor    edx,edx
    0x27a0d49: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d40);
}

// XP2 pending 0x27a0d50
int32_t IPlayerCulture::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x27a0d50: mov    rsi,QWORD PTR [rip+0x13701a1]        # 3b10ef8 <GameCore::Cache::Player::Culture::HasBoostBeenTriggered(GameCore::TechTypes) const+0x136f918>
    0x27a0d57: xor    edx,edx
    0x27a0d59: jmp    1f48cc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::TechTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d50);
}

// XP2 pending 0x27a0d60
int32_t IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x27a0d60: mov    rsi,QWORD PTR [rip+0x137c889]        # 3b1d5f0 <GameCore::Cache::Player::Culture::CivicCompletedThisTurn() const+0x13527a0>
    0x27a0d67: xor    edx,edx
    0x27a0d69: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0d60);
}

// XP2 pending 0x27a0d70
int32_t IPlayerCulture::lGetCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x27a0d70: mov    rsi,QWORD PTR [rip+0x1369cf9]        # 3b0aa70 <GameCore::Cache::Player::Culture::GetCivicCompletedThisTurn() const+0x133fbf0>
    0x27a0d77: xor    edx,edx
    0x27a0d79: jmp    1e4d920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0d70);
}

// XP2 pending 0x27a0d80
int32_t IPlayerCulture::lCivicUnlocksGovernment(lua_State * L) {
    /* XP2 assembly
    0x27a0d80: mov    rsi,QWORD PTR [rip+0x136a1d1]        # 3b0af58 <GameCore::Cache::Player::Culture::CivicUnlocksGovernment(GameCore::CivicTypes) const+0x13400a8>
    0x27a0d87: xor    edx,edx
    0x27a0d89: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0d80);
}

// XP2 pending 0x27a0d90
int32_t IPlayerCulture::lPolicyChangeMade(lua_State * L) {
    /* XP2 assembly
    0x27a0d90: mov    rsi,QWORD PTR [rip+0x137f0a9]        # 3b1fe40 <GameCore::Cache::Player::Culture::PolicyChangeMade() const+0x1354f60>
    0x27a0d97: xor    edx,edx
    0x27a0d99: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0d90);
}

// XP2 pending 0x27a0da0
int32_t IPlayerCulture::lGovernmentChangeMade(lua_State * L) {
    /* XP2 assembly
    0x27a0da0: mov    rsi,QWORD PTR [rip+0x136ec71]        # 3b0fa18 <GameCore::Cache::Player::Culture::GovernmentChangeMade() const+0x1344b08>
    0x27a0da7: xor    edx,edx
    0x27a0da9: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0da0);
}

// XP2 pending 0x27a0db0
int32_t IPlayerCulture::lGovernmentChangeConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a0db0: mov    rsi,QWORD PTR [rip+0x137d579]        # 3b1e330 <GameCore::Cache::Player::Culture::GovernmentChangeConsidered() const+0x13533c0>
    0x27a0db7: xor    edx,edx
    0x27a0db9: jmp    1f01700 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0db0);
}

// XP2 pending 0x27a0dc0
int32_t IPlayerCulture::lSetGovernmentChangeConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a0dc0: mov    rsi,QWORD PTR [rip+0x136a3d9]        # 3b0b1a0 <GameCore::Cache::Player::Culture::SetGovernmentChangeConsidered(bool)+0x1340200>
    0x27a0dc7: xor    edx,edx
    0x27a0dc9: jmp    1ea5b80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Cache::Player::Culture::*)(bool))@plt>
    */
    xp2::unimplemented(0x27a0dc0);
}

// XP2 pending 0x27a0dd0
int32_t IPlayerCulture::lGetCostToUnlockPolicies(lua_State * L) {
    /* XP2 assembly
    0x27a0dd0: mov    rsi,QWORD PTR [rip+0x137b809]        # 3b1c5e0 <GameCore::Cache::Player::Culture::GetCostToUnlockPolicies() const+0x13516a0>
    0x27a0dd7: xor    edx,edx
    0x27a0dd9: jmp    1f6e720 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0dd0);
}

// XP2 pending 0x27a0de0
int32_t IPlayerCulture::lGetFlatBonus(lua_State * L) {
    /* XP2 assembly
    0x27a0de0: mov    rsi,QWORD PTR [rip+0x1380841]        # 3b21628 <GameCore::Cache::Player::Culture::GetFlatBonus(GameCore::GovernmentBonusTypes) const+0x1356658>
    0x27a0de7: xor    edx,edx
    0x27a0de9: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0de0);
}

// XP2 pending 0x27a0df0
int32_t IPlayerCulture::lGetIncrementingBonus(lua_State * L) {
    /* XP2 assembly
    0x27a0df0: mov    rsi,QWORD PTR [rip+0x136dba1]        # 3b0e998 <GameCore::Cache::Player::Culture::GetIncrementingBonus(GameCore::GovernmentBonusTypes) const+0x13439a8>
    0x27a0df7: xor    edx,edx
    0x27a0df9: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0df0);
}

// XP2 pending 0x27a0e00
int32_t IPlayerCulture::lGetIncrementingBonusInterval(lua_State * L) {
    /* XP2 assembly
    0x27a0e00: mov    rsi,QWORD PTR [rip+0x13776a1]        # 3b184a8 <GameCore::Cache::Player::Culture::GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes) const+0x134d4a8>
    0x27a0e07: xor    edx,edx
    0x27a0e09: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0e00);
}

// XP2 pending 0x27a0e10
int32_t IPlayerCulture::lGetIncrementingBonusIncrement(lua_State * L) {
    /* XP2 assembly
    0x27a0e10: mov    rsi,QWORD PTR [rip+0x136edd9]        # 3b0fbf0 <GameCore::Cache::Player::Culture::GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes) const+0x1344be0>
    0x27a0e17: xor    edx,edx
    0x27a0e19: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0e10);
}

// XP2 pending 0x27a0e20
int32_t IPlayerCulture::lGetIncrementingBonusTurnsUntilNext(lua_State * L) {
    /* XP2 assembly
    0x27a0e20: mov    rsi,QWORD PTR [rip+0x136b929]        # 3b0c750 <GameCore::Cache::Player::Culture::GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes) const+0x1341730>
    0x27a0e27: xor    edx,edx
    0x27a0e29: jmp    1e35640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0e20);
}

// XP2 pending 0x27a0e30
int32_t IPlayerCulture::lGetTouristsAt(lua_State * L) {
    /* XP2 assembly
    0x27a0e30: mov    rsi,QWORD PTR [rip+0x136ae31]        # 3b0bc68 <GameCore::Cache::Player::Culture::GetTouristsAt(int) const+0x1340c18>
    0x27a0e37: xor    edx,edx
    0x27a0e39: jmp    1f21bf0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Player::Culture::*)(int) const)@plt>
    */
    xp2::unimplemented(0x27a0e30);
}

// XP2 pending 0x27a0e40
int32_t IPlayerCulture::lGetTourismAt(lua_State * L) {
    /* XP2 assembly
    0x27a0e40: mov    rsi,QWORD PTR [rip+0x136b489]        # 3b0c2d0 <GameCore::Cache::Player::Culture::GetTourismAt(int) const+0x1341210>
    0x27a0e47: xor    edx,edx
    0x27a0e49: jmp    1f21bf0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Player::Culture::*)(int) const)@plt>
    */
    xp2::unimplemented(0x27a0e40);
}

// XP2 pending 0x27a0e50
int32_t IPlayerCulture::lIsDominantOver(lua_State * L) {
    /* XP2 assembly
    0x27a0e50: mov    rsi,QWORD PTR [rip+0x137d621]        # 3b1e478 <GameCore::Cache::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const+0x1353388>
    0x27a0e57: xor    edx,edx
    0x27a0e59: jmp    1f61d70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0e50);
}

// XP2 pending 0x27a0e60
int32_t IPlayerCulture::lGetAutoThemedBuilding(lua_State * L) {
    /* XP2 assembly
    0x27a0e60: mov    rsi,QWORD PTR [rip+0x1373af1]        # 3b14958 <GameCore::Cache::Player::Culture::GetAutoThemedBuilding() const+0x1349838>
    0x27a0e67: xor    edx,edx
    0x27a0e69: jmp    1f1d1c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<GameCore::BuildingTypes>(lua_State*, GameCore::BuildingTypes (GameCore::Cache::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x27a0e60);
}

// XP2 pending 0x27a0e70
int32_t IPlayerCulture::lIsCivicRevealed(lua_State * L) {
    /* XP2 assembly
    0x27a0e70: mov    rsi,QWORD PTR [rip+0x13751d1]        # 3b16048 <GameCore::Cache::Player::Culture::IsCivicRevealed(GameCore::CivicTypes) const+0x1374798>
    0x27a0e77: xor    edx,edx
    0x27a0e79: jmp    1e548d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x27a0e70);
}

// Linux XP2 RVA 0x279e930
const char* IPlayerCulture::GetTypeName() { return "CachePlayerCulture"; }

// Linux XP2 RVA 0x279f3e0
void IPlayerCulture::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
