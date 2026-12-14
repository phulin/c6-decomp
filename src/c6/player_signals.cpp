#include "c6/player_signals.hpp"

namespace c6::initialization {

// XP2 pending 0x2b4d1d0
void PlayerSignals::Destruct() {
    /* XP2 assembly
    0x2b4d1d0: push   rbx
    0x2b4d1d1: mov    rbx,rdi
    0x2b4d1d4: lea    rdi,[rbx+0x2b8]
    0x2b4d1db: call   1f87020 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d1e0: lea    rdi,[rbx+0x2a0]
    0x2b4d1e7: call   1f07cf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d1ec: lea    rdi,[rbx+0x288]
    0x2b4d1f3: call   1e7b760 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d1f8: lea    rdi,[rbx+0x270]
    0x2b4d1ff: call   1f723a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::~ProtoSignal()@plt>
    0x2b4d204: lea    rdi,[rbx+0x258]
    0x2b4d20b: call   1f4ef50 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::~ProtoSignal()@plt>
    0x2b4d210: lea    rdi,[rbx+0x240]
    0x2b4d217: call   1fb0210 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d21c: lea    rdi,[rbx+0x228]
    0x2b4d223: call   1fb0210 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d228: lea    rdi,[rbx+0x210]
    0x2b4d22f: call   1f4fe40 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::~ProtoSignal()@plt>
    0x2b4d234: lea    rdi,[rbx+0x1f8]
    0x2b4d23b: call   1f55490 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d240: lea    rdi,[rbx+0x1e0]
    0x2b4d247: call   1fadf00 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::~ProtoSignal()@plt>
    0x2b4d24c: lea    rdi,[rbx+0x1c8]
    0x2b4d253: call   1f84e30 <GameCore::Message::SignalBase::ProtoSignal<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int), GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > > >::~ProtoSignal()@plt>
    0x2b4d258: lea    rdi,[rbx+0x1b0]
    0x2b4d25f: call   1ebea10 <GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::~ProtoSignal()@plt>
    0x2b4d264: lea    rdi,[rbx+0x198]
    0x2b4d26b: call   1f6b9c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d270: lea    rdi,[rbx+0x180]
    0x2b4d277: call   1e54770 <GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8u> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8u> > >::~ProtoSignal()@plt>
    0x2b4d27c: lea    rdi,[rbx+0x168]
    0x2b4d283: call   1f73a30 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::~ProtoSignal()@plt>
    0x2b4d288: lea    rdi,[rbx+0x150]
    0x2b4d28f: call   1e44ba0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d294: lea    rdi,[rbx+0x138]
    0x2b4d29b: call   1ec9d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2a0: lea    rdi,[rbx+0x120]
    0x2b4d2a7: call   1ec9d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2ac: lea    rdi,[rbx+0x108]
    0x2b4d2b3: call   1e6d940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2b8: lea    rdi,[rbx+0xf0]
    0x2b4d2bf: call   1f51700 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2c4: lea    rdi,[rbx+0xd8]
    0x2b4d2cb: call   1e32ac0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ProjectTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2d0: lea    rdi,[rbx+0xc0]
    0x2b4d2d7: call   1f46b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2dc: lea    rdi,[rbx+0xa8]
    0x2b4d2e3: call   1f6c620 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2e8: lea    rdi,[rbx+0x90]
    0x2b4d2ef: call   1eda180 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2f4: lea    rdi,[rbx+0x78]
    0x2b4d2f8: call   1e991c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d2fd: lea    rdi,[rbx+0x60]
    0x2b4d301: call   1ed83d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d306: lea    rdi,[rbx+0x48]
    0x2b4d30a: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d30f: lea    rdi,[rbx+0x30]
    0x2b4d313: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d318: lea    rdi,[rbx+0x18]
    0x2b4d31c: call   1eabc80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2b4d321: mov    rdi,rbx
    0x2b4d324: pop    rbx
    0x2b4d325: jmp    1f6b9c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    */
    ::xp2::unimplemented(0x2b4d1d0);
}

} // namespace c6::initialization
