#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CommemorationType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2112860
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21f0590
    void SetCategoryDescription(const char * categoryDescription);
    // XP2 declaration 0x21f05f0
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x21f0630
    void SetDarkAgeBonusDescription(const char * darkAgeBonusDescription);
    // XP2 declaration 0x21f0690
    void SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription);
    // XP2 declaration 0x21f06f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x21f0750
    void SetMinimumGameEra(const char * minimumGameEra);
    // XP2 declaration 0x21f07b0
    void SetNormalAgeBonusDescription(const char * normalAgeBonusDescription);
    // XP2 declaration 0x222a990
    CommemorationType();
    // XP2 declaration 0x222aaa0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a220
    // XP2 declaration 0x227a2a0
    virtual ~CommemorationType();
    // XP2 declaration 0x228b660
    void SetCommemorationCollection(GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
    // XP2 declaration 0x228b9e0
    void SetComplimentCollection(GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
    // XP2 declaration 0x228baa0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x228bad0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x22b9970
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b4d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b500
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CommemorationTypeHash;  // 0x18
    String::Basic m_CommemorationType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MaximumGameEra;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinimumGameEra;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CategoryDescription;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_DarkAgeBonusDescription;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GoldenAgeBonusDescription;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_NormalAgeBonusDescription;  // 0x78
    GameCore::Definition::CommemorationModifiersReferenceCollection m_CommemorationCollection;  // 0x88
    GameCore::Definition::ComplimentModifiersReferenceCollection m_ComplimentCollection;  // 0xa0
    const GameCore::Definition::Era * m_MaximumGameEraReference;  // 0xb8
    const GameCore::Definition::Era * m_MinimumGameEraReference;  // 0xc0
};

} // namespace xp2::GameCore::Definition
