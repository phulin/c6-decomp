#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasRiver : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetTier(std::int32_t tier);
    void SetCivilizationReference(const Civilization* civilizationReference);

    void SetCivilizationType(const char * civilizationType);
    StartBiasRiver();
    virtual ~StartBiasRiver();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    [[nodiscard]] const Civilization* civilization_reference() const;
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
