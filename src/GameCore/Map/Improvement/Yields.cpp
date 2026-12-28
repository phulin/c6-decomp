#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Improvement/Yields.hpp"

#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollection.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.inl"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/CityAttributesAccess.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameEffects/PlotYields.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Map/Improvement/Yields.cpp.h"

#include <algorithm>
#include <cstring>
#include <functional>
#include <vector>

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e910
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(x, y);
    if (plot) {
        return GetYieldFrom(district, yield, plot, changes);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3e980
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    if (district != static_cast<GameCore::DistrictTypes>(-1) && plot) {
        const GameCore::PlayerTypes owner = plot->GetCityAttributes().GetPlayer();
        if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
            return GetPlayerYieldFrom(owner, plot->GetCityAttributes().GetOwningCity().GetID(), district, yield, plot, changes);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ea20
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc, const GameCore::AI::AiMapChanges * changes) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(loc);
    if (plot) {
        return GetYieldFrom(district, yield, plot, changes);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ea80
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, GameCore::IDType cityID, GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    int currentBonus = 0;
    const GameCore::Definition::District * const & districtDef =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district));
    if (!districtDef) return currentBonus;

    const auto & yieldChanges = districtDef->GetAdjacencyYieldChanges();
    for (const auto & change : yieldChanges) {
        currentBonus += GetPlayerYieldFrom(player, change->GetYieldChangeReference(), yield, plot, nullptr, nullptr);
    }

    auto & manager = GameCore::Player::Manager::Get();
    if (!manager.IsValid(player)) {
        return currentBonus;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    const auto * city = owner.GetCities().Find(cityID);
    if (city) {
        const auto pkCity = city;
        auto dynamicBonuses = pkCity->GetDynamicAdjacencyBonuses(district, yield);
        for (const auto & bonus : dynamicBonuses) {
            int thisBonus = 0;
            if (bonus.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                && bonus.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                thisBonus += GetYieldFrom(bonus.m_eTerrainType, bonus.m_iAmount, plot);
            }
            if (bonus.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                && bonus.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                thisBonus += GetYieldFrom(bonus.m_eFeatureType, bonus.m_iAmount, plot);
            }
            if (bonus.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                && bonus.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                thisBonus += GetYieldFrom(bonus.m_eImprovementType, bonus.m_iAmount, plot);
            }
            if (plot->GetCityAttributes().GetPlayer() == player && bonus.m_bAdjacentDistrict) {
                thisBonus += GetYieldFromAdjacentDistrict(bonus.m_iAmount, plot, changes);
            }
            if (bonus.m_iAppeal >= 0 && plot->GetAppeal() >= bonus.m_iAppeal) {
                thisBonus += bonus.m_iAmount;
            }
            if (bonus.m_bRiver && plot->IsRiver()) {
                thisBonus += bonus.m_iAmount;
            }
            if (bonus.m_iTilesRequired > 1) {
                thisBonus /= bonus.m_iTilesRequired;
            }
            currentBonus += thisBonus;
        }
        return currentBonus;
    }
    return currentBonus;
}

// Linux XP2 RVA 0x2a3ed30
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(x, y);
    if (plot) {
        return GetYieldFrom(improvement, yield, plot, nullptr);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ed90
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * contributions) const {
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1) || !plot) {
        return 0;
    }
    const GameCore::PlayerTypes owner = plot->GetCityAttributes().GetPlayer();
    if (owner == static_cast<GameCore::PlayerTypes>(-1)) {
        return 0;
    }
    return GetPlayerYieldFrom(owner, improvement, yield, plot, contributions);
}

// Linux XP2 RVA 0x2a3edf0
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(loc);
    return plot > 0 ? GetYieldFrom(improvement, yield, plot, nullptr) : 0;
}

// Linux XP2 RVA 0x2a3ee50
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * contributions) const {
    GameCore::FixedPoint currentBonus(0);
    (void)Context::Globals::GetMap();
    const GameCore::Definition::Improvement * const & improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvement));
    if (!improvementDef) return 0;
    const auto & improvementYieldChanges = improvementDef->GetYieldChanges();
    for (const auto & improvementYield : improvementYieldChanges) {
        if (yield == static_cast<GameCore::YieldTypes>(-1)) {
            currentBonus += GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint(improvementYield->GetYieldChange()),
                static_cast<GameCore::YieldTypes>(improvementYield->GetYieldReference()->GetCollectionIndex()), nullptr);
        } else if (improvementYield->GetYieldReference()->GetCollectionIndex() == static_cast<unsigned int>(yield)) {
            currentBonus += GameCore::FixedPoint(improvementYield->GetYieldChange());
            break;
        }
    }

    const auto & yieldChanges = improvementDef->GetAdjacencyYieldChanges();
    for (const auto & change : yieldChanges) {
        std::vector<int> kPlots;
        currentBonus += GameCore::FixedPoint(GetPlayerYieldFrom(
            player, change->GetYieldChangeReference(), yield, plot, nullptr, contributions ? &kPlots : nullptr));
        if (contributions && kPlots.size() > 0) {
            contributions->push_back(YieldContributions());
            contributions->back().uiAdjacencyYieldChangeType = Utilities::MakeHash(change->GetYieldChangeId());
            contributions->back().kPlots = std::move(kPlots);
        }
    }

    if (contributions) {
        currentBonus += GetPlayerBonusYieldFromModifiers(improvement, plot, yield);
    }
    currentBonus += GetPlayerBonusTechYieldFrom(player, improvement, yield);
    currentBonus += GetPlayerBonusCivicYieldFrom(player, improvement, yield);
    return currentBonus.AsInt();
}

// Linux XP2 RVA 0x2a3f150
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes, GameCore::Map::Improvement::Yields::PlotIndexArray * plotArray) const {
    if (!yieldChange || !plot) {
        return 0;
    }
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    if (!IsBonusValid(player, yieldChange)) {
        return 0;
    }
    const auto & playerInstance = Context::Globals::GetPlayer(player);
    const int amount = yieldChange->GetYieldChange();
    auto * map = Context::Globals::GetMap();
    const unsigned int yieldTypeIndex = yieldChange->GetYieldTypeReference()->GetCollectionIndex();
    if (yield != static_cast<GameCore::YieldTypes>(-1)
        && yieldTypeIndex != static_cast<unsigned int>(yield)) {
        return 0;
    }

    GameCore::FixedPoint total(0);
    if (yieldChange->IsSelf()) {
        total += GameCore::FixedPoint(amount);
    }
    if (yieldChange->IsAdjacentRiver() && plot->IsRiver()) {
        total += GameCore::FixedPoint(amount);
        if (plotArray) {
            plotArray->push_back(plot->GetIndex());
        }
    }

    const auto location = plot->GetLocation();
    for (int direction = 0; direction != 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!adjacent) {
            continue;
        }

        bool includePlot = false;
        auto & visibility = map->GetPlayerVisibility();
        const auto resource = visibility.GetRevealedResourceType(playerInstance.GetID(), adjacent->GetIndex());
        if (yieldChange->IsAdjacentSeaResource() && adjacent->IsWater() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }
        if (yieldChange->IsAdjacentResource() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (std::strcmp(resourceDefinition->GetResourceClassType(), yieldChange->GetAdjacentResourceClass()) == 0) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }

        if (yieldChange->IsAdjacentWonder()
            && static_cast<int>(adjacent->GetCityAttributes().GetWonderType()) != -1
            && adjacent->GetCityAttributes().IsWonderComplete()) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }
        if (yieldChange->IsOtherDistrictAdjacent() && adjacent->GetCityAttributes().GetPlayer() == player) {
            const auto districtType = adjacent->GetCityAttributes().GetDistrictType();
            if (districtType != static_cast<GameCore::DistrictTypes>(-1)) {
                if (changes) {
                    // Linux XP2 RVA 0x2a41070
                    const auto change = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & row) {
                        if (row.PlotIndex == adjacent->GetIndex()) return true;
                        return false;
                    });
                    if (change != changes->end() && change->AddedDistrict == districtType) {
                        total += GameCore::FixedPoint(amount);
                        includePlot = true;
                    }
                }
                const auto * districtDefinition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(districtType));
                if (!districtDefinition->IsInternalOnly()) {
                    const auto districtID = adjacent->GetCityAttributes().GetDistrict().GetID();
                    const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                    if (districtInstance->IsComplete() && !districtInstance->IsPillaged()) {
                        total += GameCore::FixedPoint(amount);
                        includePlot = true;
                    }
                }
            }
        }
        if (yieldChange->IsAdjacentNaturalWonder() && adjacent->IsNaturalWonder()) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }
        if (yieldChange->GetFeatureReference()
            && yieldChange->GetFeatureReference()->GetCollectionIndex() == static_cast<unsigned int>(adjacent->GetFeatureType())) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }
        if (yieldChange->GetImprovementReference()
            && yieldChange->GetImprovementReference()->GetCollectionIndex() == static_cast<unsigned int>(adjacent->GetImprovementType())) {
            includePlot = true;
            if (!adjacent->IsImprovementPillaged()) {
                total += GameCore::FixedPoint(amount);
            }
        }
        if (yieldChange->GetTerrainReference()
            && yieldChange->GetTerrainReference()->GetCollectionIndex() == static_cast<unsigned int>(adjacent->GetTerrainType())) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }

        if (yieldChange->GetDistrictReference()) {
            if (changes && changes->size() != 0) {
                // Linux XP2 RVA 0x2a41090
                const auto change = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & row) {
                    if (row.PlotIndex == adjacent->GetIndex()) return true;
                    return false;
                });
                if (change != changes->end() && change->AddedDistrict == static_cast<GameCore::DistrictTypes>(
                        yieldChange->GetDistrictReference()->GetCollectionIndex())) {
                    total += GameCore::FixedPoint(amount);
                    includePlot = true;
                }
            } else if (static_cast<GameCore::DistrictTypes>(yieldChange->GetDistrictReference()->GetCollectionIndex())
                           == adjacent->GetCityAttributes().GetDistrictType()
                && adjacent->GetCityAttributes().IsDistrictComplete()
                && !adjacent->GetCityAttributes().IsDistrictPillaged()) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }

        if (includePlot && plotArray) {
            plotArray->push_back(adjacent->GetIndex());
        }
    }

    if (yieldChange->GetTilesRequired() > 1) {
        total /= GameCore::FixedPoint(yieldChange->GetTilesRequired());
    }
    if (yield == static_cast<GameCore::YieldTypes>(-1)) {
        total = GameCore::AI::ValueManager::NormalizeYields(total, yield, nullptr);
    }
    return total.AsInt();
}

// Linux XP2 RVA 0x2a3f9c0
int Yields::GetYieldFrom(GameCore::TerrainTypes terrain, int amount, const GameCore::Map::Plot::Instance * plot) const {
    auto * map = Context::Globals::GetMap();
    int total = 0;
    for (int direction = 0; direction != 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (terrain != static_cast<GameCore::TerrainTypes>(-1) && adjacent && adjacent->GetTerrainType() == terrain) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fa50
int Yields::GetYieldFrom(GameCore::FeatureTypes feature, int amount, const GameCore::Map::Plot::Instance * plot) const {
    auto * map = Context::Globals::GetMap();
    int total = 0;
    for (int direction = 0; direction != 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (feature != static_cast<GameCore::FeatureTypes>(-1) && adjacent && adjacent->GetFeatureType() == feature) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fae0
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, int amount, const GameCore::Map::Plot::Instance * plot) const {
    auto * map = Context::Globals::GetMap();
    int total = 0;
    for (int direction = 0; direction != 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (improvement != static_cast<GameCore::ImprovementTypes>(-1) && adjacent && adjacent->GetImprovementType() == improvement) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fb70
int Yields::GetYieldFromAdjacentDistrict(int amount, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    int total = 0;
    const auto player = plot ? plot->GetCityAttributes().GetPlayer() : static_cast<GameCore::PlayerTypes>(-1);
    auto & players = GameCore::Player::Manager::Get();
    if (!players.IsValid(player)) {
        return total;
    }
    (void)Context::Globals::GetPlayer(plot->GetCityAttributes().GetPlayer());
    auto * map = Context::Globals::GetMap();
    // Linux XP2 RVA 0x2a41190
    const auto callback = [player, amount, changes, &total](const GameCore::Map::Plot::Instance * adjacent) {
        if (changes) {
            // Linux XP2 RVA 0x2a41270
            auto it = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & change) {
                return change.PlotIndex == adjacent->GetIndex();
            });
            if (it != changes->end() && it->AddedDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
                total += amount;
                return;
            }
        }
        const auto districtID = adjacent->GetCityAttributes().GetDistrict();
        const auto * district = GameCore::City::CManager::GetDistrict(districtID);
        if (district && district->GetOwner() == player && district->IsComplete()
            && !district->GetDefinition()->IsInternalOnly()) {
            total += amount;
        }
    };
    map->IterateRing(plot, 1, callback);
    return total;
}

// Linux XP2 RVA 0x2a3fc60
GameCore::FixedPoint Yields::GetPlayerBonusYieldFromModifiers(GameCore::ImprovementTypes improvement, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto * game = Context::Globals::GetGame();
    if (game) {
        auto * effects = game->GetGameEffects();
        if (effects) {
            auto & plotYields = effects->GetPlotYields();
            const auto cityID = plot->GetCityAttributes().GetOwningCity();
            const auto * city = GameCore::City::CManager::GetCity(cityID);
            const unsigned int handle = plotYields.AddPlotYields(plot, city, improvement);
            const auto * data = plotYields.GetPlotYields(handle);
            total += GameCore::FixedPoint(data->GetPlotYield(yield));
            plotYields.RemovePlotYields(handle);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fd30
GameCore::FixedPoint Yields::GetPlayerBonusTechYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto & manager = GameCore::Player::Manager::Get();
    if (!manager.IsValid(player)) {
        return total;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    const auto & techs = owner.GetTechs();
    const auto * definition = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(improvement));
    if (!definition) {
        return total;
    }
    const auto & changes = definition->GetBonusYieldChanges();
    const auto end = changes.end();
    auto it = changes.begin();
    for (; end != it; ++it) {
        if (!*it) {
            continue;
        }
        const auto * yieldReference = (*it)->GetYieldReference();
        if (!yieldReference || yieldReference->GetCollectionIndex() != static_cast<unsigned int>(yield)) {
            continue;
        }
        const auto * techReference = (*it)->GetPrereqTechReference();
        if (!techReference) {
            continue;
        }
        const auto tech = techReference->GetCollectionIndex();
        if (techs.HasTech(static_cast<GameCore::TechTypes>(tech))) {
            total += GameCore::FixedPoint((*it)->GetBonusYieldChange());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fe40
GameCore::FixedPoint Yields::GetPlayerBonusCivicYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto & manager = GameCore::Player::Manager::Get();
    if (!manager.IsValid(player)) {
        return total;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    const auto & culture = owner.GetCulture();
    const auto * definition = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(improvement));
    if (!definition) {
        return total;
    }
    const auto & changes = definition->GetBonusYieldChanges();
    const auto end = changes.end();
    auto it = changes.begin();
    for (; end != it; ++it) {
        if (!*it) {
            continue;
        }
        const auto * yieldReference = (*it)->GetYieldReference();
        if (!yieldReference || yieldReference->GetCollectionIndex() != static_cast<unsigned int>(yield)) {
            continue;
        }
        const auto * civicReference = (*it)->GetPrereqCivicReference();
        if (!civicReference) {
            continue;
        }
        const auto civic = civicReference->GetCollectionIndex();
        if (culture.HasCivic(static_cast<GameCore::CivicTypes>(civic))) {
            total += GameCore::FixedPoint((*it)->GetBonusYieldChange());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3ff50
bool Yields::IsBonusValid(GameCore::PlayerTypes player, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange) const {
    if (!yieldChange) {
        return false;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    if (yieldChange->GetYieldChange() == 0) {
        return false;
    }
    if (const auto * civic = yieldChange->GetPrereqCivicReference()) {
        const auto index = civic->GetCollectionIndex();
        if (!owner.GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(index))) {
            return false;
        }
    }
    if (const auto * civic = yieldChange->GetObsoleteCivicReference()) {
        const auto index = civic->GetCollectionIndex();
        if (owner.GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(index))) {
            return false;
        }
    }
    if (const auto * tech = yieldChange->GetPrereqTechReference()) {
        const auto index = tech->GetCollectionIndex();
        if (!owner.GetTechs().HasTech(static_cast<GameCore::TechTypes>(index))) {
            return false;
        }
    }
    if (const auto * tech = yieldChange->GetObsoleteTechReference()) {
        const auto index = tech->GetCollectionIndex();
        if (owner.GetTechs().HasTech(static_cast<GameCore::TechTypes>(index))) {
            return false;
        }
    }

    auto it = GameCore::Definitions::GetExcludedAdjacencyDefinitions().begin();
    const auto end = GameCore::Definitions::GetExcludedAdjacencyDefinitions().end();
    for (; it != end; ++it) {
        const auto & exclusion = *it;
        if (std::strcmp(exclusion->GetYieldChangeId(), yieldChange->GetID()) != 0) {
            continue;
        }
        const auto * trait = exclusion->GetTraitReference();
        auto * context = Context::Globals::GetContext();
        const auto & configuration = context->GetConfiguration();
        const auto playerID = owner.GetID();
        const auto & playerConfig = configuration.GetPlayerConfiguration(static_cast<unsigned int>(playerID));
        const auto civilizationID = playerConfig.GetCivilizationTypeID();
        const auto& defs_ = GameCore::Definitions::GetCivilizationDefinitions();
        const auto * civilization = defs_.Find(static_cast<unsigned int>(civilizationID));
        if (!civilization || civilization->GetTraitCollection().Contains(trait)) {
            return false;
        }
        const auto & leaderConfig = configuration.GetPlayerConfiguration(static_cast<unsigned int>(owner.GetID()));
        const auto leaderID = leaderConfig.GetLeaderTypeID();
        const auto * leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned int>(leaderID));
        if (!leader || leader->GetTraitCollection().Contains(trait)) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a40190
GameCore::AdjacencyBonusTypes Yields::GetAdjacencyBonusType(GameCore::PlayerTypes player, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes direction, int & subtype) const {
    using Bonus = GameCore::AdjacencyBonusTypes;
    const auto & playerInstance = Context::Globals::GetPlayer(player);
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    const auto & districtDefinition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district));
    if (!districtDefinition) {
        return Bonus::NO_ADJACENCY;
    }

    const auto & adjacency = districtDefinition->GetAdjacencyYieldChanges();
    for (const auto & change : adjacency) {
        const auto * row = change->GetYieldChangeReference();
        if (!row || !IsBonusValid(player, row)) {
            continue;
        }

        const auto resource = Context::Globals::GetMap()->GetPlayerVisibility().GetRevealedResourceType(player, plot->GetIndex());
        if (row->IsAdjacentSeaResource() && plot->IsWater() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                return Bonus::ADJACENCY_SEA_RESOURCE;
            }
        }
        if (row->IsAdjacentResource() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                return Bonus::ADJACENCY_RESOURCE;
            }
        }
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (std::strcmp(resourceDefinition->GetResourceClassType(), row->GetAdjacentResourceClass()) == 0) {
                return Bonus::ADJACENCY_RESOURCE_CLASS;
            }
        }

        if (row->IsOtherDistrictAdjacent() && plot->GetCityAttributes().GetPlayer() == player) {
            const auto type = plot->GetCityAttributes().GetDistrictType();
            if (type != static_cast<GameCore::DistrictTypes>(-1)) {
                const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(type));
                if (!definition->IsInternalOnly()) {
                    const auto districtID = plot->GetCityAttributes().GetDistrict().GetID();
                    const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                    if (districtInstance->IsComplete() && !districtInstance->IsPillaged()) {
                        subtype = static_cast<int>(type);
                        return Bonus::ADJACENCY_DISTRICT;
                    }
                }
            }
        }
        if (row->IsAdjacentNaturalWonder() && plot->IsNaturalWonder()) {
            return Bonus::ADJACENCY_NATURAL_WONDER;
        }
        if (row->GetFeatureReference()
            && row->GetFeatureReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetFeatureType())) {
            subtype = static_cast<int>(plot->GetFeatureType());
            return Bonus::ADJACENCY_FEATURE;
        }
        if (row->GetImprovementReference()
            && row->GetImprovementReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetImprovementType())
            && !plot->IsImprovementPillaged()) {
            subtype = static_cast<int>(plot->GetImprovementType());
            return Bonus::ADJACENCY_IMPROVEMENT;
        }
        if (row->GetTerrainReference()
            && row->GetTerrainReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetTerrainType())) {
            subtype = static_cast<int>(plot->GetTerrainType());
            return Bonus::ADJACENCY_TERRAIN;
        }
        if (row->GetDistrictReference()
            && row->GetDistrictReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetCityAttributes().GetDistrictType())) {
            subtype = static_cast<int>(plot->GetCityAttributes().GetDistrictType());
            const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
            return districts.At(static_cast<unsigned int>(subtype))->IsInternalOnly()
                ? Bonus::ADJACENCY_WONDER : Bonus::ADJACENCY_DISTRICT;
        }
        if (row->IsAdjacentRiver()) {
            const int directionValue = static_cast<int>(direction);
            const int opposite = directionValue > 2 ? directionValue - 3 : directionValue + 3;
            const auto * across = Context::Globals::GetMap()->GetAdjacentPlot(plot->GetX(), plot->GetY(),
                static_cast<GameCore::DirectionTypes>(opposite));
            if (across && across->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(
                    across->GetLocation(), plot->GetLocation()))) return Bonus::ADJACENCY_RIVER;
        }
    }

    if (GameCore::Player::Manager::Get().IsValid(player)) {
        auto * city = Context::Globals::GetPlayer(player).GetCities().Find(cityID);
        if (city) {
            auto bonuses = city->GetDynamicAdjacencyBonuses(district, static_cast<GameCore::YieldTypes>(-1));
            for (auto & row : bonuses) {
                if (row.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && row.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetTerrainType() == row.m_eTerrainType) {
                        subtype = static_cast<int>(plot->GetTerrainType());
                        return Bonus::ADJACENCY_TERRAIN;
                    }
                }
                if (row.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && row.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetFeatureType() == row.m_eFeatureType) {
                        subtype = static_cast<int>(plot->GetFeatureType());
                        return Bonus::ADJACENCY_FEATURE;
                    }
                }
                if (row.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && row.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetImprovementType() == row.m_eImprovementType) {
                        subtype = static_cast<int>(plot->GetImprovementType());
                        return Bonus::ADJACENCY_IMPROVEMENT;
                    }
                }
                if (row.m_bRiver) {
                    const int directionValue = static_cast<int>(direction);
                    const int opposite = directionValue > 2 ? directionValue - 3 : directionValue + 3;
                    const auto * across = Context::Globals::GetMap()->GetAdjacentPlot(plot->GetX(), plot->GetY(),
                        static_cast<GameCore::DirectionTypes>(opposite));
                    if (across && across->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(
                            across->GetLocation(), plot->GetLocation()))) return Bonus::ADJACENCY_RIVER;
                }
                const auto type = plot->GetCityAttributes().GetDistrictType();
                if (plot->GetCityAttributes().GetPlayer() == player) {
                    if (row.m_bAdjacentDistrict && type != static_cast<GameCore::DistrictTypes>(-1)) {
                        const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(type));
                        if (!definition->IsInternalOnly()) {
                            const auto districtID = plot->GetCityAttributes().GetDistrict().GetID();
                            const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                            if (districtInstance->IsComplete()) {
                                subtype = static_cast<int>(type);
                                return Bonus::ADJACENCY_DISTRICT;
                            }
                        }
                    }
                }
            }
        }
    }
    return Bonus::NO_ADJACENCY;
}

} // namespace GameCore::Map::Improvement
