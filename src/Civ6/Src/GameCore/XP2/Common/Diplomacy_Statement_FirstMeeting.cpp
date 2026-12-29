#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919c60
void FirstMeeting::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL ||
        GetFromPlayer() != Context::Globals::GetLocalPlayer()) {
        Instance::Process(pkSession);
        return;
    }

    if (GetResponseType() != ResponseTypes::Type::POSITIVE) return;

    if (GetType() == Types::Type::FIRST_MEET_NEAR_RECIPIENT) {
        auto* statement = Create(Types::Type::FIRST_MEET_VISIT_RECIPIENT, GetToPlayer(), GetFromPlayer());
        statement->SetHospitalityCityLocation(GetHospitalityCityLocation());
        Manager::AddStatement(GetSessionID(), statement);
    } else if (GetType() == Types::Type::FIRST_MEET_VISIT_RECIPIENT) {
        SendResultAction();
        Manager::CloseSession(GetSessionID());
    } else if (GetType() == Types::Type::FIRST_MEET_NEAR_INITIATOR) {
        SendResultAction();
        Manager::AddStatement(GetSessionID(), Instance::MakeResponse(ResponseTypes::Type::POSITIVE, SubTypes::Type::POSITIVE));
    }

    if (GetType() == Types::Type::FIRST_MEET_NO_MANS) {
        auto* statement = Create(Types::Type::FIRST_MEET_NO_MANS_INFO_EXCHANGE, GetToPlayer(), GetFromPlayer());
        statement->SetHospitalityCityLocation(GetHospitalityCityLocation());
        Manager::AddStatement(GetSessionID(), statement);
    }

    if (GetType() == Types::Type::FIRST_MEET_NO_MANS_INFO_EXCHANGE) {
        SendResultAction();
        Manager::CloseSession(GetSessionID());
    }
}

// Linux XP2 RVA 0x2919e40
void FirstMeeting::ProcessResultAction() {
    if (GetResponseType() != ResponseTypes::Type::POSITIVE) return;

    if (GetType() == Types::Type::FIRST_MEET_VISIT_RECIPIENT) {
        Context::Globals::EditPlayer(GetFromPlayer()).EditDiplomacy().SetHadFriendlyMeeting(GetToPlayer(), true);
        auto& visibility = Context::Globals::EditPlayerVisibility();
        const auto plotIndex = Context::Globals::GetMap()->GetPlotIndex(GetHospitalityCityLocation());
        visibility.ChangeRadiusVisibilityCount(GetFromPlayer(), plotIndex, 1, 0);
    } else if (GetType() == Types::Type::FIRST_MEET_NEAR_INITIATOR) {
        Context::Globals::EditPlayer(GetToPlayer()).EditDiplomacy().SetHadFriendlyMeeting(GetFromPlayer(), true);
        auto& visibility = Context::Globals::EditPlayerVisibility();
        const auto plotIndex = Context::Globals::GetMap()->GetPlotIndex(GetHospitalityCityLocation());
        visibility.ChangeRadiusVisibilityCount(GetToPlayer(), plotIndex, 1, 0);
    } else if (GetType() == Types::Type::FIRST_MEET_NO_MANS_INFO_EXCHANGE) {
        Context::Globals::EditPlayer(GetToPlayer()).EditDiplomacy().SetHadFriendlyMeeting(GetFromPlayer(), true);
        Context::Globals::EditPlayer(GetFromPlayer()).EditDiplomacy().SetHadFriendlyMeeting(GetToPlayer(), true);

        auto& visibility = Context::Globals::EditPlayerVisibility();
        const auto* fromCapital = Context::Globals::GetPlayer(GetFromPlayer()).GetCities().GetCapitalCity();
        if (fromCapital) {
            const auto plotIndex = fromCapital->GetPlot()->GetIndex();
            visibility.ChangeRadiusVisibilityCount(GetToPlayer(), plotIndex, 1, 0);
        }

        const auto* toCapital = Context::Globals::GetPlayer(GetToPlayer()).GetCities().GetCapitalCity();
        if (toCapital) {
            const auto plotIndex = toCapital->GetPlot()->GetIndex();
            visibility.ChangeRadiusVisibilityCount(GetFromPlayer(), plotIndex, 1, 0);
        }
    }
}

// Linux XP2 RVA 0x291a0a0
void FirstMeeting::ToVariants(ParameterMap& kMap, const Session::Instance* pkSession) const {
    Instance::ToVariants(kMap, pkSession);
    kMap.SetVariant(0xa005ae08, m_HospitalityCityCoord,
                    Data::VariantValueType::dvt_Coord2DInt32, 0x01000000);
}

// Linux XP2 RVA 0x291a0e0
void FirstMeeting::FromVariants(const ParameterMap& kMap) {
    Instance::FromVariants(kMap);
    if (const auto* value = kMap.FindVariant(0xa005ae08)) {
        const PlotCoord coord(*value->GetAs<PlotCoord>());
        m_HospitalityCityCoord = coord;
    }
}

// Linux XP2 RVA 0x291a240
Instance* FirstMeeting::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_FirstMeeting.cpp"),
        203, 51, 0) FirstMeeting(eStatementTypeID);
}

// Linux XP2 RVA 0x291a160
bool FirstMeeting::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291a170
bool FirstMeeting::IsValid() const { return true; }

// Linux XP2 RVA 0x2919e10
FirstMeeting* FirstMeeting::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<FirstMeeting*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291a2f0
void FirstMeeting::Register() {
    Manager::Register(Types::Type::FIRST_MEET_NEAR_INITIATOR, &FirstMeeting::Create);
    Manager::Register(Types::Type::FIRST_MEET_NO_MANS, &FirstMeeting::Create);
    Manager::Register(Types::Type::FIRST_MEET_NO_MANS_INFO_EXCHANGE, &FirstMeeting::Create);
    Manager::Register(Types::Type::FIRST_MEET_NEAR_RECIPIENT, &FirstMeeting::Create);
    Manager::Register(Types::Type::FIRST_MEET_VISIT_RECIPIENT, &FirstMeeting::Create);
}

// Linux XP2 RVA 0x291a130
Instance* FirstMeeting::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType, Instance* pkDestination) const {
    auto* response = static_cast<FirstMeeting*>(Instance::MakeResponse(eResponseType, eSubType, pkDestination));
    response->m_HospitalityCityCoord = m_HospitalityCityCoord;
    return response;
}

// Linux XP2 RVA 0x291a180
bool FirstMeeting::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    kMessage = Localization::Lookup("LOC_DIPLOMACY_FIRST_MEET_NOTIFICATION_MESSAGE_INITIAL");
    kSummary = Localization::Lookup("LOC_DIPLOMACY_FIRST_MEET_NOTIFICATION_SUMMARY_INITIAL");
    kSummary << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetCivilizationDescription();
    return true;
}

// Linux XP2 RVA 0x2919c20
FirstMeeting::FirstMeeting(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291a150
Action::Types::Type FirstMeeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

FirstMeeting* FirstMeeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<FirstMeeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

} // namespace GameCore::Diplomacy::Statement
