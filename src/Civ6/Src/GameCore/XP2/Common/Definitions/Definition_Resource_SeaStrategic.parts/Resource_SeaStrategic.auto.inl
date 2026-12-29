#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaStrategic.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
inline void GameCore::Definition::Resource_SeaStrategic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_SeaStrategic::SetDuel(int32 duel) {
    this->m_Duel = duel;
}
inline void GameCore::Definition::Resource_SeaStrategic::SetMapArgument(int32 mapArgument) {
    this->m_MapArgument = mapArgument;
}
inline void GameCore::Definition::Resource_SeaStrategic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetHuge(const GameCore::Optional<int> & huge) {
    m_Huge = huge;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetLarge(const GameCore::Optional<int> & large) {
    m_Large = large;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetSmall(const GameCore::Optional<int> & small_) {
    m_Small = small_;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetStandard(const GameCore::Optional<int> & standard) {
    m_Standard = standard;
}
}
namespace GameCore::Definition {
inline void Resource_SeaStrategic::SetTiny(const GameCore::Optional<int> & tiny) {
    m_Tiny = tiny;
}
}
