#include "GameCore/Game/History/HeroCreated.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/HeroCreated.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e34a0
bool HeroCreated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroCreated,
               Message::Slot(this, &HeroCreated::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3510
void HeroCreated::OnSignal(GameCore::Unit::Instance* pkUnit,
                           GameCore::HeroClassTypes eHeroClass) {
    if (!pkUnit) return;

    const auto* heroClass =
        Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    if (!heroClass) return;

    Player::Instance& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const Player::Stats& stats = player.GetStats();
    const int numConstructed = stats.GetNumUnitsConstructed(
        static_cast<UnitTypes>(heroClass->GetUnitReference()->GetCollectionIndex()));

    {
        MomentTypes momentType;
        if (numConstructed > 0) {
            const MomentTypes firstMoment = static_cast<MomentTypes>(0x29e380a0);
            momentType = HasMoment(firstMoment, player.GetID())
                             ? static_cast<MomentTypes>(0xf2084e48)
                             : firstMoment;
        } else {
            const MomentTypes firstMoment = MomentTypes::MOMENT_HERO_CREATED_FIRST;
            momentType = HasMoment(firstMoment, player.GetID())
                             ? MomentTypes::MOMENT_HERO_CREATED
                             : firstMoment;
        }

        Moment moment(momentType, player.GetID(), pkUnit->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_HERO_CLASS,
                            static_cast<int>(eHeroClass));
        HandleMoment(moment);
    }

    if (pkUnit->GetDomain() != DomainTypes::DOMAIN_SEA) return;

    const MomentTypes firstSeaMoment = static_cast<MomentTypes>(0x1269d6e0);
    MomentTypes seaMomentType = firstSeaMoment;
    if (HasMoment(firstSeaMoment, PlayerTypes::NO_PLAYER)) {
        if (HasMoment(firstSeaMoment, player.GetID())) return;

        seaMomentType = static_cast<MomentTypes>(0x08ac7f62);
        if (HasMoment(seaMomentType, player.GetID())) return;
    }

    Moment seaMoment(seaMomentType, player.GetID(), pkUnit->GetLocation());
    seaMoment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                           static_cast<int>(pkUnit->GetType()));
    seaMoment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                           static_cast<int>(player.GetEra()));
    HandleMoment(seaMoment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::HeroCreated> autoregHeroCreated;
}
