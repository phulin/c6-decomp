#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_RebellionTag : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22772f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x23109f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2277300
    void SetNumCreated(std::int32_t numCreated) { m_NumCreated = numCreated; }
    // Linux XP2 RVA 0x2277310
    void SetRebellionLevel(std::int32_t rebellionLevel) { m_RebellionLevel = rebellionLevel; }

    std::string m_Tag{};
    std::optional<std::string> m_ForbiddenTag{};

    // Linux XP2 RVA 0x2879380
    [[nodiscard]] const char* GetForbiddenTag() const { return m_ForbiddenTag ? m_ForbiddenTag->c_str() : nullptr; }
    // Linux XP2 RVA 0x2879370
    [[nodiscard]] const char* GetTag() const { return m_Tag.c_str(); }

    std::int32_t m_NumCreated{};
    std::int32_t m_RebellionLevel{};

    // Linux XP2 RVA 0x2879360
    [[nodiscard]] std::int32_t GetNumCreated() const { return m_NumCreated; }
    // Linux XP2 RVA 0x2879350
    [[nodiscard]] std::int32_t GetRebellionLevel() const { return m_RebellionLevel; }

    // XP2 declaration 0x221e590
    void SetForbiddenTag(const char * forbiddenTag);
    // XP2 declaration 0x221e5f0
    void SetTag(const char * tag);
    // XP2 declaration 0x2277290
    static void Construct();
    // XP2 declaration 0x2281b30
    // XP2 declaration 0x2281b60
    void Destruct();
    // XP2 declaration 0x231ed80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
