#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ResolutionEffect : public IProperties {
public:
    std::string m_ResolutionType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_ResolutionEffectId{};

    // Linux XP2 RVA 0x231f590
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226b4d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fc990
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226b4e0
    void SetResolutionEffectId(std::int32_t resolutionEffectId) { m_ResolutionEffectId = resolutionEffectId; }
    // Linux XP2 RVA 0x226b4f0
    void SetWhichEffect(std::int32_t whichEffect) { m_WhichEffect = whichEffect; }

    std::string m_ModifierId{};

    // Linux XP2 RVA 0x2907880
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

    std::int32_t m_WhichEffect{};

    // Linux XP2 RVA 0x242c490
    [[nodiscard]] std::int32_t GetWhichEffect() const { return m_WhichEffect; }

    void SetModifierId(const char * modifierId);
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x226b470
    static void Construct();
    // XP2 declaration 0x227fad0
    // XP2 declaration 0x227fb00
    void Destruct();
    // XP2 declaration 0x231dd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
