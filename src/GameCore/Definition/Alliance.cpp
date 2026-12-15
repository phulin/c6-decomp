#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
    m_AllianceTypeHash = allianceType ? GameCore::Utilities::MakeHash(allianceType) : 0;
}

// Linux XP2 RVA 0x21e8e50
void Alliance::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e8e70
void Alliance::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2221860
Alliance::Alliance() = default;

// Linux XP2 RVA 0x2278570
// Linux XP2 RVA 0x22785b0
Alliance::~Alliance() = default;

// Linux XP2 RVA 0x231ab90
void Alliance::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c0b0
const char* Alliance::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2112910
    [[nodiscard]] std::int32_t Alliance::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22218f0
    void Alliance::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22aa2a0
    void Alliance::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x208ebd0
    [[nodiscard]] std::uint32_t Alliance::GetAllianceTypeHash() const { return m_AllianceTypeHash; }

    // Linux XP2 RVA 0x2283240
    void Alliance::SetActionCollection(DiplomaticActionReferenceCollection&& actionCollection) { m_ActionCollection = std::move(actionCollection); }

    // Linux XP2 RVA 0x231abc0
    [[nodiscard]] const char* Alliance::GetTypeName() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    // Linux XP2 RVA 0x206de60
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticAction>& Alliance::GetActionCollection() const { return m_ActionCollection; }

    // Linux XP2 RVA 0x2104270
    [[nodiscard]] const char* Alliance::GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    // Linux XP2 RVA 0x208ed30
    [[nodiscard]] std::uint32_t Alliance::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2082e90
    [[nodiscard]] std::uint32_t Alliance::GetTypeHash() const { return m_AllianceTypeHash; }

}
