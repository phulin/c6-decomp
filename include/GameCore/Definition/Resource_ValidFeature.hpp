#pragma once

#include "GameCore/Definition/IProperties.hpp"
#include <cstdint>
#include <string>

namespace GameCore::Definition {

struct Resource_ValidFeature : IProperties {

    [[nodiscard]] const char* GetResourceType() const;
    [[nodiscard]] const char* GetFeatureType() const;

public:
    void SetFeatureType(const char* value);
    void SetResourceType(const char* value);
    // XP2 declaration 0x226cf20
    Resource_ValidFeature();
    void SetDatabaseRowId(std::int32_t value);
    // XP2 declaration 0x227ff30
    // XP2 declaration 0x227ff60
    ~Resource_ValidFeature() override;
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    std::int32_t database_row_id{};
    std::uint32_t collection_index{};
    std::string feature, resource;
};

} // namespace GameCore::Definition
