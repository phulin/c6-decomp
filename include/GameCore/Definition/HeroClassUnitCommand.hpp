#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClassUnitCommand : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::optional<bool> IsPassive() const;
    void SetIsPassive(const std::optional<bool>& passive);
    [[nodiscard]] std::uint32_t GetUnitCommandTypeHash() const;
    [[nodiscard]] const HeroClass* GetHeroClassReference() const;
    void SetHeroClassReference(const HeroClass* heroClassReference);
    void SetUnitCommandReference(const UnitCommand* unitCommandReference);

    void SetHeroClassType(const char * heroClassType);
    void SetUnitCommandType(const char * unitCommandType);
    HeroClassUnitCommand();
    virtual ~HeroClassUnitCommand();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const UnitCommand* unit_command_reference() const;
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
