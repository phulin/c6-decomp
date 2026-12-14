#include "xp2/GameCore/Cache/Game/EventStream/GameEntry.hpp"

namespace xp2::GameCore::Cache::Game::EventStream {

// XP2 pending 0x274fdf0
GameEntry::GameEntry() {
    /* XP2 assembly
    0x274fdf0: add    rdi,0x10
    0x274fdf4: jmp    1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    */
    xp2::unimplemented(0x274fdf0);
}

// XP2 pending 0x2751150
GameEntry::~GameEntry() {
    /* XP2 assembly
    0x2751150: add    rdi,0x10
    0x2751154: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    xp2::unimplemented(0x2751150);
}

} // namespace xp2::GameCore::Cache::Game::EventStream
