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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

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

// Linux XP2 RVA 0x28194b0
GameCore::City::Commands::SetFocus * SetFocus::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_CityFocus.cpp"),
        17, 51, 0) SetFocus();
}

// Linux XP2 RVA 0x28194f0
SetFocus::SetFocus() {
    m_uiCommandTypeHash = Types::SET_FOCUS;
}

} // namespace GameCore::City::Commands
