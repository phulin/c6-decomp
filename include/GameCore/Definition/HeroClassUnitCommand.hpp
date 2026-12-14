#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClassUnitCommand : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2296bb0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2239e80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dd580
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x265b350
    [[nodiscard]] std::optional<bool> IsPassive() const { return m_Passive; }
    // Linux XP2 RVA 0x2239e90
    void SetIsPassive(const std::optional<bool>& passive) { m_Passive = passive; }
    // Linux XP2 RVA 0x265b330
    [[nodiscard]] std::uint32_t GetUnitCommandTypeHash() const { return m_UnitCommandTypeHash; }
    // Linux XP2 RVA 0x265b340
    [[nodiscard]] const HeroClass* GetHeroClassReference() const { return m_HeroClassReference; }
    // Linux XP2 RVA 0x2296bd0
    void SetHeroClassReference(const HeroClass* heroClassReference) { m_HeroClassReference = heroClassReference; }
    // Linux XP2 RVA 0x2296c60
    void SetUnitCommandReference(const UnitCommand* unitCommandReference) { m_UnitCommandReference = unitCommandReference; }

    void SetHeroClassType(const char * heroClassType);
    void SetUnitCommandType(const char * unitCommandType);
    HeroClassUnitCommand();
    virtual ~HeroClassUnitCommand();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const UnitCommand* unit_command_reference() const { return m_UnitCommandReference; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_HeroClassTypeHash;  // 0x18
    std::uint32_t m_UnitCommandTypeHash;  // 0x1c
    std::string m_HeroClassType;  // 0x20
    std::string m_UnitCommandType;  // 0x28
    std::optional<bool> m_Passive;  // 0x30
    const HeroClass* m_HeroClassReference;  // 0x38
    const UnitCommand* m_UnitCommandReference;  // 0x40
};

} // namespace GameCore::Definition
