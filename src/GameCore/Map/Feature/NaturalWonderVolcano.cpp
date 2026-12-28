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
#include "au/GameCore/Map/Feature/NaturalWonderVolcano.cpp.h"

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
    if (!m_aEruptions.empty()) {
        const int turn = Game::GetInstance().GetCurrentGameTurn();
        const auto& event = m_aEruptions.back();
        const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
        if (end <= turn) return false;
        if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
        if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dd2730
void NaturalWonderVolcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_aPlotIndices.front())),
        Reporting::Value(0x15808e44u, true),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_aPlotIndices.front()))));
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_aPlotIndices.front())),
        Reporting::Value(0x15808e44u, false),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_aPlotIndices.front()))));
}

// Linux XP2 RVA 0x2dd99d0
AutoVariableString NaturalWonderVolcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNaturalWonderVolcano=%i", m_eNaturalWonderVolcano);
    return text;
}

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd8580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::NaturalWonderVolcano & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
