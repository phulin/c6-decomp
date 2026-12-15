#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BarbarianTribe_ExtraUnit : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TribeTypeHash{};
    std::uint32_t m_UnitTypeHash{};
    std::int32_t m_Number{};
    std::string m_TribeType{};
    std::string m_UnitType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNumber(std::int32_t number);

    [[nodiscard]] const char* GetUnitType() const;

    [[nodiscard]] std::int32_t GetNumber() const;
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const;

    void SetTribeType(const char * tribeType);
    void SetUnitType(const char * unitType);
    BarbarianTribe_ExtraUnit();
    ~BarbarianTribe_ExtraUnit() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
