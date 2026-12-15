#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitUpgrade : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitHash{};
    std::string m_Unit{};
    std::string m_UpgradeUnit{};
    const Unit* m_UnitReference{};
    const Unit* m_UpgradeUnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] const Unit* GetUnitReference() const;
    void SetUnitReference(const Unit* unitReference);
    void SetUpgradeUnitReference(const Unit* upgradeUnitReference);

    [[nodiscard]] const Unit* GetUpgradeUnitReference() const;

    void SetUnit(const char * unit);
    void SetUpgradeUnit(const char * upgradeUnit);
    UnitUpgrade();
    ~UnitUpgrade() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
