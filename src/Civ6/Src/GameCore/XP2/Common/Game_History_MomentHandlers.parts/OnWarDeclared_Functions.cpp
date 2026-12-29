#include "Reconstruction/inc/GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Game/History/OnWarDeclared/Functions.cpp.h"

namespace GameCore::Game::History::OnWarDeclared {

// Linux XP2 RVA 0x29e30e0
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnWarDeclared.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e3150
void HandleSignal(const Player::Instance* pkInitator,
                  const Player::Instance* pkRecipient,
                  WarTypes eWarType,
                  bool bIsJointWar) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (!pkInitator || !pkRecipient || !pkInitator->IsMajor() || !pkRecipient->IsMajor()) return;
    switch (eWarType) {
    case WarTypes::JOINT_WAR:
    case WarTypes::SURPRISE_WAR:
    case WarTypes::DEFENSIVE_PACT:
    case WarTypes::NO_WAR:
    case WarTypes::EMERGENCY_WAR:
    case WarTypes::SUZERAIN_WAR:
    case WarTypes::FORMAL_WAR:
        return;
    default:
        break;
    }
    Moment moment(MomentTypes::MOMENT_WAR_DECLARED_USING_CASUS_BELLI, pkInitator->GetID(), PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(pkRecipient->GetID()));
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_WAR, static_cast<int>(eWarType));
    history.HandleMoment(moment);
}

} // namespace GameCore::Game::History::OnWarDeclared
