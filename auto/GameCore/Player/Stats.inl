#pragma once
#include "GameCore/Player/Stats.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Stats.hpp"
namespace GameCore::Player {
inline int Stats::GetMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer) const {
    return m_aCityStateWarCounts.get()[static_cast<size_t>(otherPlayer)];
}
}
namespace GameCore::Player {
inline int Stats::GetBarbariansKilled() const {
    return m_iBarbariansKilled.get();
}
}
namespace GameCore::Player {
inline int Stats::GetBarbarianCampsCleared() const {
    return m_iBarbarianCampsCleared.get();
}
}
namespace GameCore::Player {
inline int Stats::GetWMDCityHits() const noexcept {
    return m_iWMDCityHits.get();
}
}
namespace GameCore::Player {
inline int Stats::GetNumCitiesAnnexed() const {
    return m_iCitiesAnnexed.get();
}
}
namespace GameCore::Player {
inline int Stats::GetNumCitiesRevolted() const {
    return m_iCitiesRevolted.get();
}
}
namespace GameCore::Player {
inline void Stats::ChangeBarbarianCampsCleared(int iDelta) {
    m_iBarbarianCampsCleared = m_iBarbarianCampsCleared.get() + iDelta;
}
}
namespace GameCore::Player {
inline int Stats::GetNumCivicsCompleted() const {
    return GetNumCivicsCulturevated();
}
}
namespace GameCore::Player {
inline void Stats::ChangeBarbariansKilled(int iDelta) {
    m_iBarbariansKilled = m_iBarbariansKilled.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Stats::ChangeNumPillagedTiles(int iDelta) {
    m_iTilesPillaged = m_iTilesPillaged.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Stats::ChangeMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer, int delta) {
    m_aCityStateWarCounts.edit()[static_cast<size_t>(otherPlayer)] += delta;
}
}
namespace GameCore::Player {
inline void Stats::ChangePlayerRevived(GameCore::PlayerTypes otherPlayer, bool newData) {
    m_aPlayersRevived.edit()[static_cast<size_t>(otherPlayer)] = newData;
}
}
namespace GameCore::Player {
inline bool Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    return m_aPlayersRevived.get()[static_cast<size_t>(otherPlayer)] != 0;
}
}
inline int GameCore::Player::Stats::GetNumtTilesPillaged() const { return m_iTilesPillaged.get(); }
