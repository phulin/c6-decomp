#include "Reconstruction/inc/GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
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

} // namespace GameCore::Game::History::OnPlayersMet
