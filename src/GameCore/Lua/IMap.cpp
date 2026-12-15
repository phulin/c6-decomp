#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2cc3280
GameCore::Map::Instance * IMap::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc3280: jmp    1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    */
    xp2::unimplemented(0x2cc3280);
}

// Linux XP2 RVA 0x2cc3290
void IMap::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lFindWater, "FindWater");
    RegisterMethod(L, lFindSecondContinent, "FindSecondContinent");
    RegisterMethod(L, lGetGridSize, "GetGridSize");
    RegisterMethod(L, lGetPlotCount, "GetPlotCount");
    RegisterMethod(L, lGetResourceCount, "GetResourceCount");
    RegisterMethod(L, lGetLandResourceCount, "GetLandResourceCount");
    RegisterMethod(L, lGetFeatureCount, "GetFeatureCount");
    RegisterMethod(L, lGetPlot, "GetPlot");
    RegisterMethod(L, lGetPlotByIndex, "GetPlotByIndex");
    RegisterMethod(L, lGetPlotXY, "GetPlotXY");
    RegisterMethod(L, lGetPlotLocation, "GetPlotLocation");
    RegisterMethod(L, lGetPlotIndex, "GetPlotIndex");
    RegisterMethod(L, lGetLandPlotCount, "GetLandPlotCount");
    RegisterMethod(L, lGetMapSize, "GetMapSize");
    RegisterMethod(L, lIsPlot, "IsPlot");
    RegisterMethod(L, lIsWrapX, "IsWrapX");
    RegisterMethod(L, lIsWrapY, "IsWrapY");
    RegisterMethod(L, lGetMaxPlotDistance, "GetMaxPlotDistance");
    RegisterMethod(L, lGetPlotDistance, "GetPlotDistance");
    RegisterMethod(L, lGetPlotXYWithRangeCheck, "GetPlotXYWithRangeCheck");
    RegisterMethod(L, lGetAdjacentPlot, "GetAdjacentPlot");
    RegisterMethod(L, lGetAdjacentPlots, "GetAdjacentPlots");
    RegisterMethod(L, lGetRingPlots, "GetRingPlots");
    RegisterMethod(L, lGetNeighborPlots, "GetNeighborPlots");
    RegisterMethod(L, lGetContinentsInUse, "GetContinentsInUse");
    RegisterMethod(L, lGetContinentPlots, "GetContinentPlots");
    RegisterMethod(L, lGetContinentCoastalPlots, "GetContinentCoastalPlots");
    RegisterMethod(L, lGetContinentPlotsWaterAvailability, "GetContinentPlotsWaterAvailability");
    RegisterMethod(L, lGetContinentPlotsAppeal, "GetContinentPlotsAppeal");
    RegisterMethod(L, lGetUnitsAt, "GetUnitsAt");
}

// Linux XP2 RVA 0x2cc3530
int32_t IMap::lFindWater(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1);
    const int range = int(luaL_checkinteger(L, 2));
    const bool fresh = lua_toboolean(L, 3);
    lua_pushboolean(L, ScriptMapBindings::Get(L).map.world.FindWater(&plot->plot, range, fresh));
    return 1;
}

// Linux XP2 RVA 0x2cc35a0
int32_t IMap::lFindSecondContinent(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1);
    const int range = int(luaL_checkinteger(L, 2));
    lua_pushboolean(L, ScriptMapBindings::Get(L).map.world.FindSecondContinent(&plot->plot, range));
    return 1;
}

// XP2 pending 0x2cc38c0
int32_t IMap::lGetPlotLocation(lua_State * L) {
    /* XP2 assembly
    0x2cc38c0: push   r15
    0x2cc38c2: push   r14
    0x2cc38c4: push   rbx
    0x2cc38c5: sub    rsp,0x10
    0x2cc38c9: mov    r14,rdi
    0x2cc38cc: lea    r15,[rsp+0x8]
    0x2cc38d1: mov    rdi,r15
    0x2cc38d4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cc38d9: xor    ebx,ebx
    0x2cc38db: mov    edx,0x1
    0x2cc38e0: xor    ecx,ecx
    0x2cc38e2: xor    r8d,r8d
    0x2cc38e5: mov    rdi,r14
    0x2cc38e8: mov    rsi,r15
    0x2cc38eb: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cc38f0: test   al,al
    0x2cc38f2: je     2cc3911
    0x2cc38f4: mov    esi,DWORD PTR [rsp+0x8]
    0x2cc38f8: mov    rdi,r14
    0x2cc38fb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc3900: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc3904: mov    rdi,r14
    0x2cc3907: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc390c: mov    ebx,0x2
    0x2cc3911: mov    eax,ebx
    0x2cc3913: add    rsp,0x10
    0x2cc3917: pop    rbx
    0x2cc3918: pop    r14
    0x2cc391a: pop    r15
    0x2cc391c: ret
    */
    xp2::unimplemented(0x2cc38c0);
}

// XP2 pending 0x2cc3920
int32_t IMap::lGetPlotIndex(lua_State * L) {
    /* XP2 assembly
    0x2cc3920: push   r14
    0x2cc3922: push   rbx
    0x2cc3923: push   rax
    0x2cc3924: mov    r14,rdi
    0x2cc3927: xor    ebx,ebx
    0x2cc3929: lea    rsi,[rsp+0x4]
    0x2cc392e: mov    edx,0x1
    0x2cc3933: xor    ecx,ecx
    0x2cc3935: xor    r8d,r8d
    0x2cc3938: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cc393d: test   al,al
    0x2cc393f: je     2cc3952
    0x2cc3941: mov    esi,DWORD PTR [rsp+0x4]
    0x2cc3945: mov    rdi,r14
    0x2cc3948: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc394d: mov    ebx,0x1
    0x2cc3952: mov    eax,ebx
    0x2cc3954: add    rsp,0x8
    0x2cc3958: pop    rbx
    0x2cc3959: pop    r14
    0x2cc395b: ret
    */
    xp2::unimplemented(0x2cc3920);
}

// Linux XP2 RVA 0x2cc3990
int32_t IMap::lGetMapSize(lua_State* L) {
    lua_pushinteger(L, int(ScriptMapBindings::Get(L).map.world.grid.GetMapSize()));
    return 1;
}

// XP2 pending 0x2cc39c0
int32_t IMap::lIsPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc39c0: push   rbp
    0x2cc39c1: push   r14
    0x2cc39c3: push   rbx
    0x2cc39c4: mov    rbx,rdi
    0x2cc39c7: mov    esi,0x1
    0x2cc39cc: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc39d1: mov    r14d,eax
    0x2cc39d4: mov    esi,0x2
    0x2cc39d9: mov    rdi,rbx
    0x2cc39dc: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc39e1: mov    ebp,eax
    0x2cc39e3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc39e8: mov    rdi,rax
    0x2cc39eb: mov    esi,r14d
    0x2cc39ee: mov    edx,ebp
    0x2cc39f0: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x2cc39f5: movzx  esi,al
    0x2cc39f8: mov    rdi,rbx
    0x2cc39fb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc3a00: mov    eax,0x1
    0x2cc3a05: pop    rbx
    0x2cc3a06: pop    r14
    0x2cc3a08: pop    rbp
    0x2cc3a09: ret
    */
    xp2::unimplemented(0x2cc39c0);
}

// XP2 pending 0x2cc3a10
int32_t IMap::lIsWrapX(lua_State * L) {
    /* XP2 assembly
    0x2cc3a10: push   rbx
    0x2cc3a11: mov    rbx,rdi
    0x2cc3a14: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc3a19: mov    rdi,rax
    0x2cc3a1c: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2cc3a21: movzx  esi,al
    0x2cc3a24: mov    rdi,rbx
    0x2cc3a27: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc3a2c: mov    eax,0x1
    0x2cc3a31: pop    rbx
    0x2cc3a32: ret
    */
    xp2::unimplemented(0x2cc3a10);
}

// XP2 pending 0x2cc3a40
int32_t IMap::lIsWrapY(lua_State * L) {
    /* XP2 assembly
    0x2cc3a40: push   rbx
    0x2cc3a41: mov    rbx,rdi
    0x2cc3a44: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc3a49: mov    rdi,rax
    0x2cc3a4c: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2cc3a51: movzx  esi,al
    0x2cc3a54: mov    rdi,rbx
    0x2cc3a57: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc3a5c: mov    eax,0x1
    0x2cc3a61: pop    rbx
    0x2cc3a62: ret
    */
    xp2::unimplemented(0x2cc3a40);
}

// XP2 pending 0x2cc3a70
int32_t IMap::lGetMaxPlotDistance(lua_State * L) {
    /* XP2 assembly
    0x2cc3a70: push   rbx
    0x2cc3a71: mov    rbx,rdi
    0x2cc3a74: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc3a79: mov    rdi,rax
    0x2cc3a7c: call   1e4a080 <GameCore::Map::IInstance::GetMaxPlotDistance() const@plt>
    0x2cc3a81: mov    rdi,rbx
    0x2cc3a84: mov    esi,eax
    0x2cc3a86: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc3a8b: mov    eax,0x1
    0x2cc3a90: pop    rbx
    0x2cc3a91: ret
    */
    xp2::unimplemented(0x2cc3a70);
}

// Linux XP2 RVA 0x2cc3aa0
int32_t IMap::lGetPlotDistance(lua_State* L) {
    const auto& grid = ScriptMapBindings::Get(L).map.world.grid;
    const int count = lua_gettop(L);
    if (count == 2) {
        const int first = int(lua_tointeger(L, 1)), second = int(lua_tointeger(L, 2));
        lua_pushinteger(L, grid.GetPlotDistance(first, second));
    } else if (count == 4) {
        const int x1 = int(lua_tointeger(L, 1)), y1 = int(lua_tointeger(L, 2));
        const int x2 = int(lua_tointeger(L, 3)), y2 = int(lua_tointeger(L, 4));
        lua_pushinteger(L, grid.GetPlotDistance(x1, y1, x2, y2));
    } else {
        lua_pushinteger(L, grid.GetGridWidth());
    }
    return 1;
}

// Linux XP2 RVA 0x2cc3b80
int32_t IMap::lGetPlotXYWithRangeCheck(lua_State* L) {
    const Simulation::PlotCoord origin{int(lua_tointeger(L, 1)), int(lua_tointeger(L, 2))};
    const int dx = int(lua_tointeger(L, 3)), dy = int(lua_tointeger(L, 4));
    const int range = int(lua_tointeger(L, 5));
    auto& host = ScriptMapBindings::Get(L);
    const auto* plot = host.map.world.grid.GetPlotFromDeltaWithRangeCheck(origin, dx, dy, range);
    IMapPlot::Push(L, host.PlotView(plot));
    return 1;
}

// XP2 pending 0x2cc3cb0
int32_t IMap::lGetAdjacentPlots(lua_State * L) {
    /* XP2 assembly
    0x2cc3cb0: push   rbp
    0x2cc3cb1: push   r15
    0x2cc3cb3: push   r14
    0x2cc3cb5: push   r12
    0x2cc3cb7: push   rbx
    0x2cc3cb8: mov    r14,rdi
    0x2cc3cbb: mov    ebx,0x1
    0x2cc3cc0: mov    esi,0x1
    0x2cc3cc5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3cca: mov    r15d,eax
    0x2cc3ccd: mov    esi,0x2
    0x2cc3cd2: mov    rdi,r14
    0x2cc3cd5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3cda: mov    r12d,eax
    0x2cc3cdd: mov    esi,0x6
    0x2cc3ce2: xor    edx,edx
    0x2cc3ce4: mov    rdi,r14
    0x2cc3ce7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc3cec: nop    DWORD PTR [rax+0x0]
    0x2cc3cf0: lea    ebp,[rbx-0x1]
    0x2cc3cf3: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc3cf8: mov    rdi,rax
    0x2cc3cfb: mov    esi,r15d
    0x2cc3cfe: mov    edx,r12d
    0x2cc3d01: mov    ecx,ebp
    0x2cc3d03: call   1f65220 <GameCore::Map::IInstance::GetAdjacentPlot(int, int, GameCore::DirectionTypes) const@plt>
    0x2cc3d08: mov    rdi,r14
    0x2cc3d0b: test   rax,rax
    0x2cc3d0e: je     2cc3d20
    0x2cc3d10: mov    rsi,rax
    0x2cc3d13: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cc3d18: jmp    2cc3d25
    0x2cc3d1a: nop    WORD PTR [rax+rax*1+0x0]
    0x2cc3d20: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2cc3d25: lea    ebp,[rbx+0x1]
    0x2cc3d28: mov    esi,0xfffffffe
    0x2cc3d2d: mov    rdi,r14
    0x2cc3d30: mov    edx,ebx
    0x2cc3d32: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc3d37: mov    ebx,ebp
    0x2cc3d39: cmp    ebp,0x7
    0x2cc3d3c: jne    2cc3cf0
    0x2cc3d3e: mov    eax,0x1
    0x2cc3d43: pop    rbx
    0x2cc3d44: pop    r12
    0x2cc3d46: pop    r14
    0x2cc3d48: pop    r15
    0x2cc3d4a: pop    rbp
    0x2cc3d4b: ret
    */
    xp2::unimplemented(0x2cc3cb0);
}

// XP2 pending 0x2cc3d50
int32_t IMap::lGetRingPlots(lua_State * L) {
    /* XP2 assembly
    0x2cc3d50: push   rbp
    0x2cc3d51: push   r15
    0x2cc3d53: push   r14
    0x2cc3d55: push   r13
    0x2cc3d57: push   r12
    0x2cc3d59: push   rbx
    0x2cc3d5a: sub    rsp,0x48
    0x2cc3d5e: mov    rbx,rdi
    0x2cc3d61: mov    esi,0x1
    0x2cc3d66: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3d6b: mov    r14d,eax
    0x2cc3d6e: mov    esi,0x2
    0x2cc3d73: mov    rdi,rbx
    0x2cc3d76: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3d7b: mov    r15d,eax
    0x2cc3d7e: mov    esi,0x3
    0x2cc3d83: mov    rdi,rbx
    0x2cc3d86: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3d8b: mov    r12d,eax
    0x2cc3d8e: xor    esi,esi
    0x2cc3d90: xor    edx,edx
    0x2cc3d92: mov    rdi,rbx
    0x2cc3d95: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc3d9a: mov    DWORD PTR [rsp+0xc],0x1
    0x2cc3da2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc3da7: mov    rbp,rax
    0x2cc3daa: lea    r13,[rsp+0x10]
    0x2cc3daf: lea    rdx,[rsp+0xc]
    0x2cc3db4: mov    rdi,r13
    0x2cc3db7: mov    rsi,rbx
    0x2cc3dba: call   2cc46e0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Lua::IMap::lGetRingPlots(lua_State*)::$_0, void>(GameCore::Lua::IMap::lGetRingPlots(lua_State*)::$_0)>
    0x2cc3dbf: mov    rdi,rbp
    0x2cc3dc2: mov    esi,r14d
    0x2cc3dc5: mov    edx,r15d
    0x2cc3dc8: mov    ecx,r12d
    0x2cc3dcb: mov    r8,r13
    0x2cc3dce: call   1e80880 <GameCore::Map::IInstance::IterateRing(int, int, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2cc3dd3: lea    rdi,[rsp+0x10]
    0x2cc3dd8: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2cc3ddd: mov    eax,0x1
    0x2cc3de2: add    rsp,0x48
    0x2cc3de6: pop    rbx
    0x2cc3de7: pop    r12
    0x2cc3de9: pop    r13
    0x2cc3deb: pop    r14
    0x2cc3ded: pop    r15
    0x2cc3def: pop    rbp
    0x2cc3df0: ret
    0x2cc3df1: mov    rbx,rax
    0x2cc3df4: lea    rdi,[rsp+0x10]
    0x2cc3df9: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2cc3dfe: mov    rdi,rbx
    0x2cc3e01: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cc3d50);
}

// XP2 pending 0x2cc3e10
int32_t IMap::lGetNeighborPlots(lua_State * L) {
    /* XP2 assembly
    0x2cc3e10: push   rbp
    0x2cc3e11: push   r15
    0x2cc3e13: push   r14
    0x2cc3e15: push   r13
    0x2cc3e17: push   r12
    0x2cc3e19: push   rbx
    0x2cc3e1a: sub    rsp,0x48
    0x2cc3e1e: mov    rbx,rdi
    0x2cc3e21: mov    esi,0x1
    0x2cc3e26: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3e2b: mov    r14d,eax
    0x2cc3e2e: mov    esi,0x2
    0x2cc3e33: mov    rdi,rbx
    0x2cc3e36: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3e3b: mov    r15d,eax
    0x2cc3e3e: mov    esi,0x3
    0x2cc3e43: mov    rdi,rbx
    0x2cc3e46: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc3e4b: mov    r12d,eax
    0x2cc3e4e: xor    esi,esi
    0x2cc3e50: xor    edx,edx
    0x2cc3e52: mov    rdi,rbx
    0x2cc3e55: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc3e5a: mov    DWORD PTR [rsp+0xc],0x1
    0x2cc3e62: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc3e67: mov    rbp,rax
    0x2cc3e6a: lea    r13,[rsp+0x10]
    0x2cc3e6f: lea    rdx,[rsp+0xc]
    0x2cc3e74: mov    rdi,r13
    0x2cc3e77: mov    rsi,rbx
    0x2cc3e7a: call   2cc4700 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1, void>(GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1)>
    0x2cc3e7f: mov    rdi,rbp
    0x2cc3e82: mov    esi,r14d
    0x2cc3e85: mov    edx,r15d
    0x2cc3e88: mov    ecx,r12d
    0x2cc3e8b: mov    r8,r13
    0x2cc3e8e: call   1e1b8d0 <GameCore::Map::IInstance::IterateNeighbors(int, int, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2cc3e93: lea    rdi,[rsp+0x10]
    0x2cc3e98: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2cc3e9d: mov    eax,0x1
    0x2cc3ea2: add    rsp,0x48
    0x2cc3ea6: pop    rbx
    0x2cc3ea7: pop    r12
    0x2cc3ea9: pop    r13
    0x2cc3eab: pop    r14
    0x2cc3ead: pop    r15
    0x2cc3eaf: pop    rbp
    0x2cc3eb0: ret
    0x2cc3eb1: mov    rbx,rax
    0x2cc3eb4: lea    rdi,[rsp+0x10]
    0x2cc3eb9: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2cc3ebe: mov    rdi,rbx
    0x2cc3ec1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cc3e10);
}

// Linux XP2 RVA 0x2cc3ed0
int32_t IMap::lGetContinentsInUse(lua_State* L) {
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return luaL_error(L, "Missing continent definitions.");
    const int count = int(Definitions::GetContinentDefinitions().GetCount());
    auto& world = ScriptMapBindings::Get(L).map.world;
    lua_createtable(L, count, 0);
    int next = 1;
    for (int i = 0; i < count; ++i) {
        if (!world.GetContinentInUse(ContinentTypes{i})) continue;
        lua_pushinteger(L, i);
        lua_rawseti(L, -2, next++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cc3f60
int32_t IMap::lGetContinentPlots(lua_State* L) {
    const int type = int(lua_tointeger(L, 1));
    const auto& world = ScriptMapBindings::Get(L).map.world;
    const int count = int(world.grid.GetPlotCount());
    lua_createtable(L, count, 0);
    int next = 1;
    for (int i = 0; i < count; ++i) {
        if (world.View(i).tile().GetContinentType() != type) continue;
        lua_pushinteger(L, i);
        lua_rawseti(L, -2, next++);
    }
    return 1;
}

// XP2 pending 0x2cc4010
int32_t IMap::lGetContinentCoastalPlots(lua_State * L) {
    /* XP2 assembly
    0x2cc4010: push   rbp
    0x2cc4011: push   r15
    0x2cc4013: push   r14
    0x2cc4015: push   r13
    0x2cc4017: push   r12
    0x2cc4019: push   rbx
    0x2cc401a: sub    rsp,0x38
    0x2cc401e: mov    r13,rdi
    0x2cc4021: mov    eax,0x1
    0x2cc4026: mov    QWORD PTR [rsp+0x8],rax
    0x2cc402b: mov    esi,0x1
    0x2cc4030: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc4035: mov    DWORD PTR [rsp],eax
    0x2cc4038: mov    esi,0x2
    0x2cc403d: mov    rdi,r13
    0x2cc4040: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc4045: mov    DWORD PTR [rsp+0x4],eax
    0x2cc4049: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc404e: mov    rcx,QWORD PTR [rax]
    0x2cc4051: mov    rdi,rax
    0x2cc4054: call   QWORD PTR [rcx+0xf8]
    0x2cc405a: mov    rbp,rax
    0x2cc405d: mov    rdi,rbp
    0x2cc4060: call   1e2b740 <eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>::begin()@plt>
    0x2cc4065: mov    r14,rax
    0x2cc4068: mov    rdi,rbp
    0x2cc406b: call   1ee4910 <eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>::end()@plt>
    0x2cc4070: mov    rdx,rsp
    0x2cc4073: mov    rdi,r14
    0x2cc4076: mov    rsi,rax
    0x2cc4079: call   2cc4720 <GameCore::Map::Continent::Instance* eastl::find_if<GameCore::Map::Continent::Instance*, GameCore::Lua::IMap::lGetContinentCoastalPlots(lua_State*)::$_2>(GameCore::Map::Continent::Instance*, GameCore::Map::Continent::Instance*, GameCore::Lua::IMap::lGetContinentCoastalPlots(lua_State*)::$_2)>
    0x2cc407e: mov    rdi,rax
    0x2cc4081: call   1f17020 <GameCore::Map::Continent::Instance::GetBoundaries() const@plt>
    0x2cc4086: mov    r15,rax
    0x2cc4089: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc408e: mov    esi,DWORD PTR [r15+0xc]
    0x2cc4092: mov    edx,DWORD PTR [r15]
    0x2cc4095: mov    ecx,DWORD PTR [r15+0x8]
    0x2cc4099: mov    rdi,rax
    0x2cc409c: mov    r8d,edx
    0x2cc409f: call   1eb8a80 <GameCore::Map::IInstance::GetPlotDistance(int, int, int, int) const@plt>
    0x2cc40a4: mov    rcx,rax
    0x2cc40a7: mov    QWORD PTR [rsp+0x20],rcx
    0x2cc40ac: lea    r12d,[rax+0x1]
    0x2cc40b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc40b5: mov    esi,DWORD PTR [r15+0xc]
    0x2cc40b9: mov    r8d,DWORD PTR [r15]
    0x2cc40bc: mov    edx,DWORD PTR [r15+0x4]
    0x2cc40c0: mov    rdi,rax
    0x2cc40c3: mov    ecx,esi
    0x2cc40c5: call   1eb8a80 <GameCore::Map::IInstance::GetPlotDistance(int, int, int, int) const@plt>
    0x2cc40ca: mov    ebx,eax
    0x2cc40cc: lea    esi,[rbx+0x1]
    0x2cc40cf: imul   esi,r12d
    0x2cc40d3: xor    ebp,ebp
    0x2cc40d5: xor    edx,edx
    0x2cc40d7: mov    QWORD PTR [rsp+0x10],r13
    0x2cc40dc: mov    rdi,r13
    0x2cc40df: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc40e4: mov    edx,DWORD PTR [r15+0x4]
    0x2cc40e8: mov    esi,DWORD PTR [r15+0xc]
    0x2cc40ec: lea    rdi,[rsp+0x28]
    0x2cc40f1: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2cc40f6: mov    QWORD PTR [rsp+0x18],rbx
    0x2cc40fb: test   ebx,ebx
    0x2cc40fd: js     2cc41ec
    0x2cc4103: lea    r15,[rsp+0x30]
    0x2cc4108: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cc4110: cmp    DWORD PTR [rsp+0x20],0x0
    0x2cc4115: js     2cc41dd
    0x2cc411b: xor    r13d,r13d
    0x2cc411e: xchg   ax,ax
    0x2cc4120: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc4125: mov    rbx,rax
    0x2cc4128: mov    rdi,r15
    0x2cc412b: lea    rsi,[rsp+0x28]
    0x2cc4130: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2cc4135: mov    rdi,rbx
    0x2cc4138: mov    rsi,r15
    0x2cc413b: mov    edx,r13d
    0x2cc413e: mov    ecx,ebp
    0x2cc4140: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2cc4145: mov    r14,rax
    0x2cc4148: test   r14,r14
    0x2cc414b: je     2cc41d0
    0x2cc4151: mov    rdi,r14
    0x2cc4154: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2cc4159: test   al,al
    0x2cc415b: je     2cc41d0
    0x2cc415d: mov    rdi,r14
    0x2cc4160: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x2cc4165: test   al,al
    0x2cc4167: jne    2cc41d0
    0x2cc4169: mov    rdi,r14
    0x2cc416c: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2cc4171: cmp    eax,0xf
    0x2cc4174: jne    2cc41d0
    0x2cc4176: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc417b: mov    edx,DWORD PTR [rsp]
    0x2cc417e: mov    rdi,rax
    0x2cc4181: mov    rsi,r14
    0x2cc4184: mov    ecx,DWORD PTR [rsp+0x4]
    0x2cc4188: call   1f8e1c0 <GameCore::Map::IInstance::IsNearContinent(GameCore::Map::Plot::Instance const*, GameCore::ContinentTypes, int) const@plt>
    0x2cc418d: test   al,al
    0x2cc418f: je     2cc41d0
    0x2cc4191: mov    rdi,r14
    0x2cc4194: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc4199: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cc419e: mov    rdi,rbx
    0x2cc41a1: mov    esi,eax
    0x2cc41a3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc41a8: mov    rdx,QWORD PTR [rsp+0x8]
    0x2cc41ad: lea    r14d,[rdx+0x1]
    0x2cc41b1: mov    esi,0xfffffffe
    0x2cc41b6: mov    rdi,rbx
    0x2cc41b9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc41be: mov    eax,r14d
    0x2cc41c1: mov    QWORD PTR [rsp+0x8],rax
    0x2cc41c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc41d0: add    r13d,0x1
    0x2cc41d4: cmp    r12d,r13d
    0x2cc41d7: jne    2cc4120
    0x2cc41dd: lea    eax,[rbp+0x1]
    0x2cc41e0: cmp    ebp,DWORD PTR [rsp+0x18]
    0x2cc41e4: mov    ebp,eax
    0x2cc41e6: jne    2cc4110
    0x2cc41ec: mov    eax,0x1
    0x2cc41f1: add    rsp,0x38
    0x2cc41f5: pop    rbx
    0x2cc41f6: pop    r12
    0x2cc41f8: pop    r13
    0x2cc41fa: pop    r14
    0x2cc41fc: pop    r15
    0x2cc41fe: pop    rbp
    0x2cc41ff: ret
    */
    xp2::unimplemented(0x2cc4010);
}

// XP2 pending 0x2cc4200
int32_t IMap::lGetContinentPlotsWaterAvailability(lua_State * L) {
    /* XP2 assembly
    0x2cc4200: push   rbp
    0x2cc4201: push   r15
    0x2cc4203: push   r14
    0x2cc4205: push   r13
    0x2cc4207: push   r12
    0x2cc4209: push   rbx
    0x2cc420a: sub    rsp,0x38
    0x2cc420e: mov    rbp,rdi
    0x2cc4211: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc4216: mov    rdi,rax
    0x2cc4219: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2cc421e: mov    ebx,eax
    0x2cc4220: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x2cc4225: mov    r14d,eax
    0x2cc4228: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc422d: mov    rdi,rax
    0x2cc4230: mov    esi,r14d
    0x2cc4233: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2cc4238: mov    r15,rax
    0x2cc423b: xor    edx,edx
    0x2cc423d: mov    rdi,rbp
    0x2cc4240: mov    esi,ebx
    0x2cc4242: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4247: xor    edx,edx
    0x2cc4249: mov    rdi,rbp
    0x2cc424c: mov    esi,ebx
    0x2cc424e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4253: xor    edx,edx
    0x2cc4255: mov    rdi,rbp
    0x2cc4258: mov    esi,ebx
    0x2cc425a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc425f: xor    edx,edx
    0x2cc4261: mov    QWORD PTR [rsp+0x10],rbp
    0x2cc4266: mov    rdi,rbp
    0x2cc4269: mov    esi,ebx
    0x2cc426b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4270: test   r14d,r14d
    0x2cc4273: js     2cc441b
    0x2cc4279: test   ebx,ebx
    0x2cc427b: jle    2cc441b
    0x2cc4281: xor    ebp,ebp
    0x2cc4283: mov    eax,0x1
    0x2cc4288: mov    QWORD PTR [rsp+0x20],rax
    0x2cc428d: mov    eax,0x1
    0x2cc4292: mov    QWORD PTR [rsp+0x18],rax
    0x2cc4297: mov    eax,0x1
    0x2cc429c: mov    QWORD PTR [rsp+0x28],rax
    0x2cc42a1: mov    eax,0x1
    0x2cc42a6: mov    QWORD PTR [rsp+0x30],rax
    0x2cc42ab: mov    DWORD PTR [rsp+0xc],ebx
    0x2cc42af: nop
    0x2cc42b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc42b5: mov    rcx,QWORD PTR [rax]
    0x2cc42b8: mov    rdi,rax
    0x2cc42bb: mov    esi,ebp
    0x2cc42bd: call   QWORD PTR [rcx+0x48]
    0x2cc42c0: mov    r13,rax
    0x2cc42c3: mov    rdi,r13
    0x2cc42c6: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2cc42cb: mov    r12d,eax
    0x2cc42ce: mov    rdi,r13
    0x2cc42d1: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2cc42d6: mov    r14d,eax
    0x2cc42d9: mov    rdi,r15
    0x2cc42dc: mov    esi,r12d
    0x2cc42df: mov    edx,r14d
    0x2cc42e2: call   1f60d20 <GameCore::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2cc42e7: test   al,al
    0x2cc42e9: je     2cc4410
    0x2cc42ef: mov    rdi,r15
    0x2cc42f2: mov    esi,r12d
    0x2cc42f5: mov    edx,r14d
    0x2cc42f8: call   1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2cc42fd: test   al,al
    0x2cc42ff: je     2cc4410
    0x2cc4305: mov    rdi,r13
    0x2cc4308: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2cc430d: test   eax,eax
    0x2cc430f: js     2cc4410
    0x2cc4315: mov    edi,0xffffffff
    0x2cc431a: mov    esi,r12d
    0x2cc431d: mov    edx,r14d
    0x2cc4320: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x2cc4325: cmp    eax,0x1
    0x2cc4328: jne    2cc436c
    0x2cc432a: mov    rdi,r13
    0x2cc432d: call   1fb9270 <GameCore::Map::Plot::Instance::IsFreshWater() const@plt>
    0x2cc4332: test   al,al
    0x2cc4334: je     2cc439f
    0x2cc4336: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cc433b: mov    rdi,rbx
    0x2cc433e: mov    esi,ebp
    0x2cc4340: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc4345: mov    rdx,QWORD PTR [rsp+0x28]
    0x2cc434a: lea    r14d,[rdx+0x1]
    0x2cc434e: mov    esi,0xfffffffb
    0x2cc4353: mov    rdi,rbx
    0x2cc4356: mov    ebx,DWORD PTR [rsp+0xc]
    0x2cc435a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc435f: mov    eax,r14d
    0x2cc4362: mov    QWORD PTR [rsp+0x28],rax
    0x2cc4367: jmp    2cc4410
    0x2cc436c: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cc4371: mov    rdi,rbx
    0x2cc4374: mov    esi,ebp
    0x2cc4376: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc437b: mov    rdx,QWORD PTR [rsp+0x30]
    0x2cc4380: lea    r14d,[rdx+0x1]
    0x2cc4384: mov    esi,0xfffffffe
    0x2cc4389: mov    rdi,rbx
    0x2cc438c: mov    ebx,DWORD PTR [rsp+0xc]
    0x2cc4390: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc4395: mov    eax,r14d
    0x2cc4398: mov    QWORD PTR [rsp+0x30],rax
    0x2cc439d: jmp    2cc4410
    0x2cc439f: mov    esi,0xffffffff
    0x2cc43a4: mov    rdi,r13
    0x2cc43a7: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2cc43ac: mov    r14d,eax
    0x2cc43af: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cc43b4: mov    rdi,rbx
    0x2cc43b7: mov    esi,ebp
    0x2cc43b9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc43be: test   r14b,r14b
    0x2cc43c1: je     2cc43e3
    0x2cc43c3: mov    rdx,QWORD PTR [rsp+0x18]
    0x2cc43c8: lea    r14d,[rdx+0x1]
    0x2cc43cc: mov    esi,0xfffffffc
    0x2cc43d1: mov    rdi,rbx
    0x2cc43d4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc43d9: mov    eax,r14d
    0x2cc43dc: mov    QWORD PTR [rsp+0x18],rax
    0x2cc43e1: jmp    2cc4401
    0x2cc43e3: mov    rdx,QWORD PTR [rsp+0x20]
    0x2cc43e8: lea    r14d,[rdx+0x1]
    0x2cc43ec: mov    esi,0xfffffffd
    0x2cc43f1: mov    rdi,rbx
    0x2cc43f4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc43f9: mov    eax,r14d
    0x2cc43fc: mov    QWORD PTR [rsp+0x20],rax
    0x2cc4401: mov    ebx,DWORD PTR [rsp+0xc]
    0x2cc4405: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc4410: add    ebp,0x1
    0x2cc4413: cmp    ebx,ebp
    0x2cc4415: jne    2cc42b0
    0x2cc441b: mov    eax,0x4
    0x2cc4420: add    rsp,0x38
    0x2cc4424: pop    rbx
    0x2cc4425: pop    r12
    0x2cc4427: pop    r13
    0x2cc4429: pop    r14
    0x2cc442b: pop    r15
    0x2cc442d: pop    rbp
    0x2cc442e: ret
    */
    xp2::unimplemented(0x2cc4200);
}

// XP2 pending 0x2cc4430
int32_t IMap::lGetContinentPlotsAppeal(lua_State * L) {
    /* XP2 assembly
    0x2cc4430: push   rbp
    0x2cc4431: push   r15
    0x2cc4433: push   r14
    0x2cc4435: push   r13
    0x2cc4437: push   r12
    0x2cc4439: push   rbx
    0x2cc443a: sub    rsp,0x38
    0x2cc443e: mov    r15,rdi
    0x2cc4441: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc4446: mov    rdi,rax
    0x2cc4449: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2cc444e: mov    ebx,eax
    0x2cc4450: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x2cc4455: mov    ebp,eax
    0x2cc4457: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc445c: mov    rdi,rax
    0x2cc445f: mov    esi,ebp
    0x2cc4461: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2cc4466: mov    r14,rax
    0x2cc4469: xor    edx,edx
    0x2cc446b: mov    rdi,r15
    0x2cc446e: mov    esi,ebx
    0x2cc4470: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4475: xor    edx,edx
    0x2cc4477: mov    rdi,r15
    0x2cc447a: mov    esi,ebx
    0x2cc447c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4481: xor    edx,edx
    0x2cc4483: mov    rdi,r15
    0x2cc4486: mov    esi,ebx
    0x2cc4488: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc448d: xor    edx,edx
    0x2cc448f: mov    rdi,r15
    0x2cc4492: mov    esi,ebx
    0x2cc4494: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc4499: xor    edx,edx
    0x2cc449b: mov    rdi,r15
    0x2cc449e: mov    DWORD PTR [rsp+0xc],ebx
    0x2cc44a2: mov    esi,ebx
    0x2cc44a4: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc44a9: test   ebp,ebp
    0x2cc44ab: js     2cc463d
    0x2cc44b1: cmp    DWORD PTR [rsp+0xc],0x0
    0x2cc44b6: jle    2cc463d
    0x2cc44bc: xor    ebp,ebp
    0x2cc44be: mov    eax,0x1
    0x2cc44c3: mov    QWORD PTR [rsp+0x18],rax
    0x2cc44c8: mov    eax,0x1
    0x2cc44cd: mov    QWORD PTR [rsp+0x20],rax
    0x2cc44d2: mov    eax,0x1
    0x2cc44d7: mov    QWORD PTR [rsp+0x28],rax
    0x2cc44dc: mov    eax,0x1
    0x2cc44e1: mov    QWORD PTR [rsp+0x30],rax
    0x2cc44e6: mov    eax,0x1
    0x2cc44eb: mov    QWORD PTR [rsp+0x10],rax
    0x2cc44f0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc44f5: mov    rcx,QWORD PTR [rax]
    0x2cc44f8: mov    rdi,rax
    0x2cc44fb: mov    esi,ebp
    0x2cc44fd: call   QWORD PTR [rcx+0x48]
    0x2cc4500: mov    r12,rax
    0x2cc4503: mov    rdi,r12
    0x2cc4506: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2cc450b: mov    r13d,eax
    0x2cc450e: mov    rdi,r12
    0x2cc4511: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2cc4516: mov    ebx,eax
    0x2cc4518: mov    rdi,r14
    0x2cc451b: mov    esi,r13d
    0x2cc451e: mov    edx,ebx
    0x2cc4520: call   1f60d20 <GameCore::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2cc4525: test   al,al
    0x2cc4527: jne    2cc453e
    0x2cc4529: mov    rdi,r14
    0x2cc452c: mov    esi,r13d
    0x2cc452f: mov    edx,ebx
    0x2cc4531: call   1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2cc4536: test   al,al
    0x2cc4538: je     2cc4630
    0x2cc453e: mov    rdi,r12
    0x2cc4541: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2cc4546: test   eax,eax
    0x2cc4548: js     2cc4630
    0x2cc454e: mov    rax,QWORD PTR [r12]
    0x2cc4552: mov    rdi,r12
    0x2cc4555: call   QWORD PTR [rax+0x30]
    0x2cc4558: mov    ebx,eax
    0x2cc455a: mov    rdi,r15
    0x2cc455d: mov    esi,ebp
    0x2cc455f: cmp    ebx,0x4
    0x2cc4562: jl     2cc4590
    0x2cc4564: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc4569: mov    rdx,QWORD PTR [rsp+0x30]
    0x2cc456e: lea    ebx,[rdx+0x1]
    0x2cc4571: mov    esi,0xfffffffa
    0x2cc4576: mov    rdi,r15
    0x2cc4579: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc457e: mov    eax,ebx
    0x2cc4580: mov    QWORD PTR [rsp+0x30],rax
    0x2cc4585: jmp    2cc4630
    0x2cc458a: nop    WORD PTR [rax+rax*1+0x0]
    0x2cc4590: cmp    ebx,0x2
    0x2cc4593: jl     2cc45b8
    0x2cc4595: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc459a: mov    rdx,QWORD PTR [rsp+0x28]
    0x2cc459f: lea    ebx,[rdx+0x1]
    0x2cc45a2: mov    esi,0xfffffffb
    0x2cc45a7: mov    rdi,r15
    0x2cc45aa: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc45af: mov    eax,ebx
    0x2cc45b1: mov    QWORD PTR [rsp+0x28],rax
    0x2cc45b6: jmp    2cc4630
    0x2cc45b8: cmp    ebx,0xffffffff
    0x2cc45bb: jl     2cc45e0
    0x2cc45bd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc45c2: mov    rdx,QWORD PTR [rsp+0x20]
    0x2cc45c7: lea    ebx,[rdx+0x1]
    0x2cc45ca: mov    esi,0xfffffffc
    0x2cc45cf: mov    rdi,r15
    0x2cc45d2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc45d7: mov    eax,ebx
    0x2cc45d9: mov    QWORD PTR [rsp+0x20],rax
    0x2cc45de: jmp    2cc4630
    0x2cc45e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc45e5: cmp    ebx,0xfffffffd
    0x2cc45e8: jl     2cc4608
    0x2cc45ea: mov    rdx,QWORD PTR [rsp+0x18]
    0x2cc45ef: lea    ebx,[rdx+0x1]
    0x2cc45f2: mov    esi,0xfffffffd
    0x2cc45f7: mov    rdi,r15
    0x2cc45fa: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc45ff: mov    eax,ebx
    0x2cc4601: mov    QWORD PTR [rsp+0x18],rax
    0x2cc4606: jmp    2cc4630
    0x2cc4608: mov    rdx,QWORD PTR [rsp+0x10]
    0x2cc460d: lea    ebx,[rdx+0x1]
    0x2cc4610: mov    esi,0xfffffffe
    0x2cc4615: mov    rdi,r15
    0x2cc4618: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc461d: mov    eax,ebx
    0x2cc461f: mov    QWORD PTR [rsp+0x10],rax
    0x2cc4624: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc4630: add    ebp,0x1
    0x2cc4633: cmp    DWORD PTR [rsp+0xc],ebp
    0x2cc4637: jne    2cc44f0
    0x2cc463d: mov    eax,0x5
    0x2cc4642: add    rsp,0x38
    0x2cc4646: pop    rbx
    0x2cc4647: pop    r12
    0x2cc4649: pop    r13
    0x2cc464b: pop    r14
    0x2cc464d: pop    r15
    0x2cc464f: pop    rbp
    0x2cc4650: ret
    */
    xp2::unimplemented(0x2cc4430);
}

// XP2 pending 0x2cc4660
int32_t IMap::lGetUnitsAt(lua_State * L) {
    /* XP2 assembly
    0x2cc4660: push   r15
    0x2cc4662: push   r14
    0x2cc4664: push   r12
    0x2cc4666: push   rbx
    0x2cc4667: push   rax
    0x2cc4668: mov    r14,rdi
    0x2cc466b: mov    rbx,rsp
    0x2cc466e: mov    rdi,rbx
    0x2cc4671: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cc4676: xor    r12d,r12d
    0x2cc4679: mov    edx,0x1
    0x2cc467e: xor    ecx,ecx
    0x2cc4680: xor    r8d,r8d
    0x2cc4683: mov    rdi,r14
    0x2cc4686: mov    rsi,rbx
    0x2cc4689: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cc468e: test   al,al
    0x2cc4690: je     2cc46d1
    0x2cc4692: call   1e42330 <GameCore::Lua::IMap::GetInstance(lua_State*, int)@plt>
    0x2cc4697: mov    r15,rax
    0x2cc469a: mov    rsi,rsp
    0x2cc469d: mov    rdi,r15
    0x2cc46a0: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2cc46a5: test   al,al
    0x2cc46a7: je     2cc46d1
    0x2cc46a9: mov    rax,QWORD PTR [r15]
    0x2cc46ac: mov    rdi,r15
    0x2cc46af: call   QWORD PTR [rax+0xc0]
    0x2cc46b5: mov    rsi,rsp
    0x2cc46b8: mov    rdi,rax
    0x2cc46bb: call   1ed2780 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&) const@plt>
    0x2cc46c0: mov    rdi,r14
    0x2cc46c3: mov    rsi,rax
    0x2cc46c6: call   1f9e900 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::Push(lua_State*, GameCore::Map::ComponentIDFixedVector*)@plt>
    0x2cc46cb: mov    r12d,0x1
    0x2cc46d1: mov    eax,r12d
    0x2cc46d4: add    rsp,0x8
    0x2cc46d8: pop    rbx
    0x2cc46d9: pop    r12
    0x2cc46db: pop    r14
    0x2cc46dd: pop    r15
    0x2cc46df: ret
    */
    xp2::unimplemented(0x2cc4660);
}

// XP2 pending 0x2cc4770
int32_t IMap::lGetVisibleContinentPlots(lua_State * L) {
    /* XP2 assembly
    0x2cc4770: push   rbp
    0x2cc4771: push   r15
    0x2cc4773: push   r14
    0x2cc4775: push   r13
    0x2cc4777: push   r12
    0x2cc4779: push   rbx
    0x2cc477a: sub    rsp,0x18
    0x2cc477e: mov    rbx,rdi
    0x2cc4781: mov    eax,0x1
    0x2cc4786: mov    QWORD PTR [rsp+0x8],rax
    0x2cc478b: mov    esi,0x1
    0x2cc4790: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc4795: mov    DWORD PTR [rsp+0x4],eax
    0x2cc4799: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc479e: mov    rdi,rax
    0x2cc47a1: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2cc47a6: mov    r14d,eax
    0x2cc47a9: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x2cc47ae: mov    ebp,eax
    0x2cc47b0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc47b5: mov    rdi,rax
    0x2cc47b8: mov    esi,ebp
    0x2cc47ba: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2cc47bf: mov    r13,rax
    0x2cc47c2: xor    ebp,ebp
    0x2cc47c4: xor    edx,edx
    0x2cc47c6: mov    QWORD PTR [rsp+0x10],rbx
    0x2cc47cb: mov    rdi,rbx
    0x2cc47ce: mov    ebx,r14d
    0x2cc47d1: mov    esi,ebx
    0x2cc47d3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc47d8: test   ebx,ebx
    0x2cc47da: jle    2cc4879
    0x2cc47e0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc47e5: mov    rcx,QWORD PTR [rax]
    0x2cc47e8: mov    rdi,rax
    0x2cc47eb: mov    esi,ebp
    0x2cc47ed: call   QWORD PTR [rcx+0x48]
    0x2cc47f0: mov    r15,rax
    0x2cc47f3: mov    rdi,r15
    0x2cc47f6: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2cc47fb: mov    r14d,eax
    0x2cc47fe: mov    rdi,r15
    0x2cc4801: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2cc4806: mov    r12d,eax
    0x2cc4809: mov    rdi,r13
    0x2cc480c: mov    esi,r14d
    0x2cc480f: mov    edx,r12d
    0x2cc4812: call   1f60d20 <GameCore::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2cc4817: test   al,al
    0x2cc4819: jne    2cc482d
    0x2cc481b: mov    rdi,r13
    0x2cc481e: mov    esi,r14d
    0x2cc4821: mov    edx,r12d
    0x2cc4824: call   1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2cc4829: test   al,al
    0x2cc482b: je     2cc486e
    0x2cc482d: mov    rdi,r15
    0x2cc4830: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2cc4835: cmp    eax,DWORD PTR [rsp+0x4]
    0x2cc4839: jne    2cc486e
    0x2cc483b: mov    r15d,ebx
    0x2cc483e: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cc4843: mov    rdi,rbx
    0x2cc4846: mov    esi,ebp
    0x2cc4848: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc484d: mov    rdx,QWORD PTR [rsp+0x8]
    0x2cc4852: lea    r14d,[rdx+0x1]
    0x2cc4856: mov    esi,0xfffffffe
    0x2cc485b: mov    rdi,rbx
    0x2cc485e: mov    ebx,r15d
    0x2cc4861: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc4866: mov    eax,r14d
    0x2cc4869: mov    QWORD PTR [rsp+0x8],rax
    0x2cc486e: add    ebp,0x1
    0x2cc4871: cmp    ebx,ebp
    0x2cc4873: jne    2cc47e0
    0x2cc4879: mov    eax,0x1
    0x2cc487e: add    rsp,0x18
    0x2cc4882: pop    rbx
    0x2cc4883: pop    r12
    0x2cc4885: pop    r13
    0x2cc4887: pop    r14
    0x2cc4889: pop    r15
    0x2cc488b: pop    rbp
    0x2cc488c: ret
    */
    xp2::unimplemented(0x2cc4770);
}

// Linux XP2 RVA 0x2ce9060
const char* IMap::GetInstanceName() { return "Map"; }

} // namespace GameCore::Lua
