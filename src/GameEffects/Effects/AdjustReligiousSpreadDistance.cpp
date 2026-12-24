#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustReligiousSpreadDistance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2353bd0
bool GameEffects::Effects::AdjustReligiousSpreadDistance::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353ab0
const char * AdjustReligiousSpreadDistance::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_DISTANCE"; }

// Linux XP2 RVA 0x2353ac0
void AdjustReligiousSpreadDistance::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2353ad0
bool AdjustReligiousSpreadDistance::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDistanceChange = args.GetNumericValue("DistanceChange", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2353b50
bool AdjustReligiousSpreadDistance::Apply(GameEffects::BeliefReference object) {
    auto [beliefType, source] = object;
    auto [player, religionType] = source;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().ChangeSpreadDistance(m_iDistanceChange);
    return true;
}

// Linux XP2 RVA 0x2353b90
bool AdjustReligiousSpreadDistance::Remove(GameEffects::BeliefReference object) {
    auto [beliefType, source] = object;
    auto [player, religionType] = source;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().ChangeSpreadDistance(-m_iDistanceChange);
    return true;
}

} // namespace GameEffects::Effects
