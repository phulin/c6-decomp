#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Purchase.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\XP1\CityCommands\XP1_City_Commands_Purchase.cpp)", "Shared/XP1/CityCommands/XP1_City_Commands_Purchase.cpp");

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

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

OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& location);

IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& location);

} // namespace Serialization

namespace GameCore {

extern YieldTypes YIELD_GOLD;

} // namespace GameCore

namespace GameCore::City::Commands::XP1 {

static const int CurrentVersion = 1;

Purchase::Purchase() = default;

// Linux XP2 RVA 0x2820660
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2820690
GameCore::City::Commands::XP1::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        38, 51, 0) Purchase();
}

// Linux XP2 RVA 0x2820720
bool Purchase::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDirective;
    if (eDirective == 1) {
        Serialization::EnumToStream(saveTo, eBuildingType);
    } else if (eDirective == 0) {
        Serialization::EnumToStream(saveTo, eUnitType);
        Serialization::EnumToStream(saveTo, eMilitaryFormationType);
    } else if (eDirective == 2) {
        Serialization::EnumToStream(saveTo, eDistrictType);
    }
    Serialization::EnumToStream(saveTo, eYieldType);
    Serialization::operator<<(saveTo, kLocation0);
    return true;
}

// Linux XP2 RVA 0x28207c0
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
    } else if (eDirective == 2) {
        Serialization::EnumFromStream(loadFrom, eDistrictType);
    }
    Serialization::EnumFromStream(loadFrom, eYieldType);
    Serialization::operator>>(loadFrom, kLocation0);
    return true;
}

// Linux XP2 RVA 0x2820860
bool Purchase::ClassParameters::Read(const Data::TypedVariantMap& parameters) {
    if (const auto* property = parameters.FindVariant(0xb5361112u)) {
        const auto typeHash = property->GetValue().m_iValue;
        eDirective = 1;
        const auto& kBuildingDefinitions = Definitions::GetBuildingDefinitions();
        const auto* definition = kBuildingDefinitions.Find(static_cast<uint>(typeHash));
        if (definition) {
            eBuildingType = static_cast<BuildingTypes>(definition->GetCollectionIndex());
        } else {
            return false;
        }
    } else if (const auto* property = parameters.FindVariant(0x8ec26d13u)) {
        const auto typeHash = property->GetValue().m_iValue;
        eDirective = 0;
        const auto& kUnitDefinitions = Definitions::GetUnitDefinitions();
        const auto* definition = kUnitDefinitions.Find(static_cast<uint>(typeHash));
        if (definition) {
            eUnitType = static_cast<UnitTypes>(definition->GetCollectionIndex());
        } else {
            return false;
        }
    } else if (parameters.FindVariant(0xd17440aeu)) {
        eDirective = 4;
    } else if (const auto* property = parameters.FindVariant(0x5fae19efu)) {
        const auto typeHash = property->GetValue().m_iValue;
        eDirective = 2;
        const auto& kDistrictDefinitions = Definitions::GetDistrictDefinitions();
        const auto* definition = kDistrictDefinitions.Find(static_cast<uint>(typeHash));
        if (definition) {
            eDistrictType = static_cast<DistrictTypes>(definition->GetCollectionIndex());
        } else {
            return false;
        }
    }
    if (const auto* property = parameters.FindVariant(0x2b8aba02u))
        eYieldType = static_cast<YieldTypes>(property->GetValue().m_iValue);
    if (const auto* property = parameters.FindVariant(0x7ec3eadfu))
        eMilitaryFormationType = static_cast<MilitaryFormationTypes>(property->GetValue().m_iValue);
    return SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
}

// Linux XP2 RVA 0x28209d0
AutoVariableString Purchase::ClassParameters::toString() const {
    if (eDirective == 2) {
        AutoVariableString result;
        result.reserve(128);
        result.sprintf("uiModifiers: %u, eDirective: ORDER_ZONE, eDistrictType: %s (%d), eYieldType: %d, x: %d, y: %d",
            uiModifiers, GameCore::Types::GetName(eDistrictType), static_cast<int>(eDistrictType),
            static_cast<int>(eYieldType), kLocation0.x, kLocation0.y);
        return result;
    }
    return GameCore::City::Commands::Purchase::ClassParameters::toString();
}

// Linux XP2 RVA 0x2820a60
bool Purchase::CanStart(const GameCore::City::Instance* pkCity,
                        const GameCore::District::Instance* pkDistrict,
                        const GameCore::City::Commands::Command& kRequest,
                        bool bIsExclusionTest,
                        GameCore::City::Commands::ResultsType* pkResults) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (!pkCity || !pkParameters) return false;
    if (pkParameters->eDirective == 2) {
        if (pkCity->GetGold().CanPurchaseDistricts()) {
            if (pkCity->GetBuildQueue().CanZone(pkParameters->eDistrictType,
                    bIsExclusionTest, pkParameters->AsLocation(), pkResults)) {
                const auto eDistrict = pkParameters->eDistrictType;
                const auto* pkExistingDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, false);
                if (pkExistingDistrict && pkCity->GetDistricts().IsPillaged(pkExistingDistrict))
                    return false;
                if (bIsExclusionTest) return true;
                const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
                const auto& treasury = player.GetTreasury();
                uint cityID = pkCity->GetID();
                if (treasury.CanAffordDistrict(cityID, eDistrict)) return true;
            }
        }
    } else {
        return GameCore::City::Commands::Purchase::CanStart(
            pkCity, pkDistrict, kRequest, bIsExclusionTest, pkResults);
    }
    return false;
}

// Linux XP2 RVA 0x2820bd0
void Purchase::Start(GameCore::City::Instance* pkCity,
                     GameCore::District::Instance* pkDistrict,
                     const GameCore::City::Commands::Command& kRequest) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (pkCity != nullptr && pkParameters != nullptr) {
        auto& player = Context::Globals::EditPlayer(pkCity->GetOwner());
        auto& treasury = player.EditTreasury();
        auto& religion = player.EditReligion();
        auto& kQueue = pkCity->EditBuildQueue();
        const Map::Instance* pkMap = Context::Globals::GetMap();

        if (pkParameters->eDirective == 1) {
            BuildingTypes eBuilding = pkParameters->eBuildingType;
            const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
            const auto* prereqDistrict = pBuildingInfo->GetPrereqDistrictReference();
            const DistrictTypes eDistrict = static_cast<DistrictTypes>(prereqDistrict->GetCollectionIndex());
            const GameCore::PlotCoord& location = pkMap->GetPlotXY(
                pkCity->GetDistricts().GetPrereqDistrictPlotID(eDistrict));
            YieldTypes ePurchaseYield = pkParameters->eYieldType;
            int iGoldCost = pkCity->GetGold().GetBuildingPurchaseCost(ePurchaseYield, eBuilding);
            if (ePurchaseYield == GameCore::YIELD_GOLD) {
                treasury.ChangeGoldBalance(FixedPointT<8u>(-iGoldCost));
            } else {
                religion.ChangeFaithBalance(FixedPointT<8u>(-iGoldCost));
            }
            kQueue.CreateBuilding(eBuilding, location, 100, false, false);
            Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0xd8a30267u),
                pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eBuilding), 0);

            BaseHandler::Start(pkCity, pkDistrict, kRequest);
        } else if (pkParameters->eDirective == 0) {
            UnitTypes eUnit = pkParameters->eUnitType;
            const auto* const pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
            const GameCore::PlotCoord& location = pkCity->GetLocation();
            MilitaryFormationTypes eMilitaryFormation = pkParameters->eMilitaryFormationType;
            YieldTypes ePurchaseYield = pkParameters->eYieldType;
            int iGoldCost = pkCity->GetGold().GetUnitPurchaseCost(
                ePurchaseYield, eUnit, eMilitaryFormation);
            if (ePurchaseYield == GameCore::YIELD_GOLD) {
                treasury.ChangeGoldBalance(FixedPointT<8u>(-iGoldCost));
            } else {
                religion.ChangeFaithBalance(FixedPointT<8u>(-iGoldCost));
            }
            if (pUnitInfo->GetPopulationCost().IsValid() && pkCity->GetSettlerConsumePop()) {
                int iPopulationToRemove = pUnitInfo->GetPopulationCost().Get() < pkCity->GetPopulation() - 1
                    ? pUnitInfo->GetPopulationCost().Get() : pkCity->GetPopulation() - 1;
                pkCity->ChangePopulation(-iPopulationToRemove);
            }
            auto* pkUnit = City::Manager::CreateUnit(pkCity, eUnit, location, eMilitaryFormation, false);
            if (pkUnit) {
                bool bCanMoveAfterPurchase = static_cast<bool>(pUnitInfo->GetProperty(0x73edafdcu));
                if (!bCanMoveAfterPurchase) pkUnit->FinishMoves();
                Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x15d11e18u),
                    pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eUnit), 0);
            }

            BaseHandler::Start(pkCity, pkDistrict, kRequest);
        } else if (pkParameters->eDirective == 4) {
            GameCore::PlotCoord location = pkParameters->AsLocation();
            if (location.IsValid()) {
                int iGoldCost = pkCity->GetGold().GetPlotPurchaseCost(location, false);
                if (iGoldCost > 0) {
                    if (treasury.CanAffordPlot(pkCity->GetID(), location)) {
                        treasury.ChangeGoldBalance(FixedPointT<8u>(-iGoldCost));
                        pkCity->EditCulture().AnnexPlot(location);
                        Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x77d19dc2u), pkCity->GetComponentID(), location);
                        auto* pkPlot = Context::Globals::EditMap()->EditPlot(location);
                        auto* game = Context::Globals::GetGame();
                        auto& gameSignals = game->GetSignals();
                        gameSignals.OnPlotPurchased.Dispatch(player, pkCity, pkPlot);
                    }
                }
            }

            BaseHandler::Start(pkCity, pkDistrict, kRequest);
        } else if (pkParameters->eDirective == 2) {
            DistrictTypes eDistrict = pkParameters->eDistrictType;
            GameCore::PlotCoord location = pkParameters->AsLocation();

            if (!location.IsValid() && kQueue.HasBeenPlaced(eDistrict)) {
                int iConstructionPlotIndex = kQueue.GetZoningPlot(eDistrict);
                const Map::Plot::Instance* pkConstructionPlot = pkMap->GetPlot(iConstructionPlotIndex);
                if (pkConstructionPlot != nullptr) {
                    location = pkConstructionPlot->GetLocation();
                }
            }

            if (location.IsValid()) {
                const auto* const pDistrictInfo = Definitions::GetDistrictDefinitions().At(static_cast<uint>(eDistrict));
                if (pDistrictInfo != nullptr) {
                    auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
                    auto* pkMap = Context::Globals::EditMap();
                    auto* pkDistrictPlot = pkMap->EditPlot(location);
                    if (pkDistrictPlot != nullptr) {
                        int iGoldCost = pkCity->GetGold().GetDistrictPurchaseCost(GameCore::YIELD_GOLD, eDistrict);
                        treasury.ChangeGoldBalance(FixedPointT<8u>(-iGoldCost));

                        kQueue.CreateDistrict(eDistrict, location, 100);

                        Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x080d3734u), pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eDistrict), 0);
                        BaseHandler::Start(pkCity, pkDistrict, kRequest);
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2821220
SharedParameters::InstanceRef Purchase::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        371, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x28212b0
void Purchase::SetParameters(GameCore::DistrictTypes eDistrictType, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 2;
    parameters->eDistrictType = eDistrictType;
}

// Linux XP2 RVA 0x28212d0
void Purchase::SetParameters(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 2;
    parameters->eDistrictType = eDistrictType;
    parameters->SetAsLocation(kLocation);
}

bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}

bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord& kLocation, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}

} // namespace GameCore::City::Commands::XP1
