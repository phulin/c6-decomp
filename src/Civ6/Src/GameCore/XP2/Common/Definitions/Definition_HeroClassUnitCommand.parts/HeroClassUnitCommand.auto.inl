#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
