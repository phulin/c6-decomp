#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TechnologyPrereq : public IProperties {
public:
    std::string m_PrereqTech{};
    std::string m_Technology{};

    // Linux XP2 RVA 0x22198e0
    void SetPrereqTech(const char* value) {
        m_PrereqTech = value ? value : "";
    }
    // Linux XP2 RVA 0x2219900
    void SetTechnology(const char* value) {
        m_Technology = value ? value : "";
    }
    // Linux XP2 RVA 0x2271aa0
    TechnologyPrereq() = default;

    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x252ad50
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2271b00
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

public:
    // XP2 declaration 0x2280be0
    // XP2 declaration 0x2280c10
    void Destruct();
    // XP2 declaration 0x230ae90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e920
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2322440
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23227a0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x23227d0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
};
}
