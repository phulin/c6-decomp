#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribeForce : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e9f70
    void SetAttackForceType(const char * attackForceType);
    // XP2 declaration 0x21e9f90
    void SetSpecificTribeType(const char * specificTribeType);
    // XP2 declaration 0x21e9ff0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x22224e0
    BarbarianTribeForce();
    // XP2 declaration 0x2222560
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22788c0
    // XP2 declaration 0x2278900
    virtual ~BarbarianTribeForce();
    // XP2 declaration 0x22ada30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ae10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_AttackForceType;  // 0x18
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_SpecificTribeType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TribeType;  // 0x30
};

} // namespace xp2::GameCore::Definition
