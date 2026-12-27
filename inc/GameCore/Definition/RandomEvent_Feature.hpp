#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_Feature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    uint32 m_RandomEventTypeHash;
    ::String::Basic m_FeatureType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x2245d80
    RandomEvent_Feature() = default;
    // XP2 declaration 0x227f630
    // XP2 declaration 0x227f660
    virtual ~RandomEvent_Feature();
    RandomEvent_Feature(const GameCore::Definition::RandomEvent_Feature &);
    RandomEvent_Feature(GameCore::Definition::RandomEvent_Feature &&);
    GameCore::Definition::RandomEvent_Feature & operator=(const GameCore::Definition::RandomEvent_Feature &);
    GameCore::Definition::RandomEvent_Feature & operator=(GameCore::Definition::RandomEvent_Feature &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245de0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9640
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x29749e0
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x22090f0
    void SetFeatureType(const char * featureType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x29749d0
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209130
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231da80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
