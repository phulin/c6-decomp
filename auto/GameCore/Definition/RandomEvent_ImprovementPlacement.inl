#pragma once
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.inl"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() = default;
}
