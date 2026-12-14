#include "xp2/GameCore/Game/History/OnPlayersMet/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnPlayersMet {

// XP2 pending 0x29e2d20
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e2d20: push   rbx
    0x29e2d21: mov    rbx,rdi
    0x29e2d24: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e2d29: test   al,al
    0x29e2d2b: je     29e2d49
    0x29e2d2d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e2d32: mov    rdi,rax
    0x29e2d35: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e2d3a: lea    rdi,[rax+0xc78]
    0x29e2d41: mov    rsi,rbx
    0x29e2d44: call   1e034c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e2d49: mov    rdi,rbx
    0x29e2d4c: pop    rbx
    0x29e2d4d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e2d20);
}

} // namespace xp2::GameCore::Game::History::OnPlayersMet
