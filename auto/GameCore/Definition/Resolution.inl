#pragma once
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Resolution.inl"
namespace GameCore::Definition {
inline int32 Resolution::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Resolution::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Resolution::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline const char * Resolution::GetTypeName() const {
    return m_ResolutionType.c_str();
}
}
namespace GameCore::Definition {
inline void Resolution::SetIsInjectionOnly(bool injectionOnly) {
    m_InjectionOnly = injectionOnly;
}
}
namespace GameCore::Definition {
inline const char * Resolution::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Resolution::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Resolution::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    m_AiChangeCollectionReference = std::move(aiChangeCollectionReference);
}
}
namespace GameCore::Definition {
inline void Resolution::SetEffects(ResolutionEffectReferenceCollection && effects) {
    m_Effects = std::move(effects);
}
}
namespace GameCore::Definition {
inline void Resolution::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
