#include "xp2/GameCore/Game/History/OnPlotTriggerGoodyHut/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnPlotTriggerGoodyHut {

// XP2 pending 0x29e30a0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e30a0: push   rbx
    0x29e30a1: mov    rbx,rdi
    0x29e30a4: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e30a9: test   al,al
    0x29e30ab: je     29e30c9
    0x29e30ad: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e30b2: mov    rdi,rax
    0x29e30b5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e30ba: lea    rdi,[rax+0x1500]
    0x29e30c1: mov    rsi,rbx
    0x29e30c4: call   1f123f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e30c9: mov    rdi,rbx
    0x29e30cc: pop    rbx
    0x29e30cd: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e30a0);
}

} // namespace xp2::GameCore::Game::History::OnPlotTriggerGoodyHut
