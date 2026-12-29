#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "au/GameCore/AI/CityHasReligionRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef020
GameRequirementAnalysis::DataPtr CityHasReligionRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef030
bool CityHasReligionRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City) {
        if (analysis.Religion == static_cast<ReligionTypes>(-1) || analysis.City->GetReligion().GetMajorityReligion() == analysis.Religion) return true;
    }
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/CityIsOwnerCapitalContinentRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef070
GameRequirementAnalysis::DataPtr CityIsOwnerCapitalContinentRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef080
bool CityIsOwnerCapitalContinentRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City) {
        const GameCore::PlayerTypes ePlayer = analysis.City->GetOwner();
        if (ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
            const GameCore::Player::Instance& OwningPlayer =
                GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
            if (!OwningPlayer.GetCities().GetCapitalCity()) return true;
            if (OwningPlayer.GetCapitalContinent() == analysis.City->GetPlot()->GetContinentType())
                return true;
        }
    }
    return false;
}

} // namespace GameCore::AI
