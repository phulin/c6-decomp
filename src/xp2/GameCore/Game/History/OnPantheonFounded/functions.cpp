#include "xp2/GameCore/Game/History/OnPantheonFounded/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnPantheonFounded {

// XP2 pending 0x29e23f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e23f0: push   rbx
    0x29e23f1: mov    rbx,rdi
    0x29e23f4: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e23f9: test   al,al
    0x29e23fb: je     29e2419
    0x29e23fd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e2402: mov    rdi,rax
    0x29e2405: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e240a: lea    rdi,[rax+0x1740]
    0x29e2411: mov    rsi,rbx
    0x29e2414: call   1ea0260 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e2419: mov    rdi,rbx
    0x29e241c: pop    rbx
    0x29e241d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e23f0);
}

} // namespace xp2::GameCore::Game::History::OnPantheonFounded
