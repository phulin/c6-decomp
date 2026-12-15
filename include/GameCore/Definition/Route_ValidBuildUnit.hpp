#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Route_ValidBuildUnit : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_RouteType{};
    std::string m_UnitType{};
    const Route* m_RouteReference{};
    const Unit* m_UnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetRouteReference(const Route* routeReference);
    void SetUnitReference(const Unit* unitReference);

    [[nodiscard]] const Route* GetRouteReference() const;
    [[nodiscard]] const Unit* GetUnitReference() const;

    void SetRouteType(const char * routeType);
    void SetUnitType(const char * unitType);
    Route_ValidBuildUnit();
    ~Route_ValidBuildUnit() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
