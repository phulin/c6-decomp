#include "xp2/GameCore/WorldBuilder/City/CommandCreateBuilding.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d58cf0
CommandCreateBuilding::CommandCreateBuilding() {
    /* XP2 assembly
    0x2d58cf0: push   r14
    0x2d58cf2: push   rbx
    0x2d58cf3: push   rax
    0x2d58cf4: mov    rbx,rdi
    0x2d58cf7: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d58cfc: mov    rax,QWORD PTR [rip+0xdc8d1d]        # 3b21a20 <vtable for GameCore::WorldBuilder::City::CommandCreateBuilding+0x2a5a8>
    0x2d58d03: add    rax,0x10
    0x2d58d07: mov    QWORD PTR [rbx],rax
    0x2d58d0a: lea    rdi,[rbx+0x18]
    0x2d58d0e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d58d13: add    rsp,0x8
    0x2d58d17: pop    rbx
    0x2d58d18: pop    r14
    0x2d58d1a: ret
    0x2d58d1b: mov    r14,rax
    0x2d58d1e: mov    rdi,rbx
    0x2d58d21: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58d26: mov    rdi,r14
    0x2d58d29: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d58cf0);
}

// XP2 pending 0x2d58d30
bool CommandCreateBuilding::Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d58d30: push   rbp
    0x2d58d31: push   r15
    0x2d58d33: push   r14
    0x2d58d35: push   r12
    0x2d58d37: push   rbx
    0x2d58d38: mov    r14,r8
    0x2d58d3b: mov    r15d,ecx
    0x2d58d3e: mov    r12d,edx
    0x2d58d41: mov    rbp,rsi
    0x2d58d44: mov    rbx,rdi
    0x2d58d47: mov    rdi,rbp
    0x2d58d4a: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58d4f: test   rax,rax
    0x2d58d52: je     2d58d7f
    0x2d58d54: lea    rdi,[rbx+0x8]
    0x2d58d58: mov    rsi,rbp
    0x2d58d5b: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58d60: mov    edi,r12d
    0x2d58d63: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d58d68: mov    DWORD PTR [rbx+0x10],eax
    0x2d58d6b: cmp    eax,0xffffffff
    0x2d58d6e: je     2d58d7f
    0x2d58d70: mov    DWORD PTR [rbx+0x14],r15d
    0x2d58d74: mov    rax,QWORD PTR [r14]
    0x2d58d77: mov    QWORD PTR [rbx+0x18],rax
    0x2d58d7b: mov    al,0x1
    0x2d58d7d: jmp    2d58d81
    0x2d58d7f: xor    eax,eax
    0x2d58d81: pop    rbx
    0x2d58d82: pop    r12
    0x2d58d84: pop    r14
    0x2d58d86: pop    r15
    0x2d58d88: pop    rbp
    0x2d58d89: ret
    */
    xp2::unimplemented(0x2d58d30);
}

// XP2 pending 0x2d58d90
const char * CommandCreateBuilding::GetName() const {
    /* XP2 assembly
    0x2d58d90: lea    rax,[rip+0x2304bb]        # 2f89252 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x232>
    0x2d58d97: ret
    */
    xp2::unimplemented(0x2d58d90);
}

// XP2 pending 0x2d58da0
bool CommandCreateBuilding::CanRedo() const {
    /* XP2 assembly
    0x2d58da0: mov    al,0x1
    0x2d58da2: ret
    */
    xp2::unimplemented(0x2d58da0);
}

// XP2 pending 0x2d58db0
bool CommandCreateBuilding::Redo() {
    /* XP2 assembly
    0x2d58db0: push   r14
    0x2d58db2: push   rbx
    0x2d58db3: sub    rsp,0x68
    0x2d58db7: mov    rbx,rdi
    0x2d58dba: mov    r14,rsp
    0x2d58dbd: mov    rdi,r14
    0x2d58dc0: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d58dc5: mov    esi,0x1
    0x2d58dca: mov    rdi,rbx
    0x2d58dcd: mov    rdx,r14
    0x2d58dd0: call   1e970a0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d58dd5: add    rsp,0x68
    0x2d58dd9: pop    rbx
    0x2d58dda: pop    r14
    0x2d58ddc: ret
    */
    xp2::unimplemented(0x2d58db0);
}

// XP2 pending 0x2d58de0
bool CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, xp2::Type<"GameCore::Requirements::Results"> & kResults) {
    /* XP2 assembly
    0x2d58de0: push   rbp
    0x2d58de1: push   r15
    0x2d58de3: push   r14
    0x2d58de5: push   rbx
    0x2d58de6: push   rax
    0x2d58de7: mov    r15,rdx
    0x2d58dea: mov    ebp,esi
    0x2d58dec: mov    rbx,rdi
    0x2d58def: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d58df4: mov    r14,rax
    0x2d58df7: test   r14,r14
    0x2d58dfa: je     2d58e75
    0x2d58dfc: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2d58e01: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e04: mov    rdi,rax
    0x2d58e07: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2d58e0c: test   rax,rax
    0x2d58e0f: je     2d58e75
    0x2d58e11: mov    rdi,r14
    0x2d58e14: cmp    ebp,0x1
    0x2d58e17: jne    2d58e79
    0x2d58e19: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d58e1e: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e21: xor    ebp,ebp
    0x2d58e23: mov    ecx,0x0
    0x2d58e28: mov    r8d,0x0
    0x2d58e2e: mov    r9d,0x0
    0x2d58e34: mov    rdi,rax
    0x2d58e37: mov    rdx,r15
    0x2d58e3a: push   0x0
    0x2d58e3c: push   0x0
    0x2d58e3e: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x2d58e43: add    rsp,0x10
    0x2d58e47: test   al,al
    0x2d58e49: je     2d58e9f
    0x2d58e4b: mov    rdi,r14
    0x2d58e4e: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d58e53: lea    rdx,[rbx+0x18]
    0x2d58e57: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e5a: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d58e5d: xor    r8d,r8d
    0x2d58e60: xor    r9d,r9d
    0x2d58e63: mov    rdi,rax
    0x2d58e66: add    rsp,0x8
    0x2d58e6a: pop    rbx
    0x2d58e6b: pop    r14
    0x2d58e6d: pop    r15
    0x2d58e6f: pop    rbp
    0x2d58e70: jmp    1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2d58e75: xor    ebp,ebp
    0x2d58e77: jmp    2d58e9f
    0x2d58e79: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d58e7e: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e81: mov    rdi,rax
    0x2d58e84: call   1fb9538 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d58e89: mov    rdi,r14
    0x2d58e8c: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d58e91: mov    esi,DWORD PTR [rbx+0x10]
    0x2d58e94: mov    rdi,rax
    0x2d58e97: call   1f108c0 <GameCore::City::BuildQueue::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d58e9c: mov    bpl,0x1
    0x2d58e9f: mov    eax,ebp
    0x2d58ea1: add    rsp,0x8
    0x2d58ea5: pop    rbx
    0x2d58ea6: pop    r14
    0x2d58ea8: pop    r15
    0x2d58eaa: pop    rbp
    0x2d58eab: ret
    */
    xp2::unimplemented(0x2d58de0);
}

// XP2 pending 0x2d58eb0
bool CommandCreateBuilding::CanUndo() const {
    /* XP2 assembly
    0x2d58eb0: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d58eb0);
}

// XP2 pending 0x2d58ec0
bool CommandCreateBuilding::Undo() {
    /* XP2 assembly
    0x2d58ec0: push   r14
    0x2d58ec2: push   rbx
    0x2d58ec3: sub    rsp,0x68
    0x2d58ec7: mov    rbx,rdi
    0x2d58eca: mov    r14,rsp
    0x2d58ecd: mov    rdi,r14
    0x2d58ed0: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d58ed5: xor    esi,esi
    0x2d58ed7: mov    rdi,rbx
    0x2d58eda: mov    rdx,r14
    0x2d58edd: call   1e970a0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d58ee2: add    rsp,0x68
    0x2d58ee6: pop    rbx
    0x2d58ee7: pop    r14
    0x2d58ee9: ret
    */
    xp2::unimplemented(0x2d58ec0);
}

// XP2 pending 0x2d5a8b0
CommandCreateBuilding::~CommandCreateBuilding() {
    /* XP2 assembly
    0x2d5a8b0: push   rbx
    0x2d5a8b1: mov    rbx,rdi
    0x2d5a8b4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a8b9: mov    rdi,rbx
    0x2d5a8bc: pop    rbx
    0x2d5a8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a8b0);
}

// XP2 pending 0x2d5a8d0
unsigned int CommandCreateBuilding::GetType() const {
    /* XP2 assembly
    0x2d5a8d0: mov    eax,0x5d2ccbe4
    0x2d5a8d5: ret
    */
    xp2::unimplemented(0x2d5a8d0);
}

} // namespace xp2::GameCore::WorldBuilder::City
