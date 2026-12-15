#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit_BuildingPrereq : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_NumSupported{};
    std::string m_PrereqBuilding{};
    std::string m_Unit{};
    const Building* m_PrereqBuildingReference{};
    const Unit* m_UnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNumSupported(std::int32_t numSupported);
    void SetPrereqBuildingReference(const Building* prereqBuildingReference);
    void SetUnitReference(const Unit* unitReference);

    [[nodiscard]] const Building* GetPrereqBuildingReference() const;

    [[nodiscard]] std::int32_t GetNumSupported() const;

    void SetPrereqBuilding(const char * prereqBuilding);
    void SetUnit(const char * unit);
    Unit_BuildingPrereq();
    ~Unit_BuildingPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
