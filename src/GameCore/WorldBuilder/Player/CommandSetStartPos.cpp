#include "GameCore/WorldBuilder/Player/CommandSetStartPos.hpp"

namespace GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6da90
CommandSetStartPos::CommandSetStartPos(int iPlot, const GameCore::Map::StartPosInfo & kInfo) : m_StartPosInfo(kInfo) {
    /* XP2 assembly
    0x2d6da90: push   rbp
    0x2d6da91: push   r14
    0x2d6da93: push   rbx
    0x2d6da94: mov    r14,rdx
    0x2d6da97: mov    ebp,esi
    0x2d6da99: mov    rbx,rdi
    0x2d6da9c: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d6daa1: mov    rax,QWORD PTR [rip+0xda7b78]        # 3b15620 <vtable for GameCore::WorldBuilder::Player::CommandSetStartPos+0x1cdd0>
    0x2d6daa8: add    rax,0x10
    0x2d6daac: mov    QWORD PTR [rbx],rax
    0x2d6daaf: mov    DWORD PTR [rbx+0x8],ebp
    0x2d6dab2: mov    DWORD PTR [rbx+0xc],0xffffffff
    0x2d6dab9: mov    rax,QWORD PTR [r14]
    0x2d6dabc: mov    QWORD PTR [rbx+0x10],rax
    0x2d6dac0: pop    rbx
    0x2d6dac1: pop    r14
    0x2d6dac3: pop    rbp
    0x2d6dac4: ret
    */
    xp2::unimplemented(0x2d6da90);
}

// XP2 pending 0x2d6dad0
CommandSetStartPos::CommandSetStartPos(const GameCore::PlotCoord & rLoc, const GameCore::Map::StartPosInfo & kInfo) : m_StartPosInfo(kInfo) {
    /* XP2 assembly
    0x2d6dad0: push   r15
    0x2d6dad2: push   r14
    0x2d6dad4: push   rbx
    0x2d6dad5: mov    r14,rdx
    0x2d6dad8: mov    rbx,rsi
    0x2d6dadb: mov    r15,rdi
    0x2d6dade: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d6dae3: mov    rdi,rax
    0x2d6dae6: mov    rsi,rbx
    0x2d6dae9: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d6daee: mov    rdi,r15
    0x2d6daf1: mov    esi,eax
    0x2d6daf3: mov    rdx,r14
    0x2d6daf6: pop    rbx
    0x2d6daf7: pop    r14
    0x2d6daf9: pop    r15
    0x2d6dafb: jmp    1f49330 <GameCore::WorldBuilder::Player::CommandSetStartPos::CommandSetStartPos(int, GameCore::Map::StartPosInfo const&)@plt>
    */
    xp2::unimplemented(0x2d6dad0);
}

// XP2 pending 0x2d6db00
const char * CommandSetStartPos::GetName() const {
    /* XP2 assembly
    0x2d6db00: lea    rax,[rip+0x21ea29]        # 2f8c530 <rapidjson::internal::Pow10(int)::e+0xa20>
    0x2d6db07: ret
    */
    xp2::unimplemented(0x2d6db00);
}

// XP2 pending 0x2d6db10
bool CommandSetStartPos::CanRedo() const {
    /* XP2 assembly
    0x2d6db10: push   rbx
    0x2d6db11: mov    rbx,rdi
    0x2d6db14: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d6db19: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6db1c: mov    rdi,rax
    0x2d6db1f: pop    rbx
    0x2d6db20: jmp    1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d6db10);
}

// XP2 pending 0x2d6db30
bool CommandSetStartPos::Redo() {
    /* XP2 assembly
    0x2d6db30: push   rbp
    0x2d6db31: push   r15
    0x2d6db33: push   r14
    0x2d6db35: push   rbx
    0x2d6db36: push   rax
    0x2d6db37: mov    rbx,rdi
    0x2d6db3a: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d6db3f: mov    rbp,rax
    0x2d6db42: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6db45: mov    rdi,rbp
    0x2d6db48: call   1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    0x2d6db4d: test   al,al
    0x2d6db4f: je     2d6db7e
    0x2d6db51: mov    rdi,rbp
    0x2d6db54: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2d6db59: mov    r14,rax
    0x2d6db5c: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6db5f: mov    rdi,r14
    0x2d6db62: call   1f124a0 <GameCore::Map::StartPositioner::GetStartPosInfo(int) const@plt>
    0x2d6db67: mov    QWORD PTR [rsp],rax
    0x2d6db6b: lea    rbp,[rbx+0x10]
    0x2d6db6f: mov    rdi,rsp
    0x2d6db72: mov    rsi,rbp
    0x2d6db75: call   1f63520 <GameCore::Map::StartPosInfo::operator==(GameCore::Map::StartPosInfo const&) const@plt>
    0x2d6db7a: test   al,al
    0x2d6db7c: je     2d6db82
    0x2d6db7e: xor    eax,eax
    0x2d6db80: jmp    2d6dbee
    0x2d6db82: mov    eax,DWORD PTR [rbp+0x0]
    0x2d6db85: add    eax,0xffffffff
    0x2d6db88: mov    r15d,0xffffffff
    0x2d6db8e: cmp    eax,0x2
    0x2d6db91: ja     2d6dba1
    0x2d6db93: mov    rdi,r14
    0x2d6db96: mov    rsi,rbp
    0x2d6db99: call   1f3a490 <GameCore::Map::StartPositioner::GetStartPosition(GameCore::Map::StartPosInfo const&) const@plt>
    0x2d6db9e: mov    r15d,eax
    0x2d6dba1: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6dba4: mov    rdi,r14
    0x2d6dba7: mov    rdx,rbp
    0x2d6dbaa: call   1f11c80 <GameCore::Map::StartPositioner::SetStartPosition(int, GameCore::Map::StartPosInfo const&)@plt>
    0x2d6dbaf: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6dbb2: call   1e271a0 <GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int)@plt>
    0x2d6dbb7: cmp    r15d,0xffffffff
    0x2d6dbbb: je     2d6dbc5
    0x2d6dbbd: mov    edi,r15d
    0x2d6dbc0: call   1e271a0 <GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int)@plt>
    0x2d6dbc5: mov    esi,DWORD PTR [rbx+0xc]
    0x2d6dbc8: cmp    esi,0xffffffff
    0x2d6dbcb: je     2d6dbe0
    0x2d6dbcd: mov    rdx,rsp
    0x2d6dbd0: mov    rdi,r14
    0x2d6dbd3: call   1f11c80 <GameCore::Map::StartPositioner::SetStartPosition(int, GameCore::Map::StartPosInfo const&)@plt>
    0x2d6dbd8: mov    edi,DWORD PTR [rbx+0xc]
    0x2d6dbdb: call   1e271a0 <GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(int)@plt>
    0x2d6dbe0: mov    rax,QWORD PTR [rsp]
    0x2d6dbe4: mov    QWORD PTR [rbx+0x10],rax
    0x2d6dbe8: mov    DWORD PTR [rbx+0xc],r15d
    0x2d6dbec: mov    al,0x1
    0x2d6dbee: add    rsp,0x8
    0x2d6dbf2: pop    rbx
    0x2d6dbf3: pop    r14
    0x2d6dbf5: pop    r15
    0x2d6dbf7: pop    rbp
    0x2d6dbf8: ret
    */
    xp2::unimplemented(0x2d6db30);
}

// XP2 pending 0x2d6dc80
bool CommandSetStartPos::CanUndo() const {
    /* XP2 assembly
    0x2d6dc80: push   rbx
    0x2d6dc81: mov    rbx,rdi
    0x2d6dc84: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d6dc89: mov    esi,DWORD PTR [rbx+0x8]
    0x2d6dc8c: mov    rdi,rax
    0x2d6dc8f: pop    rbx
    0x2d6dc90: jmp    1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d6dc80);
}

// XP2 pending 0x2d6dca0
bool CommandSetStartPos::Undo() {
    /* XP2 assembly
    0x2d6dca0: mov    rax,QWORD PTR [rdi]
    0x2d6dca3: jmp    QWORD PTR [rax+0x38]
    */
    xp2::unimplemented(0x2d6dca0);
}

// XP2 pending 0x2d6e9e0
CommandSetStartPos::~CommandSetStartPos() {
    /* XP2 assembly
    0x2d6e9e0: push   rbx
    0x2d6e9e1: mov    rbx,rdi
    0x2d6e9e4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e9e9: mov    rdi,rbx
    0x2d6e9ec: pop    rbx
    0x2d6e9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e9e0);
}

// XP2 pending 0x2d6ea00
unsigned int CommandSetStartPos::GetType() const {
    /* XP2 assembly
    0x2d6ea00: mov    eax,0x23d2a0f6
    0x2d6ea05: ret
    */
    xp2::unimplemented(0x2d6ea00);
}

} // namespace GameCore::WorldBuilder::Player
