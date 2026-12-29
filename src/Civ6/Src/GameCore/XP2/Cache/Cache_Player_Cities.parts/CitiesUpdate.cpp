#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
