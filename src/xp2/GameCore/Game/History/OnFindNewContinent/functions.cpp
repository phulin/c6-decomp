#include "xp2/GameCore/Game/History/OnFindNewContinent/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnFindNewContinent {

// XP2 pending 0x29e1d10
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e1d10: push   rbx
    0x29e1d11: mov    rbx,rdi
    0x29e1d14: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e1d19: test   al,al
    0x29e1d1b: je     29e1d39
    0x29e1d1d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e1d22: mov    rdi,rax
    0x29e1d25: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e1d2a: lea    rdi,[rax+0x660]
    0x29e1d31: mov    rsi,rbx
    0x29e1d34: call   1eaac70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e1d39: mov    rdi,rbx
    0x29e1d3c: pop    rbx
    0x29e1d3d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e1d10);
}

} // namespace xp2::GameCore::Game::History::OnFindNewContinent
