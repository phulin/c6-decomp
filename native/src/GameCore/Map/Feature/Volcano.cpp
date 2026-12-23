#include "FixedPointT.inl"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2dd9a40
bool GameCore::Map::Feature::Volcano::IsNaturalWonder() const {
    return false;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd9a50
bool Feature::Volcano::IsActive() const {
    return m_iTurnActive > 0;
}

// Linux XP2 RVA 0x2a13670
const GameCore::Map::Feature::PlotIndexVector & Feature::Volcano::GetAffectedPlots() const {
    return m_affectedPlots;
}

// Linux XP2 RVA 0x2dd9610
const eastl::vector<FixedPointT<8>, eastl::allocator> & Feature::Volcano::GetEruptionPeriods() const {
    return m_eruptionPeriodsBySeverity;
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2150
int Volcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd2670
bool Volcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (m_aEruptions.empty()) return false;
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    const auto& event = m_aEruptions.back();
    const int end = event.m_iTurn + event.m_iDuration;
    if (end <= turn) return false;
    if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
    if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
    return true;
}

// Linux XP2 RVA 0x2dd1e90
void Volcano::StoreVolcanoData() {
    if (m_iPlotIndex == -1) return;

    const auto& map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(m_iPlotIndex);
    map->IterateNeighbors(plot, 1, [&affectedPlots = m_affectedPlots](const Map::Plot::Instance* neighbor) {
        affectedPlots.push_back(neighbor->GetIndex());
    });

    const auto& randomEvents = Game::RandomEvents::Get();
    const FixedPointT<8> expectedTurns(randomEvents.GetExpectedGameTurns());
    const auto realism = Context::Globals::GetConfiguration()->GetRealism();
    const auto& definitions = Definitions::GetRandomEventDefinitions();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        if (!*it || (*it)->GetEffectOperatorTypeHash() != 0x31fbdf53u) continue;
        const int severity = (*it)->GetSeverity();
        while (severity >= static_cast<int>(m_eruptionPeriodsBySeverity.size())) {
            m_eruptionPeriodsBySeverity.push_back(FixedPointT<8>(-1));
            m_eruptionChanceBySeverity.push_back(FixedPointT<8>(0));
        }
        const float frequency = randomEvents.GetFrequency(realism,
            static_cast<RandomEventTypes>((*it)->GetCollectionIndex()));
        if (!(frequency > 0.0f)) continue;
        m_eruptionPeriodsBySeverity[severity] = expectedTurns / FixedPointT<8>(frequency);
        m_eruptionChanceBySeverity[severity] = FixedPointT<8>(100) / m_eruptionPeriodsBySeverity[severity];
    }
}

// Linux XP2 RVA 0x2dd21a0
void Volcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;

    const Map::IInstance& map = Map::GetInstance();
    const Reporting::Event::Type event(0xfc5eac6eu, 0x280f6a6fu);
    {
        const PlotCoord location = map.GetPlotXY(m_iPlotIndex);
        const Reporting::Value locationValue(0x8c468e3cu, location);
        const Reporting::Value activeValue(0x15808e44u, true);
        const auto& visibility = Context::Globals::GetMap()->GetPlayerVisibility();
        const auto& observerVisibility = visibility.GetVisibility(Context::Globals::GetLocalObserver());
        const Reporting::Value revealedStateValue(
            0xf36f4928u,
            static_cast<int>(observerVisibility.GetRevealedState(m_iPlotIndex)));
        Reporting::Event::Send(event, locationValue, activeValue, revealedStateValue);
    }

    for (const int plotIndex : m_affectedPlots) {
        const Reporting::Event::Type affectedEvent(0xfc5eac6eu, 0x280f6a6fu);
        const PlotCoord affectedLocation = map.GetPlotXY(plotIndex);
        const Reporting::Value affectedLocationValue(0x8c468e3cu, affectedLocation);
        const Reporting::Value affectedActiveValue(0x15808e44u, true);
        const auto& affectedVisibility = Context::Globals::GetMap()->GetPlayerVisibility();
        const auto& affectedObserverVisibility = affectedVisibility.GetVisibility(Context::Globals::GetLocalObserver());
        const Reporting::Value affectedRevealedStateValue(
            0xf36f4928u,
            static_cast<int>(affectedObserverVisibility.GetRevealedState(plotIndex)));
        Reporting::Event::Send(affectedEvent, affectedLocationValue, affectedActiveValue, affectedRevealedStateValue);
    }
}

// Linux XP2 RVA 0x2dd2410
void Volcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;

    const Map::IInstance& map = Map::GetInstance();
    const Reporting::Event::Type event(0xfc5eac6eu, 0x280f6a6fu);
    {
        const PlotCoord location = map.GetPlotXY(m_iPlotIndex);
        const Reporting::Value locationValue(0x8c468e3cu, location);
        const Reporting::Value activeValue(0x15808e44u, false);
        const auto& visibility = Context::Globals::GetMap()->GetPlayerVisibility();
        const auto& observerVisibility = visibility.GetVisibility(Context::Globals::GetLocalObserver());
        const Reporting::Value revealedStateValue(
            0xf36f4928u,
            static_cast<int>(observerVisibility.GetRevealedState(m_iPlotIndex)));
        Reporting::Event::Send(event, locationValue, activeValue, revealedStateValue);
    }

    for (const int plotIndex : m_affectedPlots) {
        const Reporting::Event::Type affectedEvent(0xfc5eac6eu, 0x280f6a6fu);
        const PlotCoord affectedLocation = map.GetPlotXY(plotIndex);
        const Reporting::Value affectedLocationValue(0x8c468e3cu, affectedLocation);
        const Reporting::Value affectedActiveValue(0x15808e44u, false);
        const auto& affectedVisibility = Context::Globals::GetMap()->GetPlayerVisibility();
        const auto& affectedObserverVisibility = affectedVisibility.GetVisibility(Context::Globals::GetLocalObserver());
        const Reporting::Value affectedRevealedStateValue(
            0xf36f4928u,
            static_cast<int>(affectedObserverVisibility.GetRevealedState(plotIndex)));
        Reporting::Event::Send(affectedEvent, affectedLocationValue, affectedActiveValue, affectedRevealedStateValue);
    }
}

} // namespace GameCore::Map::Feature
