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

// Linux XP2 RVA 0x27c90b0
void Cities::Update(const GameCore::Player::Cities* pkPlayerCities, bool bUpdateChildObjects, bool bSyncCheck) {
    for (int i = 0; i < m_kCities.GetLastIndex(); ++i) {
        if (const auto* pkCity = m_kCities.GetAtIndex(i)) {
            const auto uiID = pkCity->GetID();
            if (!pkPlayerCities->Find(uiID)) m_kCities.Remove(uiID);
        }
    }
    for (const auto& kCity : *pkPlayerCities) m_kCities.AddAt(kCity.GetID())->Update(&kCity, bUpdateChildObjects, bSyncCheck);
}

} // namespace GameCore::Cache::Player
