#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Era_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f7f40
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2232e80
    Era_XP1();
    // XP2 declaration 0x2232ed0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2232ee0
    // DWARF: void SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns);
    void SetGameEraMaximumTurns(const xp2::Type<"GameCore::Optional<int>"> & gameEraMaximumTurns);
    // XP2 declaration 0x2232ef0
    // DWARF: void SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns);
    void SetGameEraMinimumTurns(const xp2::Type<"GameCore::Optional<int>"> & gameEraMinimumTurns);
    // XP2 declaration 0x2232f00
    void SetLiberatedEnvoys(int32_t liberatedEnvoys);
    // XP2 declaration 0x227ba60
    // XP2 declaration 0x227ba90
    virtual ~Era_XP1();
    // XP2 declaration 0x22c8ca0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bdf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231be20
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    int32_t m_LiberatedEnvoys;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_GameEraMaximumTurns;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_GameEraMinimumTurns;  // 0x28
    String::Basic m_EraType;  // 0x30
};

} // namespace xp2::GameCore::Definition
