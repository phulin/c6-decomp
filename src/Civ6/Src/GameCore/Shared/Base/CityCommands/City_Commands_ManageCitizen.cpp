#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_ManageCitizen.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/City/Commands/ManageCitizen.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::City::Commands {

static const int CurrentVersion_GameCore_City_Commands_ManageCitizen = 1;

// Linux XP2 RVA 0x281ac10
ManageCitizen::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281a820
bool ManageCitizen::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_City_Commands_ManageCitizen;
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
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_ManageCitizen.cpp"),
        138, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281ad00
bool ManageCitizen::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281ab30
void ManageCitizen::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 5;
    parameters->SetAsLocation(kLocation);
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
