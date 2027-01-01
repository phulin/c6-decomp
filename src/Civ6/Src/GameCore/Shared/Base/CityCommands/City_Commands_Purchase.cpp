#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\CityCommands\City_Commands_Purchase.cpp)", "Shared/Base/CityCommands/City_Commands_Purchase.cpp");

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore { extern YieldTypes YIELD_GOLD, YIELD_FAITH; }

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281c990
bool Purchase::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDirective;
    if (eDirective == 1) {
        Serialization::EnumToStream(saveTo, eBuildingType);
    } else if (eDirective == 0) {
        Serialization::EnumToStream(saveTo, eUnitType);
        Serialization::EnumToStream(saveTo, eMilitaryFormationType);
    }
    Serialization::EnumToStream(saveTo, eYieldType);
    Serialization::operator<<(saveTo, kLocation0);
    return true;
}

// Linux XP2 RVA 0x281ca20
bool Purchase::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eDirective;
    if (eDirective == 1) {
        Serialization::EnumFromStream(loadFrom, eBuildingType);
    } else if (eDirective == 0) {
        Serialization::EnumFromStream(loadFrom, eUnitType);
        Serialization::EnumFromStream(loadFrom, eMilitaryFormationType);
    }
    Serialization::EnumFromStream(loadFrom, eYieldType);
    Serialization::operator>>(loadFrom, kLocation0);
    return true;
}

// Linux XP2 RVA 0x281cab0
bool Purchase::ClassParameters::Read(const Data::TypedVariantMap& kParameters) {
    if (const auto* building = kParameters.FindVariant(0xb5361112u)) {
        const auto buildingHash = static_cast<uint>(building->GetValue().m_iValue);
        eDirective = 1;
        const auto& kBuildingDefinitions = Definitions::GetBuildingDefinitions();
        const auto* definition = kBuildingDefinitions.Find(buildingHash);
        if (definition) {
            eBuildingType = static_cast<BuildingTypes>(definition->GetCollectionIndex());
        } else {
            return false;
        }
    } else if (const auto* unit = kParameters.FindVariant(0x8ec26d13u)) {
        const auto unitHash = static_cast<uint>(unit->GetValue().m_iValue);
        eDirective = 0;
        const auto& kUnitDefinitions = Definitions::GetUnitDefinitions();
        const auto* definition = kUnitDefinitions.Find(unitHash);
        if (definition) {
            eUnitType = static_cast<UnitTypes>(definition->GetCollectionIndex());
        } else {
            return false;
        }
    } else if (kParameters.FindVariant(0xd17440aeu)) {
        eDirective = 4;
    }

    if (const auto* yield = kParameters.FindVariant(0x2b8aba02u))
        eYieldType = static_cast<YieldTypes>(yield->GetValue().m_iValue);
    if (const auto* formation = kParameters.FindVariant(0x7ec3eadfu))
        eMilitaryFormationType = static_cast<MilitaryFormationTypes>(formation->GetValue().m_iValue);
    return SharedParameters::SingleLocation::Read(kParameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
}

// Linux XP2 RVA 0x281c970
Purchase::Purchase() {
    m_uiCommandTypeHash = Types::PURCHASE;
}

// Linux XP2 RVA 0x281d580
SharedParameters::InstanceRef Purchase::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        411, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281cd00
bool Purchase::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance*,
    const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (pkCity) {
        if (pkParameters) {
            const auto& kQueue = pkCity->GetBuildQueue();
            const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
            const auto& treasury = player.GetTreasury();
            const auto& religion = player.GetReligion();
            uint cityID = pkCity->GetID();

            if (pkParameters->eDirective == 1) {
                if (kQueue.CanConstruct(pkParameters->eBuildingType, bIsExclusionTest,
                        pkParameters->AsLocation(), pkResults, false, false, false, false, false)) {
                    if (!pkCity->GetBuildings().IsPillaged(pkParameters->eBuildingType)) {
                        if (bIsExclusionTest) return true;
                        const auto eBuilding = pkParameters->eBuildingType;
                        const auto ePurchaseYield = pkParameters->eYieldType;
                        if (ePurchaseYield == YIELD_GOLD)
                            return treasury.CanAffordBuilding(cityID, eBuilding);
                        return religion.CanAffordBuilding(cityID, eBuilding);
                    }
                }
            } else if (pkParameters->eDirective == 0) {
                const auto eUnit = pkParameters->eUnitType;
                const auto eFormation = pkParameters->eMilitaryFormationType;
                if (kQueue.CanTrain(eUnit, bIsExclusionTest, pkResults,
                        eFormation, false, true)) {
                    if (bIsExclusionTest) return true;

                    bool bCanPurchase = true;
                    if (!pkCity->GetGold().CanPlaceUnit(eUnit)) {
                        if (pkResults) {
                            Localization::String szString("LOC_CITY_UNIT_STACK_ILLEGAL");
                            Reporting::AddString(*pkResults, 0x87150719u, szString);
                        }
                        bCanPurchase = false;
                    }
                    const auto* const pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) {
                        bCanPurchase = false;
                    } else {
                        if (const auto* const pResourceInfo = pUnitInfo->GetStrategicResourceReference()) {
                            GameCore::DomainTypes eDomain = Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
                            const auto eRequiredResource = static_cast<ResourceTypes>(pResourceInfo->GetCollectionIndex());
                            if (!Map::Resource::Manager::CanAccessResourceForUnitPurchase(
                                    *pkCity, eDomain, eRequiredResource, pkResults))
                                bCanPurchase = false;
                        }
                    }

                    const auto ePurchaseYield = pkParameters->eYieldType;
                    if (ePurchaseYield == YIELD_GOLD) {
                        if (!treasury.CanAffordUnit(cityID, eUnit, eFormation)) bCanPurchase = false;
                    } else if (ePurchaseYield == YIELD_FAITH) {
                        if (!religion.CanAffordUnit(cityID, eUnit, eFormation)) bCanPurchase = false;
                    }
                    if (bCanPurchase) return true;
                }
            } else if (pkParameters->eDirective == 4) {
                if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x44f5fe2au)) return false;
                if (pkCity->GetGold().CanPurchasePlots(pkResults)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x281d010
void Purchase::Start(GameCore::City::Instance* pkCity, GameCore::District::Instance* pkDistrict,
    const Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (!pkCity || !parameters) return;

    auto& player = Context::Globals::EditPlayer(pkCity->GetOwner());
    auto& treasury = player.EditTreasury();
    auto& religion = player.EditReligion();
    auto& queue = pkCity->EditBuildQueue();
    auto* map = Context::Globals::GetMap();

    if (parameters->eDirective == 1) {
        const BuildingTypes eBuilding = parameters->eBuildingType;
        const auto* const pBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
        const auto* const prereqDistrict = pBuildingInfo->GetPrereqDistrictReference();
        const auto eDistrict = static_cast<DistrictTypes>(prereqDistrict->GetCollectionIndex());
        const GameCore::PlotCoord& location = map->GetPlotXY(
            pkCity->GetDistricts().GetPrereqDistrictPlotID(eDistrict));
        YieldTypes ePurchaseYield = parameters->eYieldType;
        int iGoldCost = pkCity->GetGold().GetBuildingPurchaseCost(ePurchaseYield, eBuilding);
        if (ePurchaseYield == YIELD_GOLD)
            treasury.ChangeGoldBalance(FixedPoint(-iGoldCost));
        else
            religion.ChangeFaithBalance(FixedPoint(-iGoldCost));

        queue.CreateBuilding(eBuilding, location, 100, false, false);
        auto eCurrentProductionBuilding = queue.GetCurrentProductionBuilding();
        if (eCurrentProductionBuilding != static_cast<BuildingTypes>(-1)) {
            Requirements::Results kResults;
            if (!queue.CanConstruct(eCurrentProductionBuilding, kResults, false, false, false, false, false)) {
                queue.PopFront();
                queue.CheckProduction();
            }
        }
        Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0xd8a30267u),
            pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eBuilding), 0);
        BaseHandler::Start(pkCity, pkDistrict, kRequest);
    } else if (parameters->eDirective == 0) {
        UnitTypes eUnit = parameters->eUnitType;
        const auto* const pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        const auto& location = pkCity->GetLocation();
        YieldTypes ePurchaseYield = parameters->eYieldType;
        MilitaryFormationTypes eMilitaryFormation = parameters->eMilitaryFormationType;
        int iGoldCost = pkCity->GetGold().GetUnitPurchaseCost(
            ePurchaseYield, eUnit, eMilitaryFormation);
        if (ePurchaseYield == YIELD_GOLD)
            treasury.ChangeGoldBalance(FixedPoint(-iGoldCost));
        else
            religion.ChangeFaithBalance(FixedPoint(-iGoldCost));

        if (pUnitInfo->GetPopulationCost().IsValid()) {
            int iPopulationToRemove = pUnitInfo->GetPopulationCost().Get() < pkCity->GetPopulation() - 1
                ? pUnitInfo->GetPopulationCost().Get() : pkCity->GetPopulation() - 1;
            pkCity->ChangePopulation(-iPopulationToRemove);
        }

        auto* pkUnit = GameCore::City::Manager::CreateUnit(pkCity, eUnit, location,
            eMilitaryFormation, false);
        if (pkUnit) {
            bool bCanMoveAfterPurchase = pUnitInfo->GetProperty(0x73edafdcu);
            if (!bCanMoveAfterPurchase) pkUnit->FinishMoves();
            Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x15d11e18u),
                pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eUnit), 0);
        }
        BaseHandler::Start(pkCity, pkDistrict, kRequest);
    } else if (parameters->eDirective == 4) {
        GameCore::PlotCoord location = parameters->AsLocation();
        if (location.IsValid()) {
            int iGoldCost = pkCity->GetGold().GetPlotPurchaseCost(location, false);
            if (iGoldCost > 0 && treasury.CanAffordPlot(pkCity->GetID(), location)) {
                treasury.ChangeGoldBalance(FixedPoint(-iGoldCost));
                pkCity->EditCulture().AnnexPlot(location);
                Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x77d19dc2u),
                    pkCity->GetComponentID(), location);
                auto* pkPlot = Context::Globals::EditMap()->EditPlot(location);
                auto* game = Context::Globals::GetGame();
                auto& gameSignals = game->GetSignals();
                gameSignals.OnPlotPurchased.Dispatch(player, pkCity, pkPlot);
            }
        }
        BaseHandler::Start(pkCity, pkDistrict, kRequest);
    }
}

// Linux XP2 RVA 0x281d600
void Purchase::SetParameters(GameCore::BuildingTypes eBuildingType, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eBuildingType = eBuildingType;
    parameters->eDirective = 1;
}

// Linux XP2 RVA 0x281d620
void Purchase::SetParameters(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord& kLocation, GameCore::YieldTypes yieldNeeded, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 1;
    parameters->eBuildingType = eBuildingType;
    parameters->eYieldType = yieldNeeded;
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281d660
void Purchase::SetParameters(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 0;
    parameters->eUnitType = eUnitType;
    parameters->eMilitaryFormationType = eMilitaryFormation;
}

// Linux XP2 RVA 0x281d690
void Purchase::SetParameters(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::PlotCoord& kLocation, GameCore::YieldTypes yieldNeeded, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 0;
    parameters->eUnitType = eUnitType;
    parameters->eMilitaryFormationType = eMilitaryFormation;
    parameters->eYieldType = yieldNeeded;
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281d6e0
void Purchase::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 4;
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281d7c0
bool Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord& kLocation, GameCore::YieldTypes yieldNeeded, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (handler) {
        pkRequest->eCommand = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->SetParameters(eBuildingType, kLocation, yieldNeeded, pkRequest->pkParameters.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x281d930
bool Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::PlotCoord& kLocation, GameCore::YieldTypes yieldNeeded, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (handler) {
        pkRequest->eCommand = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->SetParameters(eUnitType, eMilitaryFormation, kLocation, yieldNeeded, pkRequest->pkParameters.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x281d9f0
bool Purchase::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (handler) {
        pkRequest->eCommand = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->SetParameters(kLocation, pkRequest->pkParameters.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x281cbd0
AutoVariableString Purchase::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    if (eDirective == 1) {
        result.sprintf("uiModifiers: %u, eDirective: ORDER_CONSTRUCT, eBuildingType: %s (%d), eYieldType: %d, x: %d, y: %d",
            uiModifiers, GameCore::Types::GetName(eBuildingType), static_cast<int>(eBuildingType),
            static_cast<int>(eYieldType), kLocation0.x, kLocation0.y);
    } else if (eDirective == 0) {
        result.sprintf("uiModifiers: %u, eDirective: ORDER_TRAIN, eUnitType: %s (%d), eMilitaryFormationType: %d, eYieldType: %d, x: %d, y: %d",
            uiModifiers, GameCore::Types::GetName(eUnitType), static_cast<int>(eUnitType),
            static_cast<int>(eMilitaryFormationType), static_cast<int>(eYieldType), kLocation0.x, kLocation0.y);
    } else if (eDirective == 4) {
        result.sprintf("uiModifiers: %u, eDirective: ORDER_BUY_PLOT, eYieldType: %d, x: %d, y: %d",
            uiModifiers, static_cast<int>(eYieldType), kLocation0.x, kLocation0.y);
    } else {
        result.sprintf("uiModifiers: %u, eDirective: %u, eBuildingType/eUnitType: %d, eMilitaryFormationType: %d, eYieldType: %d, x: %d, y: %d",
            uiModifiers, eDirective, static_cast<int>(eBuildingType),
            static_cast<int>(eMilitaryFormationType), static_cast<int>(eYieldType), kLocation0.x, kLocation0.y);
    }
    return result;
}

// Linux XP2 RVA 0x281c900
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281c930
GameCore::City::Commands::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        39, 51, 0) Purchase();
}

} // namespace GameCore::City::Commands

namespace GameCore::City::Commands {

bool Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eBuildingType, pkRequest->pkParameters.get());
    return true;
}

bool Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eUnitType, eMilitaryFormation, pkRequest->pkParameters.get());
    return true;
}

} // namespace GameCore::City::Commands
