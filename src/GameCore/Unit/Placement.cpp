#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/Placement.hpp"

#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "FixedPointT.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/BuildingTypeArray.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/BuildingGrantFortification.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/UnitMoved.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Functions.inl"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/UnitStateTypes.hpp"
#include "Types/Vector.inl"

namespace GameCore::Rules::Improvements { Instance& Get(); }
namespace GameCore::Rules::Diplomacy { Instance& Get(); }
namespace GameCore::Rules::Units { Instance& Get(); }
namespace GameCore::Rules::Players { Instance& Get(); }

// Linux XP2 RVA 0x2baa9e0
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Set(
    GameCore::Unit::Instance* unit, int x, int y, uint options, uint validation) {
    const GameCore::PlotCoord where(x, y);
    return Set(unit, where, options, validation);
}

// Linux XP2 RVA 0x2c41520
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Set(
    GameCore::Unit::Instance* unit, const GameCore::PlotCoord& where, uint options, uint validation) {
    auto result = VALID_LOCATION;
    const auto previous = unit->GetLocation();
    if (options & PLACEMENT_MOVEMENT_IS_JUMP) options |= PLACEMENT_ADJACENT_IS_MOVE;
    auto destination = where;
    if (options & PLACEMENT_VALIDATE_LOCATION) {
        GameCore::PlotCoord alternate;
        result = IsValidLocation(unit, destination, validation, &alternate,
                                 static_cast<int>(PLACEMENT_RANGES::NO_RANGE_LIMIT), {});
        if (result == INVALID_LOCATION) return result;
        if (result == VALID_ALTERNATE_LOCATION) destination = alternate;
    }
    const auto previousLocation = unit->GetLocation();
    auto* map = GameCore::Context::Globals::EditMap();
    if (map) {
        auto& localVisibility = GameCore::Context::Globals::GetLocalPlayerVisibility();
        auto& mapUnits = map->EditUnits();
        const auto unitID = unit->GetComponentID();
        bool previousVisible = false;
        const bool previousEmbarked = unit->IsEmbarked();
        uint previousLayer = UINT_MAX;
        if (previousLocation.IsValid()) {
            if (localVisibility.IsVisible(previousLocation) && localVisibility.IsVisible(unit)) {
                previousVisible = true;
            }
            previousLayer = mapUnits.RemoveUnit(unitID, previousLocation.x, previousLocation.y, UINT_MAX);
            if (previousLayer != UINT_MAX) {
                if (previousLayer == 0) {
                    --map->EditPlot(previousLocation.x, previousLocation.y)->m_kVariants.m_cUnitCount;
                }
                if (!destination.IsValid())
                    GameCore::Unit::Sight::Manager::UpdateMap(unit, previousLocation, false);
            }
        }
        unit->SetLocation(destination);
        if (unit->EditFormation()) unit->EditFormation()->m_kLocation = destination;
        if (unit->GetLocation().IsValid()) {
            auto stateChange = GameCore::UnitStateTypes::NO_UNIT_STATE;
            {
                const auto* destinationPlot = map->GetPlot(destination);
                const bool newLocationIsWater = destinationPlot->IsWater() &&
                    (!destinationPlot->HasCityAttributes() ||
                     !destinationPlot->GetCityAttributes().IsDomainValid(unit->GetDomain()));
                if (newLocationIsWater) {
                    if (unit->CanEmbark() && !previousEmbarked)
                        stateChange = GameCore::UnitStateTypes::UNIT_EMBARKED;
                } else if (previousEmbarked) {
                    stateChange = GameCore::UnitStateTypes::UNIT_DISEMBARKED;
                }
            }
            const uint mapLayer = previousLayer != UINT_MAX ? previousLayer :
                GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(unit);
            mapUnits.AddUnit(unitID, destination.x, destination.y, mapLayer);
            if (mapLayer == 0) ++map->EditPlot(destination)->m_kVariants.m_cUnitCount;

            const int charges = unit->GetBuildCharges() > unit->GetReligion().GetSpreadCharges()
                ? unit->GetBuildCharges()
                : unit->GetReligion().GetSpreadCharges();
            if (!previousLocation.IsValid()) {
                bool observerCanSee = true;
                if (unit->GetDefinition()->IsTeamVisibility()) {
                    observerCanSee = GameCore::Rules::Players::Get().AreOnSameTeam(
                        GameCore::Context::Globals::GetLocalObserver(), unit->GetOwner());
                }
                GameCore::Reporting::Event::Send(0xb8515a41,
                    GameCore::Reporting::Value(0xf0548bb7, unitID),
                    GameCore::Reporting::Value(0x8c468e3c, unit->GetLocation()),
                    GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(mapLayer)),
                    GameCore::Reporting::Value(0xa1fbc372, charges),
                    GameCore::Reporting::Value(0x15808e44, static_cast<uint>(stateChange)),
                    GameCore::Reporting::Value(0x6e3a8f43, observerCanSee));
            }

            bool currentlyVisible = false;
            auto revealedState = GameCore::RevealedState::NOT_REVEALED;
            const auto& ownerVisibility = GameCore::Context::Globals::GetPlayerVisibility(unitID.GetPlayer());
            const auto localPlayer = GameCore::Context::Globals::GetLocalPlayer();
            if (localPlayer == unitID.GetPlayer() ||
                (ownerVisibility.HasOutgoingVisibilityTo(localPlayer) &&
                 !ownerVisibility.HasOutgoingVisibilityBlocker(localPlayer))) {
                currentlyVisible = true;
                revealedState = GameCore::RevealedState::REVEALED_VISIBLE;
            } else if (localVisibility.IsVisible(destination) && localVisibility.IsVisible(unit)) {
                currentlyVisible = true;
                revealedState = localVisibility.GetRevealedState(destination);
            }
            if (currentlyVisible != previousVisible && currentlyVisible) {
                CompleteMovement(unit);
                if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                    GameCore::Reporting::Event::Send(0xc1300ee7,
                        GameCore::Reporting::Value(0xf0548bb7, unitID),
                        GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(revealedState)),
                        GameCore::Reporting::Value(0x6e05ff7, !previousLocation.IsValid()));
                }
            }

            if (stateChange != GameCore::UnitStateTypes::NO_UNIT_STATE) {
                CompleteMovement(unit);
                const bool embarked = stateChange == GameCore::UnitStateTypes::UNIT_EMBARKED;
                if (unit->IsEmbarked() != embarked) {
                    unit->SetEmbarked(embarked);
                    GameCore::Rules::Placement::GetInstance().EmbarkedStateChange(unit, embarked, previousLocation.IsValid());
                }
            }

            if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR && previousLocation.IsValid()) {
                if (options & PLACEMENT_ADJACENT_IS_MOVE) {
                    unit->SetNeedsMovementCompletion(true);
                    if (options & PLACEMENT_MOVEMENT_IS_CHILD) {
                        const auto parent = GameCore::ObjectPairing::Manager::GetInstance().GetParent(
                            unit->GetComponentID());
                        GameCore::Reporting::Event::Send(0xbe121408, GameCore::Reporting::Event::UnitMoved(
                            unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                            currentlyVisible, static_cast<uint>(stateChange), parent).Get());
                    } else {
                        GameCore::Reporting::Event::Send(0xbe121408, GameCore::Reporting::Event::UnitMoved(
                            unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                            currentlyVisible, static_cast<uint>(stateChange), GameCore::Player::ComponentID()).Get());
                    }
                } else {
                    CompleteMovement(unit);
                    GameCore::Reporting::Event::Send(0x9deb82e7, unitID, unit->GetLocation());
                }
            } else if ((options & PLACEMENT_MOVEMENT_IS_JUMP) && previousLocation.IsValid()) {
                unit->SetNeedsMovementCompletion(true);
                GameCore::Reporting::Event::Send(0xcc6f2070, GameCore::Reporting::Event::UnitMoved(
                    unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                    currentlyVisible, static_cast<uint>(stateChange), GameCore::Player::ComponentID()).Get());
            } else if ((options & PLACEMENT_ADJACENT_IS_MOVE) &&
                       previousLocation.IsValid() && GameCore::Context::Globals::GetMap()->GetPlotDistance(
                           previousLocation, unit->GetLocation()) == 1) {
                unit->SetNeedsMovementCompletion(true);
                GameCore::Reporting::Event::Send(0xbe121408, GameCore::Reporting::Event::UnitMoved(
                    unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                    currentlyVisible, static_cast<uint>(stateChange), GameCore::Player::ComponentID()).Get());
            } else {
                CompleteMovement(unit);
                GameCore::Reporting::Event::Send(0x9deb82e7, unitID, unit->GetLocation());
            }
            if (currentlyVisible != previousVisible && !currentlyVisible) {
                CompleteMovement(unit);
                if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                    GameCore::Reporting::Event::Send(0xc1300ee7, unitID, static_cast<int>(revealedState));
                }
            } else if (stateChange != GameCore::UnitStateTypes::NO_UNIT_STATE) {
                CompleteMovement(unit);
            }

            GameCore::Unit::Sight::Manager::UpdateMap(unit, destination, true);
            GameCore::Rules::Improvements::Get().UnitMoved(unit, previousLocation);
            unit->SetFortifyTurns(0);
            auto* postMovePlot = map->GetPlot(destination);
            if (postMovePlot) {
                if (postMovePlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
                    const auto& improvement = GameCore::Definitions::GetImprovementDefinitions().At(
                        static_cast<uint>(postMovePlot->GetImprovementType()));
                    if (improvement->GetGrantFortification() > 0 &&
                        !postMovePlot->IsImprovementPillaged())
                        unit->SetFortifyTurns(improvement->GetGrantFortification());
                } else {
                    GameCore::City::BuildingTypeArray buildings;
                    const auto* city = GameCore::City::CManager::GetCity(postMovePlot->GetCityAttributes().GetOwningCity());
                    if (city) {
                        city->GetBuildings().GetBuildingsAtLocation(postMovePlot->GetIndex(), buildings);
                        for (const auto buildingType : buildings) {
                            const auto& building = GameCore::Definitions::GetBuildingDefinitions().At(
                                static_cast<uint>(buildingType));
                            if (building->GetGrantFortification() > 0)
                                unit->SetFortifyTurns(building->GetGrantFortification());
                        }
                    }
                }
            }
            GameCore::Context::Globals::GetGame()->GetSignals().OnUnitMoved.Dispatch(
                unit, previousLocation, destination);
            if (postMovePlot) {

                const auto& destinationAttributes = postMovePlot->GetCityAttributes();
                if (destinationAttributes.IsCity()) {
                    if (auto* city = GameCore::City::CManager::EditCity(destinationAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0x89facdc3, unitID,
                                                     destinationAttributes.GetOwningCity());
                } else if (destinationAttributes.GetDistrictType() !=
                           static_cast<GameCore::DistrictTypes>(-1)) {
                    if (auto* city = GameCore::City::CManager::EditCity(destinationAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0xc1f57315, unitID,
                                                     destinationAttributes.GetDistrict());
                }
                GameCore::Rules::Combat::Get().CheckForSiegeNear(unit->GetLocation(), unit->GetOwner());
            }
            if (const auto* previousPlot = map->GetPlot(previousLocation)) {
                const auto& previousAttributes = previousPlot->GetCityAttributes();
                if (previousAttributes.IsCity()) {
                    if (auto* city = GameCore::City::CManager::EditCity(previousAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0x8ee31e6f, unitID, previousAttributes.GetOwningCity());
                } else if (previousAttributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
                    if (auto* city = GameCore::City::CManager::EditCity(previousAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0x4ce3627a, unitID, previousAttributes.GetDistrict());
                }
            }

            GameCore::Rules::Placement::GetInstance().AwardPostMoveBonuses(unit, destination);
            GameCore::Rules::Placement::GetInstance().NotifyBarbarianApproach(unit, destination);
            GameCore::Rules::Diplomacy::Get().UnitMoved(unit, previousLocation);
            GameCore::Rules::Units::Get().UnitMoved(unit, previousLocation);
        }
    } else {
        unit->SetLocation(destination);
        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitMoved.Dispatch(unit, previousLocation, destination);
    }
    return result;
}

// Linux XP2 RVA 0x2c424c0
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::IsValidLocation(
    const GameCore::Unit::Instance* unit, const GameCore::PlotCoord& location, uint options,
    GameCore::PlotCoord* output, int range, TerritoryCheckFunc check) {
    auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    const bool mustUseAlternate = options & VALIDATE_FIND_ALTERNATE;
    const bool allowAlternate = options & VALIDATE_ALLOW_ALTERNATE;
    const bool allowSeaOnLand = options & VALIDATE_LAND_SEA_FORMATION;
    const bool ignoreStacking = options & VALIDATE_IGNORE_STACKING;
    bool invalid = plot == nullptr;
    if (!mustUseAlternate && plot) {
        if (plot->IsImpassable()) invalid = true;
        if (unit->GetInvalidTerrain(plot->GetTerrainType())) invalid = true;
        const auto domain = unit->GetDomain();
        if (domain == GameCore::DomainTypes::DOMAIN_SEA) {
            if (!plot->IsWater() && !allowSeaOnLand) {
                if (!plot->HasCityAttributes() || !plot->GetCityAttributes().IsDomainValid(domain)) invalid = true;
            }
        } else if (domain == GameCore::DomainTypes::DOMAIN_LAND) {
            if (plot->IsWater() && !unit->CanEmbark()) {
                if (!plot->HasCityAttributes() || !plot->GetCityAttributes().IsDomainValid(domain)) invalid = true;
            }
        }

        const auto& definitions = GameCore::Definitions::GetUnitDefinitions();
        const auto* definition = definitions.At(static_cast<uint>(unit->GetType()));
        if (definition && definition->IsSpy() &&
            plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1)) {
            invalid = true;
        }
        const auto plotOwner = plot->GetOwner();
        const auto owner = unit->GetOwner();
        if (!invalid && plotOwner != static_cast<GameCore::PlayerTypes>(-1) && plotOwner != owner) {
            const auto type = unit->GetType();
            const auto& destinationPlayer = GameCore::Context::Globals::GetPlayer(plotOwner);
            if (destinationPlayer.GetDiplomacy().IsBlockedEntry(type)) invalid = true;
        }
        uint combatOptions = 0x108;
        if (ignoreStacking) combatOptions |= 1;
        const auto* defender = GameCore::Combat::Manager::GetBestDefender(
            location, static_cast<GameCore::PlayerTypes>(-1), owner, unit, combatOptions);
        if (defender) {
            if (!(options & VALIDATE_ALLOW_ATTACK)) invalid = true;
            if (unit->IsEmbarked() && defender->IsEmbarked()) invalid = true;
        }
        if (check) invalid |= check(plot, unit, definition);
        if (!invalid && plotOwner != static_cast<GameCore::PlayerTypes>(-1) && plotOwner != owner &&
            definition && !definition->IsSpy() && !definition->IsMakeTradeRoute()) {
            const auto& player = GameCore::Context::Globals::GetPlayer(owner);
            const bool atWar = player.GetDiplomacy().IsAtWarWith(plotOwner);
            if ((options & (VALIDATE_ALLOW_ATTACK | VALIDATE_ALLOW_DECLARE_WAR)) !=
                    (VALIDATE_ALLOW_ATTACK | VALIDATE_ALLOW_DECLARE_WAR) && !atWar) {
                if (!unit->GetMovementModifiers().IsEnterForeignLands() &&
                    !player.GetDiplomacy().HasOpenBordersFrom(plotOwner) &&
                    GameCore::Context::Globals::GetPlayer(plotOwner).GetDiplomacy().CanEnforceBorders()) {
                    invalid = true;
                } else if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
                    const auto* district = GameCore::City::CManager::GetDistrict(plot->GetCityAttributes().GetDistrict());
                    if (district && district->GetBaseDefenseStrength() > FixedPointT<8>(0)) invalid = true;
                }
            } else if (atWar) {
                const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
                if (district && district->IsDefensible()) {
                    if (unit->GetRangedCombat() > unit->GetCombat(false) ||
                        unit->GetBombardCombat() > unit->GetCombat(false) ||
                        (options & VALIDATE_NO_DEFENSIBLE_DISTRICTS)) {
                        invalid = true;
                    } else if (unit->IsCombat()) {
                        if (!(options & VALIDATE_ALLOW_ATTACK)) invalid = true;
                    }
                }
            }
            if (unit->IsBarbarian() && unit->GetBarbarianTribeIndex() >= 0) {
                const auto& manager = GameCore::Barbarian::Manager::Get();
                const auto& clans = GameCore::Barbarian::Manager::Get().GetClansManager();
                if (clans.IsActive()) {
                    const auto* tribe = manager.GetTribe(unit->GetBarbarianTribeIndex());
                    if (tribe && tribe->GetPlayerBribeTurnsRemaining(plotOwner) > 0 &&
                        !clans.IsClanExcludeUnitType(unit->GetType())) {
                        invalid = true;
                    }
                }
            }
        }
    }

    if (!mustUseAlternate && !allowAlternate && invalid) return INVALID_LOCATION;
    if (mustUseAlternate || invalid) {
        if (range == static_cast<int>(PLACEMENT_RANGES::NO_RANGE_LIMIT)) range = 10;
        plot = FindAlternateLocation(unit, location, range, true, check);
        if (!output || !plot) return INVALID_LOCATION;
        *output = plot->GetLocation();
        return VALID_ALTERNATE_LOCATION;
    }
    if (output) *output = plot->GetLocation();
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42ab0
void GameCore::Unit::Placement::CompleteMovement(GameCore::Unit::Instance* unit) {
    if (unit->GetNeedsMovementCompletion()) {
        unit->SetNeedsMovementCompletion(false);
        GameCore::Reporting::Event::Send(0x6e7ef927, unit->GetComponentID(), unit->GetLocation());
    }
}

// Linux XP2 RVA 0x2c42b10
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Set(
    GameCore::Formation::Instance* formation, const GameCore::PlotCoord& where,
    uint options, uint validation) {
    GameCore::Unit::Instance* unit = nullptr;
    const auto owner = formation->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    const uint count = formation->GetUnitCount();
    for (uint index = 0; index < count; ++index) {
        unit = player.GetUnits().Find(formation->GetUnitID(index));
        if (unit) {
            const auto result = Set(unit, where, options, validation);
            if (result != VALID_LOCATION) return result;
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42bb0
void GameCore::Unit::Placement::Remove(GameCore::Unit::Instance* unit) {
    GameCore::PlotCoord kLocation = unit->GetLocation();
    if (!kLocation.IsValid()) return;
    auto* map = GameCore::Context::Globals::EditMap();
    if (!map) return;
    auto& units = map->EditUnits();
    GameCore::Player::UnitID kUnitID = unit->GetComponentID();
    bool bWasOnLayer0 = units.IsUnitAt(kUnitID, kLocation.x, kLocation.y, 0);
    if (units.RemoveUnit(kUnitID, kLocation.x, kLocation.y, UINT_MAX) == UINT_MAX) return;
    if (bWasOnLayer0) {
        --map->EditPlot(kLocation.x, kLocation.y)->m_kVariants.m_cUnitCount;
    }
    GameCore::Unit::Sight::Manager::UpdateMap(unit, kLocation, false);
    unit->SetLocation(GameCore::PlotCoord());
    GameCore::Reporting::Event::Send(0xd8adfd71, kUnitID);
    const auto* plot = map->GetPlot(kLocation);
    if (!plot) return;
    const auto& attributes = plot->GetCityAttributes();
    if (attributes.IsCity()) {
        GameCore::Reporting::Event::Send(0x8ee31e6f, kUnitID, attributes.GetOwningCity());
    } else if (attributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
        GameCore::Reporting::Event::Send(0x4ce3627a, kUnitID, attributes.GetDistrict());
    }
}

// Linux XP2 RVA 0x2c42d50
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Validate(
    const GameCore::Unit::Instance*, bool) {
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42d60
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::ValidateRange(
    const GameCore::Unit::Instance*, int, bool) {
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42d70
const GameCore::Map::Plot::Instance* GameCore::Unit::Placement::FindAlternateLocation(
    const GameCore::Unit::Instance* unit, const GameCore::PlotCoord& center, int range,
    bool notOriginalHex, TerritoryCheckFunc check) {
    auto* map = GameCore::Context::Globals::GetMap();
    const auto& visibility =
        GameCore::Context::Globals::GetPlayerVisibility(unit->GetOwner());
    uint layer = unit->GetLocationLayer();
    if (layer == UINT_MAX) {
        layer = GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(unit->GetType());
    }
    const auto* initialPlot = map->GetPlot(center);
    if (!initialPlot) return nullptr;
    int favorAreaID = initialPlot->GetArea()->GetID();
    if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA && !initialPlot->IsWater()) {
        const auto closestWater = map->GetTerrainBuilder().GetClosestWater(center,
            GameCore::Map::Terrain::Builder::WaterSearchOptions::AnyWaterAnyDepthFavorOcean, -1);
        const auto* waterPlot = map->GetPlot(closestWater);
        if (waterPlot) favorAreaID = waterPlot->GetAreaID();
    }
    const GameCore::Map::Plot::Instance* bestPlot = nullptr;
    int bestValue = INT_MAX;
    for (int dx = -range; dx <= range; ++dx) {
        for (int dy = -range; dy <= range; ++dy) {
            const auto* plot = map->GetPlotFromDeltaWithRangeCheck(center, dx, dy, range);
            if (plot && (!notOriginalHex || dx != 0 || dy != 0)) {
                if (IsValidLocation(unit, plot->GetLocation(), VALIDATE_NO_DEFENSIBLE_DISTRICTS, nullptr,
                                    INT_MAX, check) != INVALID_LOCATION) {
                    if (visibility.IsRevealed(plot->GetLocation())) {
                        const auto& plotUnits = map->GetUnits().GetUnits(plot->GetLocation(), layer);
                        bool bIsValid = true;
                        for (const auto& plotUnitId : plotUnits) {
                            if (plotUnitId.GetOwner() != unit->GetOwner() ||
                                (plotUnitId != unit->GetComponentID() &&
                                 AreUnitsOfSameType(unit, GameCore::Unit::CManager::GetUnit(plotUnitId), false))) {
                                bIsValid = false;
                                break;
                            }
                        }
                        if (bIsValid) {
                            int value = map->GetPlotDistance(center, plot->GetLocation());
                            if (plot->GetArea()->GetID() != favorAreaID) value *= 3;
                            if (value < bestValue) {
                                bestValue = value;
                                bestPlot = plot;
                            }
                        }
                    }
                }
            }
        }
    }
    return bestPlot;
}

// Linux XP2 RVA 0x2c43140
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::IsValidLocation(
    const GameCore::Formation::Instance* formation, const GameCore::PlotCoord& where,
    uint options, GameCore::PlotCoord* output, int range, TerritoryCheckFunc check) {
    GameCore::Unit::Instance* unit = nullptr;
    const auto owner = formation->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    const uint count = formation->GetUnitCount();
    for (uint index = 0; index < count; ++index) {
        unit = player.GetUnits().Find(formation->GetUnitID(index));
        if (unit) {
            const auto result = IsValidLocation(unit, where, options, output, range, check);
            if (result != VALID_LOCATION) return result;
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c43240
bool GameCore::Unit::Placement::AreUnitsOfSameType(
    const GameCore::Unit::Instance* first, const GameCore::Unit::Instance* second, bool) {
    auto& manager = GameCore::Unit::Manager::Edit();
    return manager.AreTheSameType(first->GetType(), second->GetType());
}

// Linux XP2 RVA 0x2c432a0
uint GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
    const GameCore::Unit::Instance* unit, const GameCore::Map::ComponentIDFixedVector& units,
    bool pretendEmbarked) {
    const auto owner = unit->GetOwner();
    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(owner);
    const auto& diplomacy = player.GetDiplomacy();
    int numberOfSameType = 0;
    for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = units.begin(); itr != units.end(); ++itr) {
        const auto* loopUnit = GameCore::Unit::CManager::GetUnit(*itr);
        if (!loopUnit) continue;
        if (diplomacy.IsAtWarWith(loopUnit->GetOwner())) continue;
        if (owner != loopUnit->GetOwner() || AreUnitsOfSameType(unit, loopUnit, pretendEmbarked)) {
            if (loopUnit->IsCargo()) continue;
            const auto* definition = loopUnit->GetDefinition();
            if (definition && definition->IsMakeTradeRoute()) continue;
            if (definition && definition->IsSpy()) continue;
            if (!GameCore::Rules::Combat::Get().AreRivalUnits(unit, loopUnit))
                ++numberOfSameType;
        }
    }
    return numberOfSameType;
}

// Linux XP2 RVA 0x2c433f0
uint GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
    const GameCore::Formation::Instance* formation, const GameCore::Map::ComponentIDFixedVector& units,
    bool pretendEmbarked) {
    const auto owner = formation->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    const uint count = formation->GetUnitCount();
    uint best = 0;
    for (uint index = 0; index < count; ++index) {
        const uint unitID = formation->GetUnitID(index);
        const auto* unit = player.GetUnits().Find(unitID);
        if (unit && !unit->IsDelayedDeath()) {
            const uint current = GetFriendlyUnitsOfTypeCount(unit, units, pretendEmbarked);
            if (current > best) best = current;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2c434b0
uint GameCore::Unit::Placement::GetVisibleOpposingUnits(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units,
    GameCore::Unit::ConstInstanceArray* output) {
    output->clear();
    const auto& players = GameCore::Player::Manager::GetInstance();
    if (players.IsValid(player)) {
        const auto& visibility = GameCore::Context::Globals::GetMap()->GetPlayerVisibility(player);
        for (auto itr = units.begin(); itr != units.end(); ++itr) {
            const auto* loopUnit = GameCore::Unit::CManager::GetUnit(*itr);
            if (loopUnit && loopUnit->GetOwner() != player) {
                if (!loopUnit->HasHiddenVisibility()) {
                    output->push_back(loopUnit);
                } else if (visibility.IsLayerVisible(loopUnit->GetLocation(),
                               GameCore::Context::Globals::GetPlayerVisibility().GetHiddenVisibilityLayerID(
                                   static_cast<GameCore::HiddenVisibilityTypes>(0)))) {
                    output->push_back(loopUnit);
                }
            }
        }
    }
    return output->size();
}

// Linux XP2 RVA 0x2c435a0
uint GameCore::Unit::Placement::GetVisibleOpposingUnits(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units,
    GameCore::Unit::InstanceArray* output) {
    output->clear();
    const auto& players = GameCore::Player::Manager::GetInstance();
    if (players.IsValid(player)) {
        const auto& visibility = GameCore::Context::Globals::GetMap()->GetPlayerVisibility(player);
        for (auto itr = units.begin(); itr != units.end(); ++itr) {
            auto* loopUnit = GameCore::Unit::CManager::EditUnit(*itr);
            if (loopUnit && loopUnit->GetOwner() != player) {
                if (!loopUnit->HasHiddenVisibility()) {
                    output->push_back(loopUnit);
                } else if (visibility.IsLayerVisible(loopUnit->GetLocation(),
                               GameCore::Context::Globals::GetPlayerVisibility().GetHiddenVisibilityLayerID(
                                   static_cast<GameCore::HiddenVisibilityTypes>(0)))) {
                    output->push_back(loopUnit);
                }
            }
        }
    }
    return output->size();
}

// Linux XP2 RVA 0x2c43690
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    const GameCore::Formation::Instance* formation, const GameCore::Map::ComponentIDFixedVector& units) {
    if (formation) {
        GameCore::Unit::ConstInstanceArray opposing;
        if (GetVisibleOpposingUnits(formation->GetOwner(), units, &opposing)) {
            if (GameCore::Rules::Combat::Get().HasEnemyUnit(formation->GetOwner(), opposing)) return true;
            if (GameCore::Rules::Combat::Get().HasRivalUnit(formation, opposing)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c43730
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units) {
    GameCore::Unit::ConstInstanceArray opposing;
    if (GetVisibleOpposingUnits(player, units, &opposing) &&
        GameCore::Rules::Combat::Get().HasEnemyUnit(player, opposing)) return true;
    return false;
}

// Linux XP2 RVA 0x2c437b0
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    const GameCore::Formation::Instance* formation, const GameCore::Map::ComponentIDFixedVector& units,
    bool* isCombatUnit) {
    if (formation) {
        GameCore::Unit::ConstInstanceArray opposing;
        if (GetVisibleOpposingUnits(formation->GetOwner(), units, &opposing)) {
            if (GameCore::Rules::Combat::Get().HasEnemyUnit(formation->GetOwner(), opposing, isCombatUnit)) return true;
            if (GameCore::Rules::Combat::Get().HasRivalUnit(formation, opposing, isCombatUnit)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c43870
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units,
    bool* isCombatUnit) {
    if (isCombatUnit) *isCombatUnit = false;
    GameCore::Unit::ConstInstanceArray opposing;
    if (GetVisibleOpposingUnits(player, units, &opposing) &&
        GameCore::Rules::Combat::Get().HasEnemyUnit(player, opposing, isCombatUnit)) return true;
    return false;
}

// Linux XP2 RVA 0x2c438f0
void GameCore::Unit::Placement::CompleteMovement(GameCore::Formation::Instance* formation) {
    const auto owner = formation->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    const uint count = formation->GetUnitCount();
    for (uint index = 0; index < count; ++index) {
        auto* unit = player.GetUnits().Find(formation->GetUnitID(index));
        if (unit) CompleteMovement(unit);
    }
}

// Linux XP2 RVA 0x2c43960
void GameCore::Unit::Placement::CompleteMovement(GameCore::Player::ComponentID id) {
    if (id.IsValid() && id.GetType() == GameCore::Player::ComponentID::UNIT) {
        auto* unit = GameCore::Unit::CManager::EditUnit(id);
        if (unit) CompleteMovement(unit);
    }
}

// Linux XP2 RVA 0x2c43290
bool GameCore::Unit::Placement::CanShareLocation(
    const GameCore::Unit::Instance* first, const GameCore::Unit::Instance* second) {
    return false;
}
