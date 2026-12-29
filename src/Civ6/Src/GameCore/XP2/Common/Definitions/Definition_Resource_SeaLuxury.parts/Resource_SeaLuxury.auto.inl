#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaLuxury.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
inline void GameCore::Definition::Resource_SeaLuxury::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_SeaLuxury::SetDuel(int32 duel) {
    this->m_Duel = duel;
}
inline void GameCore::Definition::Resource_SeaLuxury::SetMapArgument(int32 mapArgument) {
    this->m_MapArgument = mapArgument;
}
inline void GameCore::Definition::Resource_SeaLuxury::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetHuge(const GameCore::Optional<int> & huge) {
    m_Huge = huge;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetLarge(const GameCore::Optional<int> & large) {
    m_Large = large;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetSmall(const GameCore::Optional<int> & small_) {
    m_Small = small_;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetStandard(const GameCore::Optional<int> & standard) {
    m_Standard = standard;
}
}
namespace GameCore::Definition {
inline void Resource_SeaLuxury::SetTiny(const GameCore::Optional<int> & tiny) {
    m_Tiny = tiny;
}
}
