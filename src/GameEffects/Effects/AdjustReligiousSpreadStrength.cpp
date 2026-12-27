#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustReligiousSpreadStrength.hpp"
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
#include "au/GameEffects/Effects/AdjustReligiousSpreadStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353be0
const char * AdjustReligiousSpreadStrength::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_STRENGTH"; }

// Linux XP2 RVA 0x2353bf0
void AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2353c00
bool AdjustReligiousSpreadStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& technologies = GameCore::Definitions::GetTechnologyDefinitions();
    ArgumentProcessor args(parameters);
    m_iSpreadMultiplier = args.GetNumericValue("SpreadMultiplier", 0).AsInt();
    m_eSpreadEnhancingTech = static_cast<GameCore::TechTypes>(
        args.GetDefinitionIndex("EnhancingTechType", technologies, UINT32_MAX));
    m_iTechEnabledSpreadMultiplier = args.GetNumericValue("TechEnabledSpreadMultiplier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2353d20
bool AdjustReligiousSpreadStrength::Apply(GameEffects::BeliefReference object) {
    auto  c6b25 = object; auto& beliefType = std::get<0>(c6b25); (void)beliefType; auto& source = std::get<1>(c6b25); (void)source;
    auto  c6b26 = source; auto& player = std::get<0>(c6b26); (void)player; auto& religionType = std::get<1>(c6b26); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().SetSpreadModifier(
        m_iSpreadMultiplier, m_eSpreadEnhancingTech, m_iTechEnabledSpreadMultiplier);
    return true;
}

// Linux XP2 RVA 0x2353d60
bool AdjustReligiousSpreadStrength::Remove(GameEffects::BeliefReference object) {
    auto  c6b27 = object; auto& beliefType = std::get<0>(c6b27); (void)beliefType; auto& source = std::get<1>(c6b27); (void)source;
    auto  c6b28 = source; auto& player = std::get<0>(c6b28); (void)player; auto& religionType = std::get<1>(c6b28); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().SetSpreadModifier(0, GameCore::TechTypes(-1), 0);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustReligiousSpreadStrength.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>> autoregAdjustReligiousSpreadStrength;
}
