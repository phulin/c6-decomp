#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/HeroExpired.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace GameCore::Game::History {
inline void HeroExpired::OnSignal(GameCore::Unit::Instance* pkUnit,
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
}
