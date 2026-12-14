#include "xp2/GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5eb00
BaseCommand::BaseCommand(xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> eType, int iPlotIndex) {
    /* XP2 assembly
    0x2d5eb00: push   rbp
    0x2d5eb01: push   r14
    0x2d5eb03: push   rbx
    0x2d5eb04: mov    r14d,edx
    0x2d5eb07: mov    ebp,esi
    0x2d5eb09: mov    rbx,rdi
    0x2d5eb0c: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d5eb11: mov    rax,QWORD PTR [rip+0xdadb60]        # 3b0c678 <vtable for GameCore::WorldBuilder::Map::BaseCommand+0x14b50>
    0x2d5eb18: add    rax,0x10
    0x2d5eb1c: mov    QWORD PTR [rbx],rax
    0x2d5eb1f: mov    DWORD PTR [rbx+0x8],ebp
    0x2d5eb22: mov    DWORD PTR [rbx+0xc],r14d
    0x2d5eb26: pop    rbx
    0x2d5eb27: pop    r14
    0x2d5eb29: pop    rbp
    0x2d5eb2a: ret
    */
    xp2::unimplemented(0x2d5eb00);
}

// XP2 pending 0x2d5eb30
BaseCommand::BaseCommand(xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> eType, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d5eb30: push   rbp
    0x2d5eb31: push   r14
    0x2d5eb33: push   rbx
    0x2d5eb34: mov    rbx,rdx
    0x2d5eb37: mov    r14d,esi
    0x2d5eb3a: mov    rbp,rdi
    0x2d5eb3d: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5eb42: mov    rdi,rax
    0x2d5eb45: mov    rsi,rbx
    0x2d5eb48: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d5eb4d: mov    rdi,rbp
    0x2d5eb50: mov    esi,r14d
    0x2d5eb53: mov    edx,eax
    0x2d5eb55: pop    rbx
    0x2d5eb56: pop    r14
    0x2d5eb58: pop    rbp
    0x2d5eb59: jmp    1e9e9d0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, int)@plt>
    */
    xp2::unimplemented(0x2d5eb30);
}

// XP2 pending 0x2d5eb60
BaseCommand::BaseCommand(xp2::Type<"GameCore::WorldBuilder::Map::BaseCommand::Type"> eType, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5eb60: push   rbp
    0x2d5eb61: push   rbx
    0x2d5eb62: push   rax
    0x2d5eb63: mov    ebp,esi
    0x2d5eb65: mov    rbx,rdi
    0x2d5eb68: test   rdx,rdx
    0x2d5eb6b: je     2d5eb79
    0x2d5eb6d: mov    rdi,rdx
    0x2d5eb70: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5eb75: mov    edx,eax
    0x2d5eb77: jmp    2d5eb7e
    0x2d5eb79: mov    edx,0xffffffff
    0x2d5eb7e: mov    rdi,rbx
    0x2d5eb81: mov    esi,ebp
    0x2d5eb83: add    rsp,0x8
    0x2d5eb87: pop    rbx
    0x2d5eb88: pop    rbp
    0x2d5eb89: jmp    1e9e9d0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, int)@plt>
    */
    xp2::unimplemented(0x2d5eb60);
}

// XP2 pending 0x2d5eb90
GameCore::Map::Plot::Instance * BaseCommand::GetPlot() {
    /* XP2 assembly
    0x2d5eb90: push   rbx
    0x2d5eb91: mov    rbx,rdi
    0x2d5eb94: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5eb99: mov    rcx,QWORD PTR [rax]
    0x2d5eb9c: mov    rcx,QWORD PTR [rcx+0x40]
    0x2d5eba0: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5eba3: mov    rdi,rax
    0x2d5eba6: pop    rbx
    0x2d5eba7: jmp    rcx
    */
    xp2::unimplemented(0x2d5eb90);
}

// XP2 pending 0x2d5ebb0
const GameCore::Map::Plot::Instance * BaseCommand::GetPlot() const {
    /* XP2 assembly
    0x2d5ebb0: push   rbx
    0x2d5ebb1: mov    rbx,rdi
    0x2d5ebb4: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5ebb9: mov    rcx,QWORD PTR [rax]
    0x2d5ebbc: mov    rcx,QWORD PTR [rcx+0x48]
    0x2d5ebc0: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5ebc3: mov    rdi,rax
    0x2d5ebc6: pop    rbx
    0x2d5ebc7: jmp    rcx
    */
    xp2::unimplemented(0x2d5ebb0);
}

// XP2 pending 0x2d5ebd0
bool BaseCommand::IsValidPlot() const {
    /* XP2 assembly
    0x2d5ebd0: push   rbx
    0x2d5ebd1: mov    rbx,rdi
    0x2d5ebd4: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5ebd9: mov    rcx,QWORD PTR [rax]
    0x2d5ebdc: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5ebdf: mov    rdi,rax
    0x2d5ebe2: call   QWORD PTR [rcx+0x48]
    0x2d5ebe5: test   rax,rax
    0x2d5ebe8: setne  al
    0x2d5ebeb: pop    rbx
    0x2d5ebec: ret
    */
    xp2::unimplemented(0x2d5ebd0);
}

// XP2 pending 0x2d62310
BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d62310: ud2
    */
    xp2::unimplemented(0x2d62310);
}

} // namespace xp2::GameCore::WorldBuilder::Map
