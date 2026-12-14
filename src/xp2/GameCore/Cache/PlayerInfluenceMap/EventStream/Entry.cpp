#include "xp2/GameCore/Cache/PlayerInfluenceMap/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerInfluenceMap::EventStream {

// XP2 pending 0x27df2c0
Entry::Entry() {
    /* XP2 assembly
    0x27df2c0: add    rdi,0x8
    0x27df2c4: jmp    1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x27df2c0);
}

// XP2 pending 0x27dfc80
Entry::~Entry() {
    /* XP2 assembly
    0x27dfc80: add    rdi,0x8
    0x27dfc84: jmp    1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x27dfc80);
}

} // namespace xp2::GameCore::Cache::PlayerInfluenceMap::EventStream
