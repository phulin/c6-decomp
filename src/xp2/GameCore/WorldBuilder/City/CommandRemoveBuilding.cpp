#include "xp2/GameCore/WorldBuilder/City/CommandRemoveBuilding.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d58ef0
CommandRemoveBuilding::CommandRemoveBuilding() {
    /* XP2 assembly
    0x2d58ef0: push   r14
    0x2d58ef2: push   rbx
    0x2d58ef3: push   rax
    0x2d58ef4: mov    rbx,rdi
    0x2d58ef7: call   1e80e30 <GameCore::WorldBuilder::City::BaseCommand::BaseCommand()@plt>
    0x2d58efc: mov    rax,QWORD PTR [rip+0xdbd745]        # 3b16648 <vtable for GameCore::WorldBuilder::City::CommandRemoveBuilding+0x1f178>
    0x2d58f03: add    rax,0x10
    0x2d58f07: mov    QWORD PTR [rbx],rax
    0x2d58f0a: lea    rdi,[rbx+0x18]
    0x2d58f0e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d58f13: add    rsp,0x8
    0x2d58f17: pop    rbx
    0x2d58f18: pop    r14
    0x2d58f1a: ret
    0x2d58f1b: mov    r14,rax
    0x2d58f1e: mov    rdi,rbx
    0x2d58f21: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d58f26: mov    rdi,r14
    0x2d58f29: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d58ef0);
}

// XP2 pending 0x2d58f30
bool CommandRemoveBuilding::Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x2d58f30: push   rbp
    0x2d58f31: push   r15
    0x2d58f33: push   r14
    0x2d58f35: push   rbx
    0x2d58f36: push   rax
    0x2d58f37: mov    r15d,edx
    0x2d58f3a: mov    rbp,rsi
    0x2d58f3d: mov    r14,rdi
    0x2d58f40: mov    rdi,rbp
    0x2d58f43: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d58f48: mov    rbx,rax
    0x2d58f4b: test   rbx,rbx
    0x2d58f4e: je     2d59006
    0x2d58f54: lea    rdi,[r14+0x8]
    0x2d58f58: mov    rsi,rbp
    0x2d58f5b: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2d58f60: mov    edi,r15d
    0x2d58f63: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d58f68: mov    DWORD PTR [r14+0x10],eax
    0x2d58f6c: cmp    eax,0xffffffff
    0x2d58f6f: je     2d59006
    0x2d58f75: mov    rdi,rbx
    0x2d58f78: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2d58f7d: mov    esi,DWORD PTR [r14+0x10]
    0x2d58f81: mov    rdi,rax
    0x2d58f84: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x2d58f89: test   al,al
    0x2d58f8b: je     2d58f97
    0x2d58f8d: mov    DWORD PTR [r14+0x14],0x64
    0x2d58f95: jmp    2d58fc5
    0x2d58f97: mov    rdi,rbx
    0x2d58f9a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d58f9f: mov    rdi,rax
    0x2d58fa2: mov    esi,r15d
    0x2d58fa5: call   1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x2d58faa: test   al,al
    0x2d58fac: je     2d59006
    0x2d58fae: mov    rdi,rbx
    0x2d58fb1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d58fb6: mov    rdi,rax
    0x2d58fb9: mov    esi,r15d
    0x2d58fbc: call   1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x2d58fc1: mov    DWORD PTR [r14+0x14],eax
    0x2d58fc5: mov    rdi,rbx
    0x2d58fc8: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2d58fcd: mov    rdi,rax
    0x2d58fd0: mov    esi,r15d
    0x2d58fd3: call   1fb93c8 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x2d58fd8: mov    ebx,eax
    0x2d58fda: mov    bpl,0x1
    0x2d58fdd: test   ebx,ebx
    0x2d58fdf: js     2d59008
    0x2d58fe1: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d58fe6: mov    rcx,QWORD PTR [rax]
    0x2d58fe9: mov    rdi,rax
    0x2d58fec: mov    esi,ebx
    0x2d58fee: call   QWORD PTR [rcx+0x48]
    0x2d58ff1: mov    rdi,rsp
    0x2d58ff4: mov    rsi,rax
    0x2d58ff7: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d58ffc: mov    rax,QWORD PTR [rsp]
    0x2d59000: mov    QWORD PTR [r14+0x18],rax
    0x2d59004: jmp    2d59008
    0x2d59006: xor    ebp,ebp
    0x2d59008: mov    eax,ebp
    0x2d5900a: add    rsp,0x8
    0x2d5900e: pop    rbx
    0x2d5900f: pop    r14
    0x2d59011: pop    r15
    0x2d59013: pop    rbp
    0x2d59014: ret
    */
    xp2::unimplemented(0x2d58f30);
}

// XP2 pending 0x2d59020
const char * CommandRemoveBuilding::GetName() const {
    /* XP2 assembly
    0x2d59020: lea    rax,[rip+0x230240]        # 2f89267 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x247>
    0x2d59027: ret
    */
    xp2::unimplemented(0x2d59020);
}

// XP2 pending 0x2d59030
bool CommandRemoveBuilding::CanRedo() const {
    /* XP2 assembly
    0x2d59030: mov    al,0x1
    0x2d59032: ret
    */
    xp2::unimplemented(0x2d59030);
}

// XP2 pending 0x2d59040
bool CommandRemoveBuilding::Redo() {
    /* XP2 assembly
    0x2d59040: mov    esi,0x1
    0x2d59045: jmp    1e8e210 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    xp2::unimplemented(0x2d59040);
}

// XP2 pending 0x2d59050
bool CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    /* XP2 assembly
    0x2d59050: push   rbp
    0x2d59051: push   r14
    0x2d59053: push   rbx
    0x2d59054: sub    rsp,0x70
    0x2d59058: mov    ebp,esi
    0x2d5905a: mov    rbx,rdi
    0x2d5905d: call   1ee91c0 <GameCore::WorldBuilder::City::BaseCommand::GetCity()@plt>
    0x2d59062: mov    r14,rax
    0x2d59065: test   r14,r14
    0x2d59068: je     2d59118
    0x2d5906e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2d59073: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59076: mov    rdi,rax
    0x2d59079: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2d5907e: test   rax,rax
    0x2d59081: je     2d59118
    0x2d59087: cmp    ebp,0x1
    0x2d5908a: jne    2d590b6
    0x2d5908c: mov    rdi,r14
    0x2d5908f: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d59094: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59097: mov    rdi,rax
    0x2d5909a: call   1fb9538 <GameCore::City::Buildings::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d5909f: mov    rdi,r14
    0x2d590a2: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d590a7: mov    esi,DWORD PTR [rbx+0x10]
    0x2d590aa: mov    rdi,rax
    0x2d590ad: call   1f108c0 <GameCore::City::BuildQueue::RemoveBuilding(GameCore::BuildingTypes)@plt>
    0x2d590b2: mov    al,0x1
    0x2d590b4: jmp    2d5911a
    0x2d590b6: lea    rbp,[rsp+0x8]
    0x2d590bb: mov    rdi,rbp
    0x2d590be: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x2d590c3: mov    rdi,r14
    0x2d590c6: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d590cb: mov    esi,DWORD PTR [rbx+0x10]
    0x2d590ce: mov    ecx,0x0
    0x2d590d3: mov    r8d,0x0
    0x2d590d9: mov    r9d,0x0
    0x2d590df: mov    rdi,rax
    0x2d590e2: mov    rdx,rbp
    0x2d590e5: push   0x0
    0x2d590e7: push   0x0
    0x2d590e9: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x2d590ee: add    rsp,0x10
    0x2d590f2: test   al,al
    0x2d590f4: je     2d59118
    0x2d590f6: mov    rdi,r14
    0x2d590f9: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2d590fe: mov    esi,DWORD PTR [rbx+0x10]
    0x2d59101: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d59104: lea    rdx,[rbx+0x18]
    0x2d59108: xor    r8d,r8d
    0x2d5910b: xor    r9d,r9d
    0x2d5910e: mov    rdi,rax
    0x2d59111: call   1e6e710 <GameCore::City::BuildQueue::CreateBuilding(GameCore::BuildingTypes, GameCore::PlotCoord const&, int, bool, bool)@plt>
    0x2d59116: jmp    2d5911a
    0x2d59118: xor    eax,eax
    0x2d5911a: add    rsp,0x70
    0x2d5911e: pop    rbx
    0x2d5911f: pop    r14
    0x2d59121: pop    rbp
    0x2d59122: ret
    */
    xp2::unimplemented(0x2d59050);
}

// XP2 pending 0x2d59130
bool CommandRemoveBuilding::CanUndo() const {
    /* XP2 assembly
    0x2d59130: jmp    1f5c8e0 <GameCore::WorldBuilder::City::BaseCommand::IsValidPlayer() const@plt>
    */
    xp2::unimplemented(0x2d59130);
}

// XP2 pending 0x2d59140
bool CommandRemoveBuilding::Undo() {
    /* XP2 assembly
    0x2d59140: xor    esi,esi
    0x2d59142: jmp    1e8e210 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    */
    xp2::unimplemented(0x2d59140);
}

// XP2 pending 0x2d5a8e0
CommandRemoveBuilding::~CommandRemoveBuilding() {
    /* XP2 assembly
    0x2d5a8e0: push   rbx
    0x2d5a8e1: mov    rbx,rdi
    0x2d5a8e4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5a8e9: mov    rdi,rbx
    0x2d5a8ec: pop    rbx
    0x2d5a8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d5a8e0);
}

// XP2 pending 0x2d5a900
unsigned int CommandRemoveBuilding::GetType() const {
    /* XP2 assembly
    0x2d5a900: mov    eax,0x3f6a3bb9
    0x2d5a905: ret
    */
    xp2::unimplemented(0x2d5a900);
}

} // namespace xp2::GameCore::WorldBuilder::City
