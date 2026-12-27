#include "GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "au/GameCore/Game/History/OnPlayersMet/Functions.cpp.h"

namespace GameCore::Game::History::OnPlayersMet {

// Linux XP2 RVA 0x29e2990
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlayersMet.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e2a00
void HandleSignal(const Player::Instance* pkFirstPlayer, const Player::Instance* pkSecondPlayer) {
    if (WorldBuilder::Manager::GetInstance().IsActive() || WorldBuilder::Manager::GetInstance().IsGenerating())
        return;
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (pkFirstPlayer && pkSecondPlayer && pkFirstPlayer->IsMajor() && pkSecondPlayer->IsMajor()) {
        auto firstType = MomentTypes::MOMENT_PLAYER_MET_MAJOR;
        auto secondType = MomentTypes::MOMENT_PLAYER_MET_MAJOR;
        bool firstMetAll = false;
        bool secondMetAll = false;
        bool anotherMetAll = false;
        for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!player) continue;
            bool metAll = true;
            for (auto id : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
                if (player->GetID() != id && !player->GetDiplomacy().HasMet(id)) {
                    metAll = false;
                    break;
                }
            }
            if (metAll) {
                if (player->GetID() == pkFirstPlayer->GetID())
                    firstMetAll = true;
                else if (player->GetID() == pkSecondPlayer->GetID())
                    secondMetAll = true;
                else
                    anotherMetAll = true;
            }
        }

        if (firstMetAll)
            firstType = anotherMetAll ? MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS
                                      : MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS_FIRST_IN_WORLD;
        if (secondMetAll)
            secondType = anotherMetAll ? MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS
                                       : MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS_FIRST_IN_WORLD;

        Moment first(firstType, pkFirstPlayer->GetID(), PlotCoord());
        first.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(pkSecondPlayer->GetID()));
        history.HandleMoment(first);
        Moment second(secondType, pkSecondPlayer->GetID(), PlotCoord());
        second.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(pkFirstPlayer->GetID()));
        history.HandleMoment(second);
    }
}

// Linux XP2 RVA 0x29e2d20
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPlayersMet.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnPlayersMet
