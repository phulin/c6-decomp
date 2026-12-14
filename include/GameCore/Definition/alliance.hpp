#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Alliance : public IProperties {
public:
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

};
}
