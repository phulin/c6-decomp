#include "xp2/GameEffects/Collections/EmergencyCapitalCities.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239b890
// XP2 pending 0x239b900
EmergencyCapitalCities::~EmergencyCapitalCities() {
    /* XP2 assembly
    0x239b890: push   r15
    0x239b892: push   r14
    0x239b894: push   rbx
    0x239b895: mov    r15,rdi
    0x239b898: mov    rax,QWORD PTR [rip+0x177d1f9]        # 3b18a98 <vtable for GameEffects::Collections::EmergencyCapitalCities+0xe7e08>
    0x239b89f: add    rax,0x10
    0x239b8a3: mov    QWORD PTR [r15],rax
    0x239b8a6: lea    r14,[r15+0x58]
    0x239b8aa: mov    rdi,r14
    0x239b8ad: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b8b2: lea    rbx,[r15+0x68]
    0x239b8b6: mov    rdi,rbx
    0x239b8b9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b8be: mov    rdi,rbx
    0x239b8c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8c6: mov    rdi,r14
    0x239b8c9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8ce: mov    rdi,r15
    0x239b8d1: pop    rbx
    0x239b8d2: pop    r14
    0x239b8d4: pop    r15
    0x239b8d6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b8db: mov    rbx,rax
    0x239b8de: lea    rdi,[r15+0x68]
    0x239b8e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8e7: mov    rdi,r14
    0x239b8ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b8ef: mov    rdi,r15
    0x239b8f2: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b8f7: mov    rdi,rbx
    0x239b8fa: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239b900: push   rbx
    0x239b901: mov    rbx,rdi
    0x239b904: call   1e04250 <GameEffects::Collections::EmergencyCapitalCities::~EmergencyCapitalCities()@plt>
    0x239b909: mov    rdi,rbx
    0x239b90c: pop    rbx
    0x239b90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239b890);
}

// XP2 pending 0x239b930
void EmergencyCapitalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239b930: ret
    */
    xp2::unimplemented(0x239b930);
}

// XP2 pending 0x2567210
EmergencyCapitalCities::EmergencyCapitalCities() {
    /* XP2 assembly
    0x2567210: push   r15
    0x2567212: push   r14
    0x2567214: push   rbx
    0x2567215: mov    rbx,rdi
    0x2567218: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256721d: mov    rax,QWORD PTR [rip+0x15b1874]        # 3b18a98 <vtable for GameEffects::Collections::EmergencyCapitalCities+0xe7e08>
    0x2567224: add    rax,0x10
    0x2567228: mov    QWORD PTR [rbx],rax
    0x256722b: lea    r14,[rbx+0x58]
    0x256722f: mov    rdi,r14
    0x2567232: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567237: lea    rdi,[rbx+0x68]
    0x256723b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2567240: pop    rbx
    0x2567241: pop    r14
    0x2567243: pop    r15
    0x2567245: ret
    0x2567246: mov    r15,rax
    0x2567249: mov    rdi,r14
    0x256724c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2567251: jmp    2567256
    0x2567253: mov    r15,rax
    0x2567256: mov    rdi,rbx
    0x2567259: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256725e: mov    rdi,r15
    0x2567261: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2567210);
}

} // namespace xp2::GameEffects::Collections
