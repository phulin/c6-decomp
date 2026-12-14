#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Trait : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_InternalOnly{};
    TraitModifierReferenceCollection m_ModifierCollection{};

    // Linux XP2 RVA 0x2282a00
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22729f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230c7f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2272a00
    void SetIsInternalOnly(bool internalOnly) { m_InternalOnly = internalOnly; }
    // Linux XP2 RVA 0x2915680
    [[nodiscard]] const TraitModifierReferenceCollection& GetModifierCollection() const { return m_ModifierCollection; }
    // Linux XP2 RVA 0x23235e0
    void SetModifierCollection(TraitModifierReferenceCollection&& modifierCollection) { m_ModifierCollection = std::move(modifierCollection); }

    std::optional<std::string> m_Name{};

    // Linux XP2 RVA 0x29d3d00
    [[nodiscard]] const char* GetName() const { return m_Name ? m_Name->c_str() : nullptr; }

    std::uint32_t m_TraitTypeHash{};

    // Linux XP2 RVA 0x263d670
    [[nodiscard]] std::uint32_t GetTraitTypeHash() const { return m_TraitTypeHash; }
    // Linux XP2 RVA 0x230cd20
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TraitTypeHash; }

    // XP2 declaration 0x221a140
    void SetDescription(const char * description);
    // XP2 declaration 0x221a1a0
    void SetName(const char * name);
    // XP2 declaration 0x221a200
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2272960
    static void Construct();
    // XP2 declaration 0x2280ee0
    // XP2 declaration 0x2280f20
    void Destruct();
    // XP2 declaration 0x231ea60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ea90
    const char * GetTypeName() const;
    // XP2 declaration 0x263d5c0
    const char * GetTraitType() const;
};
}
