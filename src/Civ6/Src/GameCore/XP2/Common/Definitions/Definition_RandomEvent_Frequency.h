#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_Frequency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RandomEventTypeHash;
    uint32 m_RealismSettingTypeHash;
    float m_OccurrencesPerGame;
    ::String::Basic m_RandomEventType;
    ::String::Basic m_RealismSettingType;
public:
    // XP2 declaration 0x2245df0
    RandomEvent_Frequency() = default;
    // XP2 declaration 0x227f680
    // XP2 declaration 0x227f6b0
    RandomEvent_Frequency(const GameCore::Definition::RandomEvent_Frequency &);
    RandomEvent_Frequency(GameCore::Definition::RandomEvent_Frequency &&);
    GameCore::Definition::RandomEvent_Frequency & operator=(const GameCore::Definition::RandomEvent_Frequency &);
    GameCore::Definition::RandomEvent_Frequency & operator=(GameCore::Definition::RandomEvent_Frequency &&);
    // XP2 declaration 0x229cc10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2245e50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9940
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x29aabb0
    float GetOccurrencesPerGame() const;
    // XP2 declaration 0x2245e60
    void SetOccurrencesPerGame(float occurrencesPerGame);
    const char * GetRandomEventType() const;
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209230
    void SetRandomEventType(const char * randomEventType);
    const char * GetRealismSettingType() const;
    // XP2 declaration 0x29aaba0
    uint32 GetRealismSettingTypeHash() const;
    // XP2 declaration 0x2209270
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x231dab0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Frequency; }

namespace GameCore::Definition {

class RandomEvent_FrequencyCollectionBuilder {
public:
    // XP2 declaration 0x22092b0
    static GameCore::Definition::RandomEvent_Frequency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209370
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209380
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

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
