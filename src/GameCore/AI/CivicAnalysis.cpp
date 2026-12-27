#include "GameCore/AI/CivicAnalyzer.hpp"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAiAnalyzers.inl"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceCultureAI.inl"
#include <algorithm>
#include <utility>

// (conversion instantiation removed)

// Linux XP2 RVA 0x2037920
bool GameCore::AI::CivicAnalysis::IsOwned() const {
    return m_isOwned;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202a7e0
CivicAnalysis::CivicAnalysis()
    : m_player(nullptr), m_civic(static_cast<decltype(m_civic)>(-1)), m_isOwned(false),
    m_isFavored(false), m_hasBoost(false), m_isRepeatable(false), m_soloValue(0), m_fullValue(0),
    m_turnsToUnlock(-1), m_nextCivicNeeded(static_cast<decltype(m_nextCivicNeeded)>(-1)) {}

// Linux XP2 RVA 0x2037950
GameCore::CivicTypes CivicAnalysis::NextCivicNeeded() const { return m_nextCivicNeeded; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x202a850
CivicAnalysis::~CivicAnalysis() = default;

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20282c0
void CivicAnalysis::Initialize(GameCore::CivicTypes civic,
    const GameCore::Player::Instance * player) {
    m_player = player;
    m_civic = civic;
    m_unlockedGovts.clear();
    m_unlockedPolicies.clear();

    m_isRepeatable = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<uint>(civic))->IsRepeatable();
    const auto * civicDef = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<uint>(civic));

    m_unlockedGovts.reserve(civicDef->GetGovernmentCollection().GetCount());
    for (const auto & govt : civicDef->GetGovernmentCollection()) {
        GameCore::GovernmentTypes govtType =
            static_cast<GameCore::GovernmentTypes>(govt->GetCollectionIndex());
        m_unlockedGovts.push_back(govtType);
    }

    m_unlockedPolicies.reserve(civicDef->GetPolicyCollection().GetCount());
    for (const auto & policy : civicDef->GetPolicyCollection()) {
        GameCore::PolicyTypes policyType =
            static_cast<GameCore::PolicyTypes>(policy->GetCollectionIndex());
        m_unlockedPolicies.push_back(policyType);
    }
}

// Linux XP2 RVA 0x202acd0
void CivicAnalysis::CalculateFullValue(
    const ::Types::Vector<GameCore::AI::CivicAnalysis,
        ::Types::LinearAlloc::Default<1, 0> > & civicAnalysis,
    bool isFavored) {
    if (m_turnsToUnlock < 0)
        return;

    m_fullValue = 0;
    ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > neededCivics;
    ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > depthCivics;
    neededCivics.push_back(m_civic);
    const auto & gameCivics = GameCore::Game::Culture::Get();

    int currentDepth = 0;
    while (currentDepth < ALLOWED_DEPTH && neededCivics.size() > 0) {
        ++currentDepth;
        for (GameCore::CivicTypes civic : neededCivics) {
            if (civic != static_cast<GameCore::CivicTypes>(-1)
                && static_cast<int>(civic) < static_cast<int>(civicAnalysis.size())) {
                m_fullValue += std::max(
                    civicAnalysis[static_cast<int>(civic)].m_soloValue, FixedPoint{0});
                const auto & prereqs = gameCivics.GetCivicPrerequisites(civic);
                depthCivics.reserve(prereqs.size());
                for (GameCore::CivicTypes prereq : prereqs) {
                    if (std::find(depthCivics.begin(), depthCivics.end(), prereq)
                        == depthCivics.end()) {
                        depthCivics.push_back(prereq);
                    }
                }
            }
        }

        neededCivics = std::move(depthCivics);
        depthCivics.clear();
    }

    if (isFavored)
        m_fullValue *= FixedPoint{1.5f};
}

// Linux XP2 RVA 0x202a870
void CivicAnalysis::Execute(const uint32) {
    if (m_civic == static_cast<GameCore::CivicTypes>(-1) || !m_player)
        return;

    m_turnsToUnlock = -1;
    m_isFavored = false;
    m_soloValue = 0;
    m_nextCivicNeeded = m_civic;

    const auto & playerCivics = m_player->GetCulture();
    const auto & gameCivics = GameCore::Game::Culture::Get();
    const GameCore::CivicTypes * currentResearch =
        playerCivics.GetCivicQueue().Front();
    GameCore::CivicTypes researchType = currentResearch
        ? *currentResearch : static_cast<GameCore::CivicTypes>(-1);

    if (m_isRepeatable || (!m_isOwned && !playerCivics.HasCivic(m_civic))) {
        int estimatedTurns = 0;

        if (!m_hasBoost && playerCivics.HasBoostBeenTriggered(m_civic))
            m_hasBoost = true;

        ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > neededCivics;
        ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > depthCivics;
        neededCivics.push_back(m_civic);

        int currentDepth = 0;
        while (currentDepth < ALLOWED_DEPTH && neededCivics.size() > 0) {
            ++currentDepth;
            for (const GameCore::CivicTypes civic : neededCivics) {
                int numTurnsLeft = m_player->GetCulture().GetTurnsLeft(civic);
                estimatedTurns += numTurnsLeft > 0 ? numTurnsLeft : gameCivics.GetCivicCost(civic, false);
                if (!m_player->GetCulture().CanProgress(civic)) {
                    const auto & prereqs = gameCivics.GetCivicPrerequisites(civic);
                    depthCivics.reserve(static_cast<unsigned int>(prereqs.size()));
                    for (GameCore::CivicTypes prereq : prereqs) {
                        if (!playerCivics.HasCivic(prereq) &&
                            std::find(depthCivics.begin(), depthCivics.end(), prereq) == depthCivics.end()) {
                            depthCivics.push_back(prereq);
                            if (prereq != researchType)
                                m_nextCivicNeeded = prereq;
                        }
                    }
                }
            }

            neededCivics = std::move(depthCivics);
            depthCivics.clear();
        }

        if (neededCivics.size() == 0) {
            m_turnsToUnlock = estimatedTurns < 0 ? 0 : estimatedTurns;
            const FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
            m_soloValue = ValueManager::Value(m_civic, discountRate, m_turnsToUnlock,
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                    ValueHorizon::STANDARD), *m_player, m_unlockedPolicies, m_unlockedGovts,
                m_player->GetCultureAI().GetPolicyAnalyzers(),
                m_player->GetCultureAI().GetGovernmentAnalyzers(),
                &m_player->GetCultureAI().GetCivicAnalyzers()[static_cast<int>(m_civic)]);
        }
    } else {
        m_isOwned = true;
        m_soloValue = 0;
    }

    m_fullValue = m_soloValue;
}

// Linux XP2 RVA 0x2037970
GameCore::FixedPoint CivicAnalysis::Value() const {
    return m_fullValue;
}

// Linux XP2 RVA 0x20379b0
void CivicAnalysis::Increase(GameCore::FixedPoint value) {
    m_fullValue += value;
}

// Linux XP2 RVA 0x2053150
GameCore::FixedPoint CivicAnalysis::SoloValue() const {
    return m_soloValue;
}

// Linux XP2 RVA 0x202b4d0
void CivicAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyzers)
        for (GameCore::AI::CivicAnalysis & analyzer : *m_analyzers) analyzer.Execute(nThreadID);
    m_isUpdated = true;
}

// Linux XP2 RVA 0x202a400
AutoVariableString CivicAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Civic %d, %s / %s / %s, %d turns, %3.1f solo, %3.1f full",
        m_civic, (m_isOwned ? "Owned" : "Unowned"), (m_isFavored ? "Favored" : "Normal"),
        (m_hasBoost ? "Boosted" : "Unboosted"), m_turnsToUnlock, m_soloValue.AsFloat(),
        m_fullValue.AsFloat());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a3b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CivicAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
