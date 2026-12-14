#include "GameCore/Lua/IMapArea.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc4d60
void IMapArea::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsNone", lIsNone);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetPlotCount", lGetPlotCount);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverEdgeCount", lGetRiverEdgeCount);
    GameCore::Lua::detail::setMethod(L, t, "IsWater", lIsWater);
    GameCore::Lua::detail::setMethod(L, t, "IsMountains", lIsMountains);
    GameCore::Lua::detail::setMethod(L, t, "IsCanyons", lIsCanyons);
    GameCore::Lua::detail::setMethod(L, t, "HasNoFlatCoast", lHasNoFlatCoast);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceCount", lGetResourceCount);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalResources", lGetTotalResources);
    GameCore::Lua::detail::setMethod(L, t, "GetImprovementCount", lGetImprovementCount);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalImprovements", lGetTotalImprovements);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalNaturalWonders", lGetTotalNaturalWonders);
    GameCore::Lua::detail::setMethod(L, t, "GetBoundaries", lGetBoundaries);
}

// XP2 pending 0x2cc4fe0
int32_t IMapArea::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2cc4fe0: push   rbx
    0x2cc4fe1: mov    rbx,rdi
    0x2cc4fe4: xor    esi,esi
    0x2cc4fe6: mov    edx,0x1
    0x2cc4feb: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc4ff0: xor    esi,esi
    0x2cc4ff2: test   rax,rax
    0x2cc4ff5: setne  sil
    0x2cc4ff9: mov    rdi,rbx
    0x2cc4ffc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5001: mov    eax,0x1
    0x2cc5006: pop    rbx
    0x2cc5007: ret
    */
    xp2::unimplemented(0x2cc4fe0);
}

// XP2 pending 0x2cc5010
int32_t IMapArea::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2cc5010: push   rbx
    0x2cc5011: mov    rbx,rdi
    0x2cc5014: mov    esi,0x1
    0x2cc5019: mov    edx,0x1
    0x2cc501e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5023: mov    rdi,rax
    0x2cc5026: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2cc502b: mov    rdi,rbx
    0x2cc502e: mov    esi,eax
    0x2cc5030: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5035: mov    eax,0x1
    0x2cc503a: pop    rbx
    0x2cc503b: ret
    */
    xp2::unimplemented(0x2cc5010);
}

// XP2 pending 0x2cc5040
int32_t IMapArea::lGetPlotCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5040: push   rbx
    0x2cc5041: mov    rbx,rdi
    0x2cc5044: mov    esi,0x1
    0x2cc5049: mov    edx,0x1
    0x2cc504e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5053: mov    rdi,rax
    0x2cc5056: call   1f62040 <GameCore::Map::Area::Instance::GetPlotCount() const@plt>
    0x2cc505b: mov    rdi,rbx
    0x2cc505e: mov    esi,eax
    0x2cc5060: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5065: mov    eax,0x1
    0x2cc506a: pop    rbx
    0x2cc506b: ret
    */
    xp2::unimplemented(0x2cc5040);
}

// XP2 pending 0x2cc5070
int32_t IMapArea::lGetRiverEdgeCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5070: push   rbx
    0x2cc5071: mov    rbx,rdi
    0x2cc5074: mov    esi,0x1
    0x2cc5079: mov    edx,0x1
    0x2cc507e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5083: mov    rdi,rax
    0x2cc5086: call   1f80b90 <GameCore::Map::Area::Instance::GetRiverEdgeCount() const@plt>
    0x2cc508b: mov    rdi,rbx
    0x2cc508e: mov    esi,eax
    0x2cc5090: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5095: mov    eax,0x1
    0x2cc509a: pop    rbx
    0x2cc509b: ret
    */
    xp2::unimplemented(0x2cc5070);
}

// XP2 pending 0x2cc50a0
int32_t IMapArea::lIsWater(lua_State * L) {
    /* XP2 assembly
    0x2cc50a0: push   rbx
    0x2cc50a1: mov    rbx,rdi
    0x2cc50a4: mov    esi,0x1
    0x2cc50a9: mov    edx,0x1
    0x2cc50ae: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc50b3: mov    rdi,rax
    0x2cc50b6: call   1e09db0 <GameCore::Map::Area::Instance::IsWater() const@plt>
    0x2cc50bb: movzx  esi,al
    0x2cc50be: mov    rdi,rbx
    0x2cc50c1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc50c6: mov    eax,0x1
    0x2cc50cb: pop    rbx
    0x2cc50cc: ret
    */
    xp2::unimplemented(0x2cc50a0);
}

// XP2 pending 0x2cc50d0
int32_t IMapArea::lIsMountains(lua_State * L) {
    /* XP2 assembly
    0x2cc50d0: push   rbx
    0x2cc50d1: mov    rbx,rdi
    0x2cc50d4: mov    esi,0x1
    0x2cc50d9: mov    edx,0x1
    0x2cc50de: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc50e3: mov    rdi,rax
    0x2cc50e6: call   1edb140 <GameCore::Map::Area::Instance::IsMountains() const@plt>
    0x2cc50eb: movzx  esi,al
    0x2cc50ee: mov    rdi,rbx
    0x2cc50f1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc50f6: mov    eax,0x1
    0x2cc50fb: pop    rbx
    0x2cc50fc: ret
    */
    xp2::unimplemented(0x2cc50d0);
}

// XP2 pending 0x2cc5100
int32_t IMapArea::lIsCanyons(lua_State * L) {
    /* XP2 assembly
    0x2cc5100: push   rbx
    0x2cc5101: mov    rbx,rdi
    0x2cc5104: mov    esi,0x1
    0x2cc5109: mov    edx,0x1
    0x2cc510e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5113: mov    rdi,rax
    0x2cc5116: call   1efa910 <GameCore::Map::Area::Instance::IsCanyons() const@plt>
    0x2cc511b: movzx  esi,al
    0x2cc511e: mov    rdi,rbx
    0x2cc5121: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5126: mov    eax,0x1
    0x2cc512b: pop    rbx
    0x2cc512c: ret
    */
    xp2::unimplemented(0x2cc5100);
}

// XP2 pending 0x2cc5130
int32_t IMapArea::lHasNoFlatCoast(lua_State * L) {
    /* XP2 assembly
    0x2cc5130: push   rbx
    0x2cc5131: mov    rbx,rdi
    0x2cc5134: mov    esi,0x1
    0x2cc5139: mov    edx,0x1
    0x2cc513e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5143: mov    rdi,rax
    0x2cc5146: call   1f75ea0 <GameCore::Map::Area::Instance::HasNoFlatCoast() const@plt>
    0x2cc514b: movzx  esi,al
    0x2cc514e: mov    rdi,rbx
    0x2cc5151: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5156: mov    eax,0x1
    0x2cc515b: pop    rbx
    0x2cc515c: ret
    */
    xp2::unimplemented(0x2cc5130);
}

// XP2 pending 0x2cc5160
int32_t IMapArea::lGetResourceCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5160: push   r14
    0x2cc5162: push   rbx
    0x2cc5163: push   rax
    0x2cc5164: mov    rbx,rdi
    0x2cc5167: mov    esi,0x1
    0x2cc516c: mov    edx,0x1
    0x2cc5171: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5176: mov    r14,rax
    0x2cc5179: mov    esi,0x2
    0x2cc517e: mov    rdi,rbx
    0x2cc5181: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc5186: mov    rdi,r14
    0x2cc5189: mov    esi,eax
    0x2cc518b: call   1f43e70 <GameCore::Map::Area::Instance::GetResourceCount(GameCore::ResourceTypes) const@plt>
    0x2cc5190: mov    rdi,rbx
    0x2cc5193: mov    esi,eax
    0x2cc5195: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc519a: mov    eax,0x1
    0x2cc519f: add    rsp,0x8
    0x2cc51a3: pop    rbx
    0x2cc51a4: pop    r14
    0x2cc51a6: ret
    */
    xp2::unimplemented(0x2cc5160);
}

// XP2 pending 0x2cc51b0
int32_t IMapArea::lGetTotalResources(lua_State * L) {
    /* XP2 assembly
    0x2cc51b0: push   rbx
    0x2cc51b1: mov    rbx,rdi
    0x2cc51b4: mov    esi,0x1
    0x2cc51b9: mov    edx,0x1
    0x2cc51be: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc51c3: mov    rdi,rax
    0x2cc51c6: call   1ea8900 <GameCore::Map::Area::Instance::GetTotalResources() const@plt>
    0x2cc51cb: mov    rdi,rbx
    0x2cc51ce: mov    esi,eax
    0x2cc51d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc51d5: mov    eax,0x1
    0x2cc51da: pop    rbx
    0x2cc51db: ret
    */
    xp2::unimplemented(0x2cc51b0);
}

// XP2 pending 0x2cc51e0
int32_t IMapArea::lGetImprovementCount(lua_State * L) {
    /* XP2 assembly
    0x2cc51e0: push   r14
    0x2cc51e2: push   rbx
    0x2cc51e3: push   rax
    0x2cc51e4: mov    rbx,rdi
    0x2cc51e7: mov    esi,0x1
    0x2cc51ec: mov    edx,0x1
    0x2cc51f1: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc51f6: mov    r14,rax
    0x2cc51f9: mov    esi,0x2
    0x2cc51fe: mov    rdi,rbx
    0x2cc5201: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc5206: mov    rdi,r14
    0x2cc5209: mov    esi,eax
    0x2cc520b: call   1e9e1a0 <GameCore::Map::Area::Instance::GetImprovementCount(GameCore::ImprovementTypes) const@plt>
    0x2cc5210: mov    rdi,rbx
    0x2cc5213: mov    esi,eax
    0x2cc5215: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc521a: mov    eax,0x1
    0x2cc521f: add    rsp,0x8
    0x2cc5223: pop    rbx
    0x2cc5224: pop    r14
    0x2cc5226: ret
    */
    xp2::unimplemented(0x2cc51e0);
}

// XP2 pending 0x2cc5230
int32_t IMapArea::lGetTotalImprovements(lua_State * L) {
    /* XP2 assembly
    0x2cc5230: push   rbx
    0x2cc5231: mov    rbx,rdi
    0x2cc5234: mov    esi,0x1
    0x2cc5239: mov    edx,0x1
    0x2cc523e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5243: mov    rdi,rax
    0x2cc5246: call   1e34eb0 <GameCore::Map::Area::Instance::GetTotalImprovements() const@plt>
    0x2cc524b: mov    rdi,rbx
    0x2cc524e: mov    esi,eax
    0x2cc5250: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5255: mov    eax,0x1
    0x2cc525a: pop    rbx
    0x2cc525b: ret
    */
    xp2::unimplemented(0x2cc5230);
}

// XP2 pending 0x2cc5260
int32_t IMapArea::lGetTotalNaturalWonders(lua_State * L) {
    /* XP2 assembly
    0x2cc5260: push   rbx
    0x2cc5261: mov    rbx,rdi
    0x2cc5264: mov    esi,0x1
    0x2cc5269: mov    edx,0x1
    0x2cc526e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5273: mov    rdi,rax
    0x2cc5276: call   1f25740 <GameCore::Map::Area::Instance::GetTotalNaturalWonders() const@plt>
    0x2cc527b: mov    rdi,rbx
    0x2cc527e: mov    esi,eax
    0x2cc5280: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5285: mov    eax,0x1
    0x2cc528a: pop    rbx
    0x2cc528b: ret
    */
    xp2::unimplemented(0x2cc5260);
}

// XP2 pending 0x2cc5290
int32_t IMapArea::lGetBoundaries(lua_State * L) {
    /* XP2 assembly
    0x2cc5290: push   rbp
    0x2cc5291: push   r15
    0x2cc5293: push   r14
    0x2cc5295: push   r12
    0x2cc5297: push   rbx
    0x2cc5298: mov    rbx,rdi
    0x2cc529b: mov    esi,0x1
    0x2cc52a0: mov    edx,0x1
    0x2cc52a5: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc52aa: mov    rdi,rax
    0x2cc52ad: call   1ea58b0 <GameCore::Map::Area::Instance::GetBoundaries() const@plt>
    0x2cc52b2: mov    ebp,DWORD PTR [rax]
    0x2cc52b4: mov    r12d,DWORD PTR [rax+0x4]
    0x2cc52b8: mov    r15d,DWORD PTR [rax+0x8]
    0x2cc52bc: mov    r14d,DWORD PTR [rax+0xc]
    0x2cc52c0: xor    esi,esi
    0x2cc52c2: mov    edx,0x4
    0x2cc52c7: mov    rdi,rbx
    0x2cc52ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc52cf: mov    rdi,rbx
    0x2cc52d2: mov    esi,ebp
    0x2cc52d4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc52d9: lea    rdx,[rip+0x2bb5ea]        # 2f808ca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10a>
    0x2cc52e0: mov    esi,0xfffffffe
    0x2cc52e5: mov    rdi,rbx
    0x2cc52e8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc52ed: mov    rdi,rbx
    0x2cc52f0: mov    esi,r12d
    0x2cc52f3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc52f8: lea    rdx,[rip+0x2bb5d5]        # 2f808d4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x114>
    0x2cc52ff: mov    esi,0xfffffffe
    0x2cc5304: mov    rdi,rbx
    0x2cc5307: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc530c: mov    rdi,rbx
    0x2cc530f: mov    esi,r15d
    0x2cc5312: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5317: lea    rdx,[rip+0x2bb5c0]        # 2f808de <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x11e>
    0x2cc531e: mov    esi,0xfffffffe
    0x2cc5323: mov    rdi,rbx
    0x2cc5326: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc532b: mov    rdi,rbx
    0x2cc532e: mov    esi,r14d
    0x2cc5331: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5336: lea    rdx,[rip+0x2bb5aa]        # 2f808e7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x127>
    0x2cc533d: mov    esi,0xfffffffe
    0x2cc5342: mov    rdi,rbx
    0x2cc5345: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc534a: mov    eax,0x1
    0x2cc534f: pop    rbx
    0x2cc5350: pop    r12
    0x2cc5352: pop    r14
    0x2cc5354: pop    r15
    0x2cc5356: pop    rbp
    0x2cc5357: ret
    */
    xp2::unimplemented(0x2cc5290);
}

} // namespace GameCore::Lua
