#include "xp2/GameCore/Messages/GameTurnComplete.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d23330
void GameTurnComplete::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23330: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d23333: lea    r8,[rip+0x261908]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2333a: xor    eax,eax
    0x2d2333c: mov    rdi,rsi
    0x2d2333f: mov    rsi,rdx
    0x2d23342: mov    rdx,r8
    0x2d23345: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    xp2::unimplemented(0x2d23330);
}

// XP2 pending 0x2d23360
GameTurnComplete::~GameTurnComplete() {
    /* XP2 assembly
    0x2d23360: push   rbx
    0x2d23361: mov    rbx,rdi
    0x2d23364: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d23369: mov    rdi,rbx
    0x2d2336c: pop    rbx
    0x2d2336d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d23360);
}

} // namespace xp2::GameCore::Messages
