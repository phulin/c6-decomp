#include "xp2/GameCore/Game/History/OnWarDeclared/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnWarDeclared {

// XP2 pending 0x29e32b0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e32b0: push   rbx
    0x29e32b1: mov    rbx,rdi
    0x29e32b4: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e32b9: test   al,al
    0x29e32bb: je     29e32d9
    0x29e32bd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e32c2: mov    rdi,rax
    0x29e32c5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e32ca: lea    rdi,[rax+0xcc0]
    0x29e32d1: mov    rsi,rbx
    0x29e32d4: call   1f96ce0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e32d9: mov    rdi,rbx
    0x29e32dc: pop    rbx
    0x29e32dd: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e32b0);
}

} // namespace xp2::GameCore::Game::History::OnWarDeclared
