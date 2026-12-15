#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MutuallyExclusiveDistrict : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_District{};
    std::string m_MutuallyExclusiveDistrict{};
    const District* m_DistrictReference{};
    const District* m_MutuallyExclusiveDistrictReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetDistrictReference(const District* districtReference);
    void SetMutuallyExclusiveDistrictReference(const District* mutuallyExclusiveDistrictReference);

    [[nodiscard]] const District* GetMutuallyExclusiveDistrictReference() const;

    void SetDistrict(const char * district);
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    MutuallyExclusiveDistrict();
    ~MutuallyExclusiveDistrict() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
