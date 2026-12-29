#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_Frequency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Frequency::SetOccurrencesPerGame(float occurrencesPerGame) {
    this->m_OccurrencesPerGame = occurrencesPerGame;
}
inline int32 GameCore::Definition::RandomEvent_Frequency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Frequency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Frequency::GetRealismSettingTypeHash() const {
    return m_RealismSettingTypeHash;
}
inline float GameCore::Definition::RandomEvent_Frequency::GetOccurrencesPerGame() const {
    return m_OccurrencesPerGame;
}
namespace GameCore::Definition {
inline void RandomEvent_Frequency::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Frequency::SetRealismSettingType(const char * realismSettingType) {
    if (realismSettingType) {
        m_RealismSettingType = realismSettingType;
        m_RealismSettingTypeHash = GameCore::Utilities::MakeHash(realismSettingType);
    } else {
        m_RealismSettingType.Empty();
        m_RealismSettingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Frequency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
