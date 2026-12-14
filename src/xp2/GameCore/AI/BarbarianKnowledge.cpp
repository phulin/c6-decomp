#include "xp2/GameCore/AI/BarbarianKnowledge.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1ffd930
xp2::Type<"AutoVariableString"> BarbarianKnowledge::toString() const {
    /* XP2 assembly
    0x1ffd930: push   r14
    0x1ffd932: push   rbx
    0x1ffd933: push   rax
    0x1ffd934: mov    rbx,rsi
    0x1ffd937: mov    r14,rdi
    0x1ffd93a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x1ffd93f: mov    edx,DWORD PTR [rbx]
    0x1ffd941: mov    ecx,DWORD PTR [rbx+0x4]
    0x1ffd944: mov    r8d,DWORD PTR [rbx+0x8]
    0x1ffd948: mov    r9d,DWORD PTR [rbx+0xc]
    0x1ffd94c: lea    rsi,[rip+0xe003e5]        # 2dfdd38 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x208>
    0x1ffd953: xor    eax,eax
    0x1ffd955: mov    rdi,r14
    0x1ffd958: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x1ffd95d: mov    rax,r14
    0x1ffd960: add    rsp,0x8
    0x1ffd964: pop    rbx
    0x1ffd965: pop    r14
    0x1ffd967: ret
    0x1ffd968: mov    rbx,rax
    0x1ffd96b: mov    rdi,r14
    0x1ffd96e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x1ffd973: mov    rdi,rbx
    0x1ffd976: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1ffd930);
}

// XP2 pending 0x1fff470
BarbarianKnowledge::BarbarianKnowledge() {
    /* XP2 assembly
    0x1fff470: push   rbx
    0x1fff471: mov    rbx,rdi
    0x1fff474: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x1fff479: movabs rax,0xffffffff00000000
    0x1fff483: mov    QWORD PTR [rbx+0x8],rax
    0x1fff487: pop    rbx
    0x1fff488: ret
    */
    xp2::unimplemented(0x1fff470);
}

// XP2 pending 0x1fff490
BarbarianKnowledge::BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot) {
    /* XP2 assembly
    0x1fff490: push   rbx
    0x1fff491: mov    rbx,rdi
    0x1fff494: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fff499: movabs rax,0xffffffff00000000
    0x1fff4a3: mov    QWORD PTR [rbx+0x8],rax
    0x1fff4a7: pop    rbx
    0x1fff4a8: ret
    */
    xp2::unimplemented(0x1fff490);
}

// XP2 pending 0x1fff4b0
void BarbarianKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1fff4b0: add    DWORD PTR [rdi+0x8],0x1
    0x1fff4b4: ret
    */
    xp2::unimplemented(0x1fff4b0);
}

// XP2 pending 0x1fff4c0
void BarbarianKnowledge::UpdateCamp(const GameCore::Map::Plot::Instance & plot) {
    /* XP2 assembly
    0x1fff4c0: push   rbp
    0x1fff4c1: push   r14
    0x1fff4c3: push   rbx
    0x1fff4c4: sub    rsp,0x10
    0x1fff4c8: mov    rbx,rdi
    0x1fff4cb: mov    DWORD PTR [rbx+0x8],0x0
    0x1fff4d2: lea    r14,[rsp+0x8]
    0x1fff4d7: mov    rdi,r14
    0x1fff4da: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x1fff4df: mov    ebp,0xffffffff
    0x1fff4e4: mov    esi,0xffffffff
    0x1fff4e9: mov    edx,0xffffffff
    0x1fff4ee: xor    ecx,ecx
    0x1fff4f0: mov    r8d,0x1
    0x1fff4f6: mov    rdi,r14
    0x1fff4f9: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x1fff4fe: test   rax,rax
    0x1fff501: je     1fff50d
    0x1fff503: mov    rdi,rax
    0x1fff506: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x1fff50b: mov    ebp,eax
    0x1fff50d: mov    DWORD PTR [rbx+0xc],ebp
    0x1fff510: add    rsp,0x10
    0x1fff514: pop    rbx
    0x1fff515: pop    r14
    0x1fff517: pop    rbp
    0x1fff518: ret
    */
    xp2::unimplemented(0x1fff4c0);
}

// XP2 pending 0x1fff520
void BarbarianKnowledge::LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const {
    /* XP2 assembly
    0x1fff520: push   rax
    0x1fff521: mov    r10d,edx
    0x1fff524: mov    edx,esi
    0x1fff526: test   rcx,rcx
    0x1fff529: je     1fff54e
    0x1fff52b: mov    r11,QWORD PTR [rcx]
    0x1fff52e: mov    r8d,DWORD PTR [rdi]
    0x1fff531: mov    r9d,DWORD PTR [rdi+0x4]
    0x1fff535: mov    eax,DWORD PTR [rdi+0xc]
    0x1fff538: mov    DWORD PTR [rsp],eax
    0x1fff53b: lea    rsi,[rip+0xdfe818]        # 2dfdd5a <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x22a>
    0x1fff542: xor    eax,eax
    0x1fff544: mov    rdi,rcx
    0x1fff547: mov    ecx,r10d
    0x1fff54a: call   QWORD PTR [r11+0x10]
    0x1fff54e: pop    rax
    0x1fff54f: ret
    */
    xp2::unimplemented(0x1fff520);
}

// XP2 pending 0x20043a0
BarbarianKnowledge::~BarbarianKnowledge() {
    /* XP2 assembly
    0x20043a0: ret
    */
    xp2::unimplemented(0x20043a0);
}

// XP2 pending 0x2008550
BarbarianKnowledge::BarbarianKnowledge(const GameCore::AI::BarbarianKnowledge &) {
    /* XP2 assembly
    0x2008550: push   r14
    0x2008552: push   rbx
    0x2008553: push   rax
    0x2008554: mov    rbx,rsi
    0x2008557: mov    r14,rdi
    0x200855a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x200855f: mov    rax,QWORD PTR [rbx+0x8]
    0x2008563: mov    QWORD PTR [r14+0x8],rax
    0x2008567: add    rsp,0x8
    0x200856b: pop    rbx
    0x200856c: pop    r14
    0x200856e: ret
    */
    xp2::unimplemented(0x2008550);
}

// XP2 pending 0x2167540
const GameCore::PlotCoord & BarbarianKnowledge::GetLocation() const {
    /* XP2 assembly
    0x2167540: mov    rax,rdi
    0x2167543: ret
    */
    xp2::unimplemented(0x2167540);
}

} // namespace xp2::GameCore::AI
