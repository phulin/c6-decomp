#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Continent : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f0ef0
    void SetContinentType(const char * continentType);
    // XP2 declaration 0x21f0f30
    void SetDescription(const char * description);
    // XP2 declaration 0x222b430
    Continent();
    // XP2 declaration 0x222b490
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a3d0
    // XP2 declaration 0x227a400
    virtual ~Continent();
    // XP2 declaration 0x22ba790
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b570
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b5a0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ContinentTypeHash;  // 0x18
    String::Basic m_ContinentType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x28
};

} // namespace xp2::GameCore::Definition
