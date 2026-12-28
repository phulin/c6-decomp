#pragma once
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Resolution.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Definition {
}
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
inline void Resolution::SetResolutionType(const char * resolutionType) {
    if (resolutionType) {
        m_ResolutionType = resolutionType;
        m_ResolutionTypeHash = GameCore::Utilities::MakeHash(resolutionType);
    } else {
        m_ResolutionType.Empty();
        m_ResolutionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Resolution::SetTargetKind(const char * targetKind) {
    if (targetKind) {
        m_TargetKind = targetKind;
        m_TargetKindHash = GameCore::Utilities::MakeHash(targetKind);
    } else {
        m_TargetKind.Empty();
        m_TargetKindHash = 0;
    }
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
