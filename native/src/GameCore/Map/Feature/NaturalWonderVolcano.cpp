#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2dd9a80
bool GameCore::Map::Feature::NaturalWonderVolcano::IsNaturalWonder() const {
    return true;
}

// Linux XP2 RVA 0x2dd9a90
bool GameCore::Map::Feature::NaturalWonderVolcano::IsActive() const {
    return true;
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd26e0
int NaturalWonderVolcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd29e0
bool NaturalWonderVolcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (m_aEruptions.empty()) return false;
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    const auto& event = m_aEruptions.back();
    const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
    if (end <= turn) return false;
    if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
    if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
    return true;
}

// Linux XP2 RVA 0x2dd2730
void NaturalWonderVolcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    const Reporting::Event::Type event(0xfc5eac6eu, 0x280f6a6fu);
    const PlotCoord location = map.GetPlotXY(m_aPlotIndices.front());
    const Reporting::Value locationValue(0x8c468e3cu, location);
    const Reporting::Value activeValue(0x15808e44u, true);
    const auto& visibility = Context::Globals::GetMap()->GetPlayerVisibility();
    const auto& observerVisibility = visibility.GetVisibility(Context::Globals::GetLocalObserver());
    const Reporting::Value revealedStateValue(
        0xf36f4928u,
        static_cast<int>(observerVisibility.GetRevealedState(m_aPlotIndices.front())));
    Reporting::Event::Send(event, locationValue, activeValue, revealedStateValue);
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    const Reporting::Event::Type event(0xfc5eac6eu, 0x280f6a6fu);
    const PlotCoord location = map.GetPlotXY(m_aPlotIndices.front());
    const Reporting::Value locationValue(0x8c468e3cu, location);
    const Reporting::Value activeValue(0x15808e44u, false);
    const auto& visibility = Context::Globals::GetMap()->GetPlayerVisibility();
    const auto& observerVisibility = visibility.GetVisibility(Context::Globals::GetLocalObserver());
    const Reporting::Value revealedStateValue(
        0xf36f4928u,
        static_cast<int>(observerVisibility.GetRevealedState(m_aPlotIndices.front())));
    Reporting::Event::Send(event, locationValue, activeValue, revealedStateValue);
}

} // namespace GameCore::Map::Feature
