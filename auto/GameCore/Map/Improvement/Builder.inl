#pragma once
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Improvement_XP2.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderReference.hpp"
#include "GameCore/Definition/TraitReference.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "String/BasicT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
namespace GameCore::Map::Improvement {
inline bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance* pkPlot) {
    const auto improvement = pkPlot->GetImprovementType();
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1)) return true;
    auto& visibility = Context::Globals::EditMap()->GetPlayerVisibility();
    if (visibility.AreVisibilityUpdateMessagesDisabled()) return true;
    const auto observer = Context::Globals::GetLocalObserver();
    if (visibility.GetRevealedImprovementType(observer, pkPlot->GetIndex()) == improvement) {
        Reporting::Event::Send(0xf391d7b3, pkPlot->GetLocation(),
            static_cast<int>(visibility.GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(pkPlot->GetIndex())));
    }
    return true;
}
}
namespace GameCore::Map::Improvement {
inline int Builder::GetNumImprovements(ImprovementTypes improvement, PlayerTypes player, ResourceTypes resource) const {
    const auto* map = Context::Globals::GetMap();
    int count = 0;
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (player != PlayerTypes::NO_PLAYER && plot->GetOwner() != player) continue;
        if (resource != ResourceTypes::NO_RESOURCE &&
            Resource::Manager::GetVisibleResource(player, plot->GetResourceType()) != resource) continue;
        if (plot->GetImprovementType() == improvement) ++count;
    }
    return count;
}
}
namespace GameCore::Map::Improvement {
inline bool Builder::SetDistrictType(int iX, int iY, GameCore::DistrictTypes eNewValue,
                              GameCore::PlayerTypes eBuilder) {
    return SetDistrictType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eBuilder);
}
}
namespace GameCore::Map::Improvement {
inline bool Builder::SetWonderType(int iX, int iY, GameCore::BuildingTypes eNewValue,
                            GameCore::PlayerTypes eBuilder) {
    return SetWonderType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eBuilder);
}
}
namespace GameCore::Map::Improvement {
inline void Builder::SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer) {
    SetImprovementPillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged, ePillagingPlayer);
}
}
