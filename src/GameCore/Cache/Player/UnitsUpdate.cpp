#include "Types/Vector.inl"
#include "RecycledIDContainer.inl"
#include "Platform/Memory.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Player/Units.hpp"
#include "Localization/String.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f32b0
void Units::Update(const GameCore::Player::Units* pkPlayerUnits, bool bUpdateChildObjects, bool bSyncCheck) {
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>> kPresent;
    const auto itEnd = pkPlayerUnits->End();
    for (auto it = pkPlayerUnits->Begin(); it != itEnd; ++it) {
        const auto& kUnit = *it;
        if (kUnit.IsDelayedDeath()) continue;
        kPresent.push_back(kUnit.GetID());
        m_kUnits.AddAt(kUnit.GetID())->Update(&kUnit, bUpdateChildObjects, bSyncCheck);
    }

    ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>> kGone;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const unsigned int uiID = (*it).GetID();
        auto itFound = kPresent.begin();
        for (; itFound != kPresent.end(); ++itFound)
            if (*itFound == uiID) break;
        if (itFound == kPresent.end()) kGone.push_back(uiID);
    }
    for (auto it = kGone.begin(); it != kGone.end(); ++it) m_kUnits.Remove(*it);
}

} // namespace GameCore::Cache::Player
