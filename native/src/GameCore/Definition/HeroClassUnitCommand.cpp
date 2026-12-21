#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239e80
void GameCore::Definition::HeroClassUnitCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2296bb0
int32 GameCore::Definition::HeroClassUnitCommand::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dd580
void GameCore::Definition::HeroClassUnitCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x265b330
uint32 GameCore::Definition::HeroClassUnitCommand::GetUnitCommandTypeHash() const {
    return m_UnitCommandTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    if (unitCommandType) {
        m_UnitCommandType = unitCommandType;
        m_UnitCommandTypeHash = GameCore::Utilities::MakeHash(unitCommandType);
    } else {
        m_UnitCommandType.Empty();
        m_UnitCommandTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2296bd0
void HeroClassUnitCommand::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }

// Linux XP2 RVA 0x2296c60
void HeroClassUnitCommand::SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference) { m_UnitCommandReference = unitCommandReference; }

// Linux XP2 RVA 0x231ca20
void HeroClassUnitCommand::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x265b340
const GameCore::Definition::HeroClass * HeroClassUnitCommand::GetHeroClassReference() const { return m_HeroClassReference; }

// Linux XP2 RVA 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x227d280
// Linux XP2 RVA 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x265b350
GameCore::Optional<bool> HeroClassUnitCommand::IsPassive() const {
    return m_Passive;
}

// Linux XP2 RVA 0x2239e90
void HeroClassUnitCommand::SetIsPassive(const GameCore::Optional<bool> & passive) {
    m_Passive = passive;
}

} // namespace GameCore::Definition
