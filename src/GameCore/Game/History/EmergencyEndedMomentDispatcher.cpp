#include "GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/EmergencyEndedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5ba0
bool EmergencyEndedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnEmergencyEnded,
               Message::Slot(this, &EmergencyEndedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5c10
void EmergencyEndedMomentDispatcher::OnSignal(
        GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency,
        int iStartingTurn) {
    if (!Context::Globals::GetGame()) return;

    auto&& v_ = Emergency::Manager::Get();
    const auto* emergency = v_.GetEmergency(
        eTarget, eEmergency, iStartingTurn);
    if (!emergency) return;

    const auto* alliance = Definitions::GetEmergencyAllianceDefinitions().Find(
        static_cast<uint32_t>(eEmergency));
    if (!alliance) return;

    const auto* xp2Alliance = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        alliance->GetEmergencyTypeHash());
    if (!xp2Alliance || !xp2Alliance->IsHostile()) return;

    if (!emergency->IsGoalCompleted()) {
        Moment moment(MomentTypes::MOMENT_EMERGENCY_WON_AS_TARGET,
                      emergency->GetTarget(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_EMERGENCY,
                            static_cast<int>(eEmergency));
        HandleMoment(moment);
    } else {
        for (auto member = emergency->GetMemberPlayers();
             member != emergency->GetMemberPlayersEnd(); ++member) {
            if (!member) continue;

            Moment moment(MomentTypes::MOMENT_EMERGENCY_WON_AS_MEMBER,
                          *member, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_EMERGENCY,
                                static_cast<int>(eEmergency));
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                static_cast<int>(emergency->GetTarget()));
            HandleMoment(moment);
        }
    }
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::EmergencyEndedMomentDispatcher> autoregEmergencyEndedMomentDispatcher;
}
