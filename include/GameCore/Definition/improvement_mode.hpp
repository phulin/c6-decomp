#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_MODE : public IProperties {
public:
    std::string m_ImprovementType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_Corporation{};

    // Linux XP2 RVA 0x223c090
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22de9b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x264cab0
    [[nodiscard]] bool IsCorporation() const { return m_Corporation; }
    // Linux XP2 RVA 0x223c0a0
    void SetIsCorporation(bool corporation) { m_Corporation = corporation; }
    // Linux XP2 RVA 0x223c0b0
    void SetIsIndustry(bool industry) { m_Industry = industry; }

    bool m_Industry{};

    // Linux XP2 RVA 0x264caa0
    [[nodiscard]] bool IsIndustry() const { return m_Industry; }

    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x22deee0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223c050
    static void Construct();
    // XP2 declaration 0x227d720
    // XP2 declaration 0x227d750
    void Destruct();
    // XP2 declaration 0x231cab0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
