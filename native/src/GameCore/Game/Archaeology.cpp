#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/TempArchaeologicalRecord.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/TempVectorRecord.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

// Linux XP2 RVA 0x295f010
void GameCore::Game::Archaeology::DoTurn() {
}

namespace GameCore::Game {

uint Archaeology::ms_uiComponentIndex = ~0u;
uint Archaeology::ms_uiComponentID = 0;

// Linux XP2 RVA 0x295efa0
void Archaeology::Reset() {
    m_vkArchaeologyList.edit().clear();
    m_bLandSitesGenerated = false;
    m_bSeaSitesGenerated = false;
}

// Linux XP2 RVA 0x295f000
void Archaeology::Uninitialize() { Archaeology::Reset(); }

// Linux XP2 RVA 0x295ecb0
const GameCore::Game::Archaeology & Archaeology::Get() {
    return *static_cast<const Archaeology*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x295ecd0
GameCore::Game::Archaeology & Archaeology::Edit() {
    return *static_cast<Archaeology*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x295ecf0
void Archaeology::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x295ef90
void Archaeology::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    Archaeology::Reset();
}

// Linux XP2 RVA 0x295fc80
const GameCore::Game::Archaeology::ArchaeologyList & Archaeology::GetArchaeologyList() const {
    return m_vkArchaeologyList.get();
}

// Linux XP2 RVA 0x295f770
void Archaeology::WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra) {
    WriteRecord(eType, kActionPlot, eActingPlayerID, eActingPlayerEra, PlayerTypes::NO_PLAYER, EraTypes::NO_ERA);
}

// Linux XP2 RVA 0x2960470
void Archaeology::WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra) {
    const ArchaeologicalRecord record(eType, kActionPlot, eActingPlayerID, eActingPlayerEra, eTargetPlayerID, eTargetPlayerEra);
    m_vkArchaeologyList.edit().push_back(record);
}

// Linux XP2 RVA 0x295fe40
bool Archaeology::ClearWithinOneHex(int iPlotIndex) const {
    return !HavePlot(iPlotIndex) && !HaveAdjacentPlot(iPlotIndex);
}

// Linux XP2 RVA 0x295fe70
bool Archaeology::HavePlot(int iPlotIndex) const {
    return m_kTempMap.find(iPlotIndex) != m_kTempMap.end();
}

// Linux XP2 RVA 0x29614a0
int Archaeology::GetPlayerCount(GameCore::PlayerTypes ePlayer) {
    return m_aPlayerCounts[static_cast<uint>(ePlayer)];
}

// Linux XP2 RVA 0x295f020
void Archaeology::GenerateLandSites() {
    const uint majors = Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    const int perCiv = Context::Globals::GetParameters()->ARCHAEOLOGY_SITES_PER_CIV_LAND();
    GenerateAntiquitySites(false, int(majors * perCiv));
}

// Linux XP2 RVA 0x295f640
void Archaeology::GenerateNavalSites() {
    const uint majors = Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    const int perCiv = Context::Globals::GetParameters()->ARCHAEOLOGY_SITES_PER_CIV_SEA();
    GenerateAntiquitySites(true, int(majors * perCiv));
}

// Linux XP2 RVA 0x295f7d0
int Archaeology::GetObjectAtPlot(int iPlotIndex) const {
    const auto plot = Context::Globals::GetMap()->GetPlotXY(iPlotIndex);
    const auto& records = m_vkArchaeologyList.get();
    for (int i = 0; i < int(records.size()); ++i) {
        const ArchaeologicalRecord record(records[i]);
        if (record.m_kActionPlot == plot) return i;
    }
    return -1;
}

} // namespace GameCore::Game
