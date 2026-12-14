#include "xp2/GameCore/WorldBuilder/Map/CommandSetResource.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5f290
CommandSetResource::CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f290: push   rbp
    0x2d5f291: push   r14
    0x2d5f293: push   rbx
    0x2d5f294: mov    r14d,edx
    0x2d5f297: mov    ebp,esi
    0x2d5f299: mov    rbx,rdi
    0x2d5f29c: mov    esi,0x3
    0x2d5f2a1: mov    rdx,rcx
    0x2d5f2a4: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f2a9: mov    rax,QWORD PTR [rip+0xdbce88]        # 3b1c138 <vtable for GameCore::WorldBuilder::Map::CommandSetResource+0x244b0>
    0x2d5f2b0: add    rax,0x10
    0x2d5f2b4: mov    QWORD PTR [rbx],rax
    0x2d5f2b7: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5f2ba: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5f2be: pop    rbx
    0x2d5f2bf: pop    r14
    0x2d5f2c1: pop    rbp
    0x2d5f2c2: ret
    */
    xp2::unimplemented(0x2d5f290);
}

// XP2 pending 0x2d5f2d0
const char * CommandSetResource::GetName() const {
    /* XP2 assembly
    0x2d5f2d0: lea    rax,[rip+0x22b062]        # 2f8a339 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x89>
    0x2d5f2d7: ret
    */
    xp2::unimplemented(0x2d5f2d0);
}

// XP2 pending 0x2d5f2e0
bool CommandSetResource::CanRedo() const {
    /* XP2 assembly
    0x2d5f2e0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f2e0);
}

// XP2 pending 0x2d5f2f0
bool CommandSetResource::Redo() {
    /* XP2 assembly
    0x2d5f2f0: mov    rax,QWORD PTR [rdi]
    0x2d5f2f3: jmp    QWORD PTR [rax+0x28]
    */
    xp2::unimplemented(0x2d5f2f0);
}

// XP2 pending 0x2d5f300
bool CommandSetResource::CanUndo() const {
    /* XP2 assembly
    0x2d5f300: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f300);
}

// XP2 pending 0x2d5f310
bool CommandSetResource::Undo() {
    /* XP2 assembly
    0x2d5f310: push   rbp
    0x2d5f311: push   r15
    0x2d5f313: push   r14
    0x2d5f315: push   rbx
    0x2d5f316: push   rax
    0x2d5f317: mov    r14,rdi
    0x2d5f31a: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f31f: mov    rbx,rax
    0x2d5f322: test   rbx,rbx
    0x2d5f325: je     2d5f368
    0x2d5f327: mov    rdi,rbx
    0x2d5f32a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d5f32f: mov    r15d,eax
    0x2d5f332: mov    rdi,rbx
    0x2d5f335: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x2d5f33a: mov    ebp,eax
    0x2d5f33c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f341: mov    rdi,rax
    0x2d5f344: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2d5f349: mov    edx,DWORD PTR [r14+0x10]
    0x2d5f34d: mov    ecx,DWORD PTR [r14+0x14]
    0x2d5f351: mov    rdi,rax
    0x2d5f354: mov    rsi,rbx
    0x2d5f357: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2d5f35c: mov    DWORD PTR [r14+0x10],r15d
    0x2d5f360: mov    DWORD PTR [r14+0x14],ebp
    0x2d5f364: mov    al,0x1
    0x2d5f366: jmp    2d5f36a
    0x2d5f368: xor    eax,eax
    0x2d5f36a: add    rsp,0x8
    0x2d5f36e: pop    rbx
    0x2d5f36f: pop    r14
    0x2d5f371: pop    r15
    0x2d5f373: pop    rbp
    0x2d5f374: ret
    */
    xp2::unimplemented(0x2d5f310);
}

// XP2 pending 0x2d62220
CommandSetResource::~CommandSetResource() {
    /* XP2 assembly
    0x2d62220: push   rbx
    0x2d62221: mov    rbx,rdi
    0x2d62224: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62229: mov    rdi,rbx
    0x2d6222c: pop    rbx
    0x2d6222d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d62220);
}

// XP2 pending 0x2d62240
unsigned int CommandSetResource::GetType() const {
    /* XP2 assembly
    0x2d62240: mov    eax,0x2ebae274
    0x2d62245: ret
    */
    xp2::unimplemented(0x2d62240);
}

} // namespace xp2::GameCore::WorldBuilder::Map
