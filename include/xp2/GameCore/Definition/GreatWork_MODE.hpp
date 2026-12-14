#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_MODE : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fdf80
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fdfc0
    void SetRequiredGovernor(const char * requiredGovernor);
    // XP2 declaration 0x2239360
    GreatWork_MODE();
    // XP2 declaration 0x22393c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cff0
    // XP2 declaration 0x227d020
    virtual ~GreatWork_MODE();
    // XP2 declaration 0x22d98a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c830
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkTypeHash;  // 0x18
    uint32_t m_RequiredGovernorHash;  // 0x1c
    String::Basic m_GreatWorkType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiredGovernor;  // 0x28
};

} // namespace xp2::GameCore::Definition
