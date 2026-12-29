#pragma once

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Localization/Functions.hpp"

#include <utility>

// Linux XP2 RVA 0x289c080
// Linux XP2 RVA 0x289c100
// Linux XP2 RVA 0x289c180
// Linux XP2 RVA 0x2b9c8d0
// Linux XP2 RVA 0x2b9cc00
// Linux XP2 RVA 0x2b9cc90
// Linux XP2 RVA 0x2b9cd20
template<class... Args>
void TrackedValue::AddStep(GameCore::FixedPoint fp, const char* key, Args&&... args) {
    AddStep(TrackedValue(false, fp), DefaultTrackedValueId, DefaultTrackedValuePriority,
            key, std::forward<Args>(args)...);
}

// Linux XP2 RVA 0x24247a0
// Linux XP2 RVA 0x2b854a0
template<class... Args>
void TrackedValue::AddStep(GameCore::FixedPoint fp, TrackedValueId id,
                           TrackedValuePriority priority, const char* key, Args&&... args) {
    AddStep(TrackedValue(false, fp), id, priority, key, std::forward<Args>(args)...);
}

// Linux XP2 RVA 0x24fa750
// Linux XP2 RVA 0x28b8090
// Linux XP2 RVA 0x28b8190
// Linux XP2 RVA 0x28b8280
// Linux XP2 RVA 0x2b89d90
// Linux XP2 RVA 0x2ba02e0
// Linux XP2 RVA 0x2ba0550
// Linux XP2 RVA 0x2ba06c0
// Linux XP2 RVA 0x2ba0800
template<class... Args>
void TrackedValue::AddStep(TrackedValue&& value, TrackedValueId id,
                           TrackedValuePriority priority, const char* key, Args&&... args) {
    if (m_IncludeSteps && value.Value() != GameCore::FixedPoint(0)) {
        auto description = Localization::Lookup(key);
        PushArguments(description, std::forward<Args>(args)...);
        AddStep(std::move(value), id, priority, std::move(description));
    } else {
        m_Value += value.Value();
    }
}

// Linux XP2 RVA 0x24fa840
// Linux XP2 RVA 0x28b8180
// Linux XP2 RVA 0x28b8370
template<class T>
void TrackedValue::PushArguments(Localization::String& text, T value) {
    text << value;
}

// Linux XP2 RVA 0x2ba03d0
// Linux XP2 RVA 0x2ba0650
// Linux XP2 RVA 0x2ba0690
// Linux XP2 RVA 0x2ba07c0
// Linux XP2 RVA 0x2ba0910
// Linux XP2 RVA 0x2ba0950
template<class T, class... Args>
void TrackedValue::PushArguments(Localization::String& text, T first, Args&&... args) {
    PushArguments(text, first);
    PushArguments(text, std::forward<Args>(args)...);
}
