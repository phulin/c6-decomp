#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ExcludedDistrict : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_DistrictType{};
    std::string m_TraitType{};
    const Trait* m_TraitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetTraitReference(const Trait* traitReference);

    [[nodiscard]] const Trait* GetTraitReference() const;

    void SetDistrictType(const char * districtType);
    void SetTraitType(const char * traitType);
    ExcludedDistrict();
    ~ExcludedDistrict() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
