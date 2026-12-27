#pragma once
#include "GameCore/Player/Espionage.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/OffMapSpy.inl"
namespace GameCore::Player {
inline int Espionage::GetNumSpiesOffMap() const {
    return m_OffMapSpies.get().size();
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalOffenseBonus(int iDelta) {
    m_iGlobalOffenseBonus = m_iGlobalOffenseBonus.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalDefenseBonus(int iDelta) {
    m_iGlobalDefenseBonus = m_iGlobalDefenseBonus.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeExtraStealTechBoosts(int iDelta) {
    m_iExtraStealTechBoosts = m_iExtraStealTechBoosts.get() + iDelta;
}
}
namespace GameCore::Player {
inline int Espionage::GetGlobalOffenseBonus() const {
    return m_iGlobalOffenseBonus.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetGlobalDefenseBonus() const {
    return m_iGlobalDefenseBonus.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetExtraStealTechBoosts() const {
    return m_iExtraStealTechBoosts.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::OffMapSpy * Espionage::GetNthOffMapSpy(int iIndex) const {
    return &m_OffMapSpies.get()[iIndex];
}
}
namespace GameCore::Player {
inline int Espionage::GetSpyCapacity() const {
    return m_iSpyCapacity.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::CapturedSpyList & Espionage::GetCapturedSpies() const {
    return m_CapturedSpies.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::CapturedSpy * Espionage::GetNthCapturedSpy(int iIndex) const {
    if (iIndex < 0 || iIndex >= GetNumSpiesCaptured()) return nullptr;
    return &m_CapturedSpies.get()[iIndex];
}
}
