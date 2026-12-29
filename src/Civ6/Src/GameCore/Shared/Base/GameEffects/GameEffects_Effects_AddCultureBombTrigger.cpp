#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddCultureBombTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AddCultureBombTrigger.cpp.h"

// Linux XP2 RVA 0x2343bb0
bool GameEffects::Effects::AddCultureBombTrigger::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23439e0
const char * AddCultureBombTrigger::GetTypeName() { return "EFFECT_ADD_CULTURE_BOMB_TRIGGER"; }

// Linux XP2 RVA 0x23439f0
void AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343b30
bool AddCultureBombTrigger::Apply(GameEffects::PlayerReference object) {
    if (m_eBuilding != GameCore::BuildingTypes(-1)) {
        object->EditCulture().AddCultureBombTrigger(m_eBuilding, m_bCaptureOwned);
    } else if (m_eDistrict != GameCore::DistrictTypes(-1)) {
        object->EditCulture().AddCultureBombTrigger(m_eDistrict, m_bCaptureOwned);
    } else if (m_eImprovement != GameCore::ImprovementTypes(-1)) {
        object->EditCulture().AddCultureBombTrigger(m_eImprovement, m_bCaptureOwned);
    }
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343a00
bool AddCultureBombTrigger::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    const auto& improvements = GameCore::Definitions::GetImprovementDefinitions();
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    m_eDistrict = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", districts, -1));
    m_eImprovement = GameCore::ImprovementTypes(args.GetDefinitionIndex("ImprovementType", improvements, -1));
    m_bCaptureOwned = args.GetBooleanValue("CaptureOwnedTerritory", true);
    return true;
}

// Linux XP2 RVA 0x2343ba0
bool AddCultureBombTrigger::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>> autoregAddCultureBombTrigger;
}
