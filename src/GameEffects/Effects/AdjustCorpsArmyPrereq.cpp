#include "GameEffects/Effects/AdjustCorpsArmyPrereq.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Effects/AdjustCorpsArmyPrereq.cpp.h"

// Linux XP2 RVA 0x2349da0
bool GameEffects::Effects::AdjustCorpsArmyPrereq::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349bb0
const char * AdjustCorpsArmyPrereq::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_PREREQ"; }

// Linux XP2 RVA 0x2349bc0
void AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349bd0
bool AdjustCorpsArmyPrereq::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bCorps = args.GetBooleanValue("Corps", true);
    const auto type = args.GetStringValue("Domain", "DOMAIN_LAND");
    m_eDomain = GameCore::DomainTypes(
        GameCore::Definition::Utility::NameToDomainType(GameCore::Utilities::MakeHash(type.c_str())));
    m_eCivic = GameCore::CivicTypes(
        args.GetDefinitionIndex("CivicType", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    m_eTech = GameCore::TechTypes(
        args.GetDefinitionIndex("TechnologyType", GameCore::Definitions::GetTechnologyDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2349d90
bool AdjustCorpsArmyPrereq::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCorpsArmyPrereq.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>> autoregAdjustCorpsArmyPrereq;
}
