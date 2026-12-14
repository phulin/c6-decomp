#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitCapture : public IProperties {
public:
    std::string m_BecomesUnitType{};
    std::string m_CapturedUnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2324030
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22756e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2313380
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2324dd0
    void SetBecomeUnitReference(const Unit* becomeUnitReference) { m_BecomeUnitReference = becomeUnitReference; }

    const Unit* m_BecomeUnitReference{};

    // Linux XP2 RVA 0x21d65e0
    [[nodiscard]] const Unit* GetBecomeUnitReference() const { return m_BecomeUnitReference; }

    void SetBecomesUnitType(const char * becomesUnitType);
    void SetCapturedUnitType(const char * capturedUnitType);
    // XP2 declaration 0x2275680
    static void Construct();
    // XP2 declaration 0x22815d0
    // XP2 declaration 0x2281600
    void Destruct();
    // XP2 declaration 0x231ef80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
