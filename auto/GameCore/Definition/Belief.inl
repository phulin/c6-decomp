#pragma once
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::Belief::GetTypeHash() const {
    return m_BeliefTypeHash;
}
inline uint32 GameCore::Definition::Belief::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::Belief::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Belief::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Belief::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Belief::GetBeliefClassTypeHash() const {
    return m_BeliefClassTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::BeliefClass * Belief::GetBeliefClassTypeReference() const { return m_BeliefClassTypeReference; }
}
namespace GameCore::Definition {
inline const char * Belief::GetBeliefType() const { return m_BeliefType.c_str(); }
}
namespace GameCore::Definition {
inline void Belief::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Belief::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Belief::SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference) { m_BeliefClassTypeReference = beliefClassTypeReference; }
}
namespace GameCore::Definition {
inline void Belief::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Belief::GetTypeName() const { return m_BeliefType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Belief::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline Belief::~Belief() = default;
}
