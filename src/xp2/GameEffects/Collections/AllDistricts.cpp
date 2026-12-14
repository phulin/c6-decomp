#include "xp2/GameEffects/Collections/AllDistricts.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2398ea0
// XP2 pending 0x2398f10
AllDistricts::~AllDistricts() {
    /* XP2 assembly
    0x2398ea0: push   r15
    0x2398ea2: push   r14
    0x2398ea4: push   rbx
    0x2398ea5: mov    r15,rdi
    0x2398ea8: mov    rax,QWORD PTR [rip+0x1772cb9]        # 3b0bb68 <vtable for GameEffects::Collections::AllDistricts+0xdb478>
    0x2398eaf: add    rax,0x10
    0x2398eb3: mov    QWORD PTR [r15],rax
    0x2398eb6: lea    r14,[r15+0x58]
    0x2398eba: mov    rdi,r14
    0x2398ebd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398ec2: lea    rbx,[r15+0x68]
    0x2398ec6: mov    rdi,rbx
    0x2398ec9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398ece: mov    rdi,rbx
    0x2398ed1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398ed6: mov    rdi,r14
    0x2398ed9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398ede: mov    rdi,r15
    0x2398ee1: pop    rbx
    0x2398ee2: pop    r14
    0x2398ee4: pop    r15
    0x2398ee6: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398eeb: mov    rbx,rax
    0x2398eee: lea    rdi,[r15+0x68]
    0x2398ef2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398ef7: mov    rdi,r14
    0x2398efa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398eff: mov    rdi,r15
    0x2398f02: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2398f07: mov    rdi,rbx
    0x2398f0a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2398f10: push   rbx
    0x2398f11: mov    rbx,rdi
    0x2398f14: call   1e251d0 <GameEffects::Collections::AllDistricts::~AllDistricts()@plt>
    0x2398f19: mov    rdi,rbx
    0x2398f1c: pop    rbx
    0x2398f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2398ea0);
}

// XP2 pending 0x2398f40
void AllDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2398f40: ret
    */
    xp2::unimplemented(0x2398f40);
}

// XP2 pending 0x25612e0
AllDistricts::AllDistricts() {
    /* XP2 assembly
    0x25612e0: push   r15
    0x25612e2: push   r14
    0x25612e4: push   rbx
    0x25612e5: mov    rbx,rdi
    0x25612e8: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25612ed: mov    rax,QWORD PTR [rip+0x15aa874]        # 3b0bb68 <vtable for GameEffects::Collections::AllDistricts+0xdb478>
    0x25612f4: add    rax,0x10
    0x25612f8: mov    QWORD PTR [rbx],rax
    0x25612fb: lea    r14,[rbx+0x58]
    0x25612ff: mov    rdi,r14
    0x2561302: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561307: lea    rdi,[rbx+0x68]
    0x256130b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2561310: pop    rbx
    0x2561311: pop    r14
    0x2561313: pop    r15
    0x2561315: ret
    0x2561316: mov    r15,rax
    0x2561319: mov    rdi,r14
    0x256131c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2561321: jmp    2561326
    0x2561323: mov    r15,rax
    0x2561326: mov    rdi,rbx
    0x2561329: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256132e: mov    rdi,r15
    0x2561331: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25612e0);
}

} // namespace xp2::GameEffects::Collections
