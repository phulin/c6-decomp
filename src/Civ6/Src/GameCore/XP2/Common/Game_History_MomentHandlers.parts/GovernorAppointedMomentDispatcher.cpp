#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernorAppointedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/Game/History/GovernorAppointedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6340
bool GovernorAppointedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernorAppointed,
               Message::Slot(this, &GovernorAppointedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e63b0
void GovernorAppointedMomentDispatcher::OnSignal(const Governor::Instance* governor) {
    if (!governor) return;

    const PlayerTypes player = governor->GetOwner();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    const auto& playerGovernors = Player::Governors::Get(player);

    for (const auto* definition : definitions) {
        const auto governorType = static_cast<GovernorTypes>(definition->GetCollectionIndex());
        bool cannotAssign = false;
        for (const auto* restriction : Definitions::GetGovernorCannotAssignDefinitions()) {
            if (restriction && restriction->GetGovernorTypeHash() == definition->GetGovernorTypeHash() &&
                restriction->IsCannotAssign()) {
                cannotAssign = true;
                break;
            }
        }

        if (cannotAssign) continue;
        if (playerGovernors.CanEverAppointGovernor(governorType) &&
            !playerGovernors.HasGovernor(governorType)) {
            return;
        }
    }

    const auto momentType = MomentTypes::MOMENT_GOVERNOR_ALL_APPOINTED_FIRST;
    if (HasMoment(momentType, player)) return;

    Moment moment(momentType, player, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GOVERNOR,
                        static_cast<int>(governor->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernorAppointedMomentDispatcher> autoregGovernorAppointedMomentDispatcher;
}
