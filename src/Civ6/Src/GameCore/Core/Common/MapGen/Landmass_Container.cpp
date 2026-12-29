#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2ceeb30
OStream& operator<<(OStream& stream, const GameCore::Map::Landmass::Container& value) {
    stream << CurrentVersion;
    stream << value.m_kLandmasses;
    return stream;
}

// Linux XP2 RVA 0x2ceeb60
IStream& operator>>(IStream& stream, GameCore::Map::Landmass::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_kLandmasses;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.auto.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2ceee10
const GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) const {
    return m_kLandmasses.Find(iID);
}

// Linux XP2 RVA 0x2ceeef0
void Landmass::Container::Clear() {
    m_kLandmasses.Clear();
}

} // namespace GameCore::Map

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2ceeb90
Container::Container(Map::Instance* parent) : m_pkParent(parent) {
    m_kLandmasses.Reserve(16);
}

// Linux XP2 RVA 0x2ceee30
GameCore::Map::Landmass::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kLandmasses.Add(&entry);
    entry->SetID(id);
    return entry;
}

// Linux XP2 RVA 0x2ceebd0
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    int count = 0;
    for (auto mass : m_kLandmasses)
        if (mass.GetPlotCount() >= iPlotCount && (!bMustBeLand || !mass.IsWater())) ++count;
    return count;
}

} // namespace GameCore::Map::Landmass

namespace GameCore::Map {

// Linux XP2 RVA 0x2ceecb0
int Landmass::Container::GetSizeNthSmallest(int n, bool bMustBeLand) const {
    if (static_cast<int>(m_kLandmasses.Size()) < n) return -1;

    eastl::vector<int> sizes;
    for (const auto& landmass : m_kLandmasses) {
        if (!bMustBeLand || !landmass.IsWater()) sizes.push_back(landmass.GetPlotCount());
    }
    if (static_cast<int>(sizes.size()) < n) return -1;

    ASL::StdLib::Sort::sort(sizes.begin(), sizes.end(),
        // Linux XP2 RVA 0x2cef3e0
        [](int a, int b) { return a > b; });
    return sizes[n - 1];
}

// Linux XP2 RVA 0x2ceee20
GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) {
    return m_kLandmasses.Find(iID);
}

// Linux XP2 RVA 0x2ceee60
void Landmass::Container::Remove(int iID) {
    m_kLandmasses.Remove(iID);
}

// Linux XP2 RVA 0x2ceee70
const GameCore::Map::Landmass::Instance * Landmass::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kLandmasses.EndIndex(pIterIdx) : m_kLandmasses.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2ceee90
GameCore::Map::Landmass::Instance * Landmass::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kLandmasses.EndIndex(pIterIdx) : m_kLandmasses.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2ceeeb0
const GameCore::Map::Landmass::Instance * Landmass::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kLandmasses.PrevIndex(pIterIdx) : m_kLandmasses.NextIndex(pIterIdx);
}

// Linux XP2 RVA 0x2ceeed0
GameCore::Map::Landmass::Instance * Landmass::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kLandmasses.PrevIndex(pIterIdx) : m_kLandmasses.NextIndex(pIterIdx);
}

} // namespace GameCore::Map
