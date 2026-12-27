#include "GameCore/Governor/Instance.inl"
#include "GameCore/Game/History/GovernorAppointedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/PlotCoord.hpp"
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

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernorAppointedMomentDispatcher> autoregGovernorAppointedMomentDispatcher;
}
