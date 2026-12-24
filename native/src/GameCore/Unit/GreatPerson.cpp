#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/UnitMeleeStrength.inl"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include <algorithm>
#include <utility>

// Linux XP2 RVA 0x2803530
int GameCore::Unit::GreatPerson::GetActionCharges() const {
    return m_iActionCharges;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b890
bool GreatPerson::IsGreatPerson() const {
    return m_eIndividual != GreatPersonIndividualTypes(-1) && m_eClass != GreatPersonClassTypes(-1);
}

// Linux XP2 RVA 0x2c19550
GreatPerson::GreatPerson() : m_pUnit(nullptr) {
    Reset();
}

// Linux XP2 RVA 0x2c19570
void GreatPerson::Reset() {
    m_eIndividual = GreatPersonIndividualTypes(-1);
    m_eClass = GreatPersonClassTypes(-1);
    m_iActionCharges = 0;
}

// Linux XP2 RVA 0x2c19580
void GreatPerson::Initialize(GameCore::Unit::Instance * unit) {
    m_pUnit = unit;
    Reset();
}

// Linux XP2 RVA 0x2c195c0
void GreatPerson::ChangeActionCharges(int iChange) {
    if (m_iActionCharges + iChange < 0) return;
    m_iActionCharges += iChange;
    Reporting::Event::Send(Reporting::Event::Type(0x9c3482f5u), m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c19790
void GreatPerson::Set(GreatPersonIndividualTypes eIndividual, GreatPersonClassTypes eClass, int iActionCharges) {
    m_eIndividual = eIndividual;
    m_eClass = eClass;
    m_iActionCharges = iActionCharges;
    Reporting::Event::Send(Reporting::Event::Type(0x9c3482f5u), m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c19610
bool GreatPerson::HasUsedActionCharges() const {
    if (GetIndividualDefinition()) {
        const int maxActionCharges = GetIndividualDefinition()->GetActionCharges();
        const int actionCharges = GetActionCharges();
        return actionCharges < maxActionCharges;
    }
    return false;
}

// Linux XP2 RVA 0x2c19650
GameCore::Definition::GreatPersonIndividualReference GreatPerson::GetIndividualDefinition() const {
    return GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(
        static_cast<unsigned int>(GetIndividual()));
}

// Linux XP2 RVA 0x2c19680
GameCore::Definition::GreatPersonClassReference GreatPerson::GetClassDefinition() const {
    return GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<unsigned int>(GetClass()));
}

// Linux XP2 RVA 0x2c196b0
bool GreatPerson::HasPassiveEffect() const {
    if (!GameCore::Context::Globals::GetGame()) return false;
    return GameCore::Game::GreatPeople::Get().HasPassiveEffect(GetIndividual());
}

// Linux XP2 RVA 0x2c197e0
GameCore::EraTypes GreatPerson::GetGreatPersonEra() const {
    const GameCore::GreatPersonIndividualTypes gpIndividual = GetIndividual();
    const GameCore::Definition::GreatPersonIndividual * const & individualDef =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned int>(gpIndividual));
    GameCore::EraTypes greatPersonEra = GameCore::EraTypes(-1);
    if (individualDef) {
        const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
        const GameCore::Definition::Unit * unitDef = m_pUnit->GetDefinition();
        if (tags->HasTag(unitDef->GetTypeHash(), "CLASS_ALL_ERAS")) {
            const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(m_pUnit->GetOwner());
            const GameCore::EraTypes playerEra = player.GetEra();
            if (playerEra != GameCore::EraTypes(-1)) return playerEra;
        }

        const GameCore::Definition::Era * era = individualDef->GetEraReference();
        if (era) return GameCore::EraTypes(individualDef->GetEraReference()->GetCollectionIndex());
    }
    return greatPersonEra;
}

// Linux XP2 RVA 0x2c198a0
int GreatPerson::GetGreatPersonEraChronologyIndex() const {
    const GameCore::GreatPersonIndividualTypes gpIndividual = GetIndividual();
    const GameCore::Definition::GreatPersonIndividual * const & individualDef =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned int>(gpIndividual));
    if (!individualDef) return -1;
    if (!individualDef->GetEraReference()) return -1;

    const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
    const GameCore::Definition::Unit * unitDef = m_pUnit->GetDefinition();
    if (tags->HasTag(unitDef->GetTypeHash(), "CLASS_ALL_ERAS")) {
        const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(m_pUnit->GetOwner());
        const GameCore::EraTypes playerEra = player.GetEra();
        if (playerEra != GameCore::EraTypes(-1)) {
            const GameCore::Definition::Era * era = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<unsigned int>(playerEra));
            return era->GetChronologyIndex();
        }
    }
    return individualDef->GetEraReference()->GetChronologyIndex();
}

// Linux XP2 RVA 0x2c19960
bool GreatPerson::CanActivate(GameCore::PlotCoord loc, GameCore::Requirements::Results & res) const {
    if (m_pUnit->IsDelayedDeath() || !m_pUnit->IsGreatPerson() || !m_pUnit->GetDefinition()) {
        res.FullFailure = true;
        return false;
    }
    if (m_pUnit->GetGreatPerson().GetActionCharges() <= 0
        && !GameCore::Game::Culture::Get().CanAddGreatWork(m_pUnit->GetGreatPerson().GetIndividual())
        && !m_pUnit->GetDefinition()->IsFoundReligion()) {
        res.FullFailure = true;
        return false;
    }
    const GameCore::Definition::GreatPersonIndividual * individualDef = GetIndividualDefinition();
    const GameCore::PlayerTypes owner = m_pUnit->GetOwner();
    const bool isFoundReligion = m_pUnit->GetDefinition()->IsFoundReligion();
    return CanActivate(individualDef, owner, isFoundReligion, loc, res);
}

// Linux XP2 RVA 0x2c1abf0
void GreatPerson::GetActivationPlots(
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & plotIndices,
    int range) const {
    GameCore::Unit::Movement::PlotList plotList;
    GetActivationPlots(plotList, range);
    plotIndices.clear();
    for (int i = 0; i < static_cast<int>(plotList.size()); ++i) {
        unsigned int plotIndex = static_cast<unsigned int>(plotList[i].plotIndex);
        plotIndices.push_back(std::move(plotIndex));
    }
}

// Linux XP2 RVA 0x2c1acb0
void GreatPerson::GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const {
    plotList.clear();
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_pUnit->GetOwner());
    // Linux XP2 RVA 0x2c1adb0
    const auto checkPlot = [this, &visibility, &plotList](const GameCore::Map::Plot::Instance * plot) {
        if (!plot) return;
        if (!visibility.IsRevealed(plot->GetLocation())) return;
        GameCore::Requirements::Results results;
        if (!CanActivate(plot->GetLocation(), results)) return;
        plotList.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
    };
    if (range != -1) {
        const GameCore::Map::Plot::Instance * unitPlot = m_pUnit->GetPlot();
        map.IterateNeighbors(unitPlot, static_cast<unsigned int>(range), checkPlot);
        return;
    }
    const int plotCount = map.GetPlotCount();
    for (int i = 0; i < plotCount; ++i) checkPlot(map.GetPlot(i));
}

// Linux XP2 RVA 0x2c1ae90
void GreatPerson::GetActivationPlots(
    GameCore::GreatPersonIndividualTypes eIndividual,
    GameCore::PlayerTypes ePlayer,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & plotIndices) {
    plotIndices.clear();
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    plotIndices.reserve(static_cast<unsigned long>(map.GetPlotCount()));
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
    const GameCore::Definition::GreatPersonIndividual * const & individualDef =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned int>(eIndividual));
    GameCore::Requirements::Results results;
    const bool isFoundReligion = individualDef->GetGreatPersonClassReference()->GetMaxPlayerInstances().IsValid()
        && individualDef->GetGreatPersonClassReference()->GetMaxPlayerInstances().Get() > 0;
    // Linux XP2 RVA 0x2c1afb0
    const auto checkPlot = [&visibility, &plotIndices, individualDef, ePlayer, isFoundReligion, &results](
                               const GameCore::Map::Plot::Instance * plot) {
        if (!plot) return;
        if (!visibility.IsRevealed(plot->GetLocation())) return;
        if (!GreatPerson::CanActivate(individualDef, ePlayer, isFoundReligion, plot->GetLocation(), results)) return;
        plotIndices.push_back(static_cast<unsigned int>(plot->GetIndex()));
    };
    const int plotCount = map.GetPlotCount();
    for (int i = 0; i < plotCount; ++i) checkPlot(map.GetPlot(i));
}

// Linux XP2 RVA 0x2c19aa0
bool GreatPerson::CanActivate(
    const GameCore::Definition::GreatPersonIndividualReference & individualDef,
    GameCore::PlayerTypes ePlayer,
    bool isFoundReligion,
    GameCore::PlotCoord loc,
    GameCore::Requirements::Results & res) {
    if (!loc.IsValid()) return true;

    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(loc);
    if (!plot || plot->IsImpassable()) {
        res.FullFailure = true;
        return false;
    }

    bool canActivate = true;
    const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(ePlayer);
    if (isFoundReligion) {
        if (!player.GetReligion().HasCreatedPantheon()) {
            res.NeedsPantheon = true;
            canActivate = false;
        }
        if (player.GetReligion().HasCreatedReligion()) canActivate = false;
        if (!GameCore::Unit::Operations::FoundReligion::GetEligibleHolyCity(ePlayer, plot)) {
            const GameCore::Definition::District * holySite = GameCore::Definitions::GetDistrictDefinitions().Find(
                0x32b15d10u);
            const auto baseHolySite = static_cast<GameCore::DistrictTypes>(holySite->GetCollectionIndex());
            res.NeededDistrict = player.GetDistricts().GetBuildDistrict(baseHolySite);
            canActivate = false;
        }
    } else if (individualDef) {
        if (individualDef->IsActionRequiresOwnedTile() && plot->GetOwner() != ePlayer) {
            res.NeedsOwnTile = true;
            canActivate = false;
        }
        if (individualDef->IsActionRequiresUnownedTile() && plot->IsOwned()) {
            res.NeedsUnownedTile = true;
            canActivate = false;
        }
        if (individualDef->IsActionRequiresEnemyTerritory()
            && (!plot->IsOwned() || !player.GetDiplomacy().IsAtWarWith(plot->GetOwner()))) {
            res.NeedsEnemyTerritory = true;
            canActivate = false;
        }
        if (individualDef->IsActionRequiresNonHostileTerritory()
            && (!plot->IsOwned() || plot->GetOwner() == player.GetID()
                || player.GetDiplomacy().IsAtWarWith(plot->GetOwner()))) {
            res.NeedsNonHostileTerritory = true;
            canActivate = false;
        }
        if (individualDef->IsActionRequiresCityStateTerritory()
            && (!plot->IsOwned() || !GameCore::Context::Globals::GetPlayer(plot->GetOwner()).IsMinor())) {
            res.NeedsCityStateTerritory = true;
            canActivate = false;
        }
        if (individualDef->IsActionRequiresSuzerainTerritory()) {
            const GameCore::Player::Instance * cityState =
                GameCore::Player::Manager::GetInstance().GetValidPlayer(plot->GetOwner());
            if (!cityState || !cityState->IsMinor() || cityState->GetInfluence().GetSuzerain() != ePlayer) {
                res.NeedsSuzerainTerritory = true;
                canActivate = false;
            }
        }

        if (individualDef->IsActionRequiresAdjacentOwnedTile()) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            if (pkMap) {
                GameCore::PlayerTypes ePlayer = player.GetID();
                bool foundAdjacentOwned = false;
                // Linux XP2 RVA 0x2c1b3a0
                const auto inspectOwned = [ePlayer, &foundAdjacentOwned](
                                              const GameCore::Map::Plot::Instance * adjacentPlot) {
                    if (adjacentPlot && adjacentPlot->GetOwner() == ePlayer) foundAdjacentOwned = true;
                };
                pkMap->IterateRing(plot, 1, inspectOwned);
                if (!foundAdjacentOwned) {
                    res.NeedsAdjacentOwnedTile = true;
                    canActivate = false;
                }
            }
        }

        const GameCore::DistrictTypes plotDistrict = plot->GetCityAttributes().GetDistrictType();

        if (individualDef->IsActionRequiresIncompleteWonder()) {
            const GameCore::Definition::District * wonderDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
                0x62f1b509u);
            if (wonderDistrict) {
                res.NeedsIncompleteWonder = true;
                const GameCore::DistrictTypes requiredDistrict = player.GetDistricts().GetBuildDistrict(
                    static_cast<GameCore::DistrictTypes>(wonderDistrict->GetCollectionIndex()));
                if (plotDistrict == requiredDistrict && !plot->GetCityAttributes().IsWonderComplete()) {
                    const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
                    const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
                    if (city) {
                        const auto & queue = city->GetBuildQueue();
                        if (queue.GetCurrentProductionBuilding() == plot->GetCityAttributes().GetWonderType()) {
                            res.NeedsIncompleteWonder = false;
                        }
                    }
                }
                if (res.NeedsIncompleteWonder) canActivate = false;
            }
        }
        if (individualDef->IsActionRequiresIncompleteSpaceRaceProject()) {
            const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
            if (city) {
                bool incompleteSpaceRaceProject = false;
                const GameCore::ProjectTypes projectType = city->GetBuildQueue().GetCurrentProductionProject();
                if (projectType != GameCore::ProjectTypes(-1)) {
                    const auto * project = GameCore::Definitions::GetProjectDefinitions().At(
                        static_cast<unsigned int>(projectType));
                    if (project && project->IsSpaceRace()) incompleteSpaceRaceProject = true;
                }
                if (!incompleteSpaceRaceProject) {
                    res.NeedsIncompleteSpaceRaceProject = true;
                    canActivate = false;
                }
            }
        }

        if (individualDef->IsActionRequiresVisibleLuxury()) {
            res.NeedsVisibleLuxury = true;
            if (!plot->IsDistrict() || plot->GetOwner() == ePlayer) {
                const GameCore::ResourceTypes resourceType = player.GetResources().GetVisibleResource(plot->GetResourceType());
                const GameCore::Definition::Resource * resource = resourceType == GameCore::ResourceTypes(-1)
                    ? nullptr : GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType));
                if (resource && resource->GetResourceClassTypeHash() == 0xa9f06a65u) {
                    const GameCore::DomainTypes domain = GameCore::Definition::Utility::NameToDomainType(
                        individualDef->GetGreatPersonClassReference()->GetUnitReference()->GetDomainHash());
                    if (domain != GameCore::DomainTypes(0) || plot->IsWater()) res.NeedsVisibleLuxury = false;
                }
            }
            if (res.NeedsVisibleLuxury) canActivate = false;
        }

        if (individualDef->GetActionRequiresCompletedDistrictType()) {
            const GameCore::Definition::District * requiredDistrictInfo =
                individualDef->GetActionRequiresCompletedDistrictReference();
            if (requiredDistrictInfo) {
                const GameCore::DistrictTypes requiredDistrict = player.GetDistricts().GetBuildDistrict(
                    static_cast<GameCore::DistrictTypes>(requiredDistrictInfo->GetCollectionIndex()));
                if ((plotDistrict != requiredDistrict
                     && plotDistrict != static_cast<GameCore::DistrictTypes>(requiredDistrictInfo->GetCollectionIndex()))
                || !plot->GetCityAttributes().IsDistrictComplete() || plot->GetCityAttributes().IsDistrictPillaged()) {
                    res.NeededDistrict = requiredDistrict;
                    canActivate = false;
                }
            }
        }

        if (individualDef->GetActionRequiresGoldCost().IsValid()) {
            GameCore::FixedPoint activationGoldNeeded(individualDef->GetActionRequiresGoldCost().Get());
            GameCore::FixedPoint treasuryGold = player.GetTreasury().GetGoldBalance();
            if (treasuryGold < activationGoldNeeded) {
                res.NeededGold = activationGoldNeeded - treasuryGold;
                canActivate = false;
            }
        }

        if (individualDef->GetActionRequiresMilitaryUnitDomain()) {
            const GameCore::DomainTypes requiredDomain = GameCore::Definition::Utility::NameToDomainType(
                static_cast<int>(individualDef->GetActionRequiresMilitaryUnitDomainHash()));
            const GameCore::Map::ComponentIDFixedVector & plotUnits =
                GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
            bool militaryUnitFound = false;
            bool requiredDomainFound = false;
            bool experienceFound = !individualDef->IsActionRequiresUnitCanGainExperience();
            for (const GameCore::Player::ComponentID unitID : plotUnits) {
                const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
                if (!plotUnit || requiredDomain != plotUnit->GetDomain() || !plotUnit->IsCombat()
                    || plotUnit->GetOwner() != ePlayer) continue;
                militaryUnitFound = true;
                requiredDomainFound = true;
                experienceFound = !individualDef->IsActionRequiresUnitCanGainExperience()
                    || plotUnit->GetExperience().CanEarnExperience(nullptr);
                if (experienceFound) break;
            }
            if (!militaryUnitFound) {
                res.NeedsMilitaryUnit = true;
                canActivate = false;
            }
            if (!requiredDomainFound) {
                res.NeededDomainType = requiredDomain;
                canActivate = false;
            }
            if (!experienceFound) {
                res.NeedsUnitCanGainExperience = true;
                canActivate = false;
            }
        }

        if (individualDef->IsActionRequiresNoMilitaryUnit()) {
            const GameCore::Map::ComponentIDFixedVector & plotUnits =
                GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
            for (const GameCore::Player::ComponentID unitID : plotUnits) {
                const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
                if (!plotUnit || !plotUnit->IsCombat()) continue;
                const GameCore::DomainTypes greatPersonDomain = GameCore::Definition::Utility::NameToDomainType(
                    individualDef->GetGreatPersonClassReference()->GetUnitReference()->GetDomainHash());
                if (plotUnit->GetDomain() == greatPersonDomain) {
                    res.NeedsNoMilitaryUnit = true;
                    canActivate = false;
                    break;
                }
            }
        }

        if (individualDef->IsActionRequiresAdjacentBarbarianUnit()) {
            bool foundBarbarian = false;
            for (int i = 0; i < 6; ++i) {
                const GameCore::Map::Plot::Instance * adjacentPlot =
                    GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
                if (!adjacentPlot) continue;
                const GameCore::Map::ComponentIDFixedVector & units =
                    GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                        adjacentPlot->GetLocation(), static_cast<unsigned int>(0));
                for (auto it = units.begin(); it != units.end(); ++it) {
                    if (GameCore::Context::Globals::GetPlayer(it->GetOwner()).IsBarbarian()) {
                        foundBarbarian = true;
                        break;
                    }
                }
            }
            if (!foundBarbarian) {
                res.NeedsAdjacentBarbarian = true;
                canActivate = false;
            }
        }

        if (individualDef->GetActionRequiresUnitMilitaryFormation()) {
            const GameCore::MilitaryFormationTypes requiredFormation =
                GameCore::Definition::Utility::NameToMilitaryFormationType(
                    static_cast<int>(individualDef->GetActionRequiresUnitMilitaryFormationHash()));
            const GameCore::Map::ComponentIDFixedVector & plotUnits =
                GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
            bool requiredFormationFound = false;
            for (const GameCore::Player::ComponentID unitID : plotUnits) {
                const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
                if (!plotUnit || requiredFormation != plotUnit->GetMilitaryFormation() || !plotUnit->IsCombat()
                    || plotUnit->GetOwner() != ePlayer) continue;
                if (plotUnit->GetDefinition()) {
                    const GameCore::Definition::Unit_XP2 * unitXP2Def =
                        GameCore::Definitions::GetUnit_XP2Definitions().Find(plotUnit->GetDefinition()->GetUnitTypeHash());
                    if (unitXP2Def && !unitXP2Def->IsCanFormMilitaryFormation()) continue;
                }
                if (plotUnit->GetDefinition() && plotUnit->GetDefinition()->IsUseMaxMeleeTrainedStrength()) continue;
                requiredFormationFound = true;
                break;
            }
            if (!requiredFormationFound) {
                res.NeedsMilitaryUnit = true;
                res.NeededMilitaryFormationType = requiredFormation;
                canActivate = false;
            }
        }

        // XP2 captures canActivate by reference in all four nearby-unit callbacks.
        bool tagUnitAFoundWithinRange = false;
        bool tagUnitBFoundWithinRange = false;
        if (individualDef->GetActionRequiresNearbyUnitWithTagA()) {
            const char * tagA = individualDef->GetActionRequiresNearbyUnitWithTagA();
            if (tagA) {
                // Linux XP2 RVA 0x2c1b490
                const auto inspectTagA = [&tagA, &ePlayer, &tagUnitAFoundWithinRange, &canActivate](
                                             const GameCore::Map::Plot::Instance * nearbyPlot) {
                    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                    const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                    for (const GameCore::Player::ComponentID unit : plotUnits) {
                        const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                        if (!plotUnit || plotUnit->GetOwner() != ePlayer) continue;
                        const GameCore::Definition::Unit * const pkUnitDefinition =
                            GameCore::Definitions::GetUnitDefinitions().At(
                                static_cast<unsigned int>(plotUnit->GetType()));
                        if (!pkUnitDefinition) continue;
                        const unsigned int unitType = pkUnitDefinition->GetTypeHash();
                        const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
                        if (tags->HasTag(unitType, tagA)) {
                            tagUnitAFoundWithinRange = true;
                            break;
                        }
                    }
                };
                GameCore::Context::Globals::GetMap()->IterateNeighbors(loc, 2, inspectTagA);
            }
        }
        if (individualDef->GetActionRequiresNearbyUnitWithTagB()) {
            const char * tagB = individualDef->GetActionRequiresNearbyUnitWithTagB();
            if (tagB) {
                // Linux XP2 RVA 0x2c1b670
                const auto inspectTagB = [&tagB, &ePlayer, &tagUnitBFoundWithinRange, &canActivate](
                                             const GameCore::Map::Plot::Instance * nearbyPlot) {
                    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                    const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                    for (const GameCore::Player::ComponentID unit : plotUnits) {
                        const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                        if (!plotUnit || plotUnit->GetOwner() != ePlayer) continue;
                        const GameCore::Definition::Unit * const pkUnitDefinition =
                            GameCore::Definitions::GetUnitDefinitions().At(
                                static_cast<unsigned int>(plotUnit->GetType()));
                        if (!pkUnitDefinition) continue;
                        const unsigned int unitType = pkUnitDefinition->GetTypeHash();
                        const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
                        if (tags->HasTag(unitType, tagB)) {
                            tagUnitBFoundWithinRange = true;
                            break;
                        }
                    }
                };
                GameCore::Context::Globals::GetMap()->IterateNeighbors(loc, 2, inspectTagB);
            }
        }
        if ((individualDef->GetActionRequiresNearbyUnitWithTagA()
             || individualDef->GetActionRequiresNearbyUnitWithTagB())
            && !tagUnitAFoundWithinRange && !tagUnitBFoundWithinRange) {
            res.NeedsNearbyValidUnit = true;
            canActivate = false;
        }

        if (individualDef->GetActionRequiresLandMilitaryUnitWithinXTiles().IsValid()) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            const int requiredRange = individualDef->GetActionRequiresLandMilitaryUnitWithinXTiles().Get();
            if (requiredRange >= 0) {
                const unsigned int range = static_cast<unsigned int>(requiredRange < 8 ? requiredRange : 8);
                bool militaryUnitFoundWithinRange = false;
                // Linux XP2 RVA 0x2c1b850
                const auto inspectLandUnit = [&ePlayer, &militaryUnitFoundWithinRange, &canActivate](
                                                const GameCore::Map::Plot::Instance * nearbyPlot) {
                    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                    const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                    for (const GameCore::Player::ComponentID unit : plotUnits) {
                        const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                        if (plotUnit && plotUnit->GetDomain() == GameCore::DomainTypes(2) && plotUnit->IsCombat()
                            && plotUnit->GetOwner() == ePlayer) {
                            militaryUnitFoundWithinRange = true;
                            break;
                        }
                    }
                };
                pkMap->IterateNeighbors(loc, range, inspectLandUnit);
                if (!militaryUnitFoundWithinRange) {
                    res.NeedsNearbyValidUnit = true;
                    canActivate = false;
                }
            }
        }

        if (individualDef->GetActionRequiresEnemyMilitaryUnitWithinXTiles().IsValid()) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::Player::Instance & rangePlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
            const int requiredRange = individualDef->GetActionRequiresEnemyMilitaryUnitWithinXTiles().Get();
            if (requiredRange >= 0) {
                const unsigned int range = static_cast<unsigned int>(requiredRange < 8 ? requiredRange : 8);
                bool enemyUnitFoundWithinRange = false;
                // Linux XP2 RVA 0x2c1ba00
                const auto inspectEnemy = [&rangePlayer, &enemyUnitFoundWithinRange, &canActivate](
                                              const GameCore::Map::Plot::Instance * nearbyPlot) {
                    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                    const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                    for (const GameCore::Player::ComponentID unit : plotUnits) {
                        const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                        if (plotUnit && plotUnit->GetOwner() != rangePlayer.GetID()
                            && rangePlayer.GetDiplomacy().IsAtWarWith(plotUnit->GetOwner())) {
                            enemyUnitFoundWithinRange = true;
                            break;
                        }
                    }
                };
                pkMap->IterateNeighbors(loc, range, inspectEnemy);
                if (!enemyUnitFoundWithinRange) {
                    res.NeedsNearbyValidUnit = true;
                    canActivate = false;
                }
            }
        }

        if (individualDef->IsActionRequiresAdjacentMountain()) {
            bool foundMountain = false;
            for (unsigned int i = 0; i < 6; ++i) {
                const GameCore::Map::Plot::Instance * adjacentPlot =
                    GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
                if (adjacentPlot && adjacentPlot->IsMountain()) {
                    foundMountain = true;
                    break;
                }
            }
            if (!foundMountain) {
                res.NeedsAdjacentMountain = true;
                canActivate = false;
            }
        }
        if (individualDef->IsActionRequiresOnOrAdjacentNaturalWonder()) {
            bool foundNaturalWonder = plot->IsNaturalWonder();
            for (unsigned int i = 0; i < 6; ++i) {
                const GameCore::Map::Plot::Instance * adjacentPlot =
                    GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
                if (adjacentPlot && adjacentPlot->IsNaturalWonder()) {
                    foundNaturalWonder = true;
                    break;
                }
            }
            if (!foundNaturalWonder) {
                res.NeedsOnOrAdjacentNaturalWonder = true;
                canActivate = false;
            }
        }

        if (individualDef->GetActionRequiresOnOrAdjacentFeatureType()) {
            bool foundFeature = false;
            const auto * requiredFeature = individualDef->GetActionRequiresOnOrAdjacentFeatureTypeReference();
            GameCore::FeatureTypes featureType = GameCore::FeatureTypes(-1);
            if (requiredFeature) {
                featureType = static_cast<GameCore::FeatureTypes>(requiredFeature->GetCollectionIndex());
            }
            if (featureType != GameCore::FeatureTypes(-1)) {
                foundFeature = plot->GetFeatureType() == featureType;
                if (!foundFeature) {
                    for (unsigned int i = 0; i < 6; ++i) {
                        const auto * adjacentPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
                            loc, GameCore::DirectionTypes(i));
                        if (adjacentPlot && adjacentPlot->GetFeatureType() == featureType) {
                            foundFeature = true;
                            break;
                        }
                    }
                }
            }
            if (!foundFeature) {
                res.NeedsOnOrAdjacentFeatureType = featureType;
                canActivate = false;
            }
        }

        if (individualDef->GetActionRequiresCityGreatWorkObjectType()) {
            const auto * requiredObject = individualDef->GetActionRequiresCityGreatWorkObjectTypeReference();
            GameCore::GreatWorkObjectTypes requiredObjectType = GameCore::GreatWorkObjectTypes(-1);
            if (requiredObject) {
                requiredObjectType = static_cast<GameCore::GreatWorkObjectTypes>(requiredObject->GetCollectionIndex());
            }
            if (requiredObjectType != GameCore::GreatWorkObjectTypes(-1)) {
                const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
                if (city && city->GetBuildings().GetNumGreatWorks(requiredObjectType) <= 0) {
                    res.NeedsCityGreatWorkObjectType = requiredObjectType;
                    canActivate = false;
                }
            } else {
                res.NeedsCityGreatWorkObjectType = GameCore::GreatWorkObjectTypes(-1);
                canActivate = false;
            }
        }

        if (individualDef->IsActionRequiresPlayerRelicSlot()) {
            GameCore::BuildingTypes buildingType;
            int slotIndex;
            if (!player.GetReligion().GetNearestRelicSlot(GameCore::PlotCoord(), buildingType, slotIndex)) {
                res.NeedsPlayerRelicSlot = true;
                canActivate = false;
            }
        }

        if (individualDef->GetActionRequiresMissingBuildingType()) {
            if (individualDef->GetActionRequiresMissingBuildingTypeReference()) {
                const GameCore::BuildingTypes buildingType = static_cast<GameCore::BuildingTypes>(
                    individualDef->GetActionRequiresMissingBuildingTypeReference()->GetCollectionIndex());
                if (buildingType != GameCore::BuildingTypes(-1)) {
                    const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
                    const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
                    if (city && city->GetBuildings().HasBuilding(buildingType)) {
                        res.NeededMissingBuilding = buildingType;
                        canActivate = false;
                    }
                }
            }
        }

        if (individualDef->GetGreatWorkCollection().GetCount() > 0
            && !GameCore::Game::Culture::Get().CanAddGreatWorkToTile(
                ePlayer, static_cast<GameCore::GreatPersonIndividualTypes>(individualDef->GetCollectionIndex()), loc)) {
            res.NeedsGreatWorkBuilding = true;
            canActivate = false;
        }
    } else {
        return false;
    }

    res.MeetsRequirements = canActivate;
    return canActivate;
}

} // namespace GameCore::Unit
