#include "xp2/GameCore/Game/History/OnPlayerGaveInfluenceToken/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnPlayerGaveInfluenceToken {

// XP2 pending 0x29e26f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e26f0: push   rbx
    0x29e26f1: mov    rbx,rdi
    0x29e26f4: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e26f9: test   al,al
    0x29e26fb: je     29e2719
    0x29e26fd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e2702: mov    rdi,rax
    0x29e2705: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e270a: lea    rdi,[rax+0xc90]
    0x29e2711: mov    rsi,rbx
    0x29e2714: call   1f0b740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e2719: mov    rdi,rbx
    0x29e271c: pop    rbx
    0x29e271d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e26f0);
}

} // namespace xp2::GameCore::Game::History::OnPlayerGaveInfluenceToken
