#pragma once
#include "GameCore/Game/History/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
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
