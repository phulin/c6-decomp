#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player::Detail {

template<class Entries>
inline __attribute__((always_inline)) void RemoveChopFeatureBehavior(
    Entries& entries, FeatureTypes feature, bool ban, YieldTypes yield) {
    auto previous = entries.get();
    entries.edit().clear();
    for (const auto& entry : previous) {
        if (entry.m_eFeatureType == feature) {
            if (entry.m_bBan != ban && entry.m_eYield != yield)
                entries.edit().push_back(entry);
        } else {
            entries.edit().push_back(entry);
        }
    }
}

template<class Entries>
inline __attribute__((always_inline)) void RemoveAdditionalPillaging(
    Entries& entries, PlunderTypes plunder, ImprovementTypes improvement, DistrictTypes district, int amount) {
    auto previous = entries.get();
    entries.edit().clear();
    bool removeFirst = true;
    for (const auto& entry : previous) {
        if (removeFirst && entry.m_ePlunderType == plunder && entry.m_eImprovementType == improvement &&
            entry.m_eDistrictType == district && entry.m_iAmount == amount) {
            removeFirst = false;
        } else {
            entries.edit().push_back(entry);
        }
    }
}

} // namespace GameCore::Player::Detail
