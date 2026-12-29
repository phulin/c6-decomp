#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::PlayerDiplomacy::Reflection {

struct Variants1 {
    ::Types::StaticArray<bool, 64> m_bAtWarWith;
    ::Types::StaticArray<int, 64> m_iMetTurn;
    ::Types::StaticArray<bool, 64> m_bCanDeclareWarOn;
    ::Types::StaticArray<bool, 64> m_bCanLiberateCityTo;
    ::Types::StaticArray<bool, 64> m_bCanMakePeaceWith;
    ::Types::StaticArray<bool, 64> m_bIsEnforcingBorders;
    ::Types::StaticArray<int, 64> m_iAtWarChangeTurn;
    ::Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64> m_diplomaticVisibility;
    ::Types::StaticArray<int, 64> m_iAllianceLevel;
    ::Types::StaticArray<int, 64> m_iAlliancePoints;
    ::Types::StaticArray<int, 64> m_iAlliancePointsForLevel;
    ::Types::StaticArray<int, 64> m_iAlliancePointsPerTurn;
    ::Types::StaticArray<int, 64> m_iAllianceType;
    ::Types::StaticArray<int, 64> m_iAllianceTurnsToExpiration;
    ::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> m_sAlliancePointTooltips;
    ::Types::StaticArray<int, 64> m_iGrievances;
    int m_iSpyCapacity;
};

} // namespace GameCore::PlayerDiplomacy::Reflection
