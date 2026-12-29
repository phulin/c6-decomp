#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::EmergencyText::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::EmergencyText::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyText::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::EmergencyText::GetTypeHash() const {
    return m_TypeHash;
}
namespace GameCore::Definition {
inline void EmergencyText::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyText::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * EmergencyText::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyText::GetDescriptionShorter() const {
    return m_DescriptionShorter.IsValid() ? m_DescriptionShorter.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyText::GetFlavor() const {
    return m_Flavor.IsValid() ? m_Flavor.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyText::GetExtraEffects() const {
    return m_ExtraEffects.IsValid() ? m_ExtraEffects.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyText::GetExtraRewards() const {
    return m_ExtraRewards.IsValid() ? m_ExtraRewards.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
