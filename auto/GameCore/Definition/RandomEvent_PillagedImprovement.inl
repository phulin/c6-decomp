#pragma once
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
inline RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement() = default;
}
