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
#include "GameCore/Definition/Unit.hpp"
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
#include "GameCore/Unit/Movement/PlotEntry.hpp"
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

// Linux XP2 RVA 0x2429d50
GameCore::GreatPersonClassTypes GreatPerson::GetClass() const { return m_eClass; }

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
            if (playerEra != GameCore::EraTypes(-1)) return greatPersonEra;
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
    bool canActivate = true;
    if (!loc.IsValid()) return canActivate;

    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(loc);
    if (!plot || plot->IsImpassable()) {
        res.FullFailure = true;
        return false;
    }

    const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(ePlayer);
    if (isFoundReligion) {
        if (!player.GetReligion().HasCreatedPantheon()) {
            res.NeedsPantheon = true;
            canActivate = false;
        }
        if (player.GetReligion().HasCreatedReligion()) canActivate = false;
        if (!GameCore::Unit::Operations::FoundReligion::GetEligibleHolyCity(ePlayer, plot)) {
            const GameCore::Definition::District * holySite = GameCore::Definitions::GetDistrictDefinitions().Find(
                GameCore::Utilities::MakeHash("DISTRICT_HOLY_SITE"));
            res.NeededDistrict = player.GetDistricts().GetBuildDistrict(
                static_cast<GameCore::DistrictTypes>(holySite->GetCollectionIndex()));
            canActivate = false;
        }
        res.MeetsRequirements = canActivate;
        return canActivate;
    }
    if (!individualDef) {
        res.FullFailure = true;
        return false;
    }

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
        && (!plot->IsOwned() || (plot->GetOwner() != player.GetID()
                                 && player.GetDiplomacy().IsAtWarWith(plot->GetOwner())))) {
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
        bool foundAdjacentOwned = false;
        // Linux XP2 RVA 0x2c1b3a0
        const auto inspectOwned = [ePlayer, &foundAdjacentOwned](
                                      const GameCore::Map::Plot::Instance * adjacentPlot) {
            if (adjacentPlot && adjacentPlot->GetOwner() == ePlayer) foundAdjacentOwned = true;
        };
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        if (pkMap) pkMap->IterateRing(plot, 1, inspectOwned);
        if (!foundAdjacentOwned) {
            res.NeedsAdjacentOwnedTile = true;
            canActivate = false;
        }
    }

    const GameCore::DistrictTypes plotDistrict = plot->GetCityAttributes().GetDistrictType();

    if (individualDef->IsActionRequiresIncompleteWonder()) {
        const GameCore::Definition::District * wonderDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
            GameCore::Utilities::MakeHash("DISTRICT_WONDER"));
        if (wonderDistrict) {
            res.NeedsIncompleteWonder = true;
            const GameCore::DistrictTypes requiredDistrict = player.GetDistricts().GetBuildDistrict(
                static_cast<GameCore::DistrictTypes>(wonderDistrict->GetCollectionIndex()));
            if (plotDistrict == requiredDistrict && !plot->GetCityAttributes().IsWonderComplete()) {
                const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
                if (city && city->GetBuildQueue().GetCurrentProductionBuilding()
                                == plot->GetCityAttributes().GetWonderType()) {
                    res.NeedsIncompleteWonder = false;
                }
            }
            if (res.NeedsIncompleteWonder) canActivate = false;
        }
    }
    if (individualDef->IsActionRequiresIncompleteSpaceRaceProject()) {
        const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
        if (city) {
            const GameCore::ProjectTypes projectType = city->GetBuildQueue().GetCurrentProductionProject();
            const GameCore::Definition::Project * project = projectType == GameCore::ProjectTypes(-1)
                ? nullptr : GameCore::Definitions::GetProjectDefinitions().At(static_cast<unsigned int>(projectType));
            if (!project || !project->IsSpaceRace()) {
                res.NeedsIncompleteSpaceRaceProject = true;
                canActivate = false;
            }
        }
    }

    if (individualDef->IsActionRequiresVisibleLuxury()) {
        res.NeedsVisibleLuxury = true;
        if (plot->IsDistrict() && plot->GetOwner() != ePlayer) {
            canActivate = false;
        } else {
            const GameCore::ResourceTypes resourceType = player.GetResources().GetVisibleResource(plot->GetResourceType());
            const GameCore::Definition::Resource * resource = resourceType == GameCore::ResourceTypes(-1)
                ? nullptr : GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType));
            if (resource && resource->GetResourceClassTypeHash() == 0xa9f06a65u) {
                const GameCore::DomainTypes domain = GameCore::Definition::Utility::NameToDomainType(
                    individualDef->GetGreatPersonClassReference()->GetUnitReference()->GetDomainHash());
                if (domain != GameCore::DomainTypes(0) || plot->IsWater()) res.NeedsVisibleLuxury = false;
            }
            if (res.NeedsVisibleLuxury) canActivate = false;
        }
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

    const GameCore::Optional<int> goldCost = individualDef->GetActionRequiresGoldCost();
    if (goldCost.IsValid()) {
        const GameCore::FixedPoint activationGoldNeeded(goldCost.Get());
        const GameCore::FixedPoint treasuryGold = player.GetTreasury().GetGoldBalance();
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
        bool experienceFound = false;
        for (const GameCore::Player::ComponentID unitID : plotUnits) {
            const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
            if (!plotUnit || plotUnit->GetDomain() != requiredDomain || !plotUnit->IsCombat()
                || plotUnit->GetOwner() != ePlayer) continue;
            militaryUnitFound = true;
            if (!individualDef->IsActionRequiresUnitCanGainExperience()
                || plotUnit->GetExperience().CanEarnExperience(nullptr)) {
                experienceFound = true;
                break;
            }
        }
        if (!militaryUnitFound) {
            res.NeedsMilitaryUnit = true;
            res.NeededDomainType = requiredDomain;
            canActivate = false;
        }
        if (individualDef->IsActionRequiresUnitCanGainExperience() && !experienceFound) {
            res.NeedsUnitCanGainExperience = true;
            canActivate = false;
        }
    }

    if (individualDef->IsActionRequiresNoMilitaryUnit()) {
        const GameCore::DomainTypes greatPersonDomain = GameCore::Definition::Utility::NameToDomainType(
            individualDef->GetGreatPersonClassReference()->GetUnitReference()->GetDomainHash());
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
        for (const GameCore::Player::ComponentID unitID : plotUnits) {
            const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
            if (plotUnit && plotUnit->IsCombat() && plotUnit->GetDomain() == greatPersonDomain) {
                res.NeedsNoMilitaryUnit = true;
                canActivate = false;
                break;
            }
        }
    }

    if (individualDef->IsActionRequiresAdjacentBarbarianUnit()) {
        bool foundBarbarian = false;
        for (int i = 0; i < 6 && !foundBarbarian; ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            if (!adjacentPlot) continue;
            const GameCore::Map::ComponentIDFixedVector & units =
                GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                    adjacentPlot->GetLocation(), static_cast<unsigned int>(0));
            for (const GameCore::Player::ComponentID unitID : units) {
                if (GameCore::Context::Globals::GetPlayer(unitID.GetOwner()).IsBarbarian()) {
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
            if (!plotUnit || plotUnit->GetMilitaryFormation() != requiredFormation || !plotUnit->IsCombat()
                || plotUnit->GetOwner() != ePlayer) continue;
            const GameCore::Definition::Unit * unitDef = plotUnit->GetDefinition();
            const GameCore::Definition::Unit_XP2 * unitXP2Def = unitDef
                ? GameCore::Definitions::GetUnit_XP2Definitions().Find(unitDef->GetUnitTypeHash()) : nullptr;
            if (unitXP2Def && !unitXP2Def->IsCanFormMilitaryFormation()) continue;
            if (unitDef && unitDef->IsUseMaxMeleeTrainedStrength()) continue;
            requiredFormationFound = true;
            break;
        }
        if (!requiredFormationFound) {
            res.NeedsMilitaryUnit = true;
            res.NeededMilitaryFormationType = requiredFormation;
            canActivate = false;
        }
    }

    bool tagUnitAFoundWithinRange = false;
    bool tagUnitBFoundWithinRange = false;
    if (individualDef->GetActionRequiresNearbyUnitWithTagA()) {
        const char * tagA = individualDef->GetActionRequiresNearbyUnitWithTagA();
        if (tagA) {
        // Linux XP2 RVA 0x2c1b490
        const auto inspectTagA = [&tagA, &ePlayer, &tagUnitAFoundWithinRange](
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
        const auto inspectTagB = [&tagB, &ePlayer, &tagUnitBFoundWithinRange](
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
        const GameCore::Optional<int> landRange = individualDef->GetActionRequiresLandMilitaryUnitWithinXTiles();
        const int requiredRange = landRange.Get();
        if (requiredRange >= 0) {
            bool militaryUnitFoundWithinRange = false;
            const unsigned int range = static_cast<unsigned int>(requiredRange < 8 ? requiredRange : 8);
            // Linux XP2 RVA 0x2c1b850
            const auto inspectLandUnit = [&ePlayer, &militaryUnitFoundWithinRange](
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
                res.NeedsMilitaryUnitWithinXTiles = 1;
                canActivate = false;
            }
        }
    }

    if (individualDef->GetActionRequiresEnemyMilitaryUnitWithinXTiles().IsValid()) {
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::Player::Instance & rangePlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        const GameCore::Optional<int> enemyRange = individualDef->GetActionRequiresEnemyMilitaryUnitWithinXTiles();
        const int requiredRange = enemyRange.Get();
        if (requiredRange >= 0) {
            bool enemyUnitFoundWithinRange = false;
            const unsigned int range = static_cast<unsigned int>(requiredRange < 8 ? requiredRange : 8);
            // Linux XP2 RVA 0x2c1ba00
            const auto inspectEnemy = [&rangePlayer, &enemyUnitFoundWithinRange](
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
                res.NeedsMilitaryUnitWithinXTiles = 1;
                canActivate = false;
            }
        }
    }

    if (individualDef->IsActionRequiresAdjacentMountain()) {
        bool foundMountain = false;
        for (int i = 0; i < 6 && !foundMountain; ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            foundMountain = adjacentPlot && adjacentPlot->IsMountain();
        }
        if (!foundMountain) {
            res.NeedsAdjacentMountain = true;
            canActivate = false;
        }
    }
    if (individualDef->IsActionRequiresOnOrAdjacentNaturalWonder()) {
        bool foundNaturalWonder = plot->IsNaturalWonder();
        for (int i = 0; i < 6 && !foundNaturalWonder; ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            foundNaturalWonder = adjacentPlot && adjacentPlot->IsNaturalWonder();
        }
        if (!foundNaturalWonder) {
            res.NeedsOnOrAdjacentNaturalWonder = true;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresOnOrAdjacentFeatureType()) {
        const GameCore::Definition::Feature * requiredFeature =
            individualDef->GetActionRequiresOnOrAdjacentFeatureTypeReference();
        const GameCore::FeatureTypes featureType = requiredFeature
            ? static_cast<GameCore::FeatureTypes>(requiredFeature->GetCollectionIndex())
            : GameCore::FeatureTypes(-1);
        bool foundFeature = featureType != GameCore::FeatureTypes(-1) && plot->GetFeatureType() == featureType;
        for (int i = 0; i < 6 && !foundFeature && featureType != GameCore::FeatureTypes(-1); ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            foundFeature = adjacentPlot && adjacentPlot->GetFeatureType() == featureType;
        }
        if (!foundFeature) {
            res.NeedsOnOrAdjacentFeatureType = featureType;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresCityGreatWorkObjectType()) {
        const GameCore::Definition::GreatWorkObjectType * requiredObject =
            individualDef->GetActionRequiresCityGreatWorkObjectTypeReference();
        if (!requiredObject) {
            res.NeedsCityGreatWorkObjectType = GameCore::GreatWorkObjectTypes(-1);
            canActivate = false;
        } else {
            const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
            if (city && city->GetBuildings().GetNumGreatWorks(
                            static_cast<GameCore::GreatWorkObjectTypes>(requiredObject->GetCollectionIndex())) <= 0) {
                res.NeedsCityGreatWorkObjectType =
                    static_cast<GameCore::GreatWorkObjectTypes>(requiredObject->GetCollectionIndex());
                canActivate = false;
            }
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
        const GameCore::Definition::Building * missingBuilding =
            individualDef->GetActionRequiresMissingBuildingTypeReference();
        if (missingBuilding) {
            const GameCore::BuildingTypes buildingType =
                static_cast<GameCore::BuildingTypes>(missingBuilding->GetCollectionIndex());
            const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
            if (city && city->GetBuildings().HasBuilding(buildingType)) {
                res.NeededMissingBuilding = buildingType;
                canActivate = false;
            }
        }
    }

    if (individualDef->GetGreatWorkCollection().GetCount() > 0
        && !GameCore::Game::Culture::Get().CanAddGreatWorkToTile(
            ePlayer, static_cast<GameCore::GreatPersonIndividualTypes>(individualDef->GetCollectionIndex()), loc)) {
        res.NeedsGreatWorkBuilding = true;
        canActivate = false;
    }

    res.MeetsRequirements = canActivate;
    return canActivate;
}

} // namespace GameCore::Unit
