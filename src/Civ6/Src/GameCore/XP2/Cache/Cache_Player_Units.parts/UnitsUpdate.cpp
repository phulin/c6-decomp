#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/Localization/String.hpp"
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

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f32b0
void Units::Update(const GameCore::Player::Units* pkPlayerUnits, bool bUpdateChildObjects, bool bSyncCheck) {
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>> kPresent;
    const auto itEnd = pkPlayerUnits->End();
    auto it = pkPlayerUnits->Begin();
    for (; it != itEnd; ++it) {
        const auto& kUnit = *it;
        if (kUnit.IsDelayedDeath()) continue;
        kPresent.push_back(kUnit.GetID());
        auto* pkCached = m_kUnits.AddAt(kUnit.GetID());
        pkCached->Update(&kUnit, bUpdateChildObjects, bSyncCheck);
    }

    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>> kGone;
    for (auto itCached = m_kUnits.Begin(); itCached != m_kUnits.End(); ++itCached) {
        const unsigned int uiID = (*itCached).GetID();
        auto itFound = kPresent.begin();
        for (; itFound != kPresent.end(); ++itFound)
            if (*itFound == uiID) break;
        if (itFound == kPresent.end()) kGone.push_back(uiID);
    }
    for (auto itGone = kGone.begin(); itGone != kGone.end(); ++itGone) m_kUnits.Remove(*itGone);
}

void Units::Update(const Game::EventStream::GamePauseEntry& entry, bool updateChildren) {
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
        (*it).Update(entry, updateChildren);
}

} // namespace GameCore::Cache::Player
#endif
