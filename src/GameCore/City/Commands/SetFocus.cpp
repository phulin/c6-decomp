#include "GameCore/City/Commands/SetFocus.hpp"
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
#include "Serialization/IStream.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/SetFocus.cpp.h"

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x28194b0
GameCore::City::Commands::SetFocus * SetFocus::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_CityFocus.cpp",
        17, 51, 0) SetFocus();
}

// Linux XP2 RVA 0x2819920
SetFocus::ClassParameters::ClassParameters() : eDirective(0), eYield(YieldTypes::NO_YIELD), bIsFavor(false) {}

// Linux XP2 RVA 0x2819510
bool SetFocus::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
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

// Linux XP2 RVA 0x28194f0
SetFocus::SetFocus() {
    m_uiCommandTypeHash = Types::SET_FOCUS;
}

// Linux XP2 RVA 0x28196c0
bool SetFocus::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance* pkDistrict, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return true;
}

// Linux XP2 RVA 0x2819840
SharedParameters::InstanceRef SetFocus::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_CityFocus.cpp",
        144, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2819a10
bool SetFocus::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x2819a20
SetFocus::ClassParameters* SetFocus::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x2819a30
const SetFocus::ClassParameters* SetFocus::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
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
