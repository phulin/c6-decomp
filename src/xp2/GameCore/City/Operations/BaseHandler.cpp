#include "xp2/GameCore/City/Operations/BaseHandler.hpp"

namespace xp2::GameCore::City::Operations {

// XP2 pending 0x28215f0
void BaseHandler::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest) {
    /* XP2 assembly
    0x28215f0: push   rbp
    0x28215f1: push   r14
    0x28215f3: push   rbx
    0x28215f4: sub    rsp,0x10
    0x28215f8: mov    rbx,rsi
    0x28215fb: mov    r14,rdi
    0x28215fe: mov    rdi,rbx
    0x2821601: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2821606: mov    ebp,eax
    0x2821608: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x282160d: cmp    ebp,eax
    0x282160f: jne    2821647
    0x2821611: mov    rdi,rsp
    0x2821614: mov    esi,0xee1daddc
    0x2821619: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x282161e: lea    rbp,[rsp+0x8]
    0x2821623: mov    rdi,rbp
    0x2821626: mov    rsi,rbx
    0x2821629: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x282162e: mov    rax,QWORD PTR [r14]
    0x2821631: mov    rdi,r14
    0x2821634: call   QWORD PTR [rax+0x18]
    0x2821637: mov    rdi,QWORD PTR [rsp]
    0x282163b: xor    ecx,ecx
    0x282163d: mov    rsi,rbp
    0x2821640: mov    edx,eax
    0x2821642: call   1eea180 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int, int)@plt>
    0x2821647: add    rsp,0x10
    0x282164b: pop    rbx
    0x282164c: pop    r14
    0x282164e: pop    rbp
    0x282164f: ret
    */
    xp2::unimplemented(0x28215f0);
}

// XP2 pending 0x2821690
// XP2 pending 0x28216a0
BaseHandler::~BaseHandler() {
    /* XP2 assembly
    0x2821690: ret
    */
    /* XP2 assembly
    0x28216a0: ud2
    */
    xp2::unimplemented(0x2821690);
}

// XP2 pending 0x28216d0
GameCore::SharedParameters::Instance * BaseHandler::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x28216d0: mov    rax,rsi
    0x28216d3: ret
    */
    xp2::unimplemented(0x28216d0);
}

// XP2 pending 0x28216e0
const GameCore::SharedParameters::Instance * BaseHandler::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x28216e0: mov    rax,rsi
    0x28216e3: ret
    */
    xp2::unimplemented(0x28216e0);
}

// XP2 pending 0x2822940
BaseHandler::BaseHandler() {
    /* XP2 assembly
    0x2822940: mov    rax,QWORD PTR [rip+0x12f0241]        # 3b12b88 <vtable for GameCore::City::Operations::BaseHandler+0x58620>
    0x2822947: add    rax,0x10
    0x282294b: mov    QWORD PTR [rdi],rax
    0x282294e: ret
    */
    xp2::unimplemented(0x2822940);
}

} // namespace xp2::GameCore::City::Operations
