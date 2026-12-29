#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameNationalParks_Reflection.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.inl"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2764210
void NationalParks::Initialize(const GameCore::Game::NationalParks* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x2764220
void NationalParks::Fill(const GameCore::Game::NationalParks* pkGame, Values& kValues, bool) {
    const auto& vParks = pkGame->m_kParks.get();
    const uint uiCount = vParks.size();
    kValues.m_kParks.resize(uiCount);
    auto* pkEntry = kValues.m_kParks.data();
    for (uint i = 0; i < uiCount; ++i) {
        Fill(&vParks[i], *pkEntry, C6_CACHE_FULL);
        ++pkEntry;
    }
}

// Linux XP2 RVA 0x27642a0
void NationalParks::Update(const GameCore::Game::NationalParks* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x27642d0
void NationalParks::Check(const GameCore::Game::NationalParks* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x2764320
void NationalParks::Update(const ParkList& vParkList) { m_kValues.m_kParks = vParkList; }

// Linux XP2 RVA 0x2764330
void NationalParks::Fill(const GameCore::Game::ParkData* pkPark, ParkData& kValues, bool) {
    kValues.m_eFounder = pkPark->m_eFounder;
    kValues.m_iTurnFounded = pkPark->m_iTurnFounded;
    kValues.m_aPlotIndices = pkPark->m_aPlotIndices;
    kValues.m_szName = pkPark->m_szName;
    kValues.m_kID = pkPark->GetID();
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
NationalParks::NationalParks() = default;
}

namespace GameCore::Cache::Game {
NationalParks::~NationalParks() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27644e0
uint NationalParks::GetCount() const {
    return m_kValues.m_kParks.size();
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2764520
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::GetAtLocation(GameCore::PlotCoord kLocation) const {
    return FindPark(kLocation);
}

// Linux XP2 RVA 0x2764450
bool NationalParks::IsNationalPark(GameCore::PlotCoord kLocation) const {
    return FindPark(kLocation);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2764390
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::FindPark(GameCore::PlotCoord kLocation) const {
    if (kLocation.IsValid()) {
        const auto plotIndex = GameCore::Cache::Map::GetInstance().GetPlotIndex(kLocation);
        if (plotIndex >= 0) {
            auto* begin2 = m_kValues.m_kParks.begin();
            auto* end2 = m_kValues.m_kParks.end();
            for (GameCore::GameNationalParks::Reflection::ParkData1 * it2 = const_cast<GameCore::GameNationalParks::Reflection::ParkData1 *>(begin2); end2 != it2; ++it2) {
                if (eastl::find<int const*, int>(it2->m_aPlotIndices.begin(), it2->m_aPlotIndices.end(), plotIndex) != it2->m_aPlotIndices.end()) return it2;
            }
            return nullptr;
        }
        return nullptr;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2764550
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::FindParkID(GameCore::NationalParkID kID) const {
    if (kID.IsValid()) {
        auto* begin2 = m_kValues.m_kParks.begin();
        auto* end2 = m_kValues.m_kParks.end();
        for (GameCore::GameNationalParks::Reflection::ParkData1 * it2 = const_cast<GameCore::GameNationalParks::Reflection::ParkData1 *>(begin2); end2 != it2; ++it2) {
            if (it2->m_kID == kID) return it2;
        }
        return nullptr;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27644f0
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::GetAtIndex(uint uiIndex) const {
    if (m_kValues.m_kParks.size() > uiIndex) return &m_kValues.m_kParks[uiIndex];
    return nullptr;
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
namespace GameCore::Cache::Game {

eastl::vector<int, eastl::allocator> NationalParks::GetPossibleParks(PlayerTypes player) const {
    return GameCore::Game::NationalParks::Get().GetPossibleParks(player);
}

} // namespace GameCore::Cache::Game
#endif
