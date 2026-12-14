#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Alliance : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2112910
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22218f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22aa2a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x208ebd0
    [[nodiscard]] std::uint32_t GetAllianceTypeHash() const { return m_AllianceTypeHash; }
    // Linux XP2 RVA 0x2283240
    void SetActionCollection(DiplomaticActionReferenceCollection&& actionCollection) { m_ActionCollection = std::move(actionCollection); }

    // Linux XP2 RVA 0x231abc0
    [[nodiscard]] const char* GetTypeName() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    std::optional<std::string> m_AllianceType{};
    DefinitionReferenceCollection<DiplomaticAction> m_ActionCollection{};

    // Linux XP2 RVA 0x206de60
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticAction>& GetActionCollection() const { return m_ActionCollection; }
    // Linux XP2 RVA 0x2104270
    [[nodiscard]] const char* GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AllianceTypeHash{};

    // Linux XP2 RVA 0x208ed30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2082e90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AllianceTypeHash; }

    // XP2 declaration 0x21e8dd0
    void SetAllianceType(const char * allianceType);
    // XP2 declaration 0x21e8e50
    void SetDescription(const char * description);
    // XP2 declaration 0x21e8e70
    void SetName(const char * name);
    // XP2 declaration 0x2221860
    static void Construct();
    // XP2 declaration 0x2278570
    // XP2 declaration 0x22785b0
    void Destruct();
    // XP2 declaration 0x231ab90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295c0b0
    const char * GetName() const;
};
}
