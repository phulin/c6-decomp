#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/HeroCreated.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace GameCore::Game::History {
inline void HeroCreated::OnSignal(GameCore::Unit::Instance* pkUnit,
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
}
