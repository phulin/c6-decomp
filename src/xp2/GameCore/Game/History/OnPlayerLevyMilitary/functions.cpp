#include "xp2/GameCore/Game/History/OnPlayerLevyMilitary/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnPlayerLevyMilitary {

// XP2 pending 0x29e2930
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e2930: push   rbx
    0x29e2931: mov    rbx,rdi
    0x29e2934: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e2939: test   al,al
    0x29e293b: je     29e2959
    0x29e293d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e2942: mov    rdi,rax
    0x29e2945: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e294a: lea    rdi,[rax+0x1218]
    0x29e2951: mov    rsi,rbx
    0x29e2954: call   1dfefd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e2959: mov    rdi,rbx
    0x29e295c: pop    rbx
    0x29e295d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e2930);
}

} // namespace xp2::GameCore::Game::History::OnPlayerLevyMilitary
