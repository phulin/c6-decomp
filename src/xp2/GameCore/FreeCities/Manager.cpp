#include "xp2/GameCore/FreeCities/Manager.hpp"

namespace xp2::GameCore::FreeCities {

// XP2 pending 0x294dd90
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x294dd90: push   r15
    0x294dd92: push   r14
    0x294dd94: push   r12
    0x294dd96: push   rbx
    0x294dd97: sub    rsp,0x38
    0x294dd9b: mov    rbx,rsi
    0x294dd9e: mov    r14,rdi
    0x294dda1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x294dda6: mov    r15,rax
    0x294dda9: mov    r12,rsp
    0x294ddac: mov    rdi,r12
    0x294ddaf: mov    rsi,rbx
    0x294ddb2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x294ddb7: mov    rdi,r15
    0x294ddba: mov    rsi,r14
    0x294ddbd: mov    rdx,r12
    0x294ddc0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x294ddc5: mov    rcx,QWORD PTR [rip+0x11bba6c]        # 3b09838 <GameCore::FreeCities::Manager::ms_uiComponentIndex-0xf6bfc>
    0x294ddcc: mov    DWORD PTR [rcx],eax
    0x294ddce: mov    rdi,rsp
    0x294ddd1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x294ddd6: mov    rdi,r14
    0x294ddd9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x294ddde: mov    rcx,QWORD PTR [rip+0x11cb3db]        # 3b191c0 <GameCore::FreeCities::Manager::ms_uiComponentID-0xec248>
    0x294dde5: mov    DWORD PTR [rcx],eax
    0x294dde7: add    rsp,0x38
    0x294ddeb: pop    rbx
    0x294ddec: pop    r12
    0x294ddee: pop    r14
    0x294ddf0: pop    r15
    0x294ddf2: ret
    0x294ddf3: mov    rbx,rax
    0x294ddf6: mov    rdi,rsp
    0x294ddf9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x294ddfe: mov    rdi,rbx
    0x294de01: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x294dd90);
}

// XP2 pending 0x294de10
GameCore::FreeCities::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x294de10: push   rbp
    0x294de11: push   r14
    0x294de13: push   rbx
    0x294de14: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x294de19: mov    ebp,eax
    0x294de1b: lea    rdx,[rip+0x5e7319]        # 2f3513b <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xdb>
    0x294de22: mov    edi,0x158
    0x294de27: mov    ecx,0x49
    0x294de2c: mov    r8d,0x33
    0x294de32: xor    r9d,r9d
    0x294de35: mov    esi,ebp
    0x294de37: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x294de3c: mov    rbx,rax
    0x294de3f: mov    rdi,rbx
    0x294de42: call   1ead7f0 <GameCore::FreeCities::Manager::Manager()@plt>
    0x294de47: mov    rax,rbx
    0x294de4a: pop    rbx
    0x294de4b: pop    r14
    0x294de4d: pop    rbp
    0x294de4e: ret
    0x294de4f: mov    r14,rax
    0x294de52: lea    rdx,[rip+0x5e72e2]        # 2f3513b <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0xdb>
    0x294de59: mov    ecx,0x49
    0x294de5e: mov    r8d,0x33
    0x294de64: xor    r9d,r9d
    0x294de67: mov    rdi,rbx
    0x294de6a: mov    esi,ebp
    0x294de6c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x294de71: mov    rdi,r14
    0x294de74: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x294de10);
}

// XP2 pending 0x294ede0
// XP2 pending 0x294ee70
Manager::~Manager() {
    /* XP2 assembly
    0x294ede0: push   rbx
    0x294ede1: mov    rbx,rdi
    0x294ede4: mov    rax,QWORD PTR [rip+0x11bccf5]        # 3b0bae0 <vtable for GameCore::FreeCities::Manager+0x44240>
    0x294edeb: add    rax,0x10
    0x294edef: mov    QWORD PTR [rbx],rax
    0x294edf2: lea    rdi,[rbx+0x148]
    0x294edf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294edfe: lea    rdi,[rbx+0x138]
    0x294ee05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee0a: lea    rdi,[rbx+0x128]
    0x294ee11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee16: lea    rdi,[rbx+0x118]
    0x294ee1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee22: lea    rdi,[rbx+0x108]
    0x294ee29: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee2e: lea    rdi,[rbx+0xf8]
    0x294ee35: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x294ee3a: lea    rdi,[rbx+0xf0]
    0x294ee41: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x294ee46: lea    rdi,[rbx+0xc8]
    0x294ee4d: call   1e969e0 <FAutoVariable<Types::Vector<GameCore::FreeCities::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::FreeCities::Manager>::~FAutoVariable()@plt>
    0x294ee52: lea    rdi,[rbx+0xb0]
    0x294ee59: call   1e95290 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::FreeCities::Manager>::~FAutoVariable()@plt>
    0x294ee5e: lea    rdi,[rbx+0x18]
    0x294ee62: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x294ee67: mov    rdi,rbx
    0x294ee6a: pop    rbx
    0x294ee6b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x294ee70: push   rbx
    0x294ee71: mov    rbx,rdi
    0x294ee74: call   1f69740 <GameCore::FreeCities::Manager::~Manager()@plt>
    0x294ee79: mov    rdi,rbx
    0x294ee7c: pop    rbx
    0x294ee7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x294ede0);
}

// XP2 pending 0x2cead50
const GameCore::Player::Instance & Manager::GetPlayer() const {
    /* XP2 assembly
    0x2cead50: add    rdi,0xf0
    0x2cead57: jmp    1f17a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*() const@plt>
    */
    xp2::unimplemented(0x2cead50);
}

} // namespace xp2::GameCore::FreeCities
