#pragma once

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include <tuple>

// Linux XP2 RVA 0x2d50c00
inline void TrackedValue::load(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    Serialization::ReadVersioned(loadFrom, m_Value, iVersion, 1, 0);
    Serialization::ReadVersioned(loadFrom, m_IncludeSteps, iVersion, 1, true);

    bool bValid;
    Serialization::ReadVersioned(loadFrom, bValid, iVersion, 1, false);
    if (bValid) {
        FixedPointT<8> fValue;
        Serialization::ReadVersioned(loadFrom, fValue, iVersion, 1, FixedPointT<8>(0.0f));
        m_MinimumValue.Assign(fValue);
    }

    Serialization::ReadVersioned(loadFrom, bValid, iVersion, 1, false);
    if (bValid) {
        FixedPointT<8> fValue;
        Serialization::ReadVersioned(loadFrom, fValue, iVersion, 1, FixedPointT<8>(0.0f));
        m_MaximumValue.Assign(fValue);
    }

    int iSteps;
    Serialization::ReadVersioned(loadFrom, iSteps, iVersion, 1, 0);
    m_Steps.reserve(iSteps);
    for (int i = 0; i < iSteps; ++i) {
        TrackedValuePriority savedPriority;
        TrackedValueId savedID;
        Localization::String savedString;
        TrackedValue savedValue;
        Serialization::ReadVersioned(loadFrom, savedPriority, iVersion, 1, 0);
        Serialization::ReadVersioned(loadFrom, savedID, iVersion, 1, 0);
        Serialization::ReadVersioned(loadFrom, savedString, iVersion, 1, Localization::String());
        Serialization::ReadVersioned(loadFrom, savedValue, iVersion, 1, TrackedValue());
        m_Steps.push_back(std::make_tuple(savedValue, savedString, savedID, savedPriority));
    }
}
