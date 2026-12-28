#pragma once
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
namespace GameCore::Diplomacy::Statement {
inline void FirstMeeting::SetHospitalityCityLocation(PlotCoord coord) { m_HospitalityCityCoord = coord; }
}
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type FirstMeeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline FirstMeeting::FirstMeeting(Types::Type eType)
    : Instance(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline PlotCoord FirstMeeting::GetHospitalityCityLocation() const { return m_HospitalityCityCoord; }
}
namespace GameCore::Diplomacy::Statement {
inline FirstMeeting* FirstMeeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<FirstMeeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
