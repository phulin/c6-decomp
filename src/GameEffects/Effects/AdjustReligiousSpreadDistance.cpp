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
#include "au/GameEffects/Effects/AdjustReligiousSpreadDistance.cpp.h"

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
    auto  c6b21 = object; auto& beliefType = std::get<0>(c6b21); (void)beliefType; auto& source = std::get<1>(c6b21); (void)source;
    auto  c6b22 = source; auto& player = std::get<0>(c6b22); (void)player; auto& religionType = std::get<1>(c6b22); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().ChangeSpreadDistance(m_iDistanceChange);
    return true;
}

// Linux XP2 RVA 0x2353b90
bool AdjustReligiousSpreadDistance::Remove(GameEffects::BeliefReference object) {
    auto  c6b23 = object; auto& beliefType = std::get<0>(c6b23); (void)beliefType; auto& source = std::get<1>(c6b23); (void)source;
    auto  c6b24 = source; auto& player = std::get<0>(c6b24); (void)player; auto& religionType = std::get<1>(c6b24); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().ChangeSpreadDistance(-m_iDistanceChange);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustReligiousSpreadDistance.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>> autoregAdjustReligiousSpreadDistance;
}
