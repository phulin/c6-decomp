#include "xp2/GameCore/Game/History/OnWorldCircumnavigated/functions.hpp"
#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Game::History::OnWorldCircumnavigated {

// XP2 pending 0x29e3460
void UnsubscribeFromSignal(GameCore::Message::Handle handle) {
    /* XP2 assembly
    0x29e3460: push   rbx
    0x29e3461: mov    rbx,rdi
    0x29e3464: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x29e3469: test   al,al
    0x29e346b: je     29e3489
    0x29e346d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29e3472: mov    rdi,rax
    0x29e3475: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29e347a: lea    rdi,[rax+0x1728]
    0x29e3481: mov    rsi,rbx
    0x29e3484: call   1ea91e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x29e3489: mov    rdi,rbx
    0x29e348c: pop    rbx
    0x29e348d: jmp    1e06bf0 <GameCore::Message::Handle::clear()@plt>
    */
    xp2::unimplemented(0x29e3460);
}

} // namespace xp2::GameCore::Game::History::OnWorldCircumnavigated
