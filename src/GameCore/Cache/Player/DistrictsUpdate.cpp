#include "Platform/Memory.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "Localization/String.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d14a0
void Districts::Update(const GameCore::Player::Districts* pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    const auto itEnd = pkPlayerDistricts->End();
    for (auto it = pkPlayerDistricts->Begin(); it != itEnd; ++it) {
        const auto& kDistrict = *it;
        m_kDistricts.AddAt(kDistrict.GetID())->Update(&kDistrict, bUpdateChildObjects, bSyncCheck);
    }
}

} // namespace GameCore::Cache::Player
