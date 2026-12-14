#include "xp2/GameCore/WorldBuilder/Map/CommandSetTerrain.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5ebf0
CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5ebf0: push   rbp
    0x2d5ebf1: push   r14
    0x2d5ebf3: push   rbx
    0x2d5ebf4: mov    r14d,edx
    0x2d5ebf7: mov    ebp,esi
    0x2d5ebf9: mov    rbx,rdi
    0x2d5ebfc: xor    esi,esi
    0x2d5ebfe: mov    rdx,rcx
    0x2d5ec01: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5ec06: mov    rax,QWORD PTR [rip+0xdbe6fb]        # 3b1d308 <vtable for GameCore::WorldBuilder::Map::CommandSetTerrain+0x25788>
    0x2d5ec0d: add    rax,0x10
    0x2d5ec11: mov    QWORD PTR [rbx],rax
    0x2d5ec14: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5ec17: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5ec1b: pop    rbx
    0x2d5ec1c: pop    r14
    0x2d5ec1e: pop    rbp
    0x2d5ec1f: ret
    */
    xp2::unimplemented(0x2d5ebf0);
}

// XP2 pending 0x2d5ec20
const char * CommandSetTerrain::GetName() const {
    /* XP2 assembly
    0x2d5ec20: lea    rax,[rip+0x22b6e1]        # 2f8a308 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x58>
    0x2d5ec27: ret
    */
    xp2::unimplemented(0x2d5ec20);
}

// XP2 pending 0x2d5ec30
bool CommandSetTerrain::CanRedo() const {
    /* XP2 assembly
    0x2d5ec30: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5ec30);
}

// XP2 pending 0x2d5ec40
bool CommandSetTerrain::Redo() {
    /* XP2 assembly
    0x2d5ec40: mov    rax,QWORD PTR [rdi]
    0x2d5ec43: jmp    QWORD PTR [rax+0x28]
    */
    xp2::unimplemented(0x2d5ec40);
}

// XP2 pending 0x2d5ec50
bool CommandSetTerrain::CanUndo() const {
    /* XP2 assembly
    0x2d5ec50: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5ec50);
}

// XP2 pending 0x2d5ec60
bool CommandSetTerrain::Undo() {
    /* XP2 assembly
    0x2d5ec60: push   rbp
    0x2d5ec61: push   r15
    0x2d5ec63: push   r14
    0x2d5ec65: push   r12
    0x2d5ec67: push   rbx
    0x2d5ec68: sub    rsp,0x10
    0x2d5ec6c: mov    rbx,rdi
    0x2d5ec6f: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5ec74: mov    rbp,rax
    0x2d5ec77: test   rbp,rbp
    0x2d5ec7a: je     2d5ece4
    0x2d5ec7c: mov    rdi,rbp
    0x2d5ec7f: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2d5ec84: mov    r14d,eax
    0x2d5ec87: mov    rdi,rbp
    0x2d5ec8a: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d5ec8f: mov    r15d,eax
    0x2d5ec92: mov    r12d,DWORD PTR [rbx+0x10]
    0x2d5ec96: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5ec9b: mov    rdi,rax
    0x2d5ec9e: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5eca3: cmp    r12d,r14d
    0x2d5eca6: jne    2d5ece8
    0x2d5eca8: mov    edx,DWORD PTR [rbx+0x14]
    0x2d5ecab: mov    rdi,rax
    0x2d5ecae: mov    rsi,rbp
    0x2d5ecb1: call   1edfbe0 <GameCore::Map::Terrain::Builder::SetContinentType(GameCore::Map::Plot::Instance*, GameCore::ContinentTypes)@plt>
    0x2d5ecb6: mov    rdi,rsp
    0x2d5ecb9: mov    esi,0x13ae3a55
    0x2d5ecbe: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d5ecc3: lea    r12,[rsp+0x8]
    0x2d5ecc8: mov    rdi,r12
    0x2d5eccb: mov    rsi,rbp
    0x2d5ecce: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d5ecd3: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5ecd6: mov    rdi,QWORD PTR [rsp]
    0x2d5ecda: mov    rsi,r12
    0x2d5ecdd: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2d5ece2: jmp    2d5ecf9
    0x2d5ece4: xor    eax,eax
    0x2d5ece6: jmp    2d5ed13
    0x2d5ece8: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5eceb: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d5ecee: mov    rdi,rax
    0x2d5ecf1: mov    rsi,rbp
    0x2d5ecf4: call   1f2a730 <GameCore::Map::Terrain::Builder::SetTerrainType(GameCore::Map::Plot::Instance*, GameCore::TerrainTypes, GameCore::ContinentTypes)@plt>
    0x2d5ecf9: mov    esi,DWORD PTR [rbx+0x14]
    0x2d5ecfc: cmp    esi,r15d
    0x2d5ecff: je     2d5ed09
    0x2d5ed01: mov    edi,DWORD PTR [rbx+0xc]
    0x2d5ed04: call   1fb49c0 <GameCore::WorldBuilder::Map::Manager::OnContinentTypeEdited(int, GameCore::ContinentTypes)@plt>
    0x2d5ed09: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5ed0d: mov    DWORD PTR [rbx+0x14],r15d
    0x2d5ed11: mov    al,0x1
    0x2d5ed13: add    rsp,0x10
    0x2d5ed17: pop    rbx
    0x2d5ed18: pop    r12
    0x2d5ed1a: pop    r14
    0x2d5ed1c: pop    r15
    0x2d5ed1e: pop    rbp
    0x2d5ed1f: ret
    */
    xp2::unimplemented(0x2d5ec60);
}

// XP2 pending 0x2d62160
CommandSetTerrain::~CommandSetTerrain() {
    /* XP2 assembly
    0x2d62160: push   rbx
    0x2d62161: mov    rbx,rdi
    0x2d62164: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62169: mov    rdi,rbx
    0x2d6216c: pop    rbx
    0x2d6216d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d62160);
}

// XP2 pending 0x2d62180
unsigned int CommandSetTerrain::GetType() const {
    /* XP2 assembly
    0x2d62180: mov    eax,0x3e84da5b
    0x2d62185: ret
    */
    xp2::unimplemented(0x2d62180);
}

} // namespace xp2::GameCore::WorldBuilder::Map
