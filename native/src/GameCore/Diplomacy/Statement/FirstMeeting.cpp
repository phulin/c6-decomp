#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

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

} // namespace GameCore::Diplomacy::Statement
