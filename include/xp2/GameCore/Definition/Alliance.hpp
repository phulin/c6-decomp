#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Alliance : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x208ebd0
    uint32_t GetAllianceTypeHash() const;
    // XP2 declaration 0x2112910
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21e8dd0
    void SetAllianceType(const char * allianceType);
    // XP2 declaration 0x21e8e50
    void SetDescription(const char * description);
    // XP2 declaration 0x21e8e70
    void SetName(const char * name);
    // XP2 declaration 0x2221860
    Alliance();
    // XP2 declaration 0x22218f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278570
    // XP2 declaration 0x22785b0
    virtual ~Alliance();
    // XP2 declaration 0x2283240
    void SetActionCollection(GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
    // XP2 declaration 0x22aa2a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ab90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295c0b0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AllianceTypeHash;  // 0x18
    String::Basic m_Description;  // 0x20
    String::Basic m_Name;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AllianceType;  // 0x30
    GameCore::Definition::DiplomaticActionReferenceCollection m_ActionCollection;  // 0x40
};

} // namespace xp2::GameCore::Definition
