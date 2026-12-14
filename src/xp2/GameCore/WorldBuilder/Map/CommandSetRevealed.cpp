#include "xp2/GameCore/WorldBuilder/Map/CommandSetRevealed.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5fdf0
CommandSetRevealed::CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d5fdf0: push   rbp
    0x2d5fdf1: push   r14
    0x2d5fdf3: push   rbx
    0x2d5fdf4: mov    r14d,edx
    0x2d5fdf7: mov    ebp,esi
    0x2d5fdf9: mov    rbx,rdi
    0x2d5fdfc: mov    esi,0x7
    0x2d5fe01: mov    rdx,rcx
    0x2d5fe04: call   1f1efe0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::PlotCoord const&)@plt>
    0x2d5fe09: mov    rax,QWORD PTR [rip+0xdb1238]        # 3b11048 <vtable for GameCore::WorldBuilder::Map::CommandSetRevealed+0x19260>
    0x2d5fe10: add    rax,0x10
    0x2d5fe14: mov    QWORD PTR [rbx],rax
    0x2d5fe17: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5fe1b: mov    BYTE PTR [rbx+0x14],bpl
    0x2d5fe1f: pop    rbx
    0x2d5fe20: pop    r14
    0x2d5fe22: pop    rbp
    0x2d5fe23: ret
    */
    xp2::unimplemented(0x2d5fdf0);
}

// XP2 pending 0x2d5fe30
const char * CommandSetRevealed::GetName() const {
    /* XP2 assembly
    0x2d5fe30: lea    rax,[rip+0x22a535]        # 2f8a36c <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xbc>
    0x2d5fe37: ret
    */
    xp2::unimplemented(0x2d5fe30);
}

// XP2 pending 0x2d5fe40
bool CommandSetRevealed::CanRedo() const {
    /* XP2 assembly
    0x2d5fe40: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5fe40);
}

// XP2 pending 0x2d5fe50
bool CommandSetRevealed::Redo() {
    /* XP2 assembly
    0x2d5fe50: push   rbx
    0x2d5fe51: mov    rbx,rdi
    0x2d5fe54: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5fe59: mov    rdi,rax
    0x2d5fe5c: call   1f71d70 <GameCore::Map::Instance::GetPlayerVisibility()@plt>
    0x2d5fe61: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5fe64: mov    rdi,rax
    0x2d5fe67: call   1e2dad0 <GameCore::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    0x2d5fe6c: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5fe6f: mov    rdi,rax
    0x2d5fe72: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2d5fe77: movzx  ecx,al
    0x2d5fe7a: movzx  eax,BYTE PTR [rbx+0x14]
    0x2d5fe7e: cmp    ecx,eax
    0x2d5fe80: jne    2d5fe86
    0x2d5fe82: xor    eax,eax
    0x2d5fe84: jmp    2d5feb5
    0x2d5fe86: xor    edx,edx
    0x2d5fe88: test   al,al
    0x2d5fe8a: setne  dl
    0x2d5fe8d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5fe90: mov    edi,DWORD PTR [rbx+0x10]
    0x2d5fe93: call   1fae510 <GameCore::Map::Player::Visibility::Builder::SetRevealed(GameCore::PlayerTypes, int, bool)@plt>
    0x2d5fe98: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5fe9d: mov    edx,DWORD PTR [rbx+0xc]
    0x2d5fea0: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5fea3: movzx  ecx,BYTE PTR [rbx+0x14]
    0x2d5fea7: mov    rdi,rax
    0x2d5feaa: call   1efdbb0 <GameCore::WorldBuilder::Manager::OnVisibilityChanged(GameCore::PlayerTypes, int, bool)@plt>
    0x2d5feaf: xor    BYTE PTR [rbx+0x14],0x1
    0x2d5feb3: mov    al,0x1
    0x2d5feb5: pop    rbx
    0x2d5feb6: ret
    */
    xp2::unimplemented(0x2d5fe50);
}

// XP2 pending 0x2d5fec0
bool CommandSetRevealed::CanUndo() const {
    /* XP2 assembly
    0x2d5fec0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5fec0);
}

// XP2 pending 0x2d5fed0
bool CommandSetRevealed::Undo() {
    /* XP2 assembly
    0x2d5fed0: mov    rax,QWORD PTR [rdi]
    0x2d5fed3: jmp    QWORD PTR [rax+0x38]
    */
    xp2::unimplemented(0x2d5fed0);
}

// XP2 pending 0x2d622e0
CommandSetRevealed::~CommandSetRevealed() {
    /* XP2 assembly
    0x2d622e0: push   rbx
    0x2d622e1: mov    rbx,rdi
    0x2d622e4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d622e9: mov    rdi,rbx
    0x2d622ec: pop    rbx
    0x2d622ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d622e0);
}

// XP2 pending 0x2d62300
unsigned int CommandSetRevealed::GetType() const {
    /* XP2 assembly
    0x2d62300: mov    eax,0x346b06fc
    0x2d62305: ret
    */
    xp2::unimplemented(0x2d62300);
}

} // namespace xp2::GameCore::WorldBuilder::Map
