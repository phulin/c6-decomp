#include "EASTL/fixed_vector.h"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x2722890
PlayerTypes Manager::GetLocalPlayer() const { return m_eLocalPlayer; }

// Linux XP2 RVA 0x27228a0
PlayerTypes Manager::GetLocalObserver() const { return m_eLocalObserver; }

// Linux XP2 RVA 0x27228e0
Instance& Manager::EditPlayer(PlayerTypes ePlayer) { return *m_aIDToPlayer[static_cast<int>(ePlayer)]; }

// Linux XP2 RVA 0x27e3f00
void Manager::UpdateLists() {
    ClearLists();
    if (m_aIDToIndex.size() < 64) return;
    for (uint i = 0; i < 64; ++i) {
        const int iIndex = m_aIDToIndex[i];
        if (iIndex < 0) continue;
        Instance* pkPlayer = m_aAllocatedPlayers[iIndex].get();
        if (!pkPlayer || !pkPlayer->IsInitialized()) continue;
        const PlayerTypes ePlayer = pkPlayer->GetID();
        if (pkPlayer->IsAlive()) {
            m_aAlivePlayers.push_back(pkPlayer);
            m_aAlivePlayerIDs.push_back(ePlayer);
            if (pkPlayer->IsMajor()) {
                m_aAliveMajorCivs.push_back(pkPlayer);
                m_aAliveMajorCivIDs.push_back(ePlayer);
            } else if (pkPlayer->IsBarbarian()) {
                m_aAliveBarbarianCivs.push_back(pkPlayer);
                m_aAliveBarbarianCivIDs.push_back(ePlayer);
            } else {
                m_aAliveMinorCivs.push_back(pkPlayer);
                m_aAliveMinorCivIDs.push_back(ePlayer);
            }
        }
        m_aWasEverAlivePlayers.push_back(pkPlayer);
        m_aWasEverAlivePlayerIDs.push_back(ePlayer);
        if (pkPlayer->IsMajor()) {
            m_aWasEverAliveMajorCivs.push_back(pkPlayer);
            m_aWasEverAliveMajorCivIDs.push_back(ePlayer);
        }
    }
}

} // namespace GameCore::Cache::Player
