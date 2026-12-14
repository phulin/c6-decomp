#include "xp2/GameCore/Game/History/OnUnitTriggerGoodyHut/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnUnitTriggerGoodyHut {

// XP2 pending 0x29e2ee0
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e2ee0: push   rbx
    0x29e2ee1: mov    rbx,rdi
    0x29e2ee4: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e2ee9: test   al,al
    0x29e2eeb: je     29e2f09
    0x29e2eed: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e2ef2: mov    rdi,rax
    0x29e2ef5: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e2efa: lea    rdi,[rax+0x14e8]
    0x29e2f01: mov    rsi,rbx
    0x29e2f04: call   1e40aa0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e2f09: mov    rdi,rbx
    0x29e2f0c: pop    rbx
    0x29e2f0d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e2ee0);
}

} // namespace xp2::GameCore::Game::History::OnUnitTriggerGoodyHut
