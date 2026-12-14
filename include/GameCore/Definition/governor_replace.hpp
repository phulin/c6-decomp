#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorReplace : public IProperties {
public:
    const Governor* m_BaseGovernorReference{};

    // Linux XP2 RVA 0x2b0d5b0
    [[nodiscard]] const Governor* GetBaseGovernorReference() const { return m_BaseGovernorReference; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b0d5c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

public:
    // XP2 declaration 0x21fbfe0
    void SetReplacesGovernorType(const char * replacesGovernorType);
    // XP2 declaration 0x21fc000
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    // XP2 declaration 0x22373d0
    static void Construct();
    // XP2 declaration 0x2237430
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cae0
    // XP2 declaration 0x227cb10
    void Destruct();
    // XP2 declaration 0x2295ae0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295b00
    void SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference);
    // XP2 declaration 0x2295b30
    void SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference);
    // XP2 declaration 0x22d74f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
