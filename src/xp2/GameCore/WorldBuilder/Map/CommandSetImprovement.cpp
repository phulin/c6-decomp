#include "xp2/GameCore/WorldBuilder/Map/CommandSetImprovement.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5f1a0
CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f1a0: push   rbp
    0x2d5f1a1: push   r14
    0x2d5f1a3: push   rbx
    0x2d5f1a4: mov    r14d,edx
    0x2d5f1a7: mov    ebp,esi
    0x2d5f1a9: mov    rbx,rdi
    0x2d5f1ac: mov    esi,0x1
    0x2d5f1b1: mov    rdx,rcx
    0x2d5f1b4: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f1b9: mov    rax,QWORD PTR [rip+0xdace88]        # 3b0c048 <vtable for GameCore::WorldBuilder::Map::CommandSetImprovement+0x14418>
    0x2d5f1c0: add    rax,0x10
    0x2d5f1c4: mov    QWORD PTR [rbx],rax
    0x2d5f1c7: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5f1ca: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5f1ce: pop    rbx
    0x2d5f1cf: pop    r14
    0x2d5f1d1: pop    rbp
    0x2d5f1d2: ret
    */
    xp2::unimplemented(0x2d5f1a0);
}

// XP2 pending 0x2d5f1e0
const char * CommandSetImprovement::GetName() const {
    /* XP2 assembly
    0x2d5f1e0: lea    rax,[rip+0x22b13f]        # 2f8a326 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x76>
    0x2d5f1e7: ret
    */
    xp2::unimplemented(0x2d5f1e0);
}

// XP2 pending 0x2d5f1f0
bool CommandSetImprovement::CanRedo() const {
    /* XP2 assembly
    0x2d5f1f0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f1f0);
}

// XP2 pending 0x2d5f200
bool CommandSetImprovement::Redo() {
    /* XP2 assembly
    0x2d5f200: mov    rax,QWORD PTR [rdi]
    0x2d5f203: jmp    QWORD PTR [rax+0x28]
    */
    xp2::unimplemented(0x2d5f200);
}

// XP2 pending 0x2d5f210
bool CommandSetImprovement::CanUndo() const {
    /* XP2 assembly
    0x2d5f210: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f210);
}

// XP2 pending 0x2d5f220
bool CommandSetImprovement::Undo() {
    /* XP2 assembly
    0x2d5f220: push   rbp
    0x2d5f221: push   r15
    0x2d5f223: push   r14
    0x2d5f225: push   rbx
    0x2d5f226: push   rax
    0x2d5f227: mov    rbx,rdi
    0x2d5f22a: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f22f: mov    r14,rax
    0x2d5f232: test   r14,r14
    0x2d5f235: je     2d5f27e
    0x2d5f237: mov    rdi,r14
    0x2d5f23a: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d5f23f: mov    r15d,eax
    0x2d5f242: mov    rdi,r14
    0x2d5f245: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2d5f24a: mov    ebp,eax
    0x2d5f24c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f251: mov    rdi,rax
    0x2d5f254: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d5f259: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5f25c: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d5f25f: mov    r8d,0xffffffff
    0x2d5f265: xor    r9d,r9d
    0x2d5f268: mov    rdi,rax
    0x2d5f26b: mov    rsi,r14
    0x2d5f26e: call   1eff830 <GameCore::Map::Improvement::Builder::SetImprovementType(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes, bool)@plt>
    0x2d5f273: mov    DWORD PTR [rbx+0x10],r15d
    0x2d5f277: mov    DWORD PTR [rbx+0x14],ebp
    0x2d5f27a: mov    al,0x1
    0x2d5f27c: jmp    2d5f280
    0x2d5f27e: xor    eax,eax
    0x2d5f280: add    rsp,0x8
    0x2d5f284: pop    rbx
    0x2d5f285: pop    r14
    0x2d5f287: pop    r15
    0x2d5f289: pop    rbp
    0x2d5f28a: ret
    */
    xp2::unimplemented(0x2d5f220);
}

// XP2 pending 0x2d621f0
CommandSetImprovement::~CommandSetImprovement() {
    /* XP2 assembly
    0x2d621f0: push   rbx
    0x2d621f1: mov    rbx,rdi
    0x2d621f4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d621f9: mov    rdi,rbx
    0x2d621fc: pop    rbx
    0x2d621fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d621f0);
}

// XP2 pending 0x2d62210
unsigned int CommandSetImprovement::GetType() const {
    /* XP2 assembly
    0x2d62210: mov    eax,0xa4f6b604
    0x2d62215: ret
    */
    xp2::unimplemented(0x2d62210);
}

} // namespace xp2::GameCore::WorldBuilder::Map
