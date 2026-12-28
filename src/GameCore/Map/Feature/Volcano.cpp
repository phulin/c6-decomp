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
#include "au/GameCore/Map/Feature/Volcano.cpp.h"

// Linux XP2 RVA 0x2dd9a40
bool GameCore::Map::Feature::Volcano::IsNaturalWonder() const {
    return false;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd9a50
bool Feature::Volcano::IsActive() const {
    return m_iTurnActive > 0;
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
    if (!m_aEruptions.empty()) {
        const int turn = Game::GetInstance().GetCurrentGameTurn();
        const auto& event = m_aEruptions.back();
        const int end = event.m_iTurn + event.m_iDuration;
        if (end <= turn) return false;
        if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
        if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
        return true;
    }
    return false;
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
    const auto end = definitions.end();
    auto it = definitions.begin();
    for (; end != it; ++it) {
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

    const Map::Instance& map = Map::GetInstance();
    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_iPlotIndex)),
        Reporting::Value(0x15808e44u, true),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_iPlotIndex))));

    for (int iPlotIndex : m_affectedPlots) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(iPlotIndex)),
            Reporting::Value(0x15808e44u, true),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2dd2410
void Volcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;

    const Map::Instance& map = Map::GetInstance();
    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_iPlotIndex)),
        Reporting::Value(0x15808e44u, false),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_iPlotIndex))));

    for (int iPlotIndex : m_affectedPlots) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(iPlotIndex)),
            Reporting::Value(0x15808e44u, false),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2dd9940
AutoVariableString Volcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eVolcano=%i, m_iPlotIndex=%i, m_uiDiscoveringCivHash=%i , m_iTurnActive=%i, m_szCustomName=%i",
        m_eVolcano, m_iPlotIndex, m_uiDiscoveringCivHash, m_iTurnActive, m_szCustomName.c_str());
    return text;
}

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd8530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Volcano & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
