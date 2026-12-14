#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Continent : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x222b490
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ba790
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::string m_ContinentType{};
    std::optional<std::string> m_Description{};

    // Linux XP2 RVA 0x2907580
    [[nodiscard]] const char* GetContinentType() const { return m_ContinentType.c_str(); }
    // Linux XP2 RVA 0x295bd20
    [[nodiscard]] const char* GetDescription() const { return m_Description ? m_Description->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ContinentTypeHash{};

    // Linux XP2 RVA 0x295bd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bacc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ContinentTypeHash; }

    // XP2 declaration 0x21f0ef0
    void SetContinentType(const char * continentType);
    // XP2 declaration 0x21f0f30
    void SetDescription(const char * description);
    // XP2 declaration 0x222b430
    static void Construct();
    // XP2 declaration 0x227a3d0
    // XP2 declaration 0x227a400
    void Destruct();
    // XP2 declaration 0x231b570
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b5a0
    const char * GetTypeName() const;
};
}
