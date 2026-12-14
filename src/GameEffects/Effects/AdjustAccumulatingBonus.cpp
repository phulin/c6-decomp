#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1510
const char* AdjustAccumulatingBonus::GetTypeName() { return "EFFECT_ADJUST_ACCUMULATING_BONUS"; }

// Linux XP2 RVA 0x23a1520
void AdjustAccumulatingBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25736b0
AdjustAccumulatingBonus::AdjustAccumulatingBonus(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x24357f0
AdjustAccumulatingBonus::~AdjustAccumulatingBonus() = default;

// Linux XP2 RVA 0x23a1530
bool AdjustAccumulatingBonus::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iIncrement = args.GetNumericValue("Increment", 10 << 8) >> 8;
    m_iInterval = args.GetNumericValue("Interval", 10 << 8) >> 8;
    const auto hash = GameCore::Utilities::MakeHash(args.GetStringValue("BonusType", nullptr).c_str());
    m_eBonus = GameCore::GovernmentBonusTypes(hash == UINT32_MAX ? 0xc819e0a3u : hash);
    return true;
}

// Linux XP2 RVA 0x23a1670
bool AdjustAccumulatingBonus::Apply(const Player&) {
    return true;
}

// Linux XP2 RVA 0x23a1680
bool AdjustAccumulatingBonus::Remove(const Player&) {
    return true;
}

} // namespace GameEffects::Effects
