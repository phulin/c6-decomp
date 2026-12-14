#include "xp2/GameCore/AI/HomelandUnit.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2134b80
HomelandUnit::HomelandUnit() {
    /* XP2 assembly
    0x2134b80: push   r14
    0x2134b82: push   rbx
    0x2134b83: push   rax
    0x2134b84: mov    rbx,rdi
    0x2134b87: mov    QWORD PTR [rbx],0x0
    0x2134b8e: mov    BYTE PTR [rbx+0x8],0x1
    0x2134b92: lea    r14,[rbx+0x10]
    0x2134b96: mov    rdi,r14
    0x2134b99: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2134b9e: add    rbx,0x30
    0x2134ba2: mov    esi,0xffffffff
    0x2134ba7: mov    rdi,rbx
    0x2134baa: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2134baf: add    rsp,0x8
    0x2134bb3: pop    rbx
    0x2134bb4: pop    r14
    0x2134bb6: ret
    0x2134bb7: mov    rbx,rax
    0x2134bba: mov    rdi,r14
    0x2134bbd: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2134bc2: mov    rdi,rbx
    0x2134bc5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2134b80);
}

// XP2 pending 0x213ca30
void HomelandUnit::SetID(unsigned int id) {
    /* XP2 assembly
    0x213ca30: mov    DWORD PTR [rdi],esi
    0x213ca32: ret
    */
    xp2::unimplemented(0x213ca30);
}

// XP2 pending 0x213ca40
void HomelandUnit::SetMarkComplete(bool mark) {
    /* XP2 assembly
    0x213ca40: mov    BYTE PTR [rdi+0x8],sil
    0x213ca44: ret
    */
    xp2::unimplemented(0x213ca40);
}

// XP2 pending 0x213ca50
void HomelandUnit::SetUnitOrder(const GameCore::Unit::Operations::Request & request) {
    /* XP2 assembly
    0x213ca50: add    rdi,0x30
    0x213ca54: jmp    1f06750 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request const&)@plt>
    */
    xp2::unimplemented(0x213ca50);
}

// XP2 pending 0x213cc50
HomelandUnit::~HomelandUnit() {
    /* XP2 assembly
    0x213cc50: push   rbx
    0x213cc51: mov    rbx,rdi
    0x213cc54: lea    rdi,[rbx+0x30]
    0x213cc58: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x213cc5d: add    rbx,0x10
    0x213cc61: mov    rdi,rbx
    0x213cc64: pop    rbx
    0x213cc65: jmp    1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    */
    xp2::unimplemented(0x213cc50);
}

// XP2 pending 0x213cd00
void HomelandUnit::SetUnitCommand(const GameCore::Unit::Commands::Request & request) {
    /* XP2 assembly
    0x213cd00: add    rdi,0x10
    0x213cd04: jmp    1f42930 <GameCore::Unit::Commands::Request::operator=(GameCore::Unit::Commands::Request const&)@plt>
    */
    xp2::unimplemented(0x213cd00);
}

// XP2 pending 0x213d0f0
int HomelandUnit::GetID() const {
    /* XP2 assembly
    0x213d0f0: mov    eax,DWORD PTR [rdi]
    0x213d0f2: ret
    */
    xp2::unimplemented(0x213d0f0);
}

// XP2 pending 0x213d100
const GameCore::Unit::Operations::Request & HomelandUnit::GetUnitOrder() const {
    /* XP2 assembly
    0x213d100: lea    rax,[rdi+0x30]
    0x213d104: ret
    */
    xp2::unimplemented(0x213d100);
}

// XP2 pending 0x213d110
bool HomelandUnit::MarkComplete() const {
    /* XP2 assembly
    0x213d110: mov    al,BYTE PTR [rdi+0x8]
    0x213d113: ret
    */
    xp2::unimplemented(0x213d110);
}

// XP2 pending 0x213d1b0
const GameCore::Unit::Commands::Request & HomelandUnit::GetUnitCommand() const {
    /* XP2 assembly
    0x213d1b0: lea    rax,[rdi+0x10]
    0x213d1b4: ret
    */
    xp2::unimplemented(0x213d1b0);
}

// XP2 pending 0x2140210
HomelandUnit::HomelandUnit(const GameCore::AI::HomelandUnit &) {
    /* XP2 assembly
    0x2140210: push   r14
    0x2140212: push   rbx
    0x2140213: push   rax
    0x2140214: mov    r14,rsi
    0x2140217: mov    rbx,rdi
    0x214021a: mov    al,BYTE PTR [r14+0x8]
    0x214021e: mov    BYTE PTR [rbx+0x8],al
    0x2140221: mov    rax,QWORD PTR [r14]
    0x2140224: mov    QWORD PTR [rbx],rax
    0x2140227: lea    rdi,[rbx+0x10]
    0x214022b: lea    rsi,[r14+0x10]
    0x214022f: call   1edf1a0 <GameCore::Unit::Commands::Request::Request(GameCore::Unit::Commands::Request const&)@plt>
    0x2140234: add    rbx,0x30
    0x2140238: add    r14,0x30
    0x214023c: mov    rdi,rbx
    0x214023f: mov    rsi,r14
    0x2140242: add    rsp,0x8
    0x2140246: pop    rbx
    0x2140247: pop    r14
    0x2140249: jmp    1e6d9b0 <GameCore::Unit::Operations::Request::Request(GameCore::Unit::Operations::Request const&)@plt>
    */
    xp2::unimplemented(0x2140210);
}

// XP2 pending 0x21402d0
HomelandUnit::HomelandUnit(GameCore::AI::HomelandUnit &&) {
    /* XP2 assembly
    0x21402d0: push   r14
    0x21402d2: push   rbx
    0x21402d3: push   rax
    0x21402d4: mov    r14,rsi
    0x21402d7: mov    rbx,rdi
    0x21402da: mov    al,BYTE PTR [r14+0x8]
    0x21402de: mov    BYTE PTR [rbx+0x8],al
    0x21402e1: mov    rax,QWORD PTR [r14]
    0x21402e4: mov    QWORD PTR [rbx],rax
    0x21402e7: lea    rdi,[rbx+0x10]
    0x21402eb: lea    rsi,[r14+0x10]
    0x21402ef: call   1f49fa0 <GameCore::Unit::Commands::Request::Request(GameCore::Unit::Commands::Request&&)@plt>
    0x21402f4: add    rbx,0x30
    0x21402f8: add    r14,0x30
    0x21402fc: mov    rdi,rbx
    0x21402ff: mov    rsi,r14
    0x2140302: add    rsp,0x8
    0x2140306: pop    rbx
    0x2140307: pop    r14
    0x2140309: jmp    1ee4a20 <GameCore::Unit::Operations::Request::Request(GameCore::Unit::Operations::Request&&)@plt>
    */
    xp2::unimplemented(0x21402d0);
}

} // namespace xp2::GameCore::AI
