#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class CivilizationTrait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f0130
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21f0170
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x222a7f0
    CivilizationTrait();
    // XP2 declaration 0x222a850
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a0f0
    // XP2 declaration 0x227a120
    virtual ~CivilizationTrait();
    // XP2 declaration 0x22b8b20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b430
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x263d5b0
    const char * GetTraitType() const;
    // XP2 declaration 0x263d600
    const char * GetCivilizationType() const;
    // XP2 declaration 0x263d680
    uint32_t GetTraitTypeHash() const;
    // XP2 declaration 0x263d6a0
    uint32_t GetCivilizationTypeHash() const;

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
