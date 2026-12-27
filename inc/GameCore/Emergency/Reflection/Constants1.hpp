#pragma once

#include "Libraries.hpp"

#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Emergency::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_eTarget;
    GameCore::EmergencyTypes m_eEmergency;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sMemberRewardText;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextFirst;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextTop;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextBottom;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sMemberRewardTextExtra;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sTargetRewardText;
    ::String::Basic m_sExtraRewards;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sBuffText;
    ::String::Basic m_sExtraBuffs;
    ::String::Basic m_sCrisisName;
    ::String::Basic m_sFlavor;
    ::String::Basic m_sTypeDescriptionTentative;
    ::String::Basic m_sTypeDescription;
    ::String::Basic m_sTypeDescriptionShort;
    ::String::Basic m_sGoalDescription;
    ::String::Basic m_sShortGoalDescription;
    ::String::Basic m_sTargetShortGoalDescription;
    ::String::Basic m_sCityName;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sScoreSourcesText;
    Constants1() = default;
    Constants1(const Constants1&) = default;
    Constants1(Constants1&&) = default;
    Constants1& operator=(const Constants1&);
    Constants1& operator=(Constants1&&) = default;
};

} // namespace GameCore::Emergency::Reflection

namespace GameCore::Emergency::Reflection {

// Linux XP2 RVA 0x2785f90
[[gnu::used]] inline Constants1& Constants1::operator=(const Constants1&) = default;

} // namespace GameCore::Emergency::Reflection
