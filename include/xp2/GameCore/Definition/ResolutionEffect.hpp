#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ResolutionEffect : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2215020
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2215040
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x226b470
    ResolutionEffect();
    // XP2 declaration 0x226b4d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226b4e0
    void SetResolutionEffectId(int32_t resolutionEffectId);
    // XP2 declaration 0x226b4f0
    void SetWhichEffect(int32_t whichEffect);
    // XP2 declaration 0x227fad0
    // XP2 declaration 0x227fb00
    virtual ~ResolutionEffect();
    // XP2 declaration 0x22fc990
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x231f590
    int32_t GetDatabaseRowId() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_ResolutionEffectId;  // 0x18
    int32_t m_WhichEffect;  // 0x1c
    String::Basic m_ModifierId;  // 0x20
    String::Basic m_ResolutionType;  // 0x28
};

} // namespace xp2::GameCore::Definition
