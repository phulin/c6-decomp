#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_CityFocus.h"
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
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/City/Commands/SetFocus.cpp.h"

namespace GameCore::City::Commands {

static const int CurrentVersion_GameCore_City_Commands_SetFocus = 1;

// Linux XP2 RVA 0x2819920
SetFocus::ClassParameters::ClassParameters() : eDirective(0), eYield(YieldTypes::NO_YIELD), bIsFavor(false) {}

// Linux XP2 RVA 0x2819510
bool SetFocus::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_City_Commands_SetFocus;
    saveTo << uiModifiers;
    saveTo << eDirective;
    Serialization::EnumToStream(saveTo, eYield);
    saveTo << bIsFavor;
    return true;
}

// Linux XP2 RVA 0x2819570
bool SetFocus::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eDirective;
    Serialization::EnumFromStream(loadFrom, eYield);
    loadFrom >> bIsFavor;
    return true;
}

// Linux XP2 RVA 0x28195d0
bool SetFocus::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* directive = parameters.FindVariant(0xc65a8ea6u))
        eDirective = static_cast<uint>(directive->GetValue());
    else
        eDirective = 0;
    if (const auto* yield = parameters.FindVariant(0x2b8aba02u))
        eYield = static_cast<YieldTypes>(yield->GetValue().m_iValue);
    if (const auto* favor = parameters.FindVariant(0xd6fcf3e4u))
        bIsFavor = favor->GetValue().m_bValue;
    return true;
}

// Linux XP2 RVA 0x2819480
void SetFocus::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x28196c0
bool SetFocus::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance* pkDistrict, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return true;
}

// Linux XP2 RVA 0x2819840
SharedParameters::InstanceRef SetFocus::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_CityFocus.cpp"),
        144, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2819a10
bool SetFocus::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x2819760
void SetFocus::SetParameters(GameCore::YieldTypes eYieldType, bool favor, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 0;
    parameters->eYield = eYieldType;
    parameters->bIsFavor = favor;
}

// Linux XP2 RVA 0x2819790
bool SetFocus::MakeRequest(GameCore::YieldTypes eYieldType, bool favor, Request* pkRequest) {
    const auto* handler = static_cast<const SetFocus*>(Manager::Get().GetHandlerFromHash(Types::SET_FOCUS));
    if (handler) {
        pkRequest->eCommand = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->SetParameters(eYieldType, favor, pkRequest->pkParameters.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28196d0
void SetFocus::Start(GameCore::City::Instance* city, District::Instance* district, const Command& request) {
    const auto* parameters = GetParameters(request.pkParameters.get());
    if (!parameters) return;
    const auto yield = parameters->eYield;
    const bool favor = parameters->bIsFavor;
    if (parameters->eDirective == 0) city->EditCitizens().SetFavoredYield(yield, favor);
    else city->EditCitizens().SetDisfavoredYield(yield, favor);
    BaseHandler::Start(city, district, request);
}

// Linux XP2 RVA 0x2819660
AutoVariableString SetFocus::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u, eDirective: %u, eYield: %d, bIsFavor: %d",
        uiModifiers, eDirective, static_cast<int>(eYield), bIsFavor);
    return result;
}

} // namespace GameCore::City::Commands
