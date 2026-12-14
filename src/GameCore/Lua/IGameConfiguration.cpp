#include "GameCore/Lua/IGameConfiguration.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2cb7530
GameCore::Configuration::Game::Instance * IGameConfiguration::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cb7530: push   rax
    0x2cb7531: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7536: mov    rdi,rax
    0x2cb7539: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb753e: pop    rcx
    0x2cb753f: ret
    */
    xp2::unimplemented(0x2cb7530);
}

// Linux XP2 RVA 0x2cb7540
void IGameConfiguration::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetValue, "GetValue");
    RegisterMethod(L, lGetStartTurn, "GetStartTurn");
    RegisterMethod(L, lGetStartYear, "GetStartYear");
    RegisterMethod(L, lGetMaxTurns, "GetMaxTurns");
    RegisterMethod(L, lGetTurnTimerType, "GetTurnTimerType");
    RegisterMethod(L, lGetGameSpeedType, "GetGameSpeedType");
    RegisterMethod(L, lGetStartEra, "GetStartEra");
    RegisterMethod(L, lIsAnyMultiplayer, "IsAnyMultiplayer");
    RegisterMethod(L, lIsNetworkMultiplayer, "IsNetworkMultiplayer");
}

// XP2 pending 0x2cb7610
int32_t IGameConfiguration::lGetValue(lua_State * L) {
    /* XP2 assembly
    0x2cb7610: push   rbp
    0x2cb7611: push   r14
    0x2cb7613: push   rbx
    0x2cb7614: mov    rbx,rdi
    0x2cb7617: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb761c: mov    rdi,rax
    0x2cb761f: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7624: mov    r14,rax
    0x2cb7627: mov    esi,0x1
    0x2cb762c: mov    rdi,rbx
    0x2cb762f: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cb7634: mov    esi,0x1
    0x2cb7639: mov    rdi,rbx
    0x2cb763c: test   eax,eax
    0x2cb763e: je     2cb7647
    0x2cb7640: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb7645: jmp    2cb766c
    0x2cb7647: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2cb764c: xor    ebp,ebp
    0x2cb764e: test   eax,eax
    0x2cb7650: je     2cb76a9
    0x2cb7652: mov    esi,0x1
    0x2cb7657: mov    rdi,rbx
    0x2cb765a: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb765f: cmp    BYTE PTR [rax],0x0
    0x2cb7662: je     2cb76a9
    0x2cb7664: mov    rdi,rax
    0x2cb7667: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb766c: mov    ebp,eax
    0x2cb766e: mov    rdi,r14
    0x2cb7671: call   1f56080 <GameCore::Configuration::Game::Instance::GetGameValues() const@plt>
    0x2cb7676: mov    rcx,QWORD PTR [rax]
    0x2cb7679: mov    rdi,rax
    0x2cb767c: mov    esi,ebp
    0x2cb767e: call   QWORD PTR [rcx+0x60]
    0x2cb7681: mov    rbp,rax
    0x2cb7684: test   rbp,rbp
    0x2cb7687: je     2cb76a7
    0x2cb7689: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2cb768e: mov    rcx,QWORD PTR [rax]
    0x2cb7691: mov    rdi,rax
    0x2cb7694: mov    rsi,rbx
    0x2cb7697: mov    rdx,rbp
    0x2cb769a: call   QWORD PTR [rcx+0xa0]
    0x2cb76a0: mov    ebp,0x1
    0x2cb76a5: jmp    2cb76a9
    0x2cb76a7: xor    ebp,ebp
    0x2cb76a9: mov    eax,ebp
    0x2cb76ab: pop    rbx
    0x2cb76ac: pop    r14
    0x2cb76ae: pop    rbp
    0x2cb76af: ret
    */
    xp2::unimplemented(0x2cb7610);
}

// XP2 pending 0x2cb76b0
int32_t IGameConfiguration::lGetStartTurn(lua_State * L) {
    /* XP2 assembly
    0x2cb76b0: push   rbx
    0x2cb76b1: mov    rbx,rdi
    0x2cb76b4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb76b9: mov    rdi,rax
    0x2cb76bc: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb76c1: mov    rdi,rax
    0x2cb76c4: call   1f7e670 <GameCore::Configuration::Game::Instance::GetStartTurn() const@plt>
    0x2cb76c9: mov    rdi,rbx
    0x2cb76cc: mov    esi,eax
    0x2cb76ce: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb76d3: mov    eax,0x1
    0x2cb76d8: pop    rbx
    0x2cb76d9: ret
    */
    xp2::unimplemented(0x2cb76b0);
}

// XP2 pending 0x2cb76e0
int32_t IGameConfiguration::lGetStartYear(lua_State * L) {
    /* XP2 assembly
    0x2cb76e0: push   rbx
    0x2cb76e1: mov    rbx,rdi
    0x2cb76e4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb76e9: mov    rdi,rax
    0x2cb76ec: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb76f1: mov    rdi,rax
    0x2cb76f4: call   1f80960 <GameCore::Configuration::Game::Instance::GetStartYear() const@plt>
    0x2cb76f9: mov    rdi,rbx
    0x2cb76fc: mov    esi,eax
    0x2cb76fe: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7703: mov    eax,0x1
    0x2cb7708: pop    rbx
    0x2cb7709: ret
    */
    xp2::unimplemented(0x2cb76e0);
}

// XP2 pending 0x2cb7710
int32_t IGameConfiguration::lGetMaxTurns(lua_State * L) {
    /* XP2 assembly
    0x2cb7710: push   rbx
    0x2cb7711: mov    rbx,rdi
    0x2cb7714: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7719: mov    rdi,rax
    0x2cb771c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7721: mov    rdi,rax
    0x2cb7724: call   1e94db0 <GameCore::Configuration::Game::Instance::GetMaxTurns() const@plt>
    0x2cb7729: mov    rdi,rbx
    0x2cb772c: mov    esi,eax
    0x2cb772e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7733: mov    eax,0x1
    0x2cb7738: pop    rbx
    0x2cb7739: ret
    */
    xp2::unimplemented(0x2cb7710);
}

// XP2 pending 0x2cb7740
int32_t IGameConfiguration::lGetTurnTimerType(lua_State * L) {
    /* XP2 assembly
    0x2cb7740: push   rbx
    0x2cb7741: mov    rbx,rdi
    0x2cb7744: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7749: mov    rdi,rax
    0x2cb774c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7751: mov    rdi,rax
    0x2cb7754: call   1e28330 <GameCore::Configuration::Game::Instance::GetTurnTimerType() const@plt>
    0x2cb7759: mov    rdi,rbx
    0x2cb775c: mov    esi,eax
    0x2cb775e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7763: mov    eax,0x1
    0x2cb7768: pop    rbx
    0x2cb7769: ret
    */
    xp2::unimplemented(0x2cb7740);
}

// XP2 pending 0x2cb7770
int32_t IGameConfiguration::lGetGameSpeedType(lua_State * L) {
    /* XP2 assembly
    0x2cb7770: push   rbx
    0x2cb7771: mov    rbx,rdi
    0x2cb7774: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7779: mov    rdi,rax
    0x2cb777c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7781: mov    rdi,rax
    0x2cb7784: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x2cb7789: mov    rdi,rbx
    0x2cb778c: mov    esi,eax
    0x2cb778e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7793: mov    eax,0x1
    0x2cb7798: pop    rbx
    0x2cb7799: ret
    */
    xp2::unimplemented(0x2cb7770);
}

// XP2 pending 0x2cb77a0
int32_t IGameConfiguration::lGetStartEra(lua_State * L) {
    /* XP2 assembly
    0x2cb77a0: push   rbx
    0x2cb77a1: mov    rbx,rdi
    0x2cb77a4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb77a9: mov    rdi,rax
    0x2cb77ac: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb77b1: mov    rdi,rax
    0x2cb77b4: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x2cb77b9: mov    rdi,rbx
    0x2cb77bc: mov    esi,eax
    0x2cb77be: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb77c3: mov    eax,0x1
    0x2cb77c8: pop    rbx
    0x2cb77c9: ret
    */
    xp2::unimplemented(0x2cb77a0);
}

// XP2 pending 0x2cb77d0
int32_t IGameConfiguration::lIsAnyMultiplayer(lua_State * L) {
    /* XP2 assembly
    0x2cb77d0: push   rbx
    0x2cb77d1: mov    rbx,rdi
    0x2cb77d4: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb77d9: mov    rdi,rax
    0x2cb77dc: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb77e1: mov    rdi,rax
    0x2cb77e4: call   1f1e8d0 <GameCore::Configuration::Game::Instance::IsAnyMultiplayer() const@plt>
    0x2cb77e9: movzx  esi,al
    0x2cb77ec: mov    rdi,rbx
    0x2cb77ef: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb77f4: mov    eax,0x1
    0x2cb77f9: pop    rbx
    0x2cb77fa: ret
    */
    xp2::unimplemented(0x2cb77d0);
}

// XP2 pending 0x2cb7800
int32_t IGameConfiguration::lIsNetworkMultiplayer(lua_State * L) {
    /* XP2 assembly
    0x2cb7800: push   rbx
    0x2cb7801: mov    rbx,rdi
    0x2cb7804: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7809: mov    rdi,rax
    0x2cb780c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7811: mov    rdi,rax
    0x2cb7814: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x2cb7819: movzx  esi,al
    0x2cb781c: mov    rdi,rbx
    0x2cb781f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb7824: mov    eax,0x1
    0x2cb7829: pop    rbx
    0x2cb782a: ret
    */
    xp2::unimplemented(0x2cb7800);
}

// XP2 pending 0x2cb7830
int32_t IGameConfiguration::lIsHotseat(lua_State * L) {
    /* XP2 assembly
    0x2cb7830: push   rbx
    0x2cb7831: mov    rbx,rdi
    0x2cb7834: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7839: mov    rdi,rax
    0x2cb783c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7841: mov    rdi,rax
    0x2cb7844: call   1f4b900 <GameCore::Configuration::Game::Instance::IsHotseat() const@plt>
    0x2cb7849: movzx  esi,al
    0x2cb784c: mov    rdi,rbx
    0x2cb784f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb7854: mov    eax,0x1
    0x2cb7859: pop    rbx
    0x2cb785a: ret
    */
    xp2::unimplemented(0x2cb7830);
}

// XP2 pending 0x2cb7860
int32_t IGameConfiguration::lIsLAN(lua_State * L) {
    /* XP2 assembly
    0x2cb7860: push   rbx
    0x2cb7861: mov    rbx,rdi
    0x2cb7864: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cb7869: mov    rdi,rax
    0x2cb786c: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cb7871: mov    rdi,rax
    0x2cb7874: call   1e58040 <GameCore::Configuration::Game::Instance::IsLAN() const@plt>
    0x2cb7879: movzx  esi,al
    0x2cb787c: mov    rdi,rbx
    0x2cb787f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb7884: mov    eax,0x1
    0x2cb7889: pop    rbx
    0x2cb788a: ret
    */
    xp2::unimplemented(0x2cb7860);
}

} // namespace GameCore::Lua
