#include "GameCore/City/Commands/Purchase.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281c930
GameCore::City::Commands::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Purchase.cpp",
        39, 51, 0) Purchase();
}

// Linux XP2 RVA 0x281dbc0
Purchase::ClassParameters::ClassParameters()
    : eDirective(0), eUnitType(UnitTypes::NO_UNIT),
      eMilitaryFormationType(MilitaryFormationTypes::NO_MILITARY_FORMATION), eYieldType(YieldTypes::NO_YIELD) {}

// Linux XP2 RVA 0x281c900
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281c970
Purchase::Purchase() {
    m_uiCommandTypeHash = Types::PURCHASE;
}

// Linux XP2 RVA 0x281d580
SharedParameters::InstanceRef Purchase::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Purchase.cpp",
        411, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2705d40
bool Purchase::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281dca0
Purchase::ClassParameters* Purchase::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281dcb0
const Purchase::ClassParameters* Purchase::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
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

// Linux XP2 RVA 0x281d710
bool Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eBuildingType, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x281d7c0
bool Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord& kLocation, GameCore::YieldTypes yieldNeeded, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eBuildingType, kLocation, yieldNeeded, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x281d880
bool Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eUnitType, eMilitaryFormation, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x281d930
bool Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::PlotCoord& kLocation, GameCore::YieldTypes yieldNeeded, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eUnitType, eMilitaryFormation, kLocation, yieldNeeded, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x281d9f0
bool Purchase::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(kLocation, pkRequest->pkParameters.get());
    return true;
}

} // namespace GameCore::City::Commands
