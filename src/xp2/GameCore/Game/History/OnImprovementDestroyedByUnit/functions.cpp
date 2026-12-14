#include "xp2/GameCore/Game/History/OnImprovementDestroyedByUnit/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnImprovementDestroyedByUnit {

// XP2 pending 0x29e2200
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e2200: push   rbx
    0x29e2201: mov    rbx,rdi
    0x29e2204: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e2209: test   al,al
    0x29e220b: je     29e2229
    0x29e220d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e2212: mov    rdi,rax
    0x29e2215: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e221a: lea    rdi,[rax+0x858]
    0x29e2221: mov    rsi,rbx
    0x29e2224: call   1e9ad60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e2229: mov    rdi,rbx
    0x29e222c: pop    rbx
    0x29e222d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e2200);
}

} // namespace xp2::GameCore::Game::History::OnImprovementDestroyedByUnit
