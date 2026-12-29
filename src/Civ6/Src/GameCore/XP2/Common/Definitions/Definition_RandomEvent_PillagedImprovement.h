#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_PillagedImprovement final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x22460b0
    RandomEvent_PillagedImprovement() = default;
    // XP2 declaration 0x227f820
    // XP2 declaration 0x227f850
    RandomEvent_PillagedImprovement(const GameCore::Definition::RandomEvent_PillagedImprovement &);
    RandomEvent_PillagedImprovement(GameCore::Definition::RandomEvent_PillagedImprovement &&);
    GameCore::Definition::RandomEvent_PillagedImprovement & operator=(const GameCore::Definition::RandomEvent_PillagedImprovement &);
    GameCore::Definition::RandomEvent_PillagedImprovement & operator=(GameCore::Definition::RandomEvent_PillagedImprovement &&);
    // XP2 declaration 0x229cfc0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2246110
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x29740b0
    const char * GetImprovementType() const;
    // XP2 declaration 0x2209a40
    void SetImprovementType(const char * improvementType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2209a60
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231dba0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_PillagedImprovement; }

namespace GameCore::Definition {

class RandomEvent_PillagedImprovementCollectionBuilder {
public:
    // XP2 declaration 0x2209a80
    static GameCore::Definition::RandomEvent_PillagedImprovement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209b20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209b30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_PillagedImprovement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::RandomEvent_PillagedImprovement::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_PillagedImprovement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedImprovement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedImprovement::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
    } else {
        m_RandomEventType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedImprovement::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedImprovement::GetImprovementType() const { return m_ImprovementType.c_str(); }
}
namespace GameCore::Definition {
}
