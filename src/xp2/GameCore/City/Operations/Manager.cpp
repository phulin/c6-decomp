#include "xp2/GameCore/City/Operations/Manager.hpp"

namespace xp2::GameCore::City::Operations {

// XP2 pending 0x2822c80
// XP2 pending 0x2822cb0
Manager::~Manager() {
    /* XP2 assembly
    0x2822c80: push   rbx
    0x2822c81: mov    rbx,rdi
    0x2822c84: mov    rax,QWORD PTR [rip+0x12fabb5]        # 3b1d840 <vtable for GameCore::City::Operations::Manager+0x63100>
    0x2822c8b: add    rax,0x10
    0x2822c8f: mov    QWORD PTR [rbx],rax
    0x2822c92: lea    rdi,[rbx+0x38]
    0x2822c96: call   1e81cd0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::CityOperationTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::CityOperationTypes> >, true, true>::~rbtree()@plt>
    0x2822c9b: lea    rdi,[rbx+0x18]
    0x2822c9f: call   1f831e0 <eastl::vector<GameCore::City::Operations::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x2822ca4: mov    rdi,rbx
    0x2822ca7: pop    rbx
    0x2822ca8: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2822cb0: push   rbx
    0x2822cb1: mov    rbx,rdi
    0x2822cb4: call   1e3aa00 <GameCore::City::Operations::Manager::~Manager()@plt>
    0x2822cb9: mov    rdi,rbx
    0x2822cbc: pop    rbx
    0x2822cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2822c80);
}

} // namespace xp2::GameCore::City::Operations
