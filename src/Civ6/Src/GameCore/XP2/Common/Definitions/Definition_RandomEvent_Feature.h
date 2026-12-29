#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Feature; }

namespace GameCore::Definition {

class RandomEvent_FeatureCollectionBuilder {
public:
    // XP2 declaration 0x2209170
    static GameCore::Definition::RandomEvent_Feature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209220
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Feature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Feature::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_Feature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Feature::SetRandomEventType(const char * randomEventType) {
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
inline void RandomEvent_Feature::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
