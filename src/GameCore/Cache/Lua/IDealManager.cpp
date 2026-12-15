#include "GameCore/Cache/Lua/IDealManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780050
void IDealManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IDealManager>();
    RegisterMethods(L);
}

// XP2 pending 0x27800c0
GameCore::Cache::Diplomacy::Deal::Manager * IDealManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27800c0: xor    eax,eax
    0x27800c2: ret
    */
    xp2::unimplemented(0x27800c0);
}

// Linux XP2 RVA 0x27800d0
void IDealManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetWorkingDeal, "GetWorkingDeal");
    RegisterMethod(L, lEditWorkingDeal, "EditWorkingDeal");
    RegisterMethod(L, lClearWorkingDeal, "ClearWorkingDeal");
    RegisterMethod(L, lCopyIncomingToOutgoingWorkingDeal, "CopyIncomingToOutgoingWorkingDeal");
    RegisterMethod(L, lSendWorkingDeal, "SendWorkingDeal");
    RegisterMethod(L, lHasPendingDeal, "HasPendingDeal");
    RegisterMethod(L, lAreWorkingDealsEqual, "AreWorkingDealsEqual");
    RegisterMethod(L, lGetPossibleDealItems, "GetPossibleDealItems");
    RegisterMethod(L, lViewPendingDeal, "ViewPendingDeal");
    RegisterMethod(L, lGetPlayerDeals, "GetPlayerDeals");
}

// XP2 pending 0x27801c0
int32_t IDealManager::lGetWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801c0: jmp    1fb8e18 <GameCore::Lua::IDealManager::lGetWorkingDeal(lua_State*)@plt>
    */
    xp2::unimplemented(0x27801c0);
}

// XP2 pending 0x27801d0
int32_t IDealManager::lEditWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801d0: jmp    1fb8e18 <GameCore::Lua::IDealManager::lGetWorkingDeal(lua_State*)@plt>
    */
    xp2::unimplemented(0x27801d0);
}

// XP2 pending 0x27801e0
int32_t IDealManager::lClearWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801e0: jmp    1fb9300 <GameCore::Lua::IDealManager::lClearWorkingDeal(lua_State*)@plt>
    */
    xp2::unimplemented(0x27801e0);
}

// XP2 pending 0x27801f0
int32_t IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x27801f0: jmp    1fb8938 <GameCore::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State*)@plt>
    */
    xp2::unimplemented(0x27801f0);
}

// XP2 pending 0x2780200
int32_t IDealManager::lSendWorkingDeal(lua_State * L) {
    /* XP2 assembly
    0x2780200: jmp    1fb8d50 <GameCore::Lua::IDealManager::lSendWorkingDeal(lua_State*)@plt>
    */
    xp2::unimplemented(0x2780200);
}

// XP2 pending 0x2780210
int32_t IDealManager::lHasPendingDeal(lua_State * L) {
    /* XP2 assembly
    0x2780210: jmp    1fb8b68 <GameCore::Lua::IDealManager::lHasPendingDeal(lua_State*)@plt>
    */
    xp2::unimplemented(0x2780210);
}

// XP2 pending 0x2780220
int32_t IDealManager::lAreWorkingDealsEqual(lua_State * L) {
    /* XP2 assembly
    0x2780220: jmp    1fb9588 <GameCore::Lua::IDealManager::lAreWorkingDealsEqual(lua_State*)@plt>
    */
    xp2::unimplemented(0x2780220);
}

// XP2 pending 0x2780230
int32_t IDealManager::lGetPossibleDealItems(lua_State * L) {
    /* XP2 assembly
    0x2780230: jmp    1fb8e90 <GameCore::Lua::IDealManager::lGetPossibleDealItems(lua_State*)@plt>
    */
    xp2::unimplemented(0x2780230);
}

// XP2 pending 0x2780240
int32_t IDealManager::lViewPendingDeal(lua_State * L) {
    /* XP2 assembly
    0x2780240: push   rbp
    0x2780241: push   rbx
    0x2780242: push   rax
    0x2780243: mov    rbx,rdi
    0x2780246: mov    esi,0x1
    0x278024b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780250: mov    ebp,eax
    0x2780252: mov    esi,0x2
    0x2780257: mov    rdi,rbx
    0x278025a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278025f: mov    edi,ebp
    0x2780261: mov    esi,eax
    0x2780263: call   1f7e200 <GameCore::Cache::Diplomacy::Deal::Manager::ViewPendingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2780268: movzx  esi,al
    0x278026b: mov    rdi,rbx
    0x278026e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2780273: mov    eax,0x1
    0x2780278: add    rsp,0x8
    0x278027c: pop    rbx
    0x278027d: pop    rbp
    0x278027e: ret
    */
    xp2::unimplemented(0x2780240);
}

// XP2 pending 0x2780280
int32_t IDealManager::lGetPlayerDeals(lua_State * L) {
    /* XP2 assembly
    0x2780280: jmp    1fb8f00 <GameCore::Lua::IDealManager::lGetPlayerDeals(lua_State*)@plt>
    */
    xp2::unimplemented(0x2780280);
}

// Linux XP2 RVA 0x2780290
IDealManager::IDealManager() = default;

// Linux XP2 RVA 0x27803a0
const char* IDealManager::GetInstanceName() { return "DealManager"; }

} // namespace GameCore::Cache::Lua
