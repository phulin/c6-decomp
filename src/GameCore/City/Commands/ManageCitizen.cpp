#include "GameCore/City/Commands/ManageCitizen.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/ManageCitizen.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281a7c0
GameCore::City::Commands::ManageCitizen * ManageCitizen::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_ManageCitizen.cpp",
        25, 51, 0) ManageCitizen();
}

// Linux XP2 RVA 0x281ac10
ManageCitizen::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281a820
bool ManageCitizen::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDirective;
    saveTo << kLocation0;
    return true;
}

// Linux XP2 RVA 0x281a870
bool ManageCitizen::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eDirective;
    loadFrom >> kLocation0;
    return true;
}

// Linux XP2 RVA 0x281a790
void ManageCitizen::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281a800
ManageCitizen::ManageCitizen() {
    m_uiCommandTypeHash = Types::MANAGE;
}

// Linux XP2 RVA 0x281a990
bool ManageCitizen::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance* pkDistrict, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (parameters && parameters->eDirective == 5) {
        if (pkCity->GetManagedPlots(pkResults)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x281aab0
SharedParameters::InstanceRef ManageCitizen::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_ManageCitizen.cpp",
        138, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281ad00
bool ManageCitizen::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281ad10
ManageCitizen::ClassParameters* ManageCitizen::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281ad20
const ManageCitizen::ClassParameters* ManageCitizen::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281ab30
void ManageCitizen::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 5;
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281ab60
bool ManageCitizen::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const ManageCitizen*>(Manager::Get().GetHandlerFromHash(Types::MANAGE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(kLocation, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x281a9d0
void ManageCitizen::Start(GameCore::City::Instance* city, District::Instance* district, const Command& request) {
    const auto* parameters = GetParameters(request.pkParameters.get());
    if (parameters && parameters->eDirective == 5) {
        const auto* map = Context::Globals::GetMap();
        const auto location = parameters->AsLocation();
        city->EditCitizens().ForceWorkerToPlot(map->GetPlot(location));
        const Reporting::Event::Type event(0xc2f385c0u, 0x15d11e18u);
        const auto id = city->GetComponentID();
        const auto& cityLocation = city->GetLocation();
        Reporting::Event::Send(event, id, cityLocation);
        BaseHandler::Start(city, district, request);
    }
}

// Linux XP2 RVA 0x281a8c0
bool ManageCitizen::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (parameters.FindVariant(0x3e129982u)) eDirective = 5;
    else if (parameters.FindVariant(0xd17440aeu)) eDirective = 4;
    else eDirective = 0;
    return SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
}

// Linux XP2 RVA 0x281a930
AutoVariableString ManageCitizen::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u, eDirective: %u, x: %d, y: %d",
        uiModifiers, eDirective, kLocation0.x, kLocation0.y);
    return result;
}

} // namespace GameCore::City::Commands
