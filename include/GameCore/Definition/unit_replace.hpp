#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitReplace : public IProperties {
public:
    std::string m_CivUniqueUnitType{};
    std::string m_ReplacesUnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueUnitTypeHash{};

    // Linux XP2 RVA 0x23245c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2276a90
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2316250
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2316780
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivUniqueUnitTypeHash; }
    // Linux XP2 RVA 0x23256c0
    void SetBaseUnitReference(const Unit* baseUnitReference) { m_BaseUnitReference = baseUnitReference; }
    // Linux XP2 RVA 0x23256f0
    void SetReplacementUnitReference(const Unit* replacementUnitReference) { m_ReplacementUnitReference = replacementUnitReference; }

    const Unit* m_BaseUnitReference{};
    const Unit* m_ReplacementUnitReference{};

    // Linux XP2 RVA 0x294d1f0
    [[nodiscard]] const Unit* GetBaseUnitReference() const { return m_BaseUnitReference; }
    // Linux XP2 RVA 0x26aeb80
    [[nodiscard]] const Unit* GetReplacementUnitReference() const { return m_ReplacementUnitReference; }

    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x2276a30
    static void Construct();
    // XP2 declaration 0x2281990
    // XP2 declaration 0x22819c0
    void Destruct();
    // XP2 declaration 0x231f1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
