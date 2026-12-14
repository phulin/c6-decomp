#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class StartEra_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22183e0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x226f080
    StartEra_XP2();
    // XP2 declaration 0x226f0c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226f0d0
    void SetDiploVP(int32_t diploVP);
    // XP2 declaration 0x22805e0
    // XP2 declaration 0x2280610
    virtual ~StartEra_XP2();
    // XP2 declaration 0x2306e20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e5a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e5d0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    int32_t m_DiploVP;  // 0x1c
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EraType;  // 0x20
};

} // namespace xp2::GameCore::Definition
