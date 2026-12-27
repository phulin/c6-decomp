#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictPrereq.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictPrereq.cpp.h"

// Linux XP2 RVA 0x23d01b0
bool GameEffects::Effects::AdjustDistrictPrereq::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0050
const char * AdjustDistrictPrereq::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PREREQ"; }

// Linux XP2 RVA 0x23d0060
void AdjustDistrictPrereq::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0070
bool AdjustDistrictPrereq::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_eCivic = GameCore::CivicTypes(
        args.GetDefinitionIndex("CivicType", GameCore::Definitions::GetCivicDefinitions(), -1));
    m_eTech = GameCore::TechTypes(
        args.GetDefinitionIndex("TechType", GameCore::Definitions::GetTechnologyDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d01a0
bool AdjustDistrictPrereq::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictPrereq.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>> autoregAdjustDistrictPrereq;
}
