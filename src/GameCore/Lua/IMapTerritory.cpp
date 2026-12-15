#include "GameCore/Lua/IMapTerritory.hpp"
#include "GameCore/Scripting/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccef90
void IMapTerritory::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsNone", lIsNone);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetTerrainClass", lGetTerrainClass);
    GameCore::Lua::detail::setMethod(L, t, "GetPlotCount", lGetPlotCount);
    GameCore::Lua::detail::setMethod(L, t, "GetFeatureCount", lGetFeatureCount);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalFeatures", lGetTotalFeatures);
    GameCore::Lua::detail::setMethod(L, t, "GetRiverEdgeCount", lGetRiverEdgeCount);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalNaturalWonders", lGetTotalNaturalWonders);
    GameCore::Lua::detail::setMethod(L, t, "IsLake", lIsLake);
    GameCore::Lua::detail::setMethod(L, t, "IsSea", lIsSea);
    GameCore::Lua::detail::setMethod(L, t, "GetBoundaries", lGetBoundaries);
    GameCore::Lua::detail::setMethod(L, t, "GetCentroid", lGetCentroid);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    if (GameCore::Scripting::Manager::IsGameCoreState(L)) {
        GameCore::Lua::detail::setMethod(L, t, "SetName", lSetName);
    }
}

// XP2 pending 0x2ccf220
int32_t IMapTerritory::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2ccf220: push   rbx
    0x2ccf221: mov    rbx,rdi
    0x2ccf224: xor    esi,esi
    0x2ccf226: mov    edx,0x1
    0x2ccf22b: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf230: xor    esi,esi
    0x2ccf232: test   rax,rax
    0x2ccf235: setne  sil
    0x2ccf239: mov    rdi,rbx
    0x2ccf23c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccf241: mov    eax,0x1
    0x2ccf246: pop    rbx
    0x2ccf247: ret
    */
    xp2::unimplemented(0x2ccf220);
}

// XP2 pending 0x2ccf250
int32_t IMapTerritory::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ccf250: push   rbx
    0x2ccf251: mov    rbx,rdi
    0x2ccf254: mov    esi,0x1
    0x2ccf259: mov    edx,0x1
    0x2ccf25e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf263: mov    rdi,rax
    0x2ccf266: call   1f572f0 <GameCore::Map::Territory::Instance::GetID() const@plt>
    0x2ccf26b: mov    rdi,rbx
    0x2ccf26e: mov    esi,eax
    0x2ccf270: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf275: mov    eax,0x1
    0x2ccf27a: pop    rbx
    0x2ccf27b: ret
    */
    xp2::unimplemented(0x2ccf250);
}

// XP2 pending 0x2ccf280
int32_t IMapTerritory::lGetTerrainClass(lua_State * L) {
    /* XP2 assembly
    0x2ccf280: push   rbx
    0x2ccf281: mov    rbx,rdi
    0x2ccf284: mov    esi,0x1
    0x2ccf289: mov    edx,0x1
    0x2ccf28e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf293: mov    rdi,rax
    0x2ccf296: call   1f4f940 <GameCore::Map::Territory::Instance::GetPrimaryTerrainClass() const@plt>
    0x2ccf29b: mov    rdi,rbx
    0x2ccf29e: mov    esi,eax
    0x2ccf2a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf2a5: mov    eax,0x1
    0x2ccf2aa: pop    rbx
    0x2ccf2ab: ret
    */
    xp2::unimplemented(0x2ccf280);
}

// XP2 pending 0x2ccf2b0
int32_t IMapTerritory::lGetPlotCount(lua_State * L) {
    /* XP2 assembly
    0x2ccf2b0: push   rbx
    0x2ccf2b1: mov    rbx,rdi
    0x2ccf2b4: mov    esi,0x1
    0x2ccf2b9: mov    edx,0x1
    0x2ccf2be: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf2c3: mov    rdi,rax
    0x2ccf2c6: call   1f75850 <GameCore::Map::Territory::Instance::GetPlotCount() const@plt>
    0x2ccf2cb: mov    rdi,rbx
    0x2ccf2ce: mov    esi,eax
    0x2ccf2d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf2d5: mov    eax,0x1
    0x2ccf2da: pop    rbx
    0x2ccf2db: ret
    */
    xp2::unimplemented(0x2ccf2b0);
}

// XP2 pending 0x2ccf2e0
int32_t IMapTerritory::lGetFeatureCount(lua_State * L) {
    /* XP2 assembly
    0x2ccf2e0: push   r14
    0x2ccf2e2: push   rbx
    0x2ccf2e3: push   rax
    0x2ccf2e4: mov    rbx,rdi
    0x2ccf2e7: mov    esi,0x1
    0x2ccf2ec: mov    edx,0x1
    0x2ccf2f1: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf2f6: mov    r14,rax
    0x2ccf2f9: mov    esi,0x1
    0x2ccf2fe: mov    rdi,rbx
    0x2ccf301: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ccf306: mov    rdi,r14
    0x2ccf309: mov    esi,eax
    0x2ccf30b: call   1f30c10 <GameCore::Map::Territory::Instance::GetFeatureCount(GameCore::FeatureTypes) const@plt>
    0x2ccf310: mov    rdi,rbx
    0x2ccf313: mov    esi,eax
    0x2ccf315: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf31a: mov    eax,0x1
    0x2ccf31f: add    rsp,0x8
    0x2ccf323: pop    rbx
    0x2ccf324: pop    r14
    0x2ccf326: ret
    */
    xp2::unimplemented(0x2ccf2e0);
}

// XP2 pending 0x2ccf330
int32_t IMapTerritory::lGetTotalFeatures(lua_State * L) {
    /* XP2 assembly
    0x2ccf330: push   rbx
    0x2ccf331: mov    rbx,rdi
    0x2ccf334: mov    esi,0x1
    0x2ccf339: mov    edx,0x1
    0x2ccf33e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf343: mov    rdi,rax
    0x2ccf346: call   1fa5460 <GameCore::Map::Territory::Instance::GetTotalFeatures() const@plt>
    0x2ccf34b: mov    rdi,rbx
    0x2ccf34e: mov    esi,eax
    0x2ccf350: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf355: mov    eax,0x1
    0x2ccf35a: pop    rbx
    0x2ccf35b: ret
    */
    xp2::unimplemented(0x2ccf330);
}

// XP2 pending 0x2ccf360
int32_t IMapTerritory::lGetRiverEdgeCount(lua_State * L) {
    /* XP2 assembly
    0x2ccf360: push   rbx
    0x2ccf361: mov    rbx,rdi
    0x2ccf364: mov    esi,0x1
    0x2ccf369: mov    edx,0x1
    0x2ccf36e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf373: mov    rdi,rax
    0x2ccf376: call   1e254a0 <GameCore::Map::Territory::Instance::GetRiverEdgeCount() const@plt>
    0x2ccf37b: mov    rdi,rbx
    0x2ccf37e: mov    esi,eax
    0x2ccf380: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf385: mov    eax,0x1
    0x2ccf38a: pop    rbx
    0x2ccf38b: ret
    */
    xp2::unimplemented(0x2ccf360);
}

// XP2 pending 0x2ccf390
int32_t IMapTerritory::lGetTotalNaturalWonders(lua_State * L) {
    /* XP2 assembly
    0x2ccf390: push   rbx
    0x2ccf391: mov    rbx,rdi
    0x2ccf394: mov    esi,0x1
    0x2ccf399: mov    edx,0x1
    0x2ccf39e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf3a3: mov    rdi,rax
    0x2ccf3a6: call   1e8bfa0 <GameCore::Map::Territory::Instance::GetTotalNaturalWonders() const@plt>
    0x2ccf3ab: mov    rdi,rbx
    0x2ccf3ae: mov    esi,eax
    0x2ccf3b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf3b5: mov    eax,0x1
    0x2ccf3ba: pop    rbx
    0x2ccf3bb: ret
    */
    xp2::unimplemented(0x2ccf390);
}

// XP2 pending 0x2ccf3c0
int32_t IMapTerritory::lIsLake(lua_State * L) {
    /* XP2 assembly
    0x2ccf3c0: push   rbx
    0x2ccf3c1: mov    rbx,rdi
    0x2ccf3c4: mov    esi,0x1
    0x2ccf3c9: mov    edx,0x1
    0x2ccf3ce: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf3d3: mov    rdi,rax
    0x2ccf3d6: call   1ede2c0 <GameCore::Map::Territory::Instance::IsLake() const@plt>
    0x2ccf3db: movzx  esi,al
    0x2ccf3de: mov    rdi,rbx
    0x2ccf3e1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccf3e6: mov    eax,0x1
    0x2ccf3eb: pop    rbx
    0x2ccf3ec: ret
    */
    xp2::unimplemented(0x2ccf3c0);
}

// XP2 pending 0x2ccf3f0
int32_t IMapTerritory::lIsSea(lua_State * L) {
    /* XP2 assembly
    0x2ccf3f0: push   rbx
    0x2ccf3f1: mov    rbx,rdi
    0x2ccf3f4: mov    esi,0x1
    0x2ccf3f9: mov    edx,0x1
    0x2ccf3fe: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf403: mov    rdi,rax
    0x2ccf406: call   1e693f0 <GameCore::Map::Territory::Instance::IsSea() const@plt>
    0x2ccf40b: movzx  esi,al
    0x2ccf40e: mov    rdi,rbx
    0x2ccf411: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccf416: mov    eax,0x1
    0x2ccf41b: pop    rbx
    0x2ccf41c: ret
    */
    xp2::unimplemented(0x2ccf3f0);
}

// XP2 pending 0x2ccf420
int32_t IMapTerritory::lGetBoundaries(lua_State * L) {
    /* XP2 assembly
    0x2ccf420: push   rbp
    0x2ccf421: push   r15
    0x2ccf423: push   r14
    0x2ccf425: push   rbx
    0x2ccf426: push   rax
    0x2ccf427: mov    rbx,rdi
    0x2ccf42a: mov    esi,0x1
    0x2ccf42f: mov    edx,0x1
    0x2ccf434: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf439: mov    rdi,rax
    0x2ccf43c: call   1f72690 <GameCore::Map::Territory::Instance::GetBoundaries() const@plt>
    0x2ccf441: mov    esi,DWORD PTR [rax]
    0x2ccf443: mov    r14d,DWORD PTR [rax+0x4]
    0x2ccf447: mov    ebp,DWORD PTR [rax+0x8]
    0x2ccf44a: mov    r15d,DWORD PTR [rax+0xc]
    0x2ccf44e: mov    rdi,rbx
    0x2ccf451: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf456: mov    rdi,rbx
    0x2ccf459: mov    esi,ebp
    0x2ccf45b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf460: mov    rdi,rbx
    0x2ccf463: mov    esi,r14d
    0x2ccf466: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf46b: mov    rdi,rbx
    0x2ccf46e: mov    esi,r15d
    0x2ccf471: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf476: mov    eax,0x4
    0x2ccf47b: add    rsp,0x8
    0x2ccf47f: pop    rbx
    0x2ccf480: pop    r14
    0x2ccf482: pop    r15
    0x2ccf484: pop    rbp
    0x2ccf485: ret
    */
    xp2::unimplemented(0x2ccf420);
}

// XP2 pending 0x2ccf490
int32_t IMapTerritory::lGetCentroid(lua_State * L) {
    /* XP2 assembly
    0x2ccf490: push   rbx
    0x2ccf491: sub    rsp,0x10
    0x2ccf495: mov    rbx,rdi
    0x2ccf498: mov    esi,0x1
    0x2ccf49d: mov    edx,0x1
    0x2ccf4a2: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf4a7: mov    rdi,rax
    0x2ccf4aa: call   1e980d0 <GameCore::Map::Territory::Instance::GetCentroid() const@plt>
    0x2ccf4af: lea    rdi,[rsp+0x8]
    0x2ccf4b4: mov    rsi,rax
    0x2ccf4b7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2ccf4bc: mov    esi,DWORD PTR [rsp+0x8]
    0x2ccf4c0: mov    rdi,rbx
    0x2ccf4c3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf4c8: mov    esi,DWORD PTR [rsp+0xc]
    0x2ccf4cc: mov    rdi,rbx
    0x2ccf4cf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf4d4: mov    eax,0x2
    0x2ccf4d9: add    rsp,0x10
    0x2ccf4dd: pop    rbx
    0x2ccf4de: ret
    */
    xp2::unimplemented(0x2ccf490);
}

// XP2 pending 0x2ccf4e0
int32_t IMapTerritory::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2ccf4e0: push   rbp
    0x2ccf4e1: push   rbx
    0x2ccf4e2: sub    rsp,0x88
    0x2ccf4e9: mov    rbx,rdi
    0x2ccf4ec: mov    esi,0x1
    0x2ccf4f1: mov    edx,0x1
    0x2ccf4f6: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf4fb: mov    rdi,rax
    0x2ccf4fe: call   1f81820 <GameCore::Map::Territory::Instance::GetName() const@plt>
    0x2ccf503: lea    rbp,[rsp+0x8]
    0x2ccf508: mov    rdi,rbp
    0x2ccf50b: mov    rsi,rax
    0x2ccf50e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2ccf513: mov    rdi,rbp
    0x2ccf516: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2ccf51b: xor    ebp,ebp
    0x2ccf51d: test   al,al
    0x2ccf51f: jne    2ccf53b
    0x2ccf521: lea    rdi,[rsp+0x8]
    0x2ccf526: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccf52b: mov    ebp,0x1
    0x2ccf530: mov    rdi,rbx
    0x2ccf533: mov    rsi,rax
    0x2ccf536: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccf53b: lea    rdi,[rsp+0x8]
    0x2ccf540: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf545: mov    eax,ebp
    0x2ccf547: add    rsp,0x88
    0x2ccf54e: pop    rbx
    0x2ccf54f: pop    rbp
    0x2ccf550: ret
    0x2ccf551: jmp    2ccf553
    0x2ccf553: mov    rbx,rax
    0x2ccf556: lea    rdi,[rsp+0x8]
    0x2ccf55b: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf560: mov    rdi,rbx
    0x2ccf563: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ccf4e0);
}

// XP2 pending 0x2ccf570
int32_t IMapTerritory::lSetName(lua_State * L) {
    /* XP2 assembly
    0x2ccf570: push   r14
    0x2ccf572: push   rbx
    0x2ccf573: sub    rsp,0x88
    0x2ccf57a: mov    rbx,rdi
    0x2ccf57d: mov    esi,0x1
    0x2ccf582: mov    edx,0x1
    0x2ccf587: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf58c: mov    r14,rax
    0x2ccf58f: mov    esi,0x1
    0x2ccf594: mov    rdi,rbx
    0x2ccf597: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ccf59c: test   rax,rax
    0x2ccf59f: je     2ccf5c6
    0x2ccf5a1: lea    rbx,[rsp+0x8]
    0x2ccf5a6: mov    rdi,rbx
    0x2ccf5a9: mov    rsi,rax
    0x2ccf5ac: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2ccf5b1: mov    rdi,r14
    0x2ccf5b4: mov    rsi,rbx
    0x2ccf5b7: call   1e7b590 <GameCore::Map::Territory::Instance::SetName(Localization::String const&)@plt>
    0x2ccf5bc: lea    rdi,[rsp+0x8]
    0x2ccf5c1: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf5c6: xor    eax,eax
    0x2ccf5c8: add    rsp,0x88
    0x2ccf5cf: pop    rbx
    0x2ccf5d0: pop    r14
    0x2ccf5d2: ret
    0x2ccf5d3: mov    rbx,rax
    0x2ccf5d6: lea    rdi,[rsp+0x8]
    0x2ccf5db: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf5e0: mov    rdi,rbx
    0x2ccf5e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ccf570);
}

// Linux XP2 RVA 0x2ccef80
const char* IMapTerritory::GetTypeName() { return "Territory"; }

// Linux XP2 RVA 0x2ccf5f0
void IMapTerritory::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
