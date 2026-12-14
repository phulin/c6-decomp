#include "xp2/GameCore/ObjectPairing/Manager.hpp"

namespace xp2::GameCore::ObjectPairing {

// XP2 pending 0x2696480
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2696480: push   r15
    0x2696482: push   r14
    0x2696484: push   r12
    0x2696486: push   rbx
    0x2696487: sub    rsp,0x38
    0x269648b: mov    rbx,rsi
    0x269648e: mov    r14,rdi
    0x2696491: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2696496: mov    r15,rax
    0x2696499: mov    r12,rsp
    0x269649c: mov    rdi,r12
    0x269649f: mov    rsi,rbx
    0x26964a2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x26964a7: mov    rdi,r15
    0x26964aa: mov    rsi,r14
    0x26964ad: mov    rdx,r12
    0x26964b0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x26964b5: mov    rcx,QWORD PTR [rip+0x14799fc]        # 3b0feb8 <GameCore::ObjectPairing::Manager::ms_uiComponentIndex-0xefdfc>
    0x26964bc: mov    DWORD PTR [rcx],eax
    0x26964be: mov    rdi,rsp
    0x26964c1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x26964c6: mov    rdi,r14
    0x26964c9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26964ce: mov    rcx,QWORD PTR [rip+0x1477e6b]        # 3b0e340 <GameCore::ObjectPairing::Manager::ms_uiComponentID-0xf3328>
    0x26964d5: mov    DWORD PTR [rcx],eax
    0x26964d7: add    rsp,0x38
    0x26964db: pop    rbx
    0x26964dc: pop    r12
    0x26964de: pop    r14
    0x26964e0: pop    r15
    0x26964e2: ret
    0x26964e3: mov    rbx,rax
    0x26964e6: mov    rdi,rsp
    0x26964e9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x26964ee: mov    rdi,rbx
    0x26964f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2696480);
}

// XP2 pending 0x2696500
GameCore::ObjectPairing::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2696500: push   rbp
    0x2696501: push   r14
    0x2696503: push   rbx
    0x2696504: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2696509: mov    ebp,eax
    0x269650b: lea    rdx,[rip+0x86bc61]        # 2f02173 <typeinfo name for GameCore::ObjectPairing::Manager+0x23>
    0x2696512: mov    edi,0x130
    0x2696517: mov    ecx,0x50
    0x269651c: mov    r8d,0x33
    0x2696522: xor    r9d,r9d
    0x2696525: mov    esi,ebp
    0x2696527: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x269652c: mov    rbx,rax
    0x269652f: mov    rdi,rbx
    0x2696532: call   1e60440 <GameCore::ObjectPairing::Manager::Manager()@plt>
    0x2696537: mov    rax,rbx
    0x269653a: pop    rbx
    0x269653b: pop    r14
    0x269653d: pop    rbp
    0x269653e: ret
    0x269653f: mov    r14,rax
    0x2696542: lea    rdx,[rip+0x86bc2a]        # 2f02173 <typeinfo name for GameCore::ObjectPairing::Manager+0x23>
    0x2696549: mov    ecx,0x50
    0x269654e: mov    r8d,0x33
    0x2696554: xor    r9d,r9d
    0x2696557: mov    rdi,rbx
    0x269655a: mov    esi,ebp
    0x269655c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2696561: mov    rdi,r14
    0x2696564: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2696500);
}

// XP2 pending 0x26966e0
// XP2 pending 0x2696720
Manager::~Manager() {
    /* XP2 assembly
    0x26966e0: push   rbx
    0x26966e1: mov    rbx,rdi
    0x26966e4: mov    rax,QWORD PTR [rip+0x147fd3d]        # 3b16428 <vtable for GameCore::ObjectPairing::Manager+0x642e8>
    0x26966eb: add    rax,0x10
    0x26966ef: mov    QWORD PTR [rbx],rax
    0x26966f2: lea    rdi,[rbx+0xf0]
    0x26966f9: call   1e6ff90 <FAutoVariable<eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager>::~FAutoVariable()@plt>
    0x26966fe: lea    rdi,[rbx+0xb0]
    0x2696705: call   1e71d10 <FAutoVariable<eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager>::~FAutoVariable()@plt>
    0x269670a: lea    rdi,[rbx+0x18]
    0x269670e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2696713: mov    rdi,rbx
    0x2696716: pop    rbx
    0x2696717: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2696720: push   rbx
    0x2696721: mov    rbx,rdi
    0x2696724: call   1e39430 <GameCore::ObjectPairing::Manager::~Manager()@plt>
    0x2696729: mov    rdi,rbx
    0x269672c: pop    rbx
    0x269672d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26966e0);
}

// XP2 pending 0x2696750
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2696750: mov    rax,QWORD PTR [rdi]
    0x2696753: jmp    QWORD PTR [rax+0x20]
    */
    xp2::unimplemented(0x2696750);
}

// XP2 pending 0x26967a0
GameCore::ObjectPairing::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x26967a0: push   rax
    0x26967a1: call   1e7ee70 <GameCore::ObjectPairing::Manager::Edit()@plt>
    0x26967a6: pop    rcx
    0x26967a7: ret
    */
    xp2::unimplemented(0x26967a0);
}

// XP2 pending 0x2696df0
xp2::Type<"AutoVariableString"> Manager::toString() const {
    /* XP2 assembly
    0x2696df0: push   rbx
    0x2696df1: mov    rbx,rdi
    0x2696df4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2696df9: mov    rax,rbx
    0x2696dfc: pop    rbx
    0x2696dfd: ret
    */
    xp2::unimplemented(0x2696df0);
}

} // namespace xp2::GameCore::ObjectPairing
