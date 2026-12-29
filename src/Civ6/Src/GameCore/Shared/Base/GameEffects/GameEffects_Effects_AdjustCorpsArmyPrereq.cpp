#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCorpsArmyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>> autoregAdjustCorpsArmyPrereq;
}
