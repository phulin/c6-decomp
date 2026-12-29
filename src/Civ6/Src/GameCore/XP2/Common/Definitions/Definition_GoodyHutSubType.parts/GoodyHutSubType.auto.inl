#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GoodyHutSubType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GoodyHutSubType::SetIsExperience(bool experience) {
    this->m_Experience = experience;
}
inline void GameCore::Definition::GoodyHutSubType::SetHeal(int32 heal) {
    this->m_Heal = heal;
}
inline void GameCore::Definition::GoodyHutSubType::SetIsMinOneCity(bool minOneCity) {
    this->m_MinOneCity = minOneCity;
}
inline void GameCore::Definition::GoodyHutSubType::SetIsRelic(bool relic) {
    this->m_Relic = relic;
}
inline void GameCore::Definition::GoodyHutSubType::SetIsRequiresUnit(bool requiresUnit) {
    this->m_RequiresUnit = requiresUnit;
}
inline void GameCore::Definition::GoodyHutSubType::SetIsTrader(bool trader) {
    this->m_Trader = trader;
}
inline void GameCore::Definition::GoodyHutSubType::SetTurn(int32 turn) {
    this->m_Turn = turn;
}
inline void GameCore::Definition::GoodyHutSubType::SetIsUpgradeUnit(bool upgradeUnit) {
    this->m_UpgradeUnit = upgradeUnit;
}
inline void GameCore::Definition::GoodyHutSubType::SetWeight(int32 weight) {
    this->m_Weight = weight;
}
inline int32 GameCore::Definition::GoodyHutSubType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GoodyHutSubType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GoodyHutSubType::GetTypeHash() const {
    return m_SubTypeGoodyHutHash;
}
inline int32 GameCore::Definition::GoodyHutSubType::GetTurn() const {
    return m_Turn;
}
inline bool GameCore::Definition::GoodyHutSubType::IsMinOneCity() const {
    return m_MinOneCity;
}
inline bool GameCore::Definition::GoodyHutSubType::IsUpgradeUnit() const {
    return m_UpgradeUnit;
}
inline bool GameCore::Definition::GoodyHutSubType::IsExperience() const {
    return m_Experience;
}
inline int32 GameCore::Definition::GoodyHutSubType::GetHeal() const {
    return m_Heal;
}
inline bool GameCore::Definition::GoodyHutSubType::IsRelic() const {
    return m_Relic;
}
inline bool GameCore::Definition::GoodyHutSubType::IsTrader() const {
    return m_Trader;
}
inline uint32 GameCore::Definition::GoodyHutSubType::GetSubTypeGoodyHutHash() const {
    return m_SubTypeGoodyHutHash;
}
inline bool GameCore::Definition::GoodyHutSubType::IsRequiresUnit() const {
    return m_RequiresUnit;
}
inline uint32 GameCore::Definition::GoodyHutSubType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void GoodyHutSubType::SetGoodyHut(const char * goodyHut) {
    if (goodyHut) {
        m_GoodyHut = goodyHut;
    } else {
        m_GoodyHut.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GoodyHutSubType::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
    } else {
        m_ModifierID.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GoodyHutSubType::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    if (subTypeGoodyHut) {
        m_SubTypeGoodyHut = subTypeGoodyHut;
        m_SubTypeGoodyHutHash = GameCore::Utilities::MakeHash(subTypeGoodyHut);
    } else {
        m_SubTypeGoodyHut.Empty();
        m_SubTypeGoodyHutHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GoodyHutSubType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GoodyHutSubType::GetSubTypeGoodyHut() const { return m_SubTypeGoodyHut.c_str(); }
}
namespace GameCore::Definition {
inline const char * GoodyHutSubType::GetGoodyHut() const { return m_GoodyHut.c_str(); }
}
namespace GameCore::Definition {
inline const char * GoodyHutSubType::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
