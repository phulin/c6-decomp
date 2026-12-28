#pragma once
#include "GameCore/Game/NameManager.hpp"
#include "Types/Vector.inl"
#include "Collection/UnsortedUnique.inl"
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
