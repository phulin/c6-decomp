#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Vector.h"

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
 inline Constants1& Constants1::operator=(const Constants1&) = default;

} // namespace GameCore::Emergency::Reflection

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
 inline DynamicData1& DynamicData1::operator=(const DynamicData1&) = default;

} // namespace GameCore::Emergency::Reflection

namespace GameCore::Emergency::Reflection {

struct Status1 {
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_bGoalCompleted;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_iPlayerScores;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_iPlayerTiers;
    bool m_bSuccess;
    int turnsleft;
    Status1() = default;
    Status1(const Status1&) = default;
    Status1(Status1&&) = default;
    Status1& operator=(const Status1&);
    Status1& operator=(Status1&&) = default;
};

} // namespace GameCore::Emergency::Reflection

namespace GameCore::Emergency::Reflection {

// Linux XP2 RVA 0x2786150
 inline Status1& Status1::operator=(const Status1&) = default;

} // namespace GameCore::Emergency::Reflection
