#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantValueType.hpp"
#include "Platform/Memory.hpp"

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
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.cpp",
        203, 51, 0) FirstMeeting(eStatementTypeID);
}

// Linux XP2 RVA 0x291a150
Action::Types::Type FirstMeeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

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

// Linux XP2 RVA 0x291a2b0
FirstMeeting* FirstMeeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<FirstMeeting*>(Create(Types::Type::GREETING));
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

// Linux XP2 RVA 0x2919c20
FirstMeeting::FirstMeeting(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291a130
Instance* FirstMeeting::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType, Instance* pkDestination) const {
    auto* response = static_cast<FirstMeeting*>(Instance::MakeResponse(eResponseType, eSubType, pkDestination));
    response->m_HospitalityCityCoord = m_HospitalityCityCoord;
    return response;
}

// Linux XP2 RVA 0x291a350
PlotCoord FirstMeeting::GetHospitalityCityLocation() const { return m_HospitalityCityCoord; }

// Linux XP2 RVA 0x291a340
void FirstMeeting::SetHospitalityCityLocation(PlotCoord coord) { m_HospitalityCityCoord = coord; }

// Linux XP2 RVA 0x291a180
bool FirstMeeting::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    kMessage = Localization::Lookup("LOC_DIPLOMACY_FIRST_MEET_NOTIFICATION_MESSAGE_INITIAL");
    kSummary = Localization::Lookup("LOC_DIPLOMACY_FIRST_MEET_NOTIFICATION_SUMMARY_INITIAL");
    kSummary << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetCivilizationDescription();
    return true;
}

} // namespace GameCore::Diplomacy::Statement
