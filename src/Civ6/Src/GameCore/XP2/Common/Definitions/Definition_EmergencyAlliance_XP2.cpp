#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyAlliance_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Clear();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char * uIBackgroundPrefix) {
    if (uIBackgroundPrefix) m_UIBackgroundPrefix = uIBackgroundPrefix;
    else m_UIBackgroundPrefix.Clear();
}

// Linux XP2 RVA 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char * uIType) {
    if (uIType) {
        m_UIType = uIType;
        m_UITypeHash = GameCore::Utilities::MakeHash(uIType);
    } else {
        m_UIType.Clear();
        m_UITypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bbf0
const char * EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/EmergencyAlliance_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f63d0
GameCore::Definition::EmergencyAlliance_XP2 * EmergencyAlliance_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231550
    auto* row = new EmergencyAlliance_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEmergencyType(nullptr);
    } else {
        row->SetEmergencyType(query->GetText(1));
    }
    row->SetIsHostile(query->GetBool(2));
    row->SetIsNoCongress(query->GetBool(3));
    row->SetIsNoTarget(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUIBackgroundPrefix(nullptr);
    } else {
        row->SetUIBackgroundPrefix(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUIType(nullptr);
    } else {
        row->SetUIType(query->GetText(6));
    }
    return row;
}

} // namespace GameCore::Definition
