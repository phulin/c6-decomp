#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DistrictReplace : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueDistrictTypeHash{};
    std::string m_CivUniqueDistrictType{};
    std::string m_ReplacesDistrictType{};
    const District* m_BaseDistrictReference{};
    const District* m_ReplacementDistrictReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBaseDistrictReference(const District* baseDistrictReference);
    void SetReplacementDistrictReference(const District* replacementDistrictReference);

    [[nodiscard]] const District* GetBaseDistrictReference() const;
    [[nodiscard]] const District* GetReplacementDistrictReference() const;
    [[nodiscard]] const char* GetReplacesDistrictType() const;

    [[nodiscard]] std::uint32_t GetCivUniqueDistrictTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetCivUniqueDistrictType(const char * civUniqueDistrictType);
    void SetReplacesDistrictType(const char * replacesDistrictType);
    DistrictReplace();
    ~DistrictReplace() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
