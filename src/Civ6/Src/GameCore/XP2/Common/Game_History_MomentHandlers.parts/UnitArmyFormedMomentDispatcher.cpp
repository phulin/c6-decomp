#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitArmyFormedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitArmyFormedMomentDispatcher> autoregUnitArmyFormedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCorpsFormedMomentDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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
    if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        type = static_cast<GameCore::MomentTypes>(0x789f7c18);
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, player)) return;
            type = static_cast<GameCore::MomentTypes>(0x660e4c26);
            if (HasMoment(type, player)) return;
        }
    } else {
        type = static_cast<GameCore::MomentTypes>(0x21c8f156);
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, player)) return;
            type = static_cast<GameCore::MomentTypes>(0xc533751e);
            if (HasMoment(type, player)) return;
        }
    }

    Moment moment(type, unit->GetOwner(), GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(unit->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitCorpsFormedMomentDispatcher> autoregUnitCorpsFormedMomentDispatcher;
}
