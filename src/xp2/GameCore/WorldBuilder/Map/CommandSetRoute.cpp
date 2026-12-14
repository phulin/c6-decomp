#include "xp2/GameCore/WorldBuilder/Map/CommandSetRoute.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5f380
CommandSetRoute::CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f380: push   rbp
    0x2d5f381: push   r14
    0x2d5f383: push   rbx
    0x2d5f384: mov    r14d,edx
    0x2d5f387: mov    ebp,esi
    0x2d5f389: mov    rbx,rdi
    0x2d5f38c: mov    esi,0x4
    0x2d5f391: mov    rdx,rcx
    0x2d5f394: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f399: mov    rax,QWORD PTR [rip+0xda98b8]        # 3b08c58 <vtable for GameCore::WorldBuilder::Map::CommandSetRoute+0x10f78>
    0x2d5f3a0: add    rax,0x10
    0x2d5f3a4: mov    QWORD PTR [rbx],rax
    0x2d5f3a7: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5f3aa: mov    BYTE PTR [rbx+0x14],r14b
    0x2d5f3ae: pop    rbx
    0x2d5f3af: pop    r14
    0x2d5f3b1: pop    rbp
    0x2d5f3b2: ret
    */
    xp2::unimplemented(0x2d5f380);
}

// XP2 pending 0x2d5f3c0
const char * CommandSetRoute::GetName() const {
    /* XP2 assembly
    0x2d5f3c0: lea    rax,[rip+0x22af82]        # 2f8a349 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x99>
    0x2d5f3c7: ret
    */
    xp2::unimplemented(0x2d5f3c0);
}

// XP2 pending 0x2d5f3d0
bool CommandSetRoute::CanRedo() const {
    /* XP2 assembly
    0x2d5f3d0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f3d0);
}

// XP2 pending 0x2d5f3e0
bool CommandSetRoute::Redo() {
    /* XP2 assembly
    0x2d5f3e0: push   rbp
    0x2d5f3e1: push   r15
    0x2d5f3e3: push   r14
    0x2d5f3e5: push   r12
    0x2d5f3e7: push   rbx
    0x2d5f3e8: mov    r14,rdi
    0x2d5f3eb: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f3f0: mov    rbx,rax
    0x2d5f3f3: test   rbx,rbx
    0x2d5f3f6: je     2d5f44e
    0x2d5f3f8: mov    rdi,rbx
    0x2d5f3fb: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x2d5f400: mov    r12d,eax
    0x2d5f403: mov    rdi,rbx
    0x2d5f406: call   1fb88a8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const@plt>
    0x2d5f40b: mov    r15d,eax
    0x2d5f40e: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f413: mov    rdi,rax
    0x2d5f416: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2d5f41b: mov    rbp,rax
    0x2d5f41e: mov    edx,DWORD PTR [r14+0x10]
    0x2d5f422: mov    ecx,0xffffffff
    0x2d5f427: mov    rdi,rbp
    0x2d5f42a: mov    rsi,rbx
    0x2d5f42d: call   1f63620 <GameCore::Map::Route::Builder::SetRouteType(GameCore::Map::Plot::Instance*, GameCore::RouteTypes, GameCore::PlayerTypes)@plt>
    0x2d5f432: movzx  edx,BYTE PTR [r14+0x14]
    0x2d5f437: mov    rdi,rbp
    0x2d5f43a: mov    rsi,rbx
    0x2d5f43d: call   1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5f442: mov    DWORD PTR [r14+0x10],r12d
    0x2d5f446: mov    BYTE PTR [r14+0x14],r15b
    0x2d5f44a: mov    al,0x1
    0x2d5f44c: jmp    2d5f450
    0x2d5f44e: xor    eax,eax
    0x2d5f450: pop    rbx
    0x2d5f451: pop    r12
    0x2d5f453: pop    r14
    0x2d5f455: pop    r15
    0x2d5f457: pop    rbp
    0x2d5f458: ret
    */
    xp2::unimplemented(0x2d5f3e0);
}

// XP2 pending 0x2d5f460
bool CommandSetRoute::CanUndo() const {
    /* XP2 assembly
    0x2d5f460: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f460);
}

// XP2 pending 0x2d5f470
bool CommandSetRoute::Undo() {
    /* XP2 assembly
    0x2d5f470: mov    rax,QWORD PTR [rdi]
    0x2d5f473: jmp    QWORD PTR [rax+0x38]
    */
    xp2::unimplemented(0x2d5f470);
}

// XP2 pending 0x2d62250
CommandSetRoute::~CommandSetRoute() {
    /* XP2 assembly
    0x2d62250: push   rbx
    0x2d62251: mov    rbx,rdi
    0x2d62254: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62259: mov    rdi,rbx
    0x2d6225c: pop    rbx
    0x2d6225d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d62250);
}

// XP2 pending 0x2d62270
unsigned int CommandSetRoute::GetType() const {
    /* XP2 assembly
    0x2d62270: mov    eax,0x4286aac7
    0x2d62275: ret
    */
    xp2::unimplemented(0x2d62270);
}

} // namespace xp2::GameCore::WorldBuilder::Map
