#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? GameCore::Utilities::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char* unitCommandType) {
    m_UnitCommandType = unitCommandType ? unitCommandType : "";
    m_UnitCommandTypeHash = unitCommandType ? GameCore::Utilities::MakeHash(unitCommandType) : 0;
}

// Linux XP2 RVA 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x227d280
// Linux XP2 RVA 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x231ca20
void HeroClassUnitCommand::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2296bb0
    [[nodiscard]] std::int32_t HeroClassUnitCommand::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2239e80
    void HeroClassUnitCommand::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dd580
    void HeroClassUnitCommand::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x265b350
    [[nodiscard]] std::optional<bool> HeroClassUnitCommand::IsPassive() const { return m_Passive; }

    // Linux XP2 RVA 0x2239e90
    void HeroClassUnitCommand::SetIsPassive(const std::optional<bool>& passive) { m_Passive = passive; }

    // Linux XP2 RVA 0x265b330
    [[nodiscard]] std::uint32_t HeroClassUnitCommand::GetUnitCommandTypeHash() const { return m_UnitCommandTypeHash; }

    // Linux XP2 RVA 0x265b340
    [[nodiscard]] const HeroClass* HeroClassUnitCommand::GetHeroClassReference() const { return m_HeroClassReference; }

    // Linux XP2 RVA 0x2296bd0
    void HeroClassUnitCommand::SetHeroClassReference(const HeroClass* heroClassReference) { m_HeroClassReference = heroClassReference; }

    // Linux XP2 RVA 0x2296c60
    void HeroClassUnitCommand::SetUnitCommandReference(const UnitCommand* unitCommandReference) { m_UnitCommandReference = unitCommandReference; }

    [[nodiscard]] const UnitCommand* HeroClassUnitCommand::unit_command_reference() const { return m_UnitCommandReference; }

}
