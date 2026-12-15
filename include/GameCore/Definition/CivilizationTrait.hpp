#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class CivilizationTrait : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetCivilizationTypeHash() const;
    [[nodiscard]] std::uint32_t GetTraitTypeHash() const;

    void SetCivilizationType(const char * civilizationType);
    void SetTraitType(const char * traitType);
    CivilizationTrait();
    virtual ~CivilizationTrait();
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetTraitType() const;
    const char * GetCivilizationType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::uint32_t m_TraitTypeHash;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    std::string m_TraitType;  // 0x28
};

} // namespace GameCore::Definition
