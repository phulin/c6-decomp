#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Trait : public IProperties {
public:
    std::optional<std::string> m_Description{};
    std::string m_TraitType{};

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

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2272960
    static void Construct();
    // XP2 declaration 0x2280ee0
    // XP2 declaration 0x2280f20
    void Destruct();
    // XP2 declaration 0x231ea60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetTraitType() const;
};
}
