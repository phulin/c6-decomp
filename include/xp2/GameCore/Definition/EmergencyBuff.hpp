#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyBuff : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f65b0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f6610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f6650
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2231980
    EmergencyBuff();
    // XP2 declaration 0x2231a00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227b530
    // XP2 declaration 0x227b570
    virtual ~EmergencyBuff();
    // XP2 declaration 0x228fd70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2290c30
    void SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef);
    // XP2 declaration 0x22c65e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bc20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x272e920
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EmergencyTypeHash;  // 0x18
    uint32_t m_ModifierIDHash;  // 0x1c
    String::Basic m_EmergencyType;  // 0x20
    String::Basic m_ModifierID;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x30
    const GameCore::Definition::EmergencyAlliance * m_EmergencyRef;  // 0x40
};

} // namespace xp2::GameCore::Definition
