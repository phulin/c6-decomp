#include "xp2/GameCore/Game/History/OnFindWonder/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnFindWonder {

// XP2 pending 0x29e1f10
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e1f10: push   rbx
    0x29e1f11: mov    rbx,rdi
    0x29e1f14: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e1f19: test   al,al
    0x29e1f1b: je     29e1f39
    0x29e1f1d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e1f22: mov    rdi,rax
    0x29e1f25: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e1f2a: lea    rdi,[rax+0x678]
    0x29e1f31: mov    rsi,rbx
    0x29e1f34: call   1e56d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e1f39: mov    rdi,rbx
    0x29e1f3c: pop    rbx
    0x29e1f3d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e1f10);
}

} // namespace xp2::GameCore::Game::History::OnFindWonder
