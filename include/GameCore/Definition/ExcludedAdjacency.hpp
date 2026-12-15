#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ExcludedAdjacency : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_TraitType{};
    std::string m_YieldChangeId{};
    const Trait* m_TraitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetTraitReference(const Trait* traitReference);

    [[nodiscard]] const Trait* GetTraitReference() const;
    [[nodiscard]] const char* GetYieldChangeId() const;

    void SetTraitType(const char * traitType);
    void SetYieldChangeId(const char * yieldChangeId);
    ExcludedAdjacency();
    ~ExcludedAdjacency() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
