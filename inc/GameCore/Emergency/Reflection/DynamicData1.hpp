#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Emergency::Reflection {

struct DynamicData1 {
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > m_eMembers;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sGoalNames;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sTargetGoalNames;
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > m_eCaresAbout;
    bool m_bStarted;
    DynamicData1() = default;
    DynamicData1(const DynamicData1&) = default;
    DynamicData1(DynamicData1&&) = default;
    DynamicData1& operator=(const DynamicData1&);
    DynamicData1& operator=(DynamicData1&&) = default;
};

} // namespace GameCore::Emergency::Reflection

namespace GameCore::Emergency::Reflection {

// Linux XP2 RVA 0x2786100
[[gnu::used]] inline DynamicData1& DynamicData1::operator=(const DynamicData1&) = default;

} // namespace GameCore::Emergency::Reflection
