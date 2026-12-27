#pragma once
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    if (unitCommandType) {
        m_UnitCommandType = unitCommandType;
        m_UnitCommandTypeHash = GameCore::Utilities::MakeHash(unitCommandType);
    } else {
        m_UnitCommandType.Empty();
        m_UnitCommandTypeHash = 0;
    }
}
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
