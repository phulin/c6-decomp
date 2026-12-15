#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Trait : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TraitTypeHash{};
    std::string m_TraitType{};
    bool m_InternalOnly{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Name{};
    TraitModifierReferenceCollection m_ModifierCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsInternalOnly(bool internalOnly);
    [[nodiscard]] const TraitModifierReferenceCollection& GetModifierCollection() const;
    void SetModifierCollection(TraitModifierReferenceCollection&& modifierCollection);

    [[nodiscard]] const char* GetName() const;

    [[nodiscard]] std::uint32_t GetTraitTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetTraitType(const char * traitType);
    Trait();
    ~Trait() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetTraitType() const;
};
}
