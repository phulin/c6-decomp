#include "GameAttribute.hpp"
#include "Platform/Memory.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Player/Cities.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/CitiesUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9000
void Cities::Initialize(const GameCore::Player::Cities* pkSource, bool bInitializeChildObjects) {
    const auto itEnd = pkSource->End();
    for (auto it = pkSource->Begin(); it != itEnd; ++it) {
        const auto& kCity = *it;
        m_kCities.AddAt(kCity.GetID())->Initialize(&kCity, bInitializeChildObjects);
    }
}

} // namespace GameCore::Cache::Player
