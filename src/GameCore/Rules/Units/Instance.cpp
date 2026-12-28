#include "FixedPointT.inl"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitMeleeStrength.inl"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/Religion.hpp"

#include <algorithm>
#include <functional>

#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GarrisonParameters.inl"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Units/Instance.cpp.h"

// Linux XP2 RVA 0x2bf4040
void GameCore::Rules::Units::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3fb0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xe11b4906) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bf3fd0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe11b4906; }

// Linux XP2 RVA 0x2bf56e0
uint Instance::GetID() const { return 0xe11b4906; }

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3fe0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Units

// Linux XP2 RVA 0x2bf4020
void GameCore::Rules::Units::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Units {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf3f20
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Units.cpp",
            53, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf3fa0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf4010
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf4030
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf4050
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Units


namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf4100
static GameCore::UnitTypes GetNextUpgrade(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    const auto& kUpgrades = pkUnit->GetUpgradeUnitCollection();
    const auto kEnd = kUpgrades.end();
    auto kUpgrade = kUpgrades.begin();
    GameCore::UnitTypes eUpgrade = static_cast<GameCore::UnitTypes>(-1);
    for (; kUpgrade != kEnd; ++kUpgrade) {
        const auto* pkUpgradeUnit = (*kUpgrade)->GetUpgradeUnitReference();
        if (!pkUpgradeUnit) continue;
        const GameCore::UnitTypes eUpgradeUnit =
            static_cast<GameCore::UnitTypes>(pkUpgradeUnit->GetCollectionIndex());
        eUpgrade = pkPlayer->GetUnits().GetBuildUnit(eUpgradeUnit);
        if (eUpgrade == static_cast<GameCore::UnitTypes>(-1)) eUpgrade = eUpgradeUnit;
        break;
    }
    return eUpgrade;
}

// Linux XP2 RVA 0x2bf52e0
static GameCore::UnitTypes GetNextUpgrade(
    GameCore::UnitTypes eUnit, const GameCore::Player::Instance* pkPlayer) {
    if (eUnit == static_cast<GameCore::UnitTypes>(-1))
        return static_cast<GameCore::UnitTypes>(-1);
    const GameCore::Definition::Unit* pkUnit =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    return GetNextUpgrade(pkUnit, pkPlayer);
}

// Linux XP2 RVA 0x2bf4200
static bool CheckForUnitUpgradeCycle(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    GameCore::UnitTypes eSlow = GetNextUpgrade(pkUnit, pkPlayer);
    GameCore::UnitTypes eFast = GetNextUpgrade(eSlow, pkPlayer);
    while (eSlow != static_cast<GameCore::UnitTypes>(-1) &&
           eFast != static_cast<GameCore::UnitTypes>(-1)) {
        if (eFast == eSlow) return true;
        eSlow = GetNextUpgrade(eSlow, pkPlayer);
        eFast = GetNextUpgrade(GetNextUpgrade(eFast, pkPlayer), pkPlayer);
    }
    return false;
}

// Linux XP2 RVA 0x2bf4080
GameCore::UnitTypes Instance::GetAvailableUpgrade(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    GameCore::UnitTypes eUpgradeUnit = GetNextUpgrade(pkUnit, pkPlayer);
    if (eUpgradeUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const GameCore::Definition::UnitReference& pUpgradeUnit =
            GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
        if (HasPrerequisites(pUpgradeUnit, pkPlayer)) {
            if (!CheckForUnitUpgradeCycle(pUpgradeUnit, pkPlayer)) {
                const GameCore::UnitTypes eNextUpgrade =
                    GetAvailableUpgrade(pUpgradeUnit, pkPlayer);
                if (eNextUpgrade != static_cast<GameCore::UnitTypes>(-1))
                    eUpgradeUnit = eNextUpgrade;
            }
            return eUpgradeUnit;
        }
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf4190
bool Instance::HasPrerequisites(const GameCore::Definition::UnitReference& pkUnit,
                                const GameCore::Player::Instance* pkPlayer) {
    const auto* pkTechnology = pkUnit->GetPrereqTechReference();
    if (pkTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkTechnology->GetCollectionIndex());
        if (!pkPlayer->GetTechs().HasTech(eTechnology)) return false;
    }

    const auto* pkCivic = pkUnit->GetPrereqCivicReference();
    if (pkCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkCivic->GetCollectionIndex());
        if (!pkPlayer->GetCulture().HasCivic(eCivic)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2bf4260
int Instance::GetUpgradeCost(GameCore::UnitTypes eCurrentUnit, GameCore::UnitTypes eUpgradeUnit,
                             const GameCore::Player::Instance* pkPlayer, int iDiscount,
                             GameCore::MilitaryFormationTypes eMilitaryFormation,
                             const GameCore::Unit::Instance* pkReferenceUnit) {
    if (pkPlayer->IsBarbarian()) return 0;
    if (eUpgradeUnit == static_cast<GameCore::UnitTypes>(-1)) return 0;

    GameCore::FixedPoint xUpgradeCost(
        GameCore::Context::Globals::GetParameters()->UPGRADE_BASE_COST());
    xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(xUpgradeCost);

    int iProductionCostCurrentUnit = pkPlayer->GetUnits().GetCost(eCurrentUnit);
    int iProductionCostUpgradeUnit = pkPlayer->GetUnits().GetCost(eUpgradeUnit);
    int iNetProduction = (iProductionCostUpgradeUnit - iProductionCostCurrentUnit) *
        GameCore::Context::Globals::GetParameters()->UPGRADE_NET_PRODUCTION_PERCENT_COST();
    if (iNetProduction >= -99)
        iNetProduction /= 100;
    else
        iNetProduction = 0;
    const int iGoldEquivalent = iNetProduction *
        GameCore::Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
    xUpgradeCost += GameCore::FixedPoint(iGoldEquivalent);
    xUpgradeCost -= GameCore::FixedPoint(iDiscount);

    if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
        xUpgradeCost *= GameCore::FixedPoint(2);
    } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
        xUpgradeCost *= GameCore::FixedPoint(3);
    }

    int iUnitUpgradeDiscountPercent =
        pkPlayer->GetTreasury().GetUnitUpgradeDiscountPercent();
    xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(
        static_cast<float>(iUnitUpgradeDiscountPercent) / 100.0f);

    int iMin = GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST();
    if (xUpgradeCost < GameCore::FixedPoint(iMin))
        xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);

    if (pkReferenceUnit && pkReferenceUnit->IsLevied()) {
        int iLeviedUnitUpgradeDiscountPercent =
            pkPlayer->GetTreasury().GetLeviedUnitUpgradeDiscountPercent();
        xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(
            static_cast<float>(iLeviedUnitUpgradeDiscountPercent) / 100.0f);

        int iMin =
            GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST_LEVY();
        if (xUpgradeCost < GameCore::FixedPoint(iMin))
            xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);
    }

    int iDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    int iCostAsInt = xUpgradeCost.AsInt();
    return iCostAsInt - iCostAsInt % iDivisor;
}

// Linux XP2 RVA 0x2bf4560
bool Instance::IsUnitObsolete(GameCore::UnitTypes eUnit,
                              const GameCore::Player::Instance& kPlayer) {
    const auto* pkUnit = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));

    const auto* pkMandatoryTechnology = pkUnit->GetMandatoryObsoleteTechReference();
    if (pkMandatoryTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkMandatoryTechnology->GetCollectionIndex());
        if (kPlayer.GetTechs().HasTech(eTechnology)) return true;
    }

    const auto* pkMandatoryCivic = pkUnit->GetMandatoryObsoleteCivicReference();
    if (pkMandatoryCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkMandatoryCivic->GetCollectionIndex());
        if (kPlayer.GetCulture().HasCivic(eCivic)) return true;
    }

    const auto* pkObsoleteTechnology = pkUnit->GetObsoleteTechReference();
    if (pkObsoleteTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkObsoleteTechnology->GetCollectionIndex());
        if (kPlayer.GetTechs().HasTech(eTechnology)) return true;
    }

    const auto* pkObsoleteCivic = pkUnit->GetObsoleteCivicReference();
    if (pkObsoleteCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkObsoleteCivic->GetCollectionIndex());
        if (kPlayer.GetCulture().HasCivic(eCivic)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bf4650
GameCore::UnitTypes Instance::HasAvailableReplacementForUnit(
    GameCore::UnitTypes eUnit, const GameCore::Player::Instance& kPlayer) {
    const auto* pkUnit = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const auto& kReplacements = pkUnit->GetReplacedByCollection();
    if (kReplacements.GetCount() != 0) {
        auto kReplacement = kReplacements.begin();
        const auto kEnd = kReplacements.end();
        for (; kReplacement != kEnd; ++kReplacement) {
            const auto* pkReplacement = *kReplacement;
            if (!pkReplacement) continue;
            const auto* pkReplacementUnit = pkReplacement->GetReplacementUnitReference();
            const GameCore::UnitTypes eReplacement =
                static_cast<GameCore::UnitTypes>(pkReplacementUnit->GetCollectionIndex());
            const auto* pkReplacementDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eReplacement));
            const bool bCanEverTrain = kPlayer.GetUnits().CanEverTrain(eReplacement);
            if (!pkReplacementDefinition || !bCanEverTrain) continue;

            const auto* pkTechnology = pkReplacementDefinition->GetPrereqTechReference();
            if (pkTechnology) {
                const GameCore::TechTypes eTechnology =
                    static_cast<GameCore::TechTypes>(pkTechnology->GetCollectionIndex());
                if (!kPlayer.GetTechs().HasTech(eTechnology))
                    return static_cast<GameCore::UnitTypes>(-1);
            }
            const auto* pkCivic = pkReplacementDefinition->GetPrereqCivicReference();
            if (pkCivic) {
                const GameCore::CivicTypes eCivic =
                    static_cast<GameCore::CivicTypes>(pkCivic->GetCollectionIndex());
                if (!kPlayer.GetCulture().HasCivic(eCivic))
                    return static_cast<GameCore::UnitTypes>(-1);
            }
            return static_cast<GameCore::UnitTypes>(
                pkReplacementDefinition->GetCollectionIndex());
        }
        return static_cast<GameCore::UnitTypes>(-1);
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf4770
bool Instance::CanFormMilitaryFormation(
    GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain,
    GameCore::MilitaryFormationTypes eMilitaryFormation,
    const GameCore::Unit::Instance* pkUnit) {
    if (eDomain != GameCore::DomainTypes::DOMAIN_LAND && eDomain != GameCore::DomainTypes::DOMAIN_SEA) {
        return false;
    } else {
        const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        const bool bLand = eDomain == GameCore::DomainTypes::DOMAIN_LAND;
        auto eUnlockCivic = static_cast<GameCore::CivicTypes>(-1);
        auto eUnlockTech = static_cast<GameCore::TechTypes>(-1);
        if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            eUnlockCivic = kPlayer.GetUnits().GetCorpsArmyUnlockCivic(bLand, true);
            eUnlockTech = kPlayer.GetUnits().GetCorpsArmyUnlockTech(bLand, true);
        } else if (eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            eUnlockCivic = kPlayer.GetUnits().GetCorpsArmyUnlockCivic(bLand, false);
            eUnlockTech = kPlayer.GetUnits().GetCorpsArmyUnlockTech(bLand, false);
        }
        if (eUnlockCivic != static_cast<GameCore::CivicTypes>(-1) && !kPlayer.GetCulture().HasCivic(eUnlockCivic))
            return false;
        if (eUnlockTech != static_cast<GameCore::TechTypes>(-1) && !kPlayer.GetTechs().HasTech(eUnlockTech))
            return false;

        if (pkUnit != nullptr) {
            if (!pkUnit->IsCombat()) return false;
            if (pkUnit->GetAirSlots() > 0) return false;
            if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;

            const auto pkUnitDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
            if (pkUnitDefinition != nullptr) {
                const auto pkXP2Definition = GameCore::Definitions::GetUnit_XP2Definitions().Find(
                    pkUnitDefinition->GetTypeHash());
                if (pkXP2Definition != nullptr) {
                    if (!pkXP2Definition->IsCanFormMilitaryFormation()) return false;
                }
            }

            if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
                if (pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION ||
                    pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    return false;
            } else if (eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
                if (pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    return false;
            }

            const auto* pkDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
                static_cast<uint>(pkUnit->GetType()));
            if (pkDefinition && pkDefinition->IsUseMaxMeleeTrainedStrength()) return false;
            if (!pkUnit->CanMove()) return false;
            if (pkUnit->IsLevied()) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2bf4940
void Instance::ViewUnit(GameCore::PlayerTypes eViewer,
                        const GameCore::Unit::Instance* pkUnit) {
    GameCore::Player::Manager& kPlayers = GameCore::Player::Manager::GetInstance();
    if (!kPlayers.IsValid(eViewer)) return;

    GameCore::Player::Instance& kPlayer = kPlayers.GetPlayer(eViewer);
    const GameCore::UnitTypes eUnit = pkUnit->GetType();
    if (kPlayer.HasEncountered(eUnit)) return;
    kPlayer.SetHasEncountered(eUnit, true);
    GameCore::Game::GetInstance().GetSignals().OnEncounterUnit.Dispatch(eViewer, eUnit);
}

// Linux XP2 RVA 0x2bf49d0
void Instance::ViewUnit(GameCore::PlayerTypes eViewer,
                        const GameCore::Unit::Instance* pkUnit,
                        int iRevealedFromPlotIndex, bool bFirstRevealOfPlotForViewer) {
    ViewUnit(eViewer, pkUnit);

    GameCore::Player::Instance& kViewer = GameCore::Context::Globals::GetPlayer(eViewer);
    if (pkUnit->GetOwner() == eViewer || !kViewer.IsBarbarian()) return;

    const GameCore::Barbarian::ClansManager& kClans =
        GameCore::Barbarian::Manager::Get().GetClansManager();
    if (!kClans.IsActive()) return;

    const auto* pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iRevealedFromPlotIndex);
    if (!pkPlot) return;
    GameCore::Barbarian::Manager::Edit().EditClansManager().OnViewForeignUnit(pkUnit, pkPlot);
}

// Linux XP2 RVA 0x2bf4a70
void Instance::UnitMoved(const GameCore::Unit::Instance* pkUnit,
                         const GameCore::PlotCoord kPrevLocation) {
    const GameCore::PlotCoord kLocation = pkUnit->GetLocation();
    if (!kLocation.IsValid()) return;

    const auto& kAlive = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* pkPlayer : kAlive) {
        if (pkPlayer->GetID() == pkUnit->GetOwner()) continue;
        if (GameCore::Context::Globals::GetPlayerVisibility(pkPlayer->GetID()).IsVisible(kLocation))
            ViewUnit(pkPlayer->GetID(), pkUnit);

        if (!pkPlayer->IsBarbarian()) continue;
        const GameCore::Barbarian::Manager& kBarbarians = GameCore::Barbarian::Manager::Get();
        if (!kBarbarians.GetClansManager().IsActive()) continue;

        const GameCore::Map::Instance& kMap = *GameCore::Context::Globals::GetMap();
        kMap.IterateNeighbors(pkUnit->GetLocation(), 1,
            [&kBarbarians, &pkUnit](const GameCore::Map::Plot::Instance* pkPlot) {
                if (kBarbarians.IsPlotBarbarianCamp(pkPlot))
                    GameCore::Barbarian::Manager::Edit().EditClansManager().OnForeignUnitMovedNearCamp(
                        pkUnit, pkPlot);
            });
    }
}

// Linux XP2 RVA 0x2bf4c10
void Instance::HealUnit(GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit) return;

    const GameCore::Player::Instance& kUnitOwner =
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::Rules::Movement::Instance& kMovement = GameCore::Rules::Movement::Get();
    GameCore::TerritoryTypes eTerritory = kMovement.GetDiplomaticTerritory(
        pkUnit->GetOwner(), pkUnit->GetPlot());

    if (!pkUnit->IsEligibleToHeal()) return;
    if (pkUnit->IsDelayedDeath()) return;
    if (!pkUnit->GetPlot()) return;

    bool bCanHeal = true;
    GameCore::Definition::UnitReference pUnitInfo = pkUnit->GetDefinition();
    static_cast<void>(pUnitInfo);
    const auto* pkResource =
        pkUnit->GetDefinition()->GetStrategicResourceReference();
    if (pkResource) {
        GameCore::ResourceTypes strategicType =
            static_cast<GameCore::ResourceTypes>(pkResource->GetCollectionIndex());
        const GameCore::Player::Resources& kPlayerResources = kUnitOwner.GetResources();
        if (!GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(kUnitOwner, strategicType)) {
            bCanHeal = kPlayerResources.GetResourceAmount(
                strategicType, static_cast<GameCore::ResourceOwnershipTypes>(0), true) > 0;
        }
    }

    if (eTerritory == static_cast<GameCore::TerritoryTypes>(3) &&
        kUnitOwner.GetUnits().IsNoForeignHeal())
        bCanHeal = false;
    else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2) &&
        kUnitOwner.GetUnits().IsNoNeutralHeal())
        bCanHeal = false;
    if (!bCanHeal) return;

    int iHealRate = 0;
    if (pkUnit->GetDomain() == static_cast<GameCore::DomainTypes>(0)) {
        if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_FRIENDLY() +
                pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
        } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_ENEMY() +
                pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
        } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_NEUTRAL() +
                pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
        }
    } else {
        const auto* pPlot = pkUnit->GetPlot();
        if (!pPlot) return;

        if (pkUnit->GetReligion().GetReligiousStrength() > 0) {
            int iDistrictHealRate = kUnitOwner.GetDistricts().GetReligionHealRate(pPlot);
            int iImprovementHealRate = 0;
            if (pPlot->GetOwner() == pkUnit->GetOwner() &&
                pPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
                !pPlot->IsImprovementPillaged()) {
                const auto* const pImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<uint>(pPlot->GetImprovementType()));
                if (pImprovementInfo && pImprovementInfo->GetReligiousUnitHealRate() > 0)
                    iImprovementHealRate = pImprovementInfo->GetReligiousUnitHealRate();
            }
            iHealRate = iDistrictHealRate > iImprovementHealRate ? iDistrictHealRate : iImprovementHealRate;

            if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraFriendlyHealReligion();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraEnemyHealReligion();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraNeutralHealReligion();
            }

            if (pPlot->GetOwner() == pkUnit->GetOwner()) {
                const auto* pkCity = GameCore::Context::Globals::GetMap()->GetCityPlots()
                                         .GetPurchasedByCity(pPlot->GetLocation());
                if (pkCity) iHealRate += pkCity->GetReligion().GetExtraReligiousHeal();
            }
        } else {
            if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
                const auto* plot = pkUnit->GetPlot();
                iHealRate = plot->IsCity()
                    ? GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON()
                    : GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_FRIENDLY();
                iHealRate += pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
                if (!pkUnit->IsEmbarked()) {
                    iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_ENEMY() +
                        pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
                }
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
                if (!pkUnit->IsEmbarked()) {
                    iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_NEUTRAL() +
                        pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
                }
            }

            if (pPlot->GetOwner() == pkUnit->GetOwner()) {
                const auto* pkCity = GameCore::Context::Globals::GetMap()->GetCityPlots()
                                         .GetPurchasedByCity(pPlot->GetLocation());
                if (pkCity) {
                    const auto& kGovernorManager = GameCore::Player::Governors::Get(
                        GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()));
                    const auto* pkGovernor = kGovernorManager.GetAssignedGovernor(pkCity);
                    if (pkGovernor && pkGovernor->IsEstablished())
                        iHealRate += pkGovernor->GetExtraHeal();
                }
            }
        }
    }

    if (iHealRate <= 0) return;
    int preHealDamage = pkUnit->GetDamage();
    pkUnit->ChangeDamage(-iHealRate);
    int postHealDamage = pkUnit->GetDamage();
    int damageHealed = preHealDamage - postHealDamage;
    GameCore::Context::Globals::GetGame()->GetSignals().UnitHealed.Dispatch(
        pkUnit, iHealRate, damageHealed);
}

// Linux XP2 RVA 0x2bf50f0
GameCore::UnitTypes Instance::GetUpgradeUnitTypeForGoodyHut(
    const GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit || pkUnit->GetCombat(false) <= 0 || pkUnit->IsBarbarian())
        return static_cast<GameCore::UnitTypes>(-1);

    const auto* pkUnitDefinition = pkUnit->GetDefinition();
    if (pkUnitDefinition) {
        for (const GameCore::Definition::UnitUpgrade* it :
             pkUnitDefinition->GetUpgradeUnitCollection()) {
            const GameCore::Definition::UnitReference& pkUpgradeUnit =
                it->GetUpgradeUnitReference();
            GameCore::UnitTypes eUpgradeUnit =
                static_cast<GameCore::UnitTypes>(pkUpgradeUnit->GetCollectionIndex());

            const GameCore::Player::Instance* pkPlayer =
                &GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const auto* pkCurrentPlayerEra = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<uint>(pkPlayer->GetEra()));
            const auto* pkUpgradeDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
            const auto& kEras = GameCore::Definitions::GetEraDefinitions();
            int iUpgradeUnitEra = 0;

            if (const auto* pkTechnologyReference =
                    pkUpgradeDefinition->GetPrereqTechReference()) {
                const auto& pkRequiredTech = *pkTechnologyReference;
                const GameCore::TechTypes eTech =
                    static_cast<GameCore::TechTypes>(pkRequiredTech.GetCollectionIndex());
                const auto* prereqTech = GameCore::Definitions::GetTechnologyDefinitions().At(
                    static_cast<uint>(eTech));
                const uint eraHash = GameCore::Utilities::MakeHash(prereqTech->GetEraType());
                const auto* pkEra = kEras.Find(eraHash);
                const int iChronologyIndex = pkEra->GetChronologyIndex();
                iUpgradeUnitEra = iChronologyIndex;
            }
            if (const auto* pkCivicReference =
                    pkUpgradeDefinition->GetPrereqCivicReference()) {
                const auto& pkRequiredCivic = *pkCivicReference;
                const GameCore::CivicTypes eCivic =
                    static_cast<GameCore::CivicTypes>(pkRequiredCivic.GetCollectionIndex());
                const auto* prereqCivic = GameCore::Definitions::GetCivicDefinitions().At(
                    static_cast<uint>(eCivic));
                const uint eraHash = GameCore::Utilities::MakeHash(prereqCivic->GetEraType());
                const auto* pkEra = kEras.Find(eraHash);
                const int iChronologyIndex = pkEra->GetChronologyIndex();
                iUpgradeUnitEra = iChronologyIndex;
            }

            if (eUpgradeUnit != static_cast<GameCore::UnitTypes>(-1)) {
                iUpgradeUnitEra -= pkCurrentPlayerEra->GetChronologyIndex();
                if (iUpgradeUnitEra < 2) return eUpgradeUnit;
            }
        }
        return static_cast<GameCore::UnitTypes>(-1);
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf52d0
bool Instance::CanUpgradeUnitWithGoodyHut(const GameCore::Unit::Instance* pkUnit) {
    return GetUpgradeUnitTypeForGoodyHut(pkUnit) != static_cast<GameCore::UnitTypes>(-1);
}

} // namespace GameCore::Rules::Units
