#include "xp2/GameCore/Messages/DiplomacyStatement.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2917d30
// XP2 pending 0x2d23030
DiplomacyStatement::~DiplomacyStatement() {
    /* XP2 assembly
    0x2917d30: push   rbx
    0x2917d31: mov    rbx,rdi
    0x2917d34: mov    rax,QWORD PTR [rip+0x12080ad]        # 3b1fde8 <vtable for GameCore::Messages::DiplomacyStatement+0x2bca8>
    0x2917d3b: add    rax,0x10
    0x2917d3f: mov    QWORD PTR [rbx],rax
    0x2917d42: lea    rdi,[rbx+0x20]
    0x2917d46: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2917d4b: mov    rdi,rbx
    0x2917d4e: pop    rbx
    0x2917d4f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d23030: push   rbx
    0x2d23031: mov    rbx,rdi
    0x2d23034: call   1e2a700 <GameCore::Messages::DiplomacyStatement::~DiplomacyStatement()@plt>
    0x2d23039: mov    rdi,rbx
    0x2d2303c: pop    rbx
    0x2d2303d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2917d30);
}

// XP2 pending 0x2d22fb0
void DiplomacyStatement::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22fb0: push   rbp
    0x2d22fb1: push   r15
    0x2d22fb3: push   r14
    0x2d22fb5: push   rbx
    0x2d22fb6: push   rax
    0x2d22fb7: mov    r14,rdx
    0x2d22fba: mov    r15,rsi
    0x2d22fbd: mov    rbx,rdi
    0x2d22fc0: lea    rdi,[rbx+0x20]
    0x2d22fc4: mov    esi,0xbaef29be
    0x2d22fc9: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2d22fce: mov    rdi,rax
    0x2d22fd1: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2d22fd6: mov    ebp,eax
    0x2d22fd8: mov    edi,ebp
    0x2d22fda: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2d22fdf: mov    ecx,DWORD PTR [rbx+0x18]
    0x2d22fe2: mov    r8d,DWORD PTR [rbx+0x1c]
    0x2d22fe6: test   rax,rax
    0x2d22fe9: lea    r9,[rip+0xdaf81]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2d22ff0: cmovne r9,rax
    0x2d22ff4: mov    DWORD PTR [rsp],ebp
    0x2d22ff7: lea    rdx,[rip+0x2618dd]        # 2f848db <typeinfo name for GameCore::Messages::CivicsCommand+0x10b>
    0x2d22ffe: xor    eax,eax
    0x2d23000: mov    rdi,r15
    0x2d23003: mov    rsi,r14
    0x2d23006: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d2300b: add    rsp,0x8
    0x2d2300f: pop    rbx
    0x2d23010: pop    r14
    0x2d23012: pop    r15
    0x2d23014: pop    rbp
    0x2d23015: ret
    */
    xp2::unimplemented(0x2d22fb0);
}

} // namespace xp2::GameCore::Messages
