#include "xp2/GameCore/WorldBuilder/Map/CommandEditCliff.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5fcf0
CommandEditCliff::CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5fcf0: push   rbp
    0x2d5fcf1: push   r14
    0x2d5fcf3: push   rbx
    0x2d5fcf4: mov    r14d,edx
    0x2d5fcf7: mov    ebp,esi
    0x2d5fcf9: mov    rbx,rdi
    0x2d5fcfc: mov    esi,0x6
    0x2d5fd01: mov    rdx,rcx
    0x2d5fd04: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5fd09: mov    rax,QWORD PTR [rip+0xdbda50]        # 3b1d760 <vtable for GameCore::WorldBuilder::Map::CommandEditCliff+0x259d0>
    0x2d5fd10: add    rax,0x10
    0x2d5fd14: mov    QWORD PTR [rbx],rax
    0x2d5fd17: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5fd1b: mov    BYTE PTR [rbx+0x14],bpl
    0x2d5fd1f: pop    rbx
    0x2d5fd20: pop    r14
    0x2d5fd22: pop    rbp
    0x2d5fd23: ret
    */
    xp2::unimplemented(0x2d5fcf0);
}

// XP2 pending 0x2d5fd30
const char * CommandEditCliff::GetName() const {
    /* XP2 assembly
    0x2d5fd30: lea    rax,[rip+0x22a62a]        # 2f8a361 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xb1>
    0x2d5fd37: ret
    */
    xp2::unimplemented(0x2d5fd30);
}

// XP2 pending 0x2d5fd40
bool CommandEditCliff::CanRedo() const {
    /* XP2 assembly
    0x2d5fd40: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5fd40);
}

// XP2 pending 0x2d5fd50
bool CommandEditCliff::Redo() {
    /* XP2 assembly
    0x2d5fd50: push   r14
    0x2d5fd52: push   rbx
    0x2d5fd53: push   rax
    0x2d5fd54: mov    rbx,rdi
    0x2d5fd57: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5fd5c: mov    r14,rax
    0x2d5fd5f: test   r14,r14
    0x2d5fd62: je     2d5fd94
    0x2d5fd64: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5fd69: mov    rdi,rax
    0x2d5fd6c: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5fd71: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d5fd74: cmp    ecx,0x3
    0x2d5fd77: je     2d5fd98
    0x2d5fd79: cmp    ecx,0x2
    0x2d5fd7c: je     2d5fda9
    0x2d5fd7e: cmp    ecx,0x1
    0x2d5fd81: jne    2d5fdb8
    0x2d5fd83: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5fd87: mov    rdi,rax
    0x2d5fd8a: mov    rsi,r14
    0x2d5fd8d: call   1ec8a00 <GameCore::Map::Terrain::Builder::SetWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5fd92: jmp    2d5fdb8
    0x2d5fd94: xor    eax,eax
    0x2d5fd96: jmp    2d5fdbe
    0x2d5fd98: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5fd9c: mov    rdi,rax
    0x2d5fd9f: mov    rsi,r14
    0x2d5fda2: call   1e22a30 <GameCore::Map::Terrain::Builder::SetNEOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5fda7: jmp    2d5fdb8
    0x2d5fda9: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5fdad: mov    rdi,rax
    0x2d5fdb0: mov    rsi,r14
    0x2d5fdb3: call   1e29830 <GameCore::Map::Terrain::Builder::SetNWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5fdb8: xor    BYTE PTR [rbx+0x14],0x1
    0x2d5fdbc: mov    al,0x1
    0x2d5fdbe: add    rsp,0x8
    0x2d5fdc2: pop    rbx
    0x2d5fdc3: pop    r14
    0x2d5fdc5: ret
    */
    xp2::unimplemented(0x2d5fd50);
}

// XP2 pending 0x2d5fdd0
bool CommandEditCliff::CanUndo() const {
    /* XP2 assembly
    0x2d5fdd0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5fdd0);
}

// XP2 pending 0x2d5fde0
bool CommandEditCliff::Undo() {
    /* XP2 assembly
    0x2d5fde0: mov    rax,QWORD PTR [rdi]
    0x2d5fde3: jmp    QWORD PTR [rax+0x38]
    */
    xp2::unimplemented(0x2d5fde0);
}

// XP2 pending 0x2d622b0
CommandEditCliff::~CommandEditCliff() {
    /* XP2 assembly
    0x2d622b0: push   rbx
    0x2d622b1: mov    rbx,rdi
    0x2d622b4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d622b9: mov    rdi,rbx
    0x2d622bc: pop    rbx
    0x2d622bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d622b0);
}

// XP2 pending 0x2d622d0
unsigned int CommandEditCliff::GetType() const {
    /* XP2 assembly
    0x2d622d0: mov    eax,0x389d71b2
    0x2d622d5: ret
    */
    xp2::unimplemented(0x2d622d0);
}

} // namespace xp2::GameCore::WorldBuilder::Map
