#pragma once
#include "GameCore/Definition/EmergencyBuff.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::EmergencyBuff::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::EmergencyBuff::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyBuff::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void EmergencyBuff::SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef) { m_EmergencyRef = emergencyRef; }
}
namespace GameCore::Definition {
inline void EmergencyBuff::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * EmergencyBuff::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyBuff::GetModifierID() const { return m_ModifierID.c_str(); }
}
namespace GameCore::Definition {
inline EmergencyBuff::~EmergencyBuff() = default;
}
