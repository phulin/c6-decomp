#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::Game::History {
inline const GameCore::Game::Instance * Manager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game::History {
inline GameCore::Game::Instance * Manager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game::History {
inline void Manager::FindPlayerTopMoments(GameCore::EraTypes eGameEra, GameCore::PlayerTypes ePlayer,
                                   int iNumMoments, GameCore::Game::History::MomentList & kMoments) const {
    FindTopMoments(iNumMoments, kMoments, [eGameEra, ePlayer](const GameCore::Game::History::Moment& kMoment) {
        const GameCore::EraTypes eMomentEra = eGameEra;
        if (!(eMomentEra == kMoment.GetGameEra())) return false;
        const GameCore::PlayerTypes eMomentPlayer = ePlayer;
        return eMomentPlayer == kMoment.GetActingPlayerID();
    });
}
}
namespace GameCore::Game::History {
inline void Manager::FindRivalTopMoments(GameCore::EraTypes eGameEra, GameCore::PlayerTypes eObserver,
                                  int iNumMoments, GameCore::Game::History::MomentList & kMoments) const {
    const auto* kObserver = &GameCore::Context::Globals::GetPlayer(eObserver);
    FindTopMoments(iNumMoments, kMoments, [eGameEra, kObserver](const GameCore::Game::History::Moment& kMoment) {
        if (eGameEra != kMoment.GetGameEra()) return false;
        if (kObserver->GetID() == kMoment.GetActingPlayerID()) return false;
        return kObserver->GetDiplomacy().HasMet(kMoment.GetActingPlayerID());
    });
}
}
namespace GameCore::Game::History {
inline GameCore::Game::History::Moment * Manager::EditMomentByID(int iID) {
    if (iID >= 0 && iID < static_cast<int>(m_vkMomentList.get().size())) {
        auto& moment = m_vkMomentList.edit()[iID];
        if (moment.GetID() == iID) return &moment;
    }
    for (auto& moment : m_vkMomentList.edit())
        if (moment.GetID() == iID) return &moment;
    return nullptr;
}
}
