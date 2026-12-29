#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void EmergencyBuff::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyBuff::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
        m_ModifierIDHash = GameCore::Utilities::MakeHash(modifierID);
    } else {
        m_ModifierID.Empty();
        m_ModifierIDHash = 0;
    }
}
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
}
