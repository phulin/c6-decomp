#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include <vector>

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48a20
const Upgrade::Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c48a40
Upgrade::Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c48a60
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2c48ae0
Upgrade::Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\Unit_Upgrade_Manager.cpp)", "XP2/Common/Unit_Upgrade_Manager.cpp"),
        42, 51, 0) Manager();
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c068a8
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x2c48b70
Game::Instance& Manager::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2c48b80
void Manager::Initialize(Game::IInstance* pkParent) {
    if (pkParent) m_pkParent = pkParent;
}

} // namespace GameCore::Unit::Upgrade

// Linux XP2 RVA 0x2c48b90
void GameCore::Unit::Upgrade::Manager::Uninitialize() {
}

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48ba0
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x2c48bd0
UnitTypes Manager::GetUpgradeUnitType(const Instance* pkUnit) const {
    if (pkUnit != nullptr) {
        auto kDefinition = pkUnit->GetDefinition();
        if (kDefinition) {
            const auto* pkPlayer = GameCore::Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
            if (pkPlayer)
                return GameCore::Rules::Units::Get().GetAvailableUpgrade(kDefinition, pkPlayer);
        }
    }
    return UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2c48c40
int Manager::GetUpgradeCost(const Instance* pkUnit) const {
    if (pkUnit) {
        const UnitTypes eUpgrade = GetUpgradeUnitType(pkUnit);
        const auto * pkPlayer = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
        if (pkPlayer) {
            return Rules::Units::Get().GetUpgradeCost(pkUnit->GetType(), eUpgrade, pkPlayer, pkUnit->GetUpgradeDiscount(),
                pkUnit->GetMilitaryFormation(), pkUnit);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2c48ce0
bool Manager::CanUpgrade(const Instance* pkUnit, bool exclusionTest, Commands::ResultsType* pkResults) const {
    if (!pkUnit) return false;
    if (pkUnit->IsBarbarian()) return false;

    const UnitTypes eUpgradeType = GetUpgradeUnitType(pkUnit);
    if (eUpgradeType == UnitTypes::NO_UNIT) return false;

    if (pkResults)
        pkResults->SetVariant(0x3c0dec5bu, static_cast<unsigned int>(eUpgradeType));

    if (exclusionTest) return true;

    bool bCanUpgrade = true;
    const GameCore::PlayerTypes eOwner = pkUnit->GetOwner();
    const GameCore::Player::Instance* pkPlayer = GameCore::Player::Manager::Get().GetValidPlayer(eOwner);
    if (!pkPlayer) return false;

    if (GameCore::FixedPoint(GetUpgradeCost(pkUnit)) > pkPlayer->GetTreasury().GetGoldBalance()) {
        if (pkResults) {
            Localization::String kMessage("LOC_UNITOPERATION_UPGRADE_INSUFFICIENT_FUNDS");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, kMessage);
        }
        bCanUpgrade = false;
    }

    if (!pkUnit->GetPlot()) return false;
    if (GameCore::Rules::Movement::Get().GetDiplomaticTerritory(eOwner, pkUnit->GetPlot()) !=
        static_cast<GameCore::TerritoryTypes>(1)) {
        if (pkResults) {
            Localization::String kMessage("LOC_UNITOPERATION_UPGRADE_MUST_BE_IN_TERRITORY");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, kMessage);
        }
        bCanUpgrade = false;
    }

    const auto& pkUpgradeDefinition =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeType));
    const GameCore::Definition::Resource* pkResource = pkUpgradeDefinition->GetStrategicResourceReference();
    if (pkResource) {
        const auto* pkPlot = pkUnit->GetPlot();
        if (pkPlot) {
            const GameCore::CivilizationLevelTypes ePlayerLevel = pkPlayer->GetLevel();
            const GameCore::Definition::CivilizationLevel* pkCivilizationLevel =
                GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(ePlayerLevel));
            if (!pkCivilizationLevel || !pkCivilizationLevel->IsIgnoresUnitStrategicResourceRequirements()) {
                const GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
                if (kCityID.IsValid()) {
                    const auto* pkCity = GameCore::City::CManager::GetCity(kCityID);
                    if (pkCity) {
                        const GameCore::Definition::Unit_XP2* pkUpgradeXP2Definition =
                            GameCore::Definitions::GetUnit_XP2Definitions().Find(pkUpgradeDefinition->GetTypeHash());
                        if (pkUpgradeXP2Definition) {
                            if (!pkCity->GetBuildQueue().CanIgnoreStrategicResourceRequirements() &&
                                !(pkPlayer->GetIgnoreStrategicResourceLevied() && pkUnit->IsLevied())) {
                                const GameCore::Player::Resources& kResources = pkPlayer->GetResources();
                                const auto eResource = static_cast<GameCore::ResourceTypes>(pkResource->GetCollectionIndex());
                                const int iAvailableResource = kResources.GetResourceAmount(eResource,
                                    static_cast<GameCore::ResourceOwnershipTypes>(0), true);
                                const int iResourceCost = GetUpgradeResourceCost(pkUnit);
                                if (iAvailableResource < iResourceCost) {
                                    if (pkResults) {
                                        Localization::String kMessage;
                                        if (iAvailableResource > 0) {
                                            kMessage = Localization::Lookup(
                                                "LOC_UNIT_UPGRADE_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                                            kMessage << iResourceCost - iAvailableResource;
                                        } else {
                                            kMessage = Localization::Lookup(
                                                "LOC_UNIT_UPGRADE_REQUIRES_RESOURCE_AMOUNT");
                                            kMessage << iResourceCost;
                                        }

                                        String::Basic sResourceIcon("[ICON_");
                                        sResourceIcon.Append(pkResource->GetTypeName());
                                        sResourceIcon.Append("]");
                                        kMessage << sResourceIcon.c_str();
                                        kMessage << pkResource->GetName();
                                        GameCore::Reporting::AddString(*pkResults, 0x87150719u, kMessage);
                                    }
                                    return false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bCanUpgrade;
}

// Linux XP2 RVA 0x2c49340
ResourceTypes Manager::ResourceForUpgrade(const Instance* pkUnit) const {
    if (pkUnit) {
        const UnitTypes eUpgradeUnit = GetUpgradeUnitType(pkUnit);
        if (eUpgradeUnit != UnitTypes::NO_UNIT) {
            const auto & pUpgradeUnit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
            const auto * const strategic = pUpgradeUnit->GetStrategicResourceReference();
            if (strategic) {
                return static_cast<ResourceTypes>(strategic->GetCollectionIndex());
            }
        }
    }
    return ResourceTypes::NO_RESOURCE;
}

// Linux XP2 RVA 0x2c49160
int Manager::GetUpgradeResourceCost(const Instance* pkUnit) const {
    int iResourceCost = 0;

    const auto* pUnitInfo = pkUnit->GetDefinition();
    if (pUnitInfo != nullptr) {
        const UnitTypes eUpgradeUnit = GetUpgradeUnitType(pkUnit);
        const GameCore::Definition::Unit* pUpgradeUnitInfo =
            GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
        if (pUpgradeUnitInfo != nullptr) {
            const GameCore::Definition::Resource* pUpgradeStrategic = pUpgradeUnitInfo->GetStrategicResourceReference();
            if (pUpgradeStrategic != nullptr) {
                const ResourceTypes eUpgradeResource = static_cast<ResourceTypes>(pUpgradeStrategic->GetCollectionIndex());
                const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
                const GameCore::Player::Units& kPlayerUnits = kPlayer.GetUnits();

                int iBaseCost = 0;
                if (pUnitInfo->GetStrategicResourceReference() == nullptr ||
                    eUpgradeResource != static_cast<ResourceTypes>(pUnitInfo->GetStrategicResourceReference()->GetCollectionIndex())) {
                    iBaseCost = kPlayerUnits.GetResourceCost(eUpgradeUnit, pkUnit->GetMilitaryFormation());
                }

                if (pkUnit->IsLevied()) {
                    GameCore::FixedPoint xUpgradeCost(iBaseCost);
                    const int iLeviedUnitUpgradeDiscountPercent = kPlayer.GetTreasury().GetLeviedUnitUpgradeDiscountPercent();
                    xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(static_cast<float>(iLeviedUnitUpgradeDiscountPercent) / 100.0f);

                    const int iMin = GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST_LEVY();
                    if (xUpgradeCost < GameCore::FixedPoint(iMin)) {
                        xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);
                    }
                    iBaseCost = xUpgradeCost.AsInt();
                }

                if (iBaseCost > 0) {
                    const GameCore::FixedPoint xCostDiscount = kPlayerUnits.GetUpgradeCostModifier() * GameCore::FixedPoint(iBaseCost);
                    iBaseCost -= xCostDiscount.AsInt();
                    if (iBaseCost < 1) iBaseCost = 1;
                    iResourceCost = iBaseCost;
                }
            }
        }
    }
    return iResourceCost;
}

// Linux XP2 RVA 0x2c49380
Instance* Manager::GoodyHutUpgradeUnit(Instance* pkUnit) {
    if (GameCore::Rules::Units::Get().CanUpgradeUnitWithGoodyHut(pkUnit)) {

        GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        const UnitTypes eUpgradeType = GameCore::Rules::Units::Get().GetUpgradeUnitTypeForGoodyHut(pkUnit);
        const int iDamage = pkUnit->GetDamage();
        const int iExperience = pkUnit->GetExperience().GetExperiencePoints();
        const int iLevel = pkUnit->GetExperience().GetLevel();
        const bool bCanPromote = pkUnit->GetExperience().CanPromote();
        const int iBuildCharges = pkUnit->GetBuildCharges();

        GameCore::Map::Plot::Instance* pkPlot = GameCore::Map::Edit().EditPlot(pkUnit->GetLocation());
        if (pkPlot) {
            auto& kImprovementBuilder = GameCore::Map::Edit().GetImprovementBuilder();
            kImprovementBuilder.SetImprovementType(
                pkPlot,
                static_cast<GameCore::ImprovementTypes>(-1), static_cast<GameCore::PlayerTypes>(-1),
                static_cast<GameCore::DirectionTypes>(-1), false);
        }

        Instance* pkUpgradedUnit = GameCore::Unit::Manager::Edit().InitUnit(&kPlayer, eUpgradeType, pkUnit->GetLocation());
        if (pkUpgradedUnit) {

            GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
            pkUpgradedUnit->SetEmbarked(pkUnit->IsEmbarked());
            if (iDamage > 0) pkUpgradedUnit->SetDamage(iDamage);
            if (iLevel > 0) pkUpgradedUnit->EditExperience().SetLevel(iLevel);
            if (iExperience > 0) pkUpgradedUnit->EditExperience().ChangeExperience(iExperience);
            if (iBuildCharges > 0) pkUpgradedUnit->ChangeBuildCharges(iBuildCharges);
            pkUpgradedUnit->EditExperience().ResetCanPromote(bCanPromote);

            const int iPromotionCount = static_cast<int>(GameCore::Definitions::GetUnitPromotionDefinitions().GetCount());
            std::vector<GameCore::UnitPromotionTypes> promotions;
            for (int i = 0; i < iPromotionCount; ++i) {
                if (pkUnit->GetExperience().HasPromotion(static_cast<GameCore::UnitPromotionTypes>(i)))
                    promotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
            }
            for (GameCore::UnitPromotionTypes ePromotion : promotions)
                pkUpgradedUnit->EditExperience().SetPromotion(ePromotion);

            pkUpgradedUnit->SetProcessedTurn(true);
            return pkUpgradedUnit;
        }
    }
    return pkUnit;
}

} // namespace GameCore::Unit::Upgrade
