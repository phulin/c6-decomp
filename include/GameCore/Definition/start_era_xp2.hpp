#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartEra_XP2 : public IProperties {
public:
    std::optional<std::string> m_EraType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x226f0c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2306e20
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226f0d0
    void SetDiploVP(std::int32_t diploVP) { m_DiploVP = diploVP; }

    std::uint32_t m_EraTypeHash{};
    std::int32_t m_DiploVP{};

    // Linux XP2 RVA 0x2b2c3b0
    [[nodiscard]] std::int32_t GetDiploVP() const { return m_DiploVP; }
    // Linux XP2 RVA 0x2307350
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

    void SetEraType(const char * eraType);
    // XP2 declaration 0x226f080
    static void Construct();
    // XP2 declaration 0x22805e0
    // XP2 declaration 0x2280610
    void Destruct();
    // XP2 declaration 0x231e5a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
