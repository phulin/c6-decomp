#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameNationalParks_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2764210
void NationalParks::Initialize(const GameCore::Game::NationalParks* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x2764220
void NationalParks::Fill(const GameCore::Game::NationalParks* pkGame, Values& kValues, bool) {
    const auto& vParks = pkGame->m_kParks.get();
    const uint uiCount = vParks.size();
    kValues.m_kParks.resize(uiCount);
    auto* pkEntry = kValues.m_kParks.data();
    for (uint i = 0; i < uiCount; ++i) {
        Fill(&vParks[i], *pkEntry, ::GameCore::Cache::FullCopy);
        ++pkEntry;
    }
}

// Linux XP2 RVA 0x27642a0
void NationalParks::Update(const GameCore::Game::NationalParks* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
}

// Linux XP2 RVA 0x27642d0
void NationalParks::Check(const GameCore::Game::NationalParks* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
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

// Linux XP2 RVA 0x2764520
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::GetAtLocation(GameCore::PlotCoord kLocation) const {
    return FindPark(kLocation);
}

// Linux XP2 RVA 0x2764450
bool NationalParks::IsNationalPark(GameCore::PlotCoord kLocation) const {
    return FindPark(kLocation);
}

// Linux XP2 RVA 0x2764390
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::FindPark(GameCore::PlotCoord kLocation) const {
    if (!kLocation.IsValid()) return nullptr;
    const auto plotIndex = GameCore::Cache::Map::GetInstance().GetPlotIndex(kLocation);
    if (plotIndex < 0) return nullptr;
    for (const auto& park : m_kValues.m_kParks) {
        if (eastl::find<int const*, int>(park.m_aPlotIndices.begin(), park.m_aPlotIndices.end(), plotIndex) != park.m_aPlotIndices.end()) return &park;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2764550
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::FindParkID(GameCore::NationalParkID kID) const {
    if (!kID.IsValid()) return nullptr;
    for (const auto& park : m_kValues.m_kParks) {
        if (park.m_kID == kID) return &park;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27644f0
const GameCore::Cache::Game::NationalParks::ParkData * NationalParks::GetAtIndex(uint uiIndex) const {
    if (uiIndex < m_kValues.m_kParks.size()) return &m_kValues.m_kParks[uiIndex];
    return nullptr;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

eastl::vector<int, eastl::allocator> NationalParks::GetPossibleParks(PlayerTypes player) const {
    return GameCore::Game::NationalParks::Get().GetPossibleParks(player);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2764290
void NationalParks::Uninitialize() {}

} // namespace GameCore::Cache::Game

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"

namespace GameCore::Cache::Game {

Localization::String NationalParks::GetNationalParkName(PlotCoord location) const {
    const auto* park = FindPark(location);
    if (park) return Localization::String(park->m_szName.c_str());
    return Localization::String("");
}

} // namespace GameCore::Cache::Game
