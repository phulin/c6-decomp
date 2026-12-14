#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Visibility : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x29fba50
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

public:
    // XP2 declaration 0x221efb0
    void SetName(const char * name);
    // XP2 declaration 0x221efd0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2277750
    static void Construct();
    // XP2 declaration 0x22777b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22777c0
    void SetIsRevealAgendas(bool revealAgendas);
    // XP2 declaration 0x2281cb0
    // XP2 declaration 0x2281ce0
    void Destruct();
    // XP2 declaration 0x229c650
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23178b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2317de0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231f2c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f2f0
    const char * GetTypeName() const;
};
}
