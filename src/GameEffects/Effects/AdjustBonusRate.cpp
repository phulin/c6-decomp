#include "GameEffects/Effects/AdjustBonusRate.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1ee0
const char* AdjustBonusRate::GetTypeName() { return "EFFECT_ADJUST_BONUS_RATE"; }

// Linux XP2 RVA 0x23a1ef0
void AdjustBonusRate::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2575710
AdjustBonusRate::AdjustBonusRate(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2435910
AdjustBonusRate::~AdjustBonusRate() = default;

// Linux XP2 RVA 0x23a1f00
bool AdjustBonusRate::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iBonusRate = args.GetNumericValue("BonusRate", 0) >> 8;
    const auto hash = GameCore::Utilities::MakeHash(args.GetStringValue("BonusType", "").c_str());
    m_eBonus = GameCore::GovernmentBonusTypes(hash);
    return true;
}

// Linux XP2 RVA 0x23a1ff0
bool AdjustBonusRate::Apply(const Player&) {
    return true;
}

// Linux XP2 RVA 0x23a2000
bool AdjustBonusRate::Remove(const Player&) {
    return true;
}

} // namespace GameEffects::Effects
