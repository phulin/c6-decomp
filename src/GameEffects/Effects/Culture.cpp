#include "GameEffects/Effects/Culture.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343a00
bool AddCultureBombTrigger::Initialize(const EffectParameters& parameters) {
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

// Linux XP2 RVA 0x2343b30
bool AddCultureBombTrigger::Apply(PlayerReference player) {
    if (m_eBuilding != GameCore::BuildingTypes(-1))
        player->EditCulture()->AddBuildingCultureBombTrigger(int(m_eBuilding), m_bCaptureOwned);
    else if (m_eDistrict != GameCore::DistrictTypes(-1))
        player->EditCulture()->AddDistrictCultureBombTrigger(int(m_eDistrict), m_bCaptureOwned);
    else if (m_eImprovement != GameCore::ImprovementTypes(-1))
        player->EditCulture()->AddImprovementCultureBombTrigger(int(m_eImprovement), m_bCaptureOwned);
    return true;
}

// Linux XP2 RVA 0x2343ba0
bool AddCultureBombTrigger::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x2343bb0
bool AddCultureBombTrigger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d8ae0
bool AllDistrictsCultureBomb::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x23d8b00
bool AllDistrictsCultureBomb::Apply(PlayerReference player) {
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        if (row->IsInternalOnly() || row->IsCityCenter()) continue;
        const auto index = row->GetCollectionIndex();
        player->EditCulture()->AddDistrictCultureBombTrigger(int(index), true);
    }
    return true;
}

// Linux XP2 RVA 0x23d8b80
bool AllDistrictsCultureBomb::Remove(PlayerReference player) {
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        if (row->IsInternalOnly() || row->IsCityCenter()) continue;
        const auto index = row->GetCollectionIndex();
        player->EditCulture()->RemoveDistrictCultureBombTrigger(int(index), true);
    }
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23439e0
const char* AddCultureBombTrigger::GetTypeName() { return "EFFECT_ADD_CULTURE_BOMB_TRIGGER"; }

// Linux XP2 RVA 0x23439f0
void AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d8ac0
const char* AllDistrictsCultureBomb::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_CULTURE_BOMB"; }

// Linux XP2 RVA 0x23d8ad0
void AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
