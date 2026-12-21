#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Alliance.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2082e90
uint32 GameCore::Definition::Alliance::GetTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x208ebd0
uint32 GameCore::Definition::Alliance::GetAllianceTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x208ed30
uint32 GameCore::Definition::Alliance::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2112910
int32 GameCore::Definition::Alliance::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22218f0
void GameCore::Definition::Alliance::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22aa2a0
void GameCore::Definition::Alliance::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2104270
const char * Alliance::GetAllianceType() const { return m_AllianceType.IsValid() ? m_AllianceType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
    m_AllianceTypeHash = allianceType ? GameCore::Utilities::MakeHash(allianceType) : 0;
}

// Linux XP2 RVA 0x21e8e50
void Alliance::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21e8e70
void Alliance::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231ab90
void Alliance::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231abc0
const char * Alliance::GetTypeName() const { return m_AllianceType ? m_AllianceType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x295c0b0
const char * Alliance::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2221860
Alliance::Alliance() = default;

// Linux XP2 RVA 0x2278570
// Linux XP2 RVA 0x22785b0
Alliance::~Alliance() = default;

// Linux XP2 RVA 0x206de60
const DiplomaticActionReferenceCollection & Alliance::GetActionCollection() const {
    return m_ActionCollection;
}

// Linux XP2 RVA 0x2283240
void Alliance::SetActionCollection(DiplomaticActionReferenceCollection && actionCollection) {
    m_ActionCollection = std::move(actionCollection);
}

} // namespace GameCore::Definition
