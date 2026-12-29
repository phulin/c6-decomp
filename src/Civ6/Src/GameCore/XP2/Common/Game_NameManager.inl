#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.parts/UnsortedUnique.inl"
inline bool GameCore::Game::NameManager::CanUseUnusedCivilizationCityNames() const {
    return true;
}
namespace GameCore::Game {
inline void NameManager::RemoveDuplicates(
    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & names) const {
    names.erase(Collection::UnsortedUnique(names.begin(), names.end()), names.end());
}
}
namespace GameCore::Game {
inline void NameManager::RemoveCityNamesInUse(
    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & names) const {
    auto first = std::remove_if(names.begin(), names.end(), [this](const GameCore::LocalizationString & name) {
        return CityNameWasUsed(name);
    });
    names.erase(first, names.end());
}
}
