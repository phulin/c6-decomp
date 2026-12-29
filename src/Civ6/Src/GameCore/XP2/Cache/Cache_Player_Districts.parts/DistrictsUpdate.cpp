#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
