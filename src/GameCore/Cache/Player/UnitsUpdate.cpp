#include "GameCore/Cache/Unit/InstanceID.inl"
#include "Types/Vector.inl"
#include "RecycledIDContainer.inl"
#include "Platform/Memory.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Player/Units.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/UnitsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f3200
void Units::Initialize(const GameCore::Player::Units* pkSource, bool bInitializeChildObjects) {
    const auto itEnd = pkSource->End();
    for (auto it = pkSource->Begin(); it != itEnd; ++it) {
        const auto& kUnit = *it;
        m_kUnits.AddAt(kUnit.GetID())->Initialize(&kUnit, bInitializeChildObjects);
    }
}

} // namespace GameCore::Cache::Player
