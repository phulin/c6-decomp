#include "GameCore/Game/History/UnitCorpsFormedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/UnitCorpsFormedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e78d0
bool UnitCorpsFormedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitCorpsFormed,
               Message::Slot(this, &UnitCorpsFormedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e7940
void UnitCorpsFormedMomentDispatcher::OnSignal(const GameCore::Unit::Instance* unit) {
    if (!unit) return;

    const auto player = unit->GetOwner();
    GameCore::MomentTypes type;
    if (unit->GetDomain() != GameCore::DomainTypes::DOMAIN_SEA) {
        type = static_cast<GameCore::MomentTypes>(0x21c8f156);
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, player)) return;
            type = static_cast<GameCore::MomentTypes>(0xc533751e);
            if (HasMoment(type, player)) return;
        }
    } else {
        type = static_cast<GameCore::MomentTypes>(0x789f7c18);
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, player)) return;
            type = static_cast<GameCore::MomentTypes>(0x660e4c26);
            if (HasMoment(type, player)) return;
        }
    }

    Moment moment(type, unit->GetOwner(), GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(unit->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitCorpsFormedMomentDispatcher> autoregUnitCorpsFormedMomentDispatcher;
}
