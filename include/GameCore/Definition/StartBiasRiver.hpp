#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasRiver : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2217e80
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x226ea10
    StartBiasRiver();
    // XP2 declaration 0x226ea50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226ea60
    void SetTier(int32_t tier);
    // XP2 declaration 0x22804f0
    // XP2 declaration 0x2280520
    virtual ~StartBiasRiver();
    // XP2 declaration 0x228a920
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2305ac0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2305ff0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e4b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e4e0
    const char * GetTypeName() const;
    // XP2 declaration 0x2321050
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);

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
