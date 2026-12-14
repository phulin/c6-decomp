#include "xp2/GameCore/Player/Operations/StartObserverMode.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x2b5a570
bool StartObserverMode::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2b5a570: mov    al,0x1
    0x2b5a572: ret
    */
    xp2::unimplemented(0x2b5a570);
}

// XP2 pending 0x2b5a580
bool StartObserverMode::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2b5a580: mov    al,0x1
    0x2b5a582: ret
    */
    xp2::unimplemented(0x2b5a580);
}

// XP2 pending 0x2b5a590
GameCore::Player::Operations::BaseHandler * StartObserverMode::Create() {
    /* XP2 assembly
    0x2b5a590: push   rbp
    0x2b5a591: push   r14
    0x2b5a593: push   rbx
    0x2b5a594: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2b5a599: mov    ebp,eax
    0x2b5a59b: lea    rdx,[rip+0x40bd4e]        # 2f662f0 <typeinfo name for GameCore::Player::Operations::BaseHandler* ()+0x30>
    0x2b5a5a2: mov    edi,0x58
    0x2b5a5a7: mov    ecx,0x50
    0x2b5a5ac: mov    r8d,0x33
    0x2b5a5b2: xor    r9d,r9d
    0x2b5a5b5: mov    esi,ebp
    0x2b5a5b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2b5a5bc: mov    rbx,rax
    0x2b5a5bf: mov    rdi,rbx
    0x2b5a5c2: call   1f32260 <GameCore::Player::Operations::StartObserverMode::StartObserverMode()@plt>
    0x2b5a5c7: mov    rax,rbx
    0x2b5a5ca: pop    rbx
    0x2b5a5cb: pop    r14
    0x2b5a5cd: pop    rbp
    0x2b5a5ce: ret
    0x2b5a5cf: mov    r14,rax
    0x2b5a5d2: lea    rdx,[rip+0x40bd17]        # 2f662f0 <typeinfo name for GameCore::Player::Operations::BaseHandler* ()+0x30>
    0x2b5a5d9: mov    ecx,0x50
    0x2b5a5de: mov    r8d,0x33
    0x2b5a5e4: xor    r9d,r9d
    0x2b5a5e7: mov    rdi,rbx
    0x2b5a5ea: mov    esi,ebp
    0x2b5a5ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2b5a5f1: mov    rdi,r14
    0x2b5a5f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b5a590);
}

// XP2 pending 0x2b5a600
StartObserverMode::~StartObserverMode() {
    /* XP2 assembly
    0x2b5a600: push   rbx
    0x2b5a601: mov    rbx,rdi
    0x2b5a604: call   1f18cf0 <GameCore::Player::Operations::BaseHandler::~BaseHandler()@plt>
    0x2b5a609: mov    rdi,rbx
    0x2b5a60c: pop    rbx
    0x2b5a60d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2b5a600);
}

} // namespace xp2::GameCore::Player::Operations
