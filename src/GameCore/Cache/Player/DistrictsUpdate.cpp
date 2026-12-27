#include "Platform/Memory.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/DistrictsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d13f0
void Districts::Initialize(const GameCore::Player::Districts* pkSource, bool bInitializeChildObjects) {
    const auto itEnd = pkSource->End();
    for (auto it = pkSource->Begin(); it != itEnd; ++it) {
        const auto& kDistrict = *it;
        m_kDistricts.AddAt(kDistrict.GetID())->Initialize(&kDistrict, bInitializeChildObjects);
    }
}

// Linux XP2 RVA 0x27d14a0
void Districts::Update(const GameCore::Player::Districts* pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    const auto itEnd = pkPlayerDistricts->End();
    for (auto it = pkPlayerDistricts->Begin(); it != itEnd; ++it) {
        const auto& kDistrict = *it;
        m_kDistricts.AddAt(kDistrict.GetID())->Update(&kDistrict, bUpdateChildObjects, bSyncCheck);
    }
}

} // namespace GameCore::Cache::Player
