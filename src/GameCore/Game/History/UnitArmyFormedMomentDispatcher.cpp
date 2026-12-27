#include "GameCore/Game/History/UnitArmyFormedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/UnitArmyFormedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7740
bool UnitArmyFormedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitArmyFormed,
               Message::Slot(this, &UnitArmyFormedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e77b0
void UnitArmyFormedMomentDispatcher::OnSignal(const GameCore::Unit::Instance* unit) {
    if (!unit) return;

    const GameCore::PlayerTypes owner = unit->GetOwner();
    GameCore::MomentTypes momentType;
    if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMADA_FIRST_IN_WORLD;
        if (HasMoment(momentType, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(momentType, owner)) return;
            momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMADA_FIRST;
            if (HasMoment(momentType, owner)) return;
        }
    } else {
        momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMY_FIRST_IN_WORLD;
        if (HasMoment(momentType, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(momentType, owner)) return;
            momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMY_FIRST;
            if (HasMoment(momentType, owner)) return;
        }
    }

    Moment moment(momentType, unit->GetOwner(), GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(unit->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitArmyFormedMomentDispatcher> autoregUnitArmyFormedMomentDispatcher;
}
