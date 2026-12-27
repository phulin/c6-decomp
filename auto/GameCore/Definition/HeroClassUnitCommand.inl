#pragma once
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Optional.inl"
inline void GameCore::Definition::HeroClassUnitCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::HeroClassUnitCommand::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::HeroClassUnitCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::HeroClassUnitCommand::GetUnitCommandTypeHash() const {
    return m_UnitCommandTypeHash;
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference) { m_UnitCommandReference = unitCommandReference; }
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::HeroClass * HeroClassUnitCommand::GetHeroClassReference() const { return m_HeroClassReference; }
}
namespace GameCore::Definition {
inline HeroClassUnitCommand::~HeroClassUnitCommand() = default;
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> HeroClassUnitCommand::IsPassive() const {
    return m_Passive;
}
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetIsPassive(const GameCore::Optional<bool> & passive) {
    m_Passive = passive;
}
}
