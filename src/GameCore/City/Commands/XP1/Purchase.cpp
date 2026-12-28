#include "GameCore/Types/Functions.hpp"
#include "GameCore/City/Commands/XP1/Purchase.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Optional.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "FixedPointT.inl"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Data/TypedVariant.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/XP1/Purchase.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& location);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& location);
}

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::City::Commands::XP1 {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2820690
GameCore::City::Commands::XP1::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Purchase.cpp",
        38, 51, 0) Purchase();
}


// Linux XP2 RVA 0x2820660
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2821220
SharedParameters::InstanceRef Purchase::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Purchase.cpp",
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

// Linux XP2 RVA 0x2821300
bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x28213b0
bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord& kLocation, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x2705d50
Purchase::ClassParameters* Purchase::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x2705d60
const Purchase::ClassParameters* Purchase::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x2820720
bool Purchase::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDirective;
    switch (eDirective) {
    case 1:
        Serialization::EnumToStream(saveTo, eBuildingType);
        break;
    case 0:
        Serialization::EnumToStream(saveTo, eUnitType);
        Serialization::EnumToStream(saveTo, eMilitaryFormationType);
        break;
    case 2:
        Serialization::EnumToStream(saveTo, eDistrictType);
        break;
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
    switch (eDirective) {
    case 1:
        Serialization::EnumFromStream(loadFrom, eBuildingType);
        break;
    case 0:
        Serialization::EnumFromStream(loadFrom, eUnitType);
        Serialization::EnumFromStream(loadFrom, eMilitaryFormationType);
        break;
    case 2:
        Serialization::EnumFromStream(loadFrom, eDistrictType);
        break;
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
        if (!Definitions::GetBuildingDefinitions().Find(static_cast<uint>(typeHash))) return false;
        eBuildingType = static_cast<BuildingTypes>(Definitions::GetBuildingDefinitions().Find(static_cast<uint>(typeHash))->GetCollectionIndex());
    } else if (const auto* property = parameters.FindVariant(0x8ec26d13u)) {
        const auto typeHash = property->GetValue().m_iValue;
        eDirective = 0;
        const auto* unit = Definitions::GetUnitDefinitions().Find(static_cast<uint>(typeHash));
        if (!unit) return false;
        eUnitType = static_cast<UnitTypes>(unit->GetCollectionIndex());
    } else if (parameters.FindVariant(0xd17440aeu)) {
        eDirective = 4;
    } else if (const auto* property = parameters.FindVariant(0x5fae19efu)) {
        const auto typeHash = property->GetValue().m_iValue;
        eDirective = 2;
        if (!Definitions::GetDistrictDefinitions().Find(static_cast<uint>(typeHash))) return false;
        eDistrictType = static_cast<DistrictTypes>(Definitions::GetDistrictDefinitions().Find(static_cast<uint>(typeHash))->GetCollectionIndex());
    }
    if (const auto* property = parameters.FindVariant(0x2b8aba02u))
        eYieldType = static_cast<YieldTypes>(property->GetValue().m_iValue);
    if (const auto* property = parameters.FindVariant(0x7ec3eadfu))
        eMilitaryFormationType = static_cast<MilitaryFormationTypes>(property->GetValue().m_iValue);
    return SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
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
    if (!pkCity || !pkParameters) return;

    auto& player = Context::Globals::EditPlayer(pkCity->GetOwner());
    auto& treasury = player.EditTreasury();
    auto& religion = player.EditReligion();
    auto& kQueue = pkCity->EditBuildQueue();

    if (pkParameters->eDirective == 1) {
        const BuildingTypes eBuilding = pkParameters->eBuildingType;
        const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eBuilding));
        const auto* prereqDistrict = pBuildingInfo->GetPrereqDistrictReference();
        const DistrictTypes eDistrict = static_cast<DistrictTypes>(prereqDistrict->GetCollectionIndex());
        const GameCore::PlotCoord& location = Context::Globals::GetMap()->GetPlotXY(
            pkCity->GetDistricts().GetPrereqDistrictPlotID(eDistrict));
        const YieldTypes ePurchaseYield = pkParameters->eYieldType;
        const int iGoldCost = pkCity->GetGold().GetBuildingPurchaseCost(ePurchaseYield, eBuilding);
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
            const int iGoldCost = pkCity->GetGold().GetPlotPurchaseCost(location, false);
            if (iGoldCost > 0 && treasury.CanAffordPlot(pkCity->GetID(), location)) {
                treasury.ChangeGoldBalance(FixedPointT<8u>(-iGoldCost));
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
    } else if (pkParameters->eDirective == 2) {
        DistrictTypes eDistrict = pkParameters->eDistrictType;
        GameCore::PlotCoord location = pkParameters->AsLocation();
        if (!location.IsValid()) {
            if (kQueue.HasBeenPlaced(eDistrict)) {
                const int iConstructionPlotIndex = kQueue.GetZoningPlot(eDistrict);
                if (Context::Globals::GetMap()->GetPlot(iConstructionPlotIndex)) location = Context::Globals::GetMap()->GetPlot(iConstructionPlotIndex)->GetLocation();
            }
        }
        if (!location.IsValid()) return;
        const auto* const pDistrictInfo = Definitions::GetDistrictDefinitions().At(static_cast<uint>(eDistrict));
        if (!pDistrictInfo) return;
        auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
        auto* pkMutableMap = Context::Globals::EditMap();
        auto* pkDistrictPlot = pkMutableMap->EditPlot(location);
        if (!pkDistrictPlot) return;
        int iGoldCost = pkCity->GetGold().GetDistrictPurchaseCost(GameCore::YIELD_GOLD, eDistrict);
        treasury.ChangeGoldBalance(FixedPointT<8u>(-iGoldCost));
        kQueue.CreateDistrict(eDistrict, location, 100);
        Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x080d3734u),
            pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eDistrict), 0);
        BaseHandler::Start(pkCity, pkDistrict, kRequest);
    }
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

} // namespace GameCore::City::Commands::XP1

namespace GameCore::City::Commands::XP1 {
Purchase::Purchase() = default;
}
