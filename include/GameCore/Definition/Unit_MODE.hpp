#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit_MODE : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitTypeHash{};
    std::int32_t m_ActionCharges{};
    std::string m_UnitType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetActionCharges(std::int32_t actionCharges);

    [[nodiscard]] std::int32_t GetActionCharges() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetUnitType(const char * unitType);
    Unit_MODE();
    ~Unit_MODE() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
