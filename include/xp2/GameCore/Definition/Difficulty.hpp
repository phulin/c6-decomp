#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Difficulty : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f2280
    void SetDifficultyType(const char * difficultyType);
    // XP2 declaration 0x21f22c0
    void SetName(const char * name);
    // XP2 declaration 0x222b7e0
    Difficulty();
    // XP2 declaration 0x222b840
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a5e0
    // XP2 declaration 0x227a610
    virtual ~Difficulty();
    // XP2 declaration 0x2282f50
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22bd380
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b780
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x26db250
    const char * GetDifficultyType() const;
    // XP2 declaration 0x295c0a0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DifficultyTypeHash;  // 0x18
    String::Basic m_DifficultyType;  // 0x20
    String::Basic m_Name;  // 0x28
};

} // namespace xp2::GameCore::Definition
