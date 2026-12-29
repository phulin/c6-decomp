#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_ImprovementPlacement final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    uint32 m_RandomEventTypeHash;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x2245e70
    RandomEvent_ImprovementPlacement() = default;
    // XP2 declaration 0x227f6d0
    // XP2 declaration 0x227f700
    RandomEvent_ImprovementPlacement(const GameCore::Definition::RandomEvent_ImprovementPlacement &);
    RandomEvent_ImprovementPlacement(GameCore::Definition::RandomEvent_ImprovementPlacement &&);
    GameCore::Definition::RandomEvent_ImprovementPlacement & operator=(const GameCore::Definition::RandomEvent_ImprovementPlacement &);
    GameCore::Definition::RandomEvent_ImprovementPlacement & operator=(GameCore::Definition::RandomEvent_ImprovementPlacement &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245ed0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9c40
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2974e50
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2209390
    void SetImprovementType(const char * improvementType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2974e40
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x22093d0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231dae0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_ImprovementPlacement; }

namespace GameCore::Definition {

class RandomEvent_ImprovementPlacementCollectionBuilder {
public:
    // XP2 declaration 0x2209410
    static GameCore::Definition::RandomEvent_ImprovementPlacement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22094b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22094c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2974e40
inline uint32 GameCore::Definition::RandomEvent_ImprovementPlacement::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2974e50
inline uint32 GameCore::Definition::RandomEvent_ImprovementPlacement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_ImprovementPlacement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_ImprovementPlacement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomEvent_ImprovementPlacement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_ImprovementPlacement::SetRandomEventType(const char * randomEventType) {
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
inline void RandomEvent_ImprovementPlacement::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
