#include "xp2/GameCore/YieldMonitor/Instance.hpp"

namespace xp2::GameCore::YieldMonitor {

// XP2 pending 0x2c66bc0
Instance::Instance() {
    /* XP2 assembly
    0x2c66bc0: xorps  xmm0,xmm0
    0x2c66bc3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2c66bc7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2c66bcb: movups XMMWORD PTR [rdi],xmm0
    0x2c66bce: ret
    */
    xp2::unimplemented(0x2c66bc0);
}

// XP2 pending 0x2c66bd0
Instance::~Instance() {
    /* XP2 assembly
    0x2c66bd0: push   rbx
    0x2c66bd1: mov    rbx,rdi
    0x2c66bd4: lea    rdi,[rbx+0x18]
    0x2c66bd8: call   1f72cd0 <std::__1::__vector_base<GameCore::YieldMonitor::Instance::TradeYields, std::__1::allocator<GameCore::YieldMonitor::Instance::TradeYields> >::~__vector_base()@plt>
    0x2c66bdd: mov    rdi,rbx
    0x2c66be0: pop    rbx
    0x2c66be1: jmp    1f9abc0 <std::__1::__vector_base<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, std::__1::allocator<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2c66bd0);
}

} // namespace xp2::GameCore::YieldMonitor
