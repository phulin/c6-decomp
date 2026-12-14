#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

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
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivilizationTypeHash;  // 0x18
    int32_t m_Tier;  // 0x1c
    String::Basic m_CivilizationType;  // 0x20
    const GameCore::Definition::Civilization * m_CivilizationReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
