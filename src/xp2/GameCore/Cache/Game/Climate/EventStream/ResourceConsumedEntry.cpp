#include "xp2/GameCore/Cache/Game/Climate/EventStream/ResourceConsumedEntry.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

// XP2 pending 0x273dfd0
ResourceConsumedEntry::ResourceConsumedEntry() {
    /* XP2 assembly
    0x273dfd0: add    rdi,0x4
    0x273dfd4: jmp    1ea04b0 <GameCore::Game::Climate::ResourceConsumed::ResourceConsumed()@plt>
    */
    xp2::unimplemented(0x273dfd0);
}

// XP2 pending 0x2742360
ResourceConsumedEntry::ResourceConsumedEntry(GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &&) {
    /* XP2 assembly
    0x2742360: mov    eax,DWORD PTR [rsi]
    0x2742362: mov    DWORD PTR [rdi],eax
    0x2742364: add    rdi,0x4
    0x2742368: add    rsi,0x4
    0x274236c: jmp    1ea42d0 <GameCore::Game::Climate::ResourceConsumed::ResourceConsumed(GameCore::Game::Climate::ResourceConsumed&&)@plt>
    */
    xp2::unimplemented(0x2742360);
}

// XP2 pending 0x2742940
ResourceConsumedEntry::ResourceConsumedEntry(const GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &) {
    /* XP2 assembly
    0x2742940: mov    eax,DWORD PTR [rsi]
    0x2742942: mov    DWORD PTR [rdi],eax
    0x2742944: add    rdi,0x4
    0x2742948: add    rsi,0x4
    0x274294c: jmp    1f44b50 <GameCore::Game::Climate::ResourceConsumed::ResourceConsumed(GameCore::Game::Climate::ResourceConsumed const&)@plt>
    */
    xp2::unimplemented(0x2742940);
}

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
