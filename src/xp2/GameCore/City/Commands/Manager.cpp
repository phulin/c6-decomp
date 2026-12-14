#include "xp2/GameCore/City/Commands/Manager.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x281aef0
// XP2 pending 0x281af50
Manager::~Manager() {
    /* XP2 assembly
    0x281aef0: push   r14
    0x281aef2: push   rbx
    0x281aef3: push   rax
    0x281aef4: mov    rbx,rdi
    0x281aef7: mov    rax,QWORD PTR [rip+0x12f92f2]        # 3b141f0 <vtable for GameCore::City::Commands::Manager+0x5a730>
    0x281aefe: add    rax,0x10
    0x281af02: mov    QWORD PTR [rbx],rax
    0x281af05: call   1ea7700 <GameCore::City::Commands::Manager::Uninitialize()@plt>
    0x281af0a: lea    rdi,[rbx+0x38]
    0x281af0e: call   1f7e4f0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::CityCommandTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::CityCommandTypes> >, true, true>::~rbtree()@plt>
    0x281af13: lea    rdi,[rbx+0x18]
    0x281af17: call   1f09ee0 <eastl::vector<GameCore::City::Commands::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x281af1c: mov    rdi,rbx
    0x281af1f: add    rsp,0x8
    0x281af23: pop    rbx
    0x281af24: pop    r14
    0x281af26: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x281af2b: mov    r14,rax
    0x281af2e: lea    rdi,[rbx+0x38]
    0x281af32: call   1f7e4f0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::CityCommandTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::CityCommandTypes> >, true, true>::~rbtree()@plt>
    0x281af37: lea    rdi,[rbx+0x18]
    0x281af3b: call   1f09ee0 <eastl::vector<GameCore::City::Commands::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x281af40: mov    rdi,rbx
    0x281af43: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x281af48: mov    rdi,r14
    0x281af4b: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x281af50: push   rbx
    0x281af51: mov    rbx,rdi
    0x281af54: call   1f2e250 <GameCore::City::Commands::Manager::~Manager()@plt>
    0x281af59: mov    rdi,rbx
    0x281af5c: pop    rbx
    0x281af5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281aef0);
}

} // namespace xp2::GameCore::City::Commands
