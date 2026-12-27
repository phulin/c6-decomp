#include "GameCore/Game/History/HeroExpired.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/HeroExpired.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3730
bool HeroExpired::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroExpired,
               Message::Slot(this, &HeroExpired::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e37a0
void HeroExpired::OnSignal(GameCore::Unit::Instance* pkUnit,
                           GameCore::HeroClassTypes eHeroClass) {
    if (!pkUnit) return;

    if (!Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass)))
        return;

    Player::Instance& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const MomentTypes firstMoment = MomentTypes::MOMENT_HERO_EXPIRED_FIRST;
    const MomentTypes momentType =
        HasMoment(firstMoment, player.GetID()) ? MomentTypes::MOMENT_HERO_EXPIRED : firstMoment;

    Moment moment(momentType, player.GetID(), pkUnit->GetLocation());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_HERO_CLASS,
                        static_cast<int>(eHeroClass));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::HeroExpired> autoregHeroExpired;
}
