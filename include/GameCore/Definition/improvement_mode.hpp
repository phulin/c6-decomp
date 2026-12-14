#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_MODE : public IProperties {
public:
    bool m_Industry{};

    // Linux XP2 RVA 0x264caa0
    [[nodiscard]] bool IsIndustry() const { return m_Industry; }

    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x22deee0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

public:
    // XP2 declaration 0x2200150
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223c050
    static void Construct();
    // XP2 declaration 0x223c090
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223c0a0
    void SetIsCorporation(bool corporation);
    // XP2 declaration 0x223c0b0
    void SetIsIndustry(bool industry);
    // XP2 declaration 0x227d720
    // XP2 declaration 0x227d750
    void Destruct();
    // XP2 declaration 0x22de9b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cab0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cae0
    const char * GetTypeName() const;
    // XP2 declaration 0x264cab0
    bool IsCorporation() const;
};
}
