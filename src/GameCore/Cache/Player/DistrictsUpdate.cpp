#include "auto/GameCore/Player/Districts.inl"
#include "auto/GameCore/District/Instance.inl"
#include "GameCore/Player/Functions.hpp"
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
void Districts::Initialize(const GameCore::Player::Districts * pkPlayerDistricts, bool bInitailizeChildObjects) {
    auto end = pkPlayerDistricts->End();
    auto begin = pkPlayerDistricts->Begin();
    while (begin != end) {
        auto& value = *begin;
        auto* addAt = m_kDistricts.AddAt(value.GetID());
        addAt->Initialize(&value, bInitailizeChildObjects);
        ++begin;
    }
}

} // namespace GameCore::Cache::Player
