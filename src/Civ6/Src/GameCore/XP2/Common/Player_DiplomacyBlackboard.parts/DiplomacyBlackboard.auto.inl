#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
namespace GameCore::Player {
inline const eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator> & DiplomacyBlackboard::GetAllDiplomaticModifiersFrom(GameCore::PlayerTypes opponent) const {
    return m_diplomaticModifiers[static_cast<size_t>(opponent)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPromises[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ResetBrokenPromisesOn(GameCore::PlayerTypes ePlayer) {
    m_aiBrokenPromises[static_cast<size_t>(ePlayer)] = 0;
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetKeptPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiKeptPromises[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetNoPromisesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiNoPromises[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer) const {
    return m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPledges[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ResetBrokenPledgesOn(GameCore::PlayerTypes ePlayer) {
    m_aiBrokenPledges[static_cast<size_t>(ePlayer)] = 0;
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetKeptPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiKeptPledges[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetNoPledgesOn(GameCore::PlayerTypes ePlayer) const {
    return m_aiNoPledges[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetFirstImpression(GameCore::PlayerTypes ePlayer) const {
    return m_aiFirstImpressions[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int DiplomacyBlackboard::GetBrokenPromiseTurn(GameCore::PlayerTypes ePlayer) const {
    return m_aiBrokenPromiseTurn[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & DiplomacyBlackboard::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeKeptPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiKeptPromises[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeNoPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiNoPromises[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeKeptPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiKeptPledges[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeNoPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiNoPledges[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void DiplomacyBlackboard::ChangeBrokenPledgesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiBrokenPledges[static_cast<size_t>(ePlayer)] += iDelta;
}
}
