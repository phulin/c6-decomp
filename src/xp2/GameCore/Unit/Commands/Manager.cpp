#include "xp2/GameCore/Unit/Commands/Manager.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8b400
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2d8b400: push   r15
    0x2d8b402: push   r14
    0x2d8b404: push   r12
    0x2d8b406: push   rbx
    0x2d8b407: sub    rsp,0x38
    0x2d8b40b: mov    rbx,rsi
    0x2d8b40e: mov    r14,rdi
    0x2d8b411: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2d8b416: mov    r15,rax
    0x2d8b419: mov    r12,rsp
    0x2d8b41c: mov    rdi,r12
    0x2d8b41f: mov    rsi,rbx
    0x2d8b422: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2d8b427: mov    rdi,r15
    0x2d8b42a: mov    rsi,r14
    0x2d8b42d: mov    rdx,r12
    0x2d8b430: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2d8b435: mov    rcx,QWORD PTR [rip+0xd90f04]        # 3b1c340 <GameCore::Unit::Commands::Manager::ms_uiComponentIndex-0xe4340>
    0x2d8b43c: mov    DWORD PTR [rcx],eax
    0x2d8b43e: mov    rdi,rsp
    0x2d8b441: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2d8b446: mov    rdi,r14
    0x2d8b449: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2d8b44e: mov    rcx,QWORD PTR [rip+0xd80dfb]        # 3b0c250 <GameCore::Unit::Commands::Manager::ms_uiComponentID-0xfbac4>
    0x2d8b455: mov    DWORD PTR [rcx],eax
    0x2d8b457: add    rsp,0x38
    0x2d8b45b: pop    rbx
    0x2d8b45c: pop    r12
    0x2d8b45e: pop    r14
    0x2d8b460: pop    r15
    0x2d8b462: ret
    0x2d8b463: mov    rbx,rax
    0x2d8b466: mov    rdi,rsp
    0x2d8b469: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2d8b46e: mov    rdi,rbx
    0x2d8b471: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d8b400);
}

// XP2 pending 0x2d8b480
GameCore::Unit::Commands::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2d8b480: push   rbp
    0x2d8b481: push   r14
    0x2d8b483: push   rbx
    0x2d8b484: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8b489: mov    ebp,eax
    0x2d8b48b: lea    rdx,[rip+0x208085]        # 2f93517 <typeinfo name for GameCore::Unit::Commands::Jump::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x67>
    0x2d8b492: mov    edi,0x68
    0x2d8b497: mov    ecx,0x1e
    0x2d8b49c: mov    r8d,0x33
    0x2d8b4a2: xor    r9d,r9d
    0x2d8b4a5: mov    esi,ebp
    0x2d8b4a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8b4ac: mov    rbx,rax
    0x2d8b4af: xorps  xmm0,xmm0
    0x2d8b4b2: movups XMMWORD PTR [rbx+0x50],xmm0
    0x2d8b4b6: movups XMMWORD PTR [rbx+0x40],xmm0
    0x2d8b4ba: movups XMMWORD PTR [rbx+0x30],xmm0
    0x2d8b4be: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2d8b4c2: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2d8b4c6: movups XMMWORD PTR [rbx],xmm0
    0x2d8b4c9: mov    QWORD PTR [rbx+0x60],0x0
    0x2d8b4d1: mov    rdi,rbx
    0x2d8b4d4: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d8b4d9: mov    rax,rbx
    0x2d8b4dc: pop    rbx
    0x2d8b4dd: pop    r14
    0x2d8b4df: pop    rbp
    0x2d8b4e0: ret
    0x2d8b4e1: mov    r14,rax
    0x2d8b4e4: lea    rdx,[rip+0x20802c]        # 2f93517 <typeinfo name for GameCore::Unit::Commands::Jump::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x67>
    0x2d8b4eb: mov    ecx,0x1e
    0x2d8b4f0: mov    r8d,0x33
    0x2d8b4f6: xor    r9d,r9d
    0x2d8b4f9: mov    rdi,rbx
    0x2d8b4fc: mov    esi,ebp
    0x2d8b4fe: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d8b503: mov    rdi,r14
    0x2d8b506: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d8b480);
}

// XP2 pending 0x2d8b510
// XP2 pending 0x2d8b570
Manager::~Manager() {
    /* XP2 assembly
    0x2d8b510: push   r14
    0x2d8b512: push   rbx
    0x2d8b513: push   rax
    0x2d8b514: mov    rbx,rdi
    0x2d8b517: mov    rax,QWORD PTR [rip+0xd86a8a]        # 3b11fa8 <vtable for GameCore::Unit::Commands::Manager+0x15258>
    0x2d8b51e: add    rax,0x10
    0x2d8b522: mov    QWORD PTR [rbx],rax
    0x2d8b525: call   1e81890 <GameCore::Unit::Commands::Manager::Uninitialize()@plt>
    0x2d8b52a: lea    rdi,[rbx+0x38]
    0x2d8b52e: call   1f9e640 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::UnitCommandTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::UnitCommandTypes> >, true, true>::~rbtree()@plt>
    0x2d8b533: lea    rdi,[rbx+0x18]
    0x2d8b537: call   1e4b430 <eastl::vector<GameCore::Unit::Commands::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x2d8b53c: mov    rdi,rbx
    0x2d8b53f: add    rsp,0x8
    0x2d8b543: pop    rbx
    0x2d8b544: pop    r14
    0x2d8b546: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2d8b54b: mov    r14,rax
    0x2d8b54e: lea    rdi,[rbx+0x38]
    0x2d8b552: call   1f9e640 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::UnitCommandTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::UnitCommandTypes> >, true, true>::~rbtree()@plt>
    0x2d8b557: lea    rdi,[rbx+0x18]
    0x2d8b55b: call   1e4b430 <eastl::vector<GameCore::Unit::Commands::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x2d8b560: mov    rdi,rbx
    0x2d8b563: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2d8b568: mov    rdi,r14
    0x2d8b56b: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2d8b570: push   rbx
    0x2d8b571: mov    rbx,rdi
    0x2d8b574: call   1f1fbd0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8b579: mov    rdi,rbx
    0x2d8b57c: pop    rbx
    0x2d8b57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d8b510);
}

// XP2 pending 0x2d8b5e0
void Manager::RegisterCommands() {
    /* XP2 assembly
    0x2d8b5e0: ret
    */
    xp2::unimplemented(0x2d8b5e0);
}

} // namespace xp2::GameCore::Unit::Commands
