#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCreatedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Game/History/UnitCreatedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7a60
bool UnitCreatedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitCreated,
               Message::Slot(this, &UnitCreatedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e7ad0
void UnitCreatedMomentDispatcher::OnSignal(const GameCore::Unit::Instance* unit,
                                             const GameCore::City::Instance*) {
    auto* game = GameCore::Context::Globals::EditGame();
    if (!unit) return;
    if (!game) return;

    auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    if (player.IsScratch() || unit->IsLevied() || unit->IsHero()) return;

    const int type = static_cast<int>(unit->GetType());
    const auto* definition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned int>(type));
    if (!definition) return;

    if (definition->GetTraitReference()) {
        const auto civilizationType = player.GetConfiguration().GetCivilizationTypeID();
        auto&& v_ = GameCore::Definitions::GetCivilizationDefinitions();
        const auto* civilization = v_.Find(
            static_cast<unsigned int>(civilizationType));
        const auto leaderType = player.GetConfiguration().GetLeaderTypeID();
        const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(
            static_cast<unsigned int>(leaderType));
        if (civilization && leader &&
            (civilization->GetTraitCollection().Contains(definition->GetTraitReference()) ||
             leader->GetTraitCollection().Contains(definition->GetTraitReference())) &&
            !HasMomentWithData(static_cast<GameCore::MomentTypes>(0x69770679),
                               static_cast<GameCore::MomentDataTypes>(0xa136e882), type, player.GetID())) {
            Moment moment(static_cast<GameCore::MomentTypes>(0x69770679), player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            HandleMoment(moment);
        }
    }

    if (definition->GetStrategicResourceReference() &&
        player.GetUnits().CanEverTrain(static_cast<GameCore::UnitTypes>(type))) {
        const int index = static_cast<int>(
            definition->GetStrategicResourceReference()->GetCollectionIndex());
        const auto world = static_cast<GameCore::MomentTypes>(0x60c5d5f2);
        const auto personal = static_cast<GameCore::MomentTypes>(0xdcff48fb);
        const auto resourceData = static_cast<GameCore::MomentDataTypes>(0x3bda8bb9);
        const bool previous = HasMomentWithData(world, resourceData, index,
                                                static_cast<GameCore::PlayerTypes>(-1));
        auto momentType = world;
        bool create = true;
        if (previous) {
            if (HasMomentWithData(world, resourceData, index, player.GetID())) {
                create = false;
            } else if (HasMomentWithData(personal, resourceData, index, player.GetID())) {
                create = false;
            } else {
                momentType = personal;
            }
        }
        if (create) {
            Moment moment(momentType, player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            moment.SetExtraData(resourceData, index);
            HandleMoment(moment);
        }
    }

    const auto domain = unit->GetDomain();
    if (domain == static_cast<GameCore::DomainTypes>(0)) {
        const auto world = static_cast<GameCore::MomentTypes>(0x1269d6e0);
        const auto personal = static_cast<GameCore::MomentTypes>(0x08ac7f62);
        const bool previous = HasMoment(world, static_cast<GameCore::PlayerTypes>(-1));
        auto momentType = world;
        bool create = true;
        if (previous) {
            if (HasMoment(world, player.GetID())) {
                create = false;
            } else if (HasMoment(personal, player.GetID())) {
                create = false;
            } else {
                momentType = personal;
            }
        }
        if (create) {
            Moment moment(momentType, player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x4de4292b),
                                static_cast<int>(player.GetEra()));
            HandleMoment(moment);
        }
    } else if (domain == static_cast<GameCore::DomainTypes>(1)) {
        const auto world = static_cast<GameCore::MomentTypes>(0x34c90daf);
        const auto personal = static_cast<GameCore::MomentTypes>(0x3f0506ae);
        const bool previous = HasMoment(world, static_cast<GameCore::PlayerTypes>(-1));
        auto momentType = world;
        bool create = true;
        if (previous) {
            if (HasMoment(world, player.GetID())) {
                create = false;
            } else if (HasMoment(personal, player.GetID())) {
                create = false;
            } else {
                momentType = personal;
            }
        }
        if (create) {
            Moment moment(momentType, player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x4de4292b),
                                static_cast<int>(player.GetEra()));
            HandleMoment(moment);
        }
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitCreatedMomentDispatcher> autoregUnitCreatedMomentDispatcher;
}
