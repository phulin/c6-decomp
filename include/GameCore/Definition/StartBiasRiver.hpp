#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasRiver : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228a920
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226ea50
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2305ac0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2305ff0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivilizationTypeHash; }
    // Linux XP2 RVA 0x226ea60
    void SetTier(std::int32_t tier) { m_Tier = tier; }
    // Linux XP2 RVA 0x2321050
    void SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }

    void SetCivilizationType(const char * civilizationType);
    StartBiasRiver();
    virtual ~StartBiasRiver();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    [[nodiscard]] const Civilization* civilization_reference() const { return m_CivilizationReference; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::int32_t m_Tier;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    const Civilization* m_CivilizationReference;  // 0x28
};

} // namespace GameCore::Definition
