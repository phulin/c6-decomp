#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include <string>
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"

#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "au/TrackedValue.cpp.h"

#include <utility>

// Linux XP2 RVA 0x2128eb0
bool TrackedValue::TrackedStepComparer::operator()(const TrackedStep& step, const int& priority) const {
    return std::get<3>(step) < priority;
}

// Argument packs used by XP2's localized value breakdowns.
template void TrackedValue::AddStep<const char*>(GameCore::FixedPoint, const char*, const char*&&);
template void TrackedValue::AddStep<const char (&)[17]>(GameCore::FixedPoint, const char*, const char (&)[17]);
template void TrackedValue::AddStep<int&>(GameCore::FixedPoint, const char*, int&);
template void TrackedValue::AddStep<const char*, int>(GameCore::FixedPoint, const char*, const char*&&, int&&);
template void TrackedValue::AddStep<const char*, int, int&>(GameCore::FixedPoint, const char*, const char*&&, int&&, int&);
template void TrackedValue::AddStep<const char*, int&, int&>(GameCore::FixedPoint, const char*, const char*&&, int&, int&);
template void TrackedValue::AddStep<const char*, int&, int&, int&>(GameCore::FixedPoint, const char*, const char*&&, int&, int&, int&);
template void TrackedValue::AddStep(GameCore::FixedPoint, unsigned, int, const char*, float&&);
template void TrackedValue::AddStep(GameCore::FixedPoint, unsigned, int, const char*, int&&);

// Linux XP2 RVA 0x2f88e98
const uint TrackedValue::TrackedValueSerializationVersion;

// Linux XP2 RVA 0x2d55690
AutoVariableString & operator<<(AutoVariableString & saveTo, const TrackedValue & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
