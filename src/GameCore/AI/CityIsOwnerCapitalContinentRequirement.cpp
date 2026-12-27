#include "GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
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
