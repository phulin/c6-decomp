#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Scripting/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cce6f0
void IMapTerrainManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsFlooded, "IsFlooded");
    RegisterMethod(L, lIsSubmerged, "IsSubmerged");
    RegisterMethod(L, lIsProtected, "IsProtected");
    RegisterMethod(L, lGetCoastalLowlandType, "GetCoastalLowlandType");
    if (GameCore::Scripting::Manager::IsGameCoreState(L)) {
        RegisterMethod(L, lFloodCoast, "FloodCoast");
        RegisterMethod(L, lSubmergeCoast, "SubmergeCoast");
        RegisterMethod(L, lClearCoastalFlooding, "ClearCoastalFlooding");
    }
}

// XP2 pending 0x2cce7b0
int32_t IMapTerrainManager::lIsFlooded(lua_State * L) {
    /* XP2 assembly
    0x2cce7b0: push   r14
    0x2cce7b2: push   rbx
    0x2cce7b3: push   rax
    0x2cce7b4: mov    rbx,rdi
    0x2cce7b7: xor    r14d,r14d
    0x2cce7ba: lea    rsi,[rsp+0x4]
    0x2cce7bf: mov    edx,0x1
    0x2cce7c4: xor    ecx,ecx
    0x2cce7c6: xor    r8d,r8d
    0x2cce7c9: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cce7ce: test   al,al
    0x2cce7d0: je     2cce7ea
    0x2cce7d2: mov    rdi,rbx
    0x2cce7d5: call   2ccea00 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cce7da: mov    esi,DWORD PTR [rsp+0x4]
    0x2cce7de: mov    rdi,rax
    0x2cce7e1: call   1e24bf0 <GameCore::Map::Terrain::CoastalLowlandDataModel::IsFlooded(int) const@plt>
    0x2cce7e6: movzx  r14d,al
    0x2cce7ea: mov    rdi,rbx
    0x2cce7ed: mov    esi,r14d
    0x2cce7f0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce7f5: mov    eax,0x1
    0x2cce7fa: add    rsp,0x8
    0x2cce7fe: pop    rbx
    0x2cce7ff: pop    r14
    0x2cce801: ret
    */
    xp2::unimplemented(0x2cce7b0);
}

// XP2 pending 0x2cce810
int32_t IMapTerrainManager::lIsSubmerged(lua_State * L) {
    /* XP2 assembly
    0x2cce810: push   r14
    0x2cce812: push   rbx
    0x2cce813: push   rax
    0x2cce814: mov    rbx,rdi
    0x2cce817: xor    r14d,r14d
    0x2cce81a: lea    rsi,[rsp+0x4]
    0x2cce81f: mov    edx,0x1
    0x2cce824: xor    ecx,ecx
    0x2cce826: xor    r8d,r8d
    0x2cce829: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cce82e: test   al,al
    0x2cce830: je     2cce84a
    0x2cce832: mov    rdi,rbx
    0x2cce835: call   2ccea00 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cce83a: mov    esi,DWORD PTR [rsp+0x4]
    0x2cce83e: mov    rdi,rax
    0x2cce841: call   1ed8380 <GameCore::Map::Terrain::CoastalLowlandDataModel::IsSubmerged(int) const@plt>
    0x2cce846: movzx  r14d,al
    0x2cce84a: mov    rdi,rbx
    0x2cce84d: mov    esi,r14d
    0x2cce850: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce855: mov    eax,0x1
    0x2cce85a: add    rsp,0x8
    0x2cce85e: pop    rbx
    0x2cce85f: pop    r14
    0x2cce861: ret
    */
    xp2::unimplemented(0x2cce810);
}

// XP2 pending 0x2cce870
int32_t IMapTerrainManager::lIsProtected(lua_State * L) {
    /* XP2 assembly
    0x2cce870: push   r14
    0x2cce872: push   rbx
    0x2cce873: push   rax
    0x2cce874: mov    rbx,rdi
    0x2cce877: xor    r14d,r14d
    0x2cce87a: lea    rsi,[rsp+0x4]
    0x2cce87f: mov    edx,0x1
    0x2cce884: xor    ecx,ecx
    0x2cce886: xor    r8d,r8d
    0x2cce889: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cce88e: test   al,al
    0x2cce890: je     2cce8aa
    0x2cce892: mov    rdi,rbx
    0x2cce895: call   2ccea00 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cce89a: mov    esi,DWORD PTR [rsp+0x4]
    0x2cce89e: mov    rdi,rax
    0x2cce8a1: call   1f42ce0 <GameCore::Map::Terrain::CoastalLowlandDataModel::IsProtected(int) const@plt>
    0x2cce8a6: movzx  r14d,al
    0x2cce8aa: mov    rdi,rbx
    0x2cce8ad: mov    esi,r14d
    0x2cce8b0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce8b5: mov    eax,0x1
    0x2cce8ba: add    rsp,0x8
    0x2cce8be: pop    rbx
    0x2cce8bf: pop    r14
    0x2cce8c1: ret
    */
    xp2::unimplemented(0x2cce870);
}

// XP2 pending 0x2cce8d0
int32_t IMapTerrainManager::lGetCoastalLowlandType(lua_State * L) {
    /* XP2 assembly
    0x2cce8d0: push   rbx
    0x2cce8d1: sub    rsp,0x10
    0x2cce8d5: mov    rbx,rdi
    0x2cce8d8: lea    rsi,[rsp+0xc]
    0x2cce8dd: mov    edx,0x1
    0x2cce8e2: xor    ecx,ecx
    0x2cce8e4: xor    r8d,r8d
    0x2cce8e7: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cce8ec: mov    esi,0xffffffff
    0x2cce8f1: test   al,al
    0x2cce8f3: je     2cce90b
    0x2cce8f5: mov    rdi,rbx
    0x2cce8f8: call   2ccea00 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2cce8fd: mov    esi,DWORD PTR [rsp+0xc]
    0x2cce901: mov    rdi,rax
    0x2cce904: call   1f95fe0 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowlandType(int) const@plt>
    0x2cce909: mov    esi,eax
    0x2cce90b: mov    rdi,rbx
    0x2cce90e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cce913: mov    eax,0x1
    0x2cce918: add    rsp,0x10
    0x2cce91c: pop    rbx
    0x2cce91d: ret
    */
    xp2::unimplemented(0x2cce8d0);
}

// XP2 pending 0x2cce920
int32_t IMapTerrainManager::lFloodCoast(lua_State * L) {
    /* XP2 assembly
    0x2cce920: push   rbp
    0x2cce921: push   r14
    0x2cce923: push   rbx
    0x2cce924: mov    rbx,rdi
    0x2cce927: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2cce92c: mov    r14,rax
    0x2cce92f: mov    esi,0x1
    0x2cce934: mov    rdi,rbx
    0x2cce937: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cce93c: mov    ebp,eax
    0x2cce93e: mov    esi,0x2
    0x2cce943: mov    rdi,rbx
    0x2cce946: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cce94b: mov    rdi,r14
    0x2cce94e: mov    esi,ebp
    0x2cce950: mov    edx,eax
    0x2cce952: call   1f31550 <GameCore::Map::Terrain::Manager::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)@plt>
    0x2cce957: xor    eax,eax
    0x2cce959: pop    rbx
    0x2cce95a: pop    r14
    0x2cce95c: pop    rbp
    0x2cce95d: ret
    */
    xp2::unimplemented(0x2cce920);
}

// XP2 pending 0x2cce960
int32_t IMapTerrainManager::lSubmergeCoast(lua_State * L) {
    /* XP2 assembly
    0x2cce960: push   rbp
    0x2cce961: push   r14
    0x2cce963: push   rbx
    0x2cce964: mov    rbx,rdi
    0x2cce967: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2cce96c: mov    r14,rax
    0x2cce96f: mov    esi,0x1
    0x2cce974: mov    rdi,rbx
    0x2cce977: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cce97c: mov    ebp,eax
    0x2cce97e: mov    esi,0x2
    0x2cce983: mov    rdi,rbx
    0x2cce986: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cce98b: mov    rdi,r14
    0x2cce98e: mov    esi,ebp
    0x2cce990: mov    edx,eax
    0x2cce992: call   1ec4ac0 <GameCore::Map::Terrain::Manager::SubmergeCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)@plt>
    0x2cce997: xor    eax,eax
    0x2cce999: pop    rbx
    0x2cce99a: pop    r14
    0x2cce99c: pop    rbp
    0x2cce99d: ret
    */
    xp2::unimplemented(0x2cce960);
}

// XP2 pending 0x2cce9a0
int32_t IMapTerrainManager::lClearCoastalFlooding(lua_State * L) {
    /* XP2 assembly
    0x2cce9a0: push   r14
    0x2cce9a2: push   rbx
    0x2cce9a3: sub    rsp,0x18
    0x2cce9a7: mov    rax,rdi
    0x2cce9aa: lea    rbx,[rsp+0x8]
    0x2cce9af: mov    edx,0x1
    0x2cce9b4: xor    ecx,ecx
    0x2cce9b6: xor    r8d,r8d
    0x2cce9b9: mov    rdi,rbx
    0x2cce9bc: mov    rsi,rax
    0x2cce9bf: call   1f51fd0 <GameCore::Lua::Utility::GetCityID(lua_State*, int, int, int*)@plt>
    0x2cce9c4: mov    rdi,rbx
    0x2cce9c7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2cce9cc: test   al,al
    0x2cce9ce: je     2cce9f5
    0x2cce9d0: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2cce9d5: mov    rbx,rax
    0x2cce9d8: lea    r14,[rsp+0x10]
    0x2cce9dd: lea    rsi,[rsp+0x8]
    0x2cce9e2: mov    rdi,r14
    0x2cce9e5: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2cce9ea: mov    rdi,rbx
    0x2cce9ed: mov    rsi,r14
    0x2cce9f0: call   1f44c20 <GameCore::Map::Terrain::Manager::ClearCoastalFlooding(GameCore::Player::CityID)@plt>
    0x2cce9f5: xor    eax,eax
    0x2cce9f7: add    rsp,0x18
    0x2cce9fb: pop    rbx
    0x2cce9fc: pop    r14
    0x2cce9fe: ret
    */
    xp2::unimplemented(0x2cce9a0);
}

} // namespace GameCore::Lua
