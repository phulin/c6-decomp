#include "xp2/GameCore/Unit/Upgrade/Manager.hpp"

namespace xp2::GameCore::Unit::Upgrade {

// XP2 pending 0x2c48a60
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2c48a60: push   r15
    0x2c48a62: push   r14
    0x2c48a64: push   r12
    0x2c48a66: push   rbx
    0x2c48a67: sub    rsp,0x38
    0x2c48a6b: mov    rbx,rsi
    0x2c48a6e: mov    r14,rdi
    0x2c48a71: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c48a76: mov    r15,rax
    0x2c48a79: mov    r12,rsp
    0x2c48a7c: mov    rdi,r12
    0x2c48a7f: mov    rsi,rbx
    0x2c48a82: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2c48a87: mov    rdi,r15
    0x2c48a8a: mov    rsi,r14
    0x2c48a8d: mov    rdx,r12
    0x2c48a90: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2c48a95: mov    rcx,QWORD PTR [rip+0xecd354]        # 3b15df0 <GameCore::Unit::Upgrade::Manager::ms_uiComponentIndex-0xea724>
    0x2c48a9c: mov    DWORD PTR [rcx],eax
    0x2c48a9e: mov    rdi,rsp
    0x2c48aa1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2c48aa6: mov    rdi,r14
    0x2c48aa9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c48aae: mov    rcx,QWORD PTR [rip+0xed4a8b]        # 3b1d540 <GameCore::Unit::Upgrade::Manager::ms_uiComponentID-0xe9368>
    0x2c48ab5: mov    DWORD PTR [rcx],eax
    0x2c48ab7: add    rsp,0x38
    0x2c48abb: pop    rbx
    0x2c48abc: pop    r12
    0x2c48abe: pop    r14
    0x2c48ac0: pop    r15
    0x2c48ac2: ret
    0x2c48ac3: mov    rbx,rax
    0x2c48ac6: mov    rdi,rsp
    0x2c48ac9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2c48ace: mov    rdi,rbx
    0x2c48ad1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c48a60);
}

// XP2 pending 0x2c48ae0
GameCore::Unit::Upgrade::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2c48ae0: push   rbp
    0x2c48ae1: push   r14
    0x2c48ae3: push   rbx
    0x2c48ae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c48ae9: mov    ebp,eax
    0x2c48aeb: lea    rdx,[rip+0x32ac41]        # 2f73733 <Serialization::CurrentVersion+0x93>
    0x2c48af2: mov    edi,0x18
    0x2c48af7: mov    ecx,0x2a
    0x2c48afc: mov    r8d,0x33
    0x2c48b02: xor    r9d,r9d
    0x2c48b05: mov    esi,ebp
    0x2c48b07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c48b0c: mov    rbx,rax
    0x2c48b0f: xorps  xmm0,xmm0
    0x2c48b12: movups XMMWORD PTR [rbx],xmm0
    0x2c48b15: mov    QWORD PTR [rbx+0x10],0x0
    0x2c48b1d: mov    rdi,rbx
    0x2c48b20: call   1dff7d0 <GameCore::Unit::Upgrade::Manager::Manager()@plt>
    0x2c48b25: mov    rax,rbx
    0x2c48b28: pop    rbx
    0x2c48b29: pop    r14
    0x2c48b2b: pop    rbp
    0x2c48b2c: ret
    0x2c48b2d: mov    r14,rax
    0x2c48b30: lea    rdx,[rip+0x32abfc]        # 2f73733 <Serialization::CurrentVersion+0x93>
    0x2c48b37: mov    ecx,0x2a
    0x2c48b3c: mov    r8d,0x33
    0x2c48b42: xor    r9d,r9d
    0x2c48b45: mov    rdi,rbx
    0x2c48b48: mov    esi,ebp
    0x2c48b4a: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c48b4f: mov    rdi,r14
    0x2c48b52: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c48ae0);
}

// XP2 pending 0x2c48b60
const GameCore::Game::Instance & Manager::GetParent() const {
    /* XP2 assembly
    0x2c48b60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b64: ret
    */
    xp2::unimplemented(0x2c48b60);
}

// XP2 pending 0x2c48b70
GameCore::Game::Instance & Manager::EditParent() {
    /* XP2 assembly
    0x2c48b70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b74: ret
    */
    xp2::unimplemented(0x2c48b70);
}

// XP2 pending 0x2c49660
Manager::Manager() {
    /* XP2 assembly
    0x2c49660: push   rbx
    0x2c49661: mov    rbx,rdi
    0x2c49664: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2c49669: mov    rax,QWORD PTR [rip+0xecce08]        # 3b16478 <vtable for GameCore::Unit::Upgrade::Manager+0x2ef08>
    0x2c49670: add    rax,0x10
    0x2c49674: mov    QWORD PTR [rbx],rax
    0x2c49677: pop    rbx
    0x2c49678: ret
    */
    xp2::unimplemented(0x2c49660);
}

// XP2 pending 0x2c496c0
Manager::~Manager() {
    /* XP2 assembly
    0x2c496c0: push   rbx
    0x2c496c1: mov    rbx,rdi
    0x2c496c4: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2c496c9: mov    rdi,rbx
    0x2c496cc: pop    rbx
    0x2c496cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c496c0);
}

} // namespace xp2::GameCore::Unit::Upgrade
