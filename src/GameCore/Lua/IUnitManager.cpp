#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Rebase.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2ce49b0
GameCore::Unit::Manager * IUnitManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ce49b0: xor    eax,eax
    0x2ce49b2: ret
    */
    xp2::unimplemented(0x2ce49b0);
}

// Linux XP2 RVA 0x2ce49c0
void IUnitManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lRestoreMovement, "RestoreMovement");
    RegisterMethod(L, lRestoreMovementToFormation, "RestoreMovementToFormation");
    RegisterMethod(L, lRestoreUnitAttacks, "RestoreUnitAttacks");
    RegisterMethod(L, lChangeMovesRemaining, "ChangeMovesRemaining");
    RegisterMethod(L, lFinishMoves, "FinishMoves");
    RegisterMethod(L, lMoveUnit, "MoveUnit");
    RegisterMethod(L, lPlaceUnit, "PlaceUnit");
    RegisterMethod(L, lWakeUnit, "WakeUnit");
    RegisterMethod(L, lGetTypeName, "GetTypeName");
    RegisterMethod(L, lGetMoveToPath, "GetMoveToPath");
    RegisterMethod(L, lGetOperationTypeName, "GetOperationTypeName");
    RegisterMethod(L, lGetOwnerName, "GetOwnerName");
    RegisterMethod(L, lKill, "Kill");
    RegisterMethod(L, lGetUnit, "GetUnit");
    RegisterMethod(L, lInitUnit, "InitUnit");
    RegisterMethod(L, lInitUnitValidAdjacentHex, "InitUnitValidAdjacentHex");
    RegisterMethod(L, lCanFormMilitaryFormation, "CanFormMilitaryFormation");
    RegisterMethod(L, lReportActivation, "ReportActivation");
}

// Linux XP2 RVA 0x2ce4b50
int32_t IUnitManager::lRestoreMovement(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1);
    if (!unit) return 0;
    auto& grants = unitGrants(L);
    grants.players.at(unit->owner).movement.RestoreUnitMovement(unit->id, grants.reports);
    return 0;
}

// Linux XP2 RVA 0x2ce4b80
int32_t IUnitManager::lRestoreMovementToFormation(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1);
    if (!unit) return 0;
    auto& grants = unitGrants(L);
    auto& player = grants.players.at(unit->owner).movement;
    if (unit->EditFormation(grants))
        player.RestoreFormationMovement(*player.units.at(unit->id).formation, grants.reports);
    return 0;
}

// XP2 pending 0x2ce4bd0
int32_t IUnitManager::lRestoreUnitAttacks(lua_State * L) {
    /* XP2 assembly
    0x2ce4bd0: push   rbx
    0x2ce4bd1: mov    esi,0x1
    0x2ce4bd6: mov    edx,0x1
    0x2ce4bdb: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce4be0: mov    rbx,rax
    0x2ce4be3: test   rbx,rbx
    0x2ce4be6: je     2ce4bfc
    0x2ce4be8: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2ce4bed: mov    rcx,QWORD PTR [rax]
    0x2ce4bf0: mov    rdi,rax
    0x2ce4bf3: mov    rsi,rbx
    0x2ce4bf6: call   QWORD PTR [rcx+0xa8]
    0x2ce4bfc: xor    eax,eax
    0x2ce4bfe: pop    rbx
    0x2ce4bff: ret
    */
    xp2::unimplemented(0x2ce4bd0);
}

// Linux XP2 RVA 0x2ce4c00
int32_t IUnitManager::lChangeMovesRemaining(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1);
    if (unit) unitManager(L).ChangeMovesRemaining(*unit, int(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce4c50
int32_t IUnitManager::lFinishMoves(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1);
    if (unit) unitManager(L).FinishMoves(*unit);
    return 0;
}

namespace {
int relocateUnit(lua_State* L, bool place) {
    auto* unit = IUnit::GetInstance(L, 1);
    auto destination = Simulation::PlotCoord::Default();
    Utility::GetPlotLocation(L, &destination, 2, 0, nullptr);
    if (!unit) return 0;
    auto& owners = ScriptMapBindings::Get(L).rebases;
    auto it = owners.find(unit->owner);
    auto* service = it == owners.end() ? nullptr : it->second;
    auto* member = service ? service->Find(Simulation::UnitLifetime::GetComponentID(*unit)) : nullptr;
    if (!member || &member->unit.health != &unit->health || !member->manager)
        return luaL_error(L, "Unit movement is not bound to this unit.");
    if (place) service->PlaceUnit(*member, destination);
    else service->MoveUnit(*member, destination);
    return 0;
}
} // namespace

// Linux XP2 RVA 0x2ce4c80
int32_t IUnitManager::lMoveUnit(lua_State* L) {
    return relocateUnit(L, false);
}

// Linux XP2 RVA 0x2ce4cf0
int32_t IUnitManager::lPlaceUnit(lua_State* L) {
    return relocateUnit(L, true);
}

// XP2 pending 0x2ce4d60
int32_t IUnitManager::lWakeUnit(lua_State * L) {
    /* XP2 assembly
    0x2ce4d60: push   rbx
    0x2ce4d61: mov    esi,0x1
    0x2ce4d66: mov    edx,0x1
    0x2ce4d6b: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce4d70: mov    rbx,rax
    0x2ce4d73: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2ce4d78: mov    rcx,QWORD PTR [rax]
    0x2ce4d7b: mov    edx,0x6b25012e
    0x2ce4d80: mov    rdi,rax
    0x2ce4d83: mov    rsi,rbx
    0x2ce4d86: call   QWORD PTR [rcx+0xc8]
    0x2ce4d8c: xor    eax,eax
    0x2ce4d8e: pop    rbx
    0x2ce4d8f: ret
    */
    xp2::unimplemented(0x2ce4d60);
}

// XP2 pending 0x2ce4d90
int32_t IUnitManager::lGetTypeName(lua_State * L) {
    /* XP2 assembly
    0x2ce4d90: push   rbp
    0x2ce4d91: push   rbx
    0x2ce4d92: push   rax
    0x2ce4d93: mov    rbx,rdi
    0x2ce4d96: mov    ebp,0x1
    0x2ce4d9b: mov    esi,0x1
    0x2ce4da0: mov    edx,0x1
    0x2ce4da5: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce4daa: test   rax,rax
    0x2ce4dad: je     2ce4dc4
    0x2ce4daf: mov    rdi,rax
    0x2ce4db2: call   1f96fb0 <GameCore::Unit::CManager::GetTypeName(GameCore::Unit::Instance const*)@plt>
    0x2ce4db7: mov    rdi,rbx
    0x2ce4dba: mov    rsi,rax
    0x2ce4dbd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce4dc2: jmp    2ce4dc6
    0x2ce4dc4: xor    ebp,ebp
    0x2ce4dc6: mov    eax,ebp
    0x2ce4dc8: add    rsp,0x8
    0x2ce4dcc: pop    rbx
    0x2ce4dcd: pop    rbp
    0x2ce4dce: ret
    */
    xp2::unimplemented(0x2ce4d90);
}

// XP2 pending 0x2ce4dd0
int32_t IUnitManager::lGetMoveToPath(lua_State * L) {
    /* XP2 assembly
    0x2ce4dd0: push   rbp
    0x2ce4dd1: push   r15
    0x2ce4dd3: push   r14
    0x2ce4dd5: push   r12
    0x2ce4dd7: push   rbx
    0x2ce4dd8: sub    rsp,0x450
    0x2ce4ddf: mov    r12,rdi
    0x2ce4de2: mov    esi,0x1
    0x2ce4de7: mov    edx,0x1
    0x2ce4dec: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce4df1: mov    rbp,rax
    0x2ce4df4: test   rbp,rbp
    0x2ce4df7: je     2ce4fb2
    0x2ce4dfd: mov    esi,0x2
    0x2ce4e02: mov    rdi,r12
    0x2ce4e05: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce4e0a: mov    ebx,eax
    0x2ce4e0c: lea    rdi,[rsp+0x8]
    0x2ce4e11: call   1e80f10 <GameCore::Unit::MovementNodeArray::MovementNodeArray()@plt>
    0x2ce4e16: lea    rdi,[rsp+0x28]
    0x2ce4e1b: call   1ed8d80 <GameCore::Unit::MovementObstacles::MovementObstacles()@plt>
    0x2ce4e20: lea    rdi,[rsp+0x20]
    0x2ce4e25: mov    rsi,rbp
    0x2ce4e28: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce4e2d: lea    rdi,[rsp+0x20]
    0x2ce4e32: lea    rdx,[rsp+0x8]
    0x2ce4e37: lea    rcx,[rsp+0x28]
    0x2ce4e3c: mov    esi,ebx
    0x2ce4e3e: call   1fa44b0 <GameCore::Unit::Manager::GetMoveToPath(GameCore::Player::ComponentID const&, unsigned int, GameCore::Unit::MovementNodeArray&, GameCore::Unit::MovementObstacles&)@plt>
    0x2ce4e43: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ce4e48: mov    r15,rax
    0x2ce4e4b: lea    rdi,[rsp+0x8]
    0x2ce4e50: call   1f2e950 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ce4e55: xor    edx,edx
    0x2ce4e57: mov    rdi,r12
    0x2ce4e5a: mov    esi,eax
    0x2ce4e5c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce4e61: lea    rbx,[rsp+0x8]
    0x2ce4e66: mov    rdi,rbx
    0x2ce4e69: call   1e69a50 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2ce4e6e: mov    r14,rax
    0x2ce4e71: mov    rdi,rbx
    0x2ce4e74: call   1e12ff0 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ce4e79: mov    rbx,rax
    0x2ce4e7c: cmp    rbx,r14
    0x2ce4e7f: jbe    2ce4ec5
    0x2ce4e81: mov    ebp,0x1
    0x2ce4e86: cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce4e90: movsx  esi,WORD PTR [rbx-0x8]
    0x2ce4e94: movsx  edx,WORD PTR [rbx-0x6]
    0x2ce4e98: mov    rdi,r15
    0x2ce4e9b: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2ce4ea0: mov    rdi,r12
    0x2ce4ea3: mov    esi,eax
    0x2ce4ea5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce4eaa: mov    esi,0xfffffffe
    0x2ce4eaf: mov    rdi,r12
    0x2ce4eb2: mov    edx,ebp
    0x2ce4eb4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce4eb9: add    rbx,0xffffffffffffffec
    0x2ce4ebd: add    ebp,0x1
    0x2ce4ec0: cmp    rbx,r14
    0x2ce4ec3: ja     2ce4e90
    0x2ce4ec5: lea    rdi,[rsp+0x8]
    0x2ce4eca: call   1f2e950 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2ce4ecf: xor    edx,edx
    0x2ce4ed1: mov    rdi,r12
    0x2ce4ed4: mov    esi,eax
    0x2ce4ed6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce4edb: lea    rdi,[rsp+0x8]
    0x2ce4ee0: call   1e12ff0 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2ce4ee5: mov    rbx,rax
    0x2ce4ee8: cmp    rbx,r14
    0x2ce4eeb: jbe    2ce4f2d
    0x2ce4eed: mov    ebp,0x1
    0x2ce4ef2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce4f00: add    rbx,0xffffffffffffffec
    0x2ce4f04: mov    rdi,rbx
    0x2ce4f07: call   1f4eaf0 <GameCore::Pathfinder::ResultNode::GetTurns() const@plt>
    0x2ce4f0c: mov    rdi,r12
    0x2ce4f0f: mov    esi,eax
    0x2ce4f11: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce4f16: mov    esi,0xfffffffe
    0x2ce4f1b: mov    rdi,r12
    0x2ce4f1e: mov    edx,ebp
    0x2ce4f20: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce4f25: add    ebp,0x1
    0x2ce4f28: cmp    rbx,r14
    0x2ce4f2b: ja     2ce4f00
    0x2ce4f2d: lea    rdi,[rsp+0x28]
    0x2ce4f32: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x2ce4f37: xor    edx,edx
    0x2ce4f39: mov    rdi,r12
    0x2ce4f3c: mov    esi,eax
    0x2ce4f3e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce4f43: lea    rdi,[rsp+0x28]
    0x2ce4f48: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x2ce4f4d: test   eax,eax
    0x2ce4f4f: jle    2ce4f97
    0x2ce4f51: xor    ebx,ebx
    0x2ce4f53: lea    rbp,[rsp+0x28]
    0x2ce4f58: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ce4f60: mov    rdi,rbp
    0x2ce4f63: mov    rsi,rbx
    0x2ce4f66: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2ce4f6b: mov    esi,DWORD PTR [rax]
    0x2ce4f6d: mov    rdi,r12
    0x2ce4f70: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce4f75: add    rbx,0x1
    0x2ce4f79: mov    esi,0xfffffffe
    0x2ce4f7e: mov    rdi,r12
    0x2ce4f81: mov    edx,ebx
    0x2ce4f83: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce4f88: mov    rdi,rbp
    0x2ce4f8b: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x2ce4f90: cdqe
    0x2ce4f92: cmp    rbx,rax
    0x2ce4f95: jl     2ce4f60
    0x2ce4f97: lea    rdi,[rsp+0x28]
    0x2ce4f9c: call   1e3b7d0 <GameCore::Unit::MovementObstacles::~MovementObstacles()@plt>
    0x2ce4fa1: lea    rdi,[rsp+0x8]
    0x2ce4fa6: call   1eae510 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ce4fab: mov    eax,0x3
    0x2ce4fb0: jmp    2ce4fb4
    0x2ce4fb2: xor    eax,eax
    0x2ce4fb4: add    rsp,0x450
    0x2ce4fbb: pop    rbx
    0x2ce4fbc: pop    r12
    0x2ce4fbe: pop    r14
    0x2ce4fc0: pop    r15
    0x2ce4fc2: pop    rbp
    0x2ce4fc3: ret
    0x2ce4fc4: jmp    2ce4fd3
    0x2ce4fc6: mov    rbx,rax
    0x2ce4fc9: jmp    2ce4fe0
    0x2ce4fcb: jmp    2ce4fd3
    0x2ce4fcd: jmp    2ce4fd3
    0x2ce4fcf: jmp    2ce4fd3
    0x2ce4fd1: jmp    2ce4fd3
    0x2ce4fd3: mov    rbx,rax
    0x2ce4fd6: lea    rdi,[rsp+0x28]
    0x2ce4fdb: call   1e3b7d0 <GameCore::Unit::MovementObstacles::~MovementObstacles()@plt>
    0x2ce4fe0: lea    rdi,[rsp+0x8]
    0x2ce4fe5: call   1eae510 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ce4fea: mov    rdi,rbx
    0x2ce4fed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ce4dd0);
}

// XP2 pending 0x2ce5000
int32_t IUnitManager::lGetOperationTypeName(lua_State * L) {
    /* XP2 assembly
    0x2ce5000: push   r14
    0x2ce5002: push   rbx
    0x2ce5003: push   rax
    0x2ce5004: mov    r14,rdi
    0x2ce5007: mov    esi,0x1
    0x2ce500c: xor    edx,edx
    0x2ce500e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce5013: test   rax,rax
    0x2ce5016: je     2ce503b
    0x2ce5018: mov    rdi,rax
    0x2ce501b: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2ce5020: mov    rbx,rax
    0x2ce5023: mov    rdi,rbx
    0x2ce5026: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2ce502b: test   eax,eax
    0x2ce502d: je     2ce504c
    0x2ce502f: mov    rdi,rbx
    0x2ce5032: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce5037: mov    edi,DWORD PTR [rax]
    0x2ce5039: jmp    2ce5051
    0x2ce503b: mov    esi,0x1
    0x2ce5040: mov    rdi,r14
    0x2ce5043: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5048: mov    edi,eax
    0x2ce504a: jmp    2ce5051
    0x2ce504c: mov    edi,0xffffffff
    0x2ce5051: call   1e74f60 <GameCore::Types::GetName(GameCore::UnitOperationTypes)@plt>
    0x2ce5056: mov    rdi,r14
    0x2ce5059: mov    rsi,rax
    0x2ce505c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce5061: mov    eax,0x1
    0x2ce5066: add    rsp,0x8
    0x2ce506a: pop    rbx
    0x2ce506b: pop    r14
    0x2ce506d: ret
    */
    xp2::unimplemented(0x2ce5000);
}

// XP2 pending 0x2ce5070
int32_t IUnitManager::lGetOwnerName(lua_State * L) {
    /* XP2 assembly
    0x2ce5070: push   rbp
    0x2ce5071: push   rbx
    0x2ce5072: push   rax
    0x2ce5073: mov    rbx,rdi
    0x2ce5076: mov    ebp,0x1
    0x2ce507b: mov    esi,0x1
    0x2ce5080: mov    edx,0x1
    0x2ce5085: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce508a: test   rax,rax
    0x2ce508d: je     2ce50a4
    0x2ce508f: mov    rdi,rax
    0x2ce5092: call   1e1d5f0 <GameCore::Unit::CManager::GetOwnerName(GameCore::Unit::Instance const*)@plt>
    0x2ce5097: mov    rdi,rbx
    0x2ce509a: mov    rsi,rax
    0x2ce509d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce50a2: jmp    2ce50a6
    0x2ce50a4: xor    ebp,ebp
    0x2ce50a6: mov    eax,ebp
    0x2ce50a8: add    rsp,0x8
    0x2ce50ac: pop    rbx
    0x2ce50ad: pop    rbp
    0x2ce50ae: ret
    */
    xp2::unimplemented(0x2ce5070);
}

// Linux XP2 RVA 0x2ce50b0
int32_t IUnitManager::lKill(lua_State* L) {
    auto* unit = IUnit::GetInstance(L, 1);
    if (unit) unitManager(L).Kill(unit, lua_toboolean(L, 2) != 0, -1);
    return 0;
}

// XP2 pending 0x2ce5110
int32_t IUnitManager::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x2ce5110: push   rbp
    0x2ce5111: push   r15
    0x2ce5113: push   r14
    0x2ce5115: push   rbx
    0x2ce5116: push   rax
    0x2ce5117: mov    rbx,rdi
    0x2ce511a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce511f: mov    ebp,eax
    0x2ce5121: xor    r14d,r14d
    0x2ce5124: test   ebp,ebp
    0x2ce5126: jle    2ce51a7
    0x2ce5128: mov    r15,rsp
    0x2ce512b: mov    rdi,r15
    0x2ce512e: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce5133: mov    edx,0x1
    0x2ce5138: mov    rdi,rbx
    0x2ce513b: mov    rsi,r15
    0x2ce513e: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce5143: cmp    ebp,0x2
    0x2ce5146: jne    2ce517d
    0x2ce5148: test   al,al
    0x2ce514a: jne    2ce517d
    0x2ce514c: mov    esi,0x1
    0x2ce5151: mov    rdi,rbx
    0x2ce5154: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5159: mov    rbp,rsp
    0x2ce515c: mov    rdi,rbp
    0x2ce515f: mov    esi,eax
    0x2ce5161: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce5166: mov    esi,0x2
    0x2ce516b: mov    rdi,rbx
    0x2ce516e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5173: mov    rdi,rbp
    0x2ce5176: mov    esi,eax
    0x2ce5178: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ce517d: mov    rdi,rsp
    0x2ce5180: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce5185: test   al,al
    0x2ce5187: je     2ce51a7
    0x2ce5189: mov    rdi,rsp
    0x2ce518c: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2ce5191: test   rax,rax
    0x2ce5194: je     2ce51a7
    0x2ce5196: mov    rdi,rbx
    0x2ce5199: mov    rsi,rax
    0x2ce519c: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce51a1: mov    r14d,0x1
    0x2ce51a7: mov    eax,r14d
    0x2ce51aa: add    rsp,0x8
    0x2ce51ae: pop    rbx
    0x2ce51af: pop    r14
    0x2ce51b1: pop    r15
    0x2ce51b3: pop    rbp
    0x2ce51b4: ret
    */
    xp2::unimplemented(0x2ce5110);
}

// Linux XP2 RVA 0x2ce51c0
int32_t IUnitManager::lInitUnit(lua_State* L) {
    const auto* player = IPlayer::GetPlayerInstance(L, 1);
    if (!player) return 0;
    const int owner = player->GetID();
    const int type = Utility::GetNumberOrHash(L, 2);
    if (type == -1) return 0;
    auto location = Simulation::PlotCoord::Default();
    if (lua_gettop(L) >= 4)
        location = {int(lua_tointeger(L, 3)), int(lua_tointeger(L, 4))};
    auto& grants = unitGrants(L);
    auto* unit = grants.InitUnit(owner, type, location);
    if (!unit) return 0;
    grants.game.GetSignals().unit_initialized.Emit(unit, nullptr);
    IUnit::Push(L, unit);
    return 1;
}

// Linux XP2 RVA 0x2ce52e0
int32_t IUnitManager::lInitUnitValidAdjacentHex(lua_State* L) {
    const auto* player = IPlayer::GetPlayerInstance(L, 1);
    if (!player) return 0;
    const int owner = player->GetID();
    const int type = Utility::GetNumberOrHash(L, 2);
    if (type == -1) return 0;
    const Simulation::PlotCoord location{int(lua_tointeger(L, 3)), int(lua_tointeger(L, 4))};
    const int range = int(lua_tointeger(L, 5));
    auto& grants = unitGrants(L);
    auto* unit = grants.InitUnit(owner, type, location);
    auto alternate = Simulation::PlotCoord::Default();
    if (!unit || grants.IsValidLocation(*unit, location, 0x20, &alternate, range) != 2)
        return 0;
    grants.Set(*unit, alternate, 0, 0);
    grants.game.GetSignals().unit_initialized.Emit(unit, nullptr);
    return 1; // No push, unlike InitUnit.
}

// XP2 pending 0x2ce5440
int32_t IUnitManager::lCanFormMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x2ce5440: push   rbp
    0x2ce5441: push   r15
    0x2ce5443: push   r14
    0x2ce5445: push   r12
    0x2ce5447: push   rbx
    0x2ce5448: mov    rbx,rdi
    0x2ce544b: mov    esi,0x1
    0x2ce5450: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5455: mov    r14d,eax
    0x2ce5458: mov    esi,0x2
    0x2ce545d: mov    rdi,rbx
    0x2ce5460: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5465: mov    r15d,eax
    0x2ce5468: mov    esi,0x3
    0x2ce546d: mov    rdi,rbx
    0x2ce5470: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5475: mov    r12d,eax
    0x2ce5478: mov    esi,0x4
    0x2ce547d: mov    rdi,rbx
    0x2ce5480: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce5485: test   eax,eax
    0x2ce5487: je     2ce548d
    0x2ce5489: xor    ebp,ebp
    0x2ce548b: jmp    2ce54a2
    0x2ce548d: mov    esi,0x4
    0x2ce5492: mov    edx,0x1
    0x2ce5497: mov    rdi,rbx
    0x2ce549a: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce549f: mov    rbp,rax
    0x2ce54a2: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x2ce54a7: mov    rdi,rax
    0x2ce54aa: mov    esi,r14d
    0x2ce54ad: mov    edx,r15d
    0x2ce54b0: mov    ecx,r12d
    0x2ce54b3: mov    r8,rbp
    0x2ce54b6: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x2ce54bb: movzx  esi,al
    0x2ce54be: mov    rdi,rbx
    0x2ce54c1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce54c6: mov    eax,0x1
    0x2ce54cb: pop    rbx
    0x2ce54cc: pop    r12
    0x2ce54ce: pop    r14
    0x2ce54d0: pop    r15
    0x2ce54d2: pop    rbp
    0x2ce54d3: ret
    */
    xp2::unimplemented(0x2ce5440);
}

// XP2 pending 0x2ce54e0
int32_t IUnitManager::lReportActivation(lua_State * L) {
    /* XP2 assembly
    0x2ce54e0: push   rbp
    0x2ce54e1: push   r14
    0x2ce54e3: push   rbx
    0x2ce54e4: sub    rsp,0x50
    0x2ce54e8: mov    rbx,rdi
    0x2ce54eb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce54f0: mov    ebp,eax
    0x2ce54f2: test   ebp,ebp
    0x2ce54f4: jle    2ce55b1
    0x2ce54fa: mov    esi,0x1
    0x2ce54ff: mov    edx,0x1
    0x2ce5504: mov    rdi,rbx
    0x2ce5507: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce550c: mov    r14,rax
    0x2ce550f: test   r14,r14
    0x2ce5512: je     2ce55b1
    0x2ce5518: xor    edx,edx
    0x2ce551a: cmp    ebp,0x2
    0x2ce551d: jl     2ce552e
    0x2ce551f: mov    esi,0x2
    0x2ce5524: mov    rdi,rbx
    0x2ce5527: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce552c: mov    edx,eax
    0x2ce552e: mov    rdi,rsp
    0x2ce5531: mov    esi,0x981a9186
    0x2ce5536: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2ce553b: lea    rbx,[rsp+0x28]
    0x2ce5540: mov    rdi,rbx
    0x2ce5543: mov    rsi,r14
    0x2ce5546: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce554b: lea    rdi,[rsp+0x30]
    0x2ce5550: mov    esi,0xf0548bb7
    0x2ce5555: mov    rdx,rbx
    0x2ce5558: call   1e83070 <GameCore::Reporting::Value::Value(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x2ce555d: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2ce5562: mov    rbx,rax
    0x2ce5565: mov    rdi,r14
    0x2ce5568: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ce556d: mov    rdi,rbx
    0x2ce5570: mov    rsi,rax
    0x2ce5573: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2ce5578: movzx  edx,al
    0x2ce557b: lea    rdi,[rsp+0x8]
    0x2ce5580: mov    esi,0x6e3a8f43
    0x2ce5585: call   1e9f570 <GameCore::Reporting::Value::Value(unsigned int, bool)@plt>
    0x2ce558a: mov    rdi,QWORD PTR [rsp]
    0x2ce558e: lea    rsi,[rsp+0x30]
    0x2ce5593: lea    rdx,[rsp+0x8]
    0x2ce5598: call   1e578a0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2ce559d: lea    rdi,[rsp+0x8]
    0x2ce55a2: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2ce55a7: lea    rdi,[rsp+0x30]
    0x2ce55ac: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2ce55b1: xor    eax,eax
    0x2ce55b3: add    rsp,0x50
    0x2ce55b7: pop    rbx
    0x2ce55b8: pop    r14
    0x2ce55ba: pop    rbp
    0x2ce55bb: ret
    0x2ce55bc: mov    rbx,rax
    0x2ce55bf: lea    rdi,[rsp+0x8]
    0x2ce55c4: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2ce55c9: jmp    2ce55ce
    0x2ce55cb: mov    rbx,rax
    0x2ce55ce: lea    rdi,[rsp+0x30]
    0x2ce55d3: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2ce55d8: mov    rdi,rbx
    0x2ce55db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ce54e0);
}

// XP2 pending 0x2ce55e0
int32_t IUnitManager::lGetFormationUnits(lua_State * L) {
    /* XP2 assembly
    0x2ce55e0: push   rbp
    0x2ce55e1: push   r15
    0x2ce55e3: push   r14
    0x2ce55e5: push   r13
    0x2ce55e7: push   r12
    0x2ce55e9: push   rbx
    0x2ce55ea: sub    rsp,0x28
    0x2ce55ee: mov    r15,rdi
    0x2ce55f1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce55f6: mov    ebx,eax
    0x2ce55f8: xor    r14d,r14d
    0x2ce55fb: test   ebx,ebx
    0x2ce55fd: jle    2ce57a1
    0x2ce5603: lea    rbp,[rsp+0x8]
    0x2ce5608: mov    rdi,rbp
    0x2ce560b: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce5610: mov    edx,0x1
    0x2ce5615: mov    rdi,r15
    0x2ce5618: mov    rsi,rbp
    0x2ce561b: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce5620: cmp    ebx,0x2
    0x2ce5623: jne    2ce565c
    0x2ce5625: test   al,al
    0x2ce5627: jne    2ce565c
    0x2ce5629: mov    esi,0x1
    0x2ce562e: mov    rdi,r15
    0x2ce5631: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5636: lea    rbx,[rsp+0x8]
    0x2ce563b: mov    rdi,rbx
    0x2ce563e: mov    esi,eax
    0x2ce5640: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce5645: mov    esi,0x2
    0x2ce564a: mov    rdi,r15
    0x2ce564d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5652: mov    rdi,rbx
    0x2ce5655: mov    esi,eax
    0x2ce5657: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ce565c: lea    rdi,[rsp+0x8]
    0x2ce5661: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce5666: test   al,al
    0x2ce5668: je     2ce56b0
    0x2ce566a: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2ce566f: mov    rbx,rax
    0x2ce5672: lea    rdi,[rsp+0x8]
    0x2ce5677: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce567c: mov    rdi,rbx
    0x2ce567f: mov    esi,eax
    0x2ce5681: call   1f767c0 <GameCore::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x2ce5686: test   rax,rax
    0x2ce5689: je     2ce57a1
    0x2ce568f: mov    rdi,rax
    0x2ce5692: call   1e2d460 <GameCore::Player::Instance::GetFormations() const@plt>
    0x2ce5697: mov    rbx,rax
    0x2ce569a: lea    rdi,[rsp+0x8]
    0x2ce569f: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce56a4: mov    rdi,rbx
    0x2ce56a7: mov    esi,eax
    0x2ce56a9: call   1fb1c40 <GameCore::Player::Formations::Find(unsigned int) const@plt>
    0x2ce56ae: jmp    2ce56d0
    0x2ce56b0: mov    esi,0x1
    0x2ce56b5: xor    edx,edx
    0x2ce56b7: mov    rdi,r15
    0x2ce56ba: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce56bf: test   rax,rax
    0x2ce56c2: je     2ce57a1
    0x2ce56c8: mov    rdi,rax
    0x2ce56cb: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x2ce56d0: mov    rbx,rax
    0x2ce56d3: test   rbx,rbx
    0x2ce56d6: je     2ce57a1
    0x2ce56dc: mov    rdi,rbx
    0x2ce56df: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce56e4: mov    rdi,rax
    0x2ce56e7: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x2ce56ec: xor    edx,edx
    0x2ce56ee: mov    QWORD PTR [rsp+0x18],r15
    0x2ce56f3: mov    rdi,r15
    0x2ce56f6: mov    esi,eax
    0x2ce56f8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce56fd: mov    rdi,rbx
    0x2ce5700: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce5705: mov    QWORD PTR [rsp+0x10],rbx
    0x2ce570a: mov    rbp,rax
    0x2ce570d: mov    rdi,rbp
    0x2ce5710: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x2ce5715: mov    rbx,rax
    0x2ce5718: mov    rdi,rbp
    0x2ce571b: mov    rbp,QWORD PTR [rsp+0x10]
    0x2ce5720: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x2ce5725: mov    r14,rax
    0x2ce5728: cmp    rbx,r14
    0x2ce572b: je     2ce579b
    0x2ce572d: mov    r12d,0x1
    0x2ce5733: lea    r13,[rsp+0x20]
    0x2ce5738: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ce5740: mov    r15d,DWORD PTR [rbx]
    0x2ce5743: mov    rdi,rbp
    0x2ce5746: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2ce574b: mov    rdi,r13
    0x2ce574e: mov    esi,eax
    0x2ce5750: mov    edx,r15d
    0x2ce5753: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce5758: mov    rdi,r13
    0x2ce575b: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2ce5760: test   rax,rax
    0x2ce5763: je     2ce5792
    0x2ce5765: mov    rbp,QWORD PTR [rsp+0x18]
    0x2ce576a: mov    rdi,rbp
    0x2ce576d: mov    rsi,rax
    0x2ce5770: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce5775: lea    r15d,[r12+0x1]
    0x2ce577a: mov    esi,0xfffffffe
    0x2ce577f: mov    rdi,rbp
    0x2ce5782: mov    rbp,QWORD PTR [rsp+0x10]
    0x2ce5787: mov    edx,r12d
    0x2ce578a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce578f: mov    r12d,r15d
    0x2ce5792: add    rbx,0x4
    0x2ce5796: cmp    r14,rbx
    0x2ce5799: jne    2ce5740
    0x2ce579b: mov    r14d,0x1
    0x2ce57a1: mov    eax,r14d
    0x2ce57a4: add    rsp,0x28
    0x2ce57a8: pop    rbx
    0x2ce57a9: pop    r12
    0x2ce57ab: pop    r13
    0x2ce57ad: pop    r14
    0x2ce57af: pop    r15
    0x2ce57b1: pop    rbp
    0x2ce57b2: ret
    */
    xp2::unimplemented(0x2ce55e0);
}

// XP2 pending 0x2ce57c0
int32_t IUnitManager::lGetFormationUnitIDs(lua_State * L) {
    /* XP2 assembly
    0x2ce57c0: push   rbp
    0x2ce57c1: push   r15
    0x2ce57c3: push   r14
    0x2ce57c5: push   r13
    0x2ce57c7: push   r12
    0x2ce57c9: push   rbx
    0x2ce57ca: sub    rsp,0x18
    0x2ce57ce: mov    r12,rdi
    0x2ce57d1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce57d6: mov    ebx,eax
    0x2ce57d8: xor    r14d,r14d
    0x2ce57db: test   ebx,ebx
    0x2ce57dd: jle    2ce595b
    0x2ce57e3: mov    rbp,rsp
    0x2ce57e6: mov    rdi,rbp
    0x2ce57e9: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce57ee: mov    edx,0x1
    0x2ce57f3: mov    rdi,r12
    0x2ce57f6: mov    rsi,rbp
    0x2ce57f9: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce57fe: cmp    ebx,0x2
    0x2ce5801: jne    2ce5838
    0x2ce5803: test   al,al
    0x2ce5805: jne    2ce5838
    0x2ce5807: mov    esi,0x1
    0x2ce580c: mov    rdi,r12
    0x2ce580f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce5814: mov    rbx,rsp
    0x2ce5817: mov    rdi,rbx
    0x2ce581a: mov    esi,eax
    0x2ce581c: call   1e080d0 <GameCore::Player::ComponentID::SetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce5821: mov    esi,0x2
    0x2ce5826: mov    rdi,r12
    0x2ce5829: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce582e: mov    rdi,rbx
    0x2ce5831: mov    esi,eax
    0x2ce5833: call   1f44d40 <GameCore::Player::ComponentID::SetID(unsigned int)@plt>
    0x2ce5838: mov    rdi,rsp
    0x2ce583b: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce5840: test   al,al
    0x2ce5842: je     2ce5886
    0x2ce5844: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2ce5849: mov    rbx,rax
    0x2ce584c: mov    rdi,rsp
    0x2ce584f: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce5854: mov    rdi,rbx
    0x2ce5857: mov    esi,eax
    0x2ce5859: call   1f767c0 <GameCore::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x2ce585e: test   rax,rax
    0x2ce5861: je     2ce595b
    0x2ce5867: mov    rdi,rax
    0x2ce586a: call   1e2d460 <GameCore::Player::Instance::GetFormations() const@plt>
    0x2ce586f: mov    rbx,rax
    0x2ce5872: mov    rdi,rsp
    0x2ce5875: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce587a: mov    rdi,rbx
    0x2ce587d: mov    esi,eax
    0x2ce587f: call   1fb1c40 <GameCore::Player::Formations::Find(unsigned int) const@plt>
    0x2ce5884: jmp    2ce58a6
    0x2ce5886: mov    esi,0x1
    0x2ce588b: xor    edx,edx
    0x2ce588d: mov    rdi,r12
    0x2ce5890: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce5895: test   rax,rax
    0x2ce5898: je     2ce595b
    0x2ce589e: mov    rdi,rax
    0x2ce58a1: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x2ce58a6: mov    rbx,rax
    0x2ce58a9: test   rbx,rbx
    0x2ce58ac: je     2ce595b
    0x2ce58b2: mov    rdi,rbx
    0x2ce58b5: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce58ba: mov    rdi,rax
    0x2ce58bd: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x2ce58c2: xor    edx,edx
    0x2ce58c4: mov    rdi,r12
    0x2ce58c7: mov    esi,eax
    0x2ce58c9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce58ce: mov    rdi,rbx
    0x2ce58d1: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce58d6: mov    QWORD PTR [rsp+0x8],rbx
    0x2ce58db: mov    rbx,rax
    0x2ce58de: mov    rdi,rbx
    0x2ce58e1: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x2ce58e6: mov    rbp,rax
    0x2ce58e9: mov    rdi,rbx
    0x2ce58ec: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x2ce58f1: mov    r14,rax
    0x2ce58f4: cmp    rbp,r14
    0x2ce58f7: je     2ce5955
    0x2ce58f9: mov    ebx,0x1
    0x2ce58fe: lea    r13,[rsp+0x10]
    0x2ce5903: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce5910: mov    r15d,DWORD PTR [rbp+0x0]
    0x2ce5914: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ce5919: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2ce591e: mov    rdi,r13
    0x2ce5921: mov    esi,eax
    0x2ce5923: mov    edx,r15d
    0x2ce5926: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce592b: mov    rdi,r12
    0x2ce592e: mov    rsi,r13
    0x2ce5931: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce5936: lea    r15d,[rbx+0x1]
    0x2ce593a: mov    esi,0xfffffffe
    0x2ce593f: mov    rdi,r12
    0x2ce5942: mov    edx,ebx
    0x2ce5944: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce5949: add    rbp,0x4
    0x2ce594d: mov    ebx,r15d
    0x2ce5950: cmp    r14,rbp
    0x2ce5953: jne    2ce5910
    0x2ce5955: mov    r14d,0x1
    0x2ce595b: mov    eax,r14d
    0x2ce595e: add    rsp,0x18
    0x2ce5962: pop    rbx
    0x2ce5963: pop    r12
    0x2ce5965: pop    r13
    0x2ce5967: pop    r14
    0x2ce5969: pop    r15
    0x2ce596b: pop    rbp
    0x2ce596c: ret
    */
    xp2::unimplemented(0x2ce57c0);
}

// Linux XP2 RVA 0x2ce97d0
const char* IUnitManager::GetInstanceName() { return "UnitManager"; }

} // namespace GameCore::Lua
