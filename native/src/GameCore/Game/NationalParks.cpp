#include "FAutoVariableAccess.inl"
#include "GameCore/Game/ParkData.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x2a04e90
void GameCore::Game::NationalParks::DoTurn() {
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04e30
void NationalParks::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_kParks.edit().clear();
}

// Linux XP2 RVA 0x2a04e50
void NationalParks::Uninitialize() {
    m_kParks.edit().clear();
}

// Linux XP2 RVA 0x2a04e70
void NationalParks::Reset() {
    m_kParks.edit().clear();
}

// Linux XP2 RVA 0x2a06410
bool NationalParks::IsNationalPark(PlotCoord location) const {
    return FindPark(location) != nullptr;
}

// Linux XP2 RVA 0x2a06670
const ParkData* NationalParks::FindPark(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const int index = Context::Globals::GetMap()->GetPlotIndex(location);
    if (index < 0) return nullptr;
    for (const auto& park : m_kParks.get()) {
        const auto& plots = park.m_aPlotIndices;
        if (eastl::find(plots.begin(), plots.end(), index) != plots.end()) return &park;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a067f0
const ParkData* NationalParks::GetAtLocation(PlotCoord location) const {
    return FindPark(location);
}

uint NationalParks::ms_uiComponentIndex = ~0u;
uint NationalParks::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a04bb0
const GameCore::Game::NationalParks & NationalParks::Get() {
    return *static_cast<const NationalParks*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a04bd0
GameCore::Game::NationalParks & NationalParks::Edit() {
    return *static_cast<NationalParks*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a04bf0
void NationalParks::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game
