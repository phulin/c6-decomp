#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~RandomEvent_Frequency();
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
