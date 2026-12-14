#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdbf0
const char* AdjustAnyoneTradeToFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR"; }

// Linux XP2 RVA 0x23cdc00
void AdjustAnyoneTradeToFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cdc10
bool AdjustAnyoneTradeToFavor::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iAmount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 256));
    return true;
}

// Linux XP2 RVA 0x23cdca0
bool AdjustAnyoneTradeToFavor::Apply(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* trade = player ? player->EditTrade() : nullptr;
    if (!trade) return false;
    trade->ChangeAnyoneTradeToFavor(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cdcc0
bool AdjustAnyoneTradeToFavor::Remove(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* trade = player ? player->EditTrade() : nullptr;
    if (!trade) return false;
    trade->ChangeAnyoneTradeToFavor(int(0u - m_iAmount));
    return false;
}

// Linux XP2 RVA 0x2437470
AdjustAnyoneTradeToFavor::~AdjustAnyoneTradeToFavor() = default;

// Linux XP2 RVA 0x25e5ef0
AdjustAnyoneTradeToFavor::AdjustAnyoneTradeToFavor(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

} // namespace GameEffects::Effects
