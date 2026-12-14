#include "xp2/GameEffects/ObjectPool.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2335090
ObjectPool::~ObjectPool() {
    /* XP2 assembly
    0x2335090: push   rbx
    0x2335091: mov    rbx,rdi
    0x2335094: lea    rdi,[rbx+0x58]
    0x2335098: call   1f8dab0 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> > > >::~__vector_base()@plt>
    0x233509d: lea    rdi,[rbx+0x40]
    0x23350a1: call   1e23d00 <std::__1::map<Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > >, std::__1::less<Types::guid_t>, std::__1::allocator<std::__1::pair<Types::guid_t const, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > > > > >::~map()@plt>
    0x23350a6: lea    rdi,[rbx+0x20]
    0x23350aa: call   1f8dab0 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> > > >::~__vector_base()@plt>
    0x23350af: add    rbx,0x8
    0x23350b3: mov    rdi,rbx
    0x23350b6: pop    rbx
    0x23350b7: jmp    1e23d00 <std::__1::map<Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > >, std::__1::less<Types::guid_t>, std::__1::allocator<std::__1::pair<Types::guid_t const, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > > > > >::~map()@plt>
    */
    xp2::unimplemented(0x2335090);
}

} // namespace xp2::GameEffects
