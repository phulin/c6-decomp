#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Difficulty : public IProperties {
public:
    std::string m_DifficultyType{};

    // Linux XP2 RVA 0x231b7b0
    [[nodiscard]] const char* GetTypeName() const { return m_DifficultyType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DifficultyTypeHash{};

    // Linux XP2 RVA 0x20e9eb0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20e9360
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DifficultyTypeHash; }

public:
    // XP2 declaration 0x21f2280
    void SetDifficultyType(const char * difficultyType);
    // XP2 declaration 0x21f22c0
    void SetName(const char * name);
    // XP2 declaration 0x222b7e0
    static void Construct();
    // XP2 declaration 0x222b840
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a5e0
    // XP2 declaration 0x227a610
    void Destruct();
    // XP2 declaration 0x2282f50
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22bd380
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b780
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x26db250
    const char * GetDifficultyType() const;
    // XP2 declaration 0x295c0a0
    const char * GetName() const;
};
}
