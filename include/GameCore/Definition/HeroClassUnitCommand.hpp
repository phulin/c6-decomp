#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClassUnitCommand : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fee90
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x21feed0
    void SetUnitCommandType(const char * unitCommandType);
    // XP2 declaration 0x2239e10
    HeroClassUnitCommand();
    // XP2 declaration 0x2239e80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2239e90
    // DWARF: void SetIsPassive(const GameCore::Optional<bool> & passive);
    void SetIsPassive(const xp2::Type<"GameCore::Optional<bool>"> & passive);
    // XP2 declaration 0x227d280
    // XP2 declaration 0x227d2b0
    virtual ~HeroClassUnitCommand();
    // XP2 declaration 0x2296bb0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296bd0
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    // XP2 declaration 0x2296c60
    void SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference);
    // XP2 declaration 0x22dd580
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x265b330
    uint32_t GetUnitCommandTypeHash() const;
    // XP2 declaration 0x265b340
    const GameCore::Definition::HeroClass * GetHeroClassReference() const;
    // XP2 declaration 0x265b350
    // DWARF: GameCore::Optional<bool> IsPassive() const;
    xp2::Type<"GameCore::Optional<bool>"> IsPassive() const;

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
