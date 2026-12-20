#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"

#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359600
const char* AdjustUnitMaxLevel::GetTypeName() { return "EFFECT_ADJUST_CITY_UNIT_MAX_LEVEL"; }

// Linux XP2 RVA 0x2359610
void AdjustUnitMaxLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24c0e20
AdjustUnitMaxLevel::AdjustUnitMaxLevel() = default;

// Linux XP2 RVA 0x24332d0
AdjustUnitMaxLevel::~AdjustUnitMaxLevel() = default;

// Linux XP2 RVA 0x2359620
bool AdjustUnitMaxLevel::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    m_Amount = FixedPointT<8>::AsInt(arguments.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23596a0
bool AdjustUnitMaxLevel::Apply(GameCore::City::Instance& city) {
    city.ChangeMaxUnitLevel(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23596c0
bool AdjustUnitMaxLevel::Remove(GameCore::City::Instance& city) {
    city.ChangeMaxUnitLevel(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
