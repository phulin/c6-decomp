#include <algorithm>

#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Techs.hpp"

extern template FixedPointT<8>::FixedPointT(int);

// Linux XP2 RVA 0x2189f60
bool GameCore::AI::TechTreeAnalysis::HasTech() const {
    return m_hasTech;
}

// Linux XP2 RVA 0x218a5f0
bool GameCore::AI::TechTreeAnalysis::IsLeaf() const {
    return m_isLeaf;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2184190
void TechTreeAnalysis::Initialize(GameCore::TechTypes tech,
                                  const GameCore::Player::Instance& player) {
    m_tech = tech;
    m_nextTech = tech;
    m_hasTech = false;
    m_hasBoost = false;
    const unsigned index = static_cast<unsigned>(tech);
    m_isRepeatable =
        GameCore::Definitions::GetTechnologyDefinitions().At(index)->IsRepeatable();
    m_player = &player;
    m_value = 0;
    m_fullValue = 0;

    const auto& units = GameCore::Definitions::GetUnitDefinitions();
    for (const auto& unit : units) {
        if (unit->GetPrereqTechReference() != nullptr) {
            if (unit->GetPrereqTechReference()->GetCollectionIndex() ==
                static_cast<unsigned>(m_tech)) {
                m_units.push_back(static_cast<GameCore::UnitTypes>(static_cast<int>(unit->GetCollectionIndex())));
            }
        }
    }

    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (const auto& building : buildings) {
        if (building->GetPrereqTechReference() != nullptr) {
            if (building->GetPrereqTechReference()->GetCollectionIndex() ==
                static_cast<unsigned>(m_tech)) {
                m_buildings.push_back(static_cast<GameCore::BuildingTypes>(static_cast<int>(building->GetPrereqTechReference()
                                         ->GetCollectionIndex())));
            }
        }
    }

    m_isLeaf = true;
    const GameCore::Game::Techs& gameTechs = GameCore::Game::Techs::Get();
    for (const GameCore::TechTypes checkTech : gameTechs) {
        const auto& prerequisites = gameTechs.GetTechPrerequisites(checkTech);
        for (const GameCore::TechTypes checkTechPrereq : prerequisites) {
            if (checkTechPrereq == tech) {
                m_isLeaf = false;
                break;
            }
        }
        if (!m_isLeaf) break;
    }
}

// Linux XP2 RVA 0x2189d20
GameCore::FixedPoint TechTreeAnalysis::Value() const {
    return m_fullValue;
}

// Linux XP2 RVA 0x2190b00
GameCore::FixedPoint TechTreeAnalysis::SoloValue() const {
    return m_value;
}

// Linux XP2 RVA 0x2184770
void TechTreeAnalysis::CalculateFullValue(
    const ::Types::Vector<GameCore::AI::TechTreeAnalysis,
                          ::Types::LinearAlloc::Default<1, 0> >& techAnalysis,
    bool isFavored) {
    if (m_turnsToResearch < 0) return;

    ::Types::Vector<GameCore::TechTypes,
                    ::Types::LinearAlloc::Default<1, 0> > neededTechs;
    neededTechs.push_back(m_tech);
    const GameCore::Game::Techs& gameTechs = GameCore::Game::Techs::Get();

    int currentDepth = 0;
    while (currentDepth < ALLOWED_DEPTH && neededTechs.size() > 0) {
        ++currentDepth;
        ::Types::Vector<GameCore::TechTypes,
                        ::Types::LinearAlloc::Default<1, 0> > depthTechs;
        for (const GameCore::TechTypes tech : neededTechs) {
            if (tech != m_tech) {
                m_fullValue += std::max(
                    techAnalysis[static_cast<int>(tech)].m_value, FixedPoint{0});
            }

            for (const GameCore::TechTypes prereq :
                 gameTechs.GetTechPrerequisites(tech)) {
                if (!m_player->GetTechs().HasTech(prereq) &&
                    std::find(depthTechs.begin(), depthTechs.end(), prereq) == depthTechs.end()) {
                    depthTechs.push_back(prereq);
                }
            }
        }
        neededTechs = depthTechs;
    }

    if (isFavored) m_fullValue *= GameCore::FixedPoint(1.5f);
}

// Linux XP2 RVA 0x2184100
TechTreeAnalysis::TechTreeAnalysis()
    : m_tech(static_cast<decltype(m_tech)>(-1)), m_nextTech(static_cast<decltype(m_nextTech)>(-1)), m_player(nullptr),
      m_value(0), m_fullValue(0), m_hasTech(false), m_hasBoost(false),
      m_turnsToResearch(-1) {}

// Linux XP2 RVA 0x21843d0
void TechTreeAnalysis::Evaluate() {
    m_nextTech = m_tech;
    const GameCore::Player::Techs& playerTechs = m_player->GetTechs();
    const GameCore::Game::Techs& gameTechs = GameCore::Game::Techs::Get();
    m_turnsToResearch = -1;

    const GameCore::TechTypes* currentResearch =
        playerTechs.GetResearchQueue().Front();
    const GameCore::TechTypes researchType =
        currentResearch ? *currentResearch : static_cast<GameCore::TechTypes>(-1);

    if (!m_hasBoost)
        m_hasBoost = playerTechs.HasBoostBeenTriggered(m_tech);

    if (m_isRepeatable || (!m_hasTech && !playerTechs.HasTech(m_tech))) {
        int estimatedTurns = 0;
        ::Types::Vector<GameCore::TechTypes,
                        ::Types::LinearAlloc::Default<1, 0> > neededTechs;
        neededTechs.push_back(m_tech);

        int currentDepth = 0;
        while (currentDepth < ALLOWED_DEPTH && neededTechs.size() > 0) {
            ++currentDepth;
            ::Types::Vector<GameCore::TechTypes,
                            ::Types::LinearAlloc::Default<1, 0> > depthTechs;

            for (const GameCore::TechTypes tech : neededTechs) {
                int numTurnsLeft = m_player->GetTechs().GetTurnsLeft(tech);
                if (numTurnsLeft <= 0)
                    numTurnsLeft = gameTechs.GetTechCost(tech, false);
                estimatedTurns += numTurnsLeft;

                if (!m_player->GetTechs().CanResearch(tech)) {
                    for (GameCore::TechTypes prereq : gameTechs.GetTechPrerequisites(tech)) {
                        if (!playerTechs.HasTech(prereq) &&
                            std::find(depthTechs.begin(), depthTechs.end(), prereq) == depthTechs.end()) {
                            depthTechs.push_back(prereq);
                            if (prereq != researchType) m_nextTech = prereq;
                        }
                    }
                }
            }

            neededTechs = depthTechs;
        }

        if (neededTechs.size() == 0) {
            m_turnsToResearch = estimatedTurns < 0 ? 0 : estimatedTurns;
            const GameCore::FixedPoint discountRate =
                m_player->GetGrandStrategicAI().GetPlayerDiscount();
            m_value = ValueManager::Value(
                m_tech, discountRate, m_turnsToResearch,
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                    ValueHorizon::STANDARD),
                *m_player,
                &m_player->GetResearchAI().GetTechModifierAnalyzers()[
                    static_cast<int>(m_tech)]);
        }
    } else {
        m_hasTech = true;
        m_value = 0;
    }

    m_fullValue = m_value;
}

// Linux XP2 RVA 0x21843a0
void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
}

// Linux XP2 RVA 0x2189d70
GameCore::TechTypes TechTreeAnalysis::NextTech() const { return m_nextTech; }

// Linux XP2 RVA 0x2189fb0
int TechTreeAnalysis::GetNumUnits() const { return static_cast<int>(m_units.size()); }

// Linux XP2 RVA 0x2189fc0
GameCore::UnitTypes TechTreeAnalysis::GetUnit(int i) const { return m_units[i]; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2184170
TechTreeAnalysis::~TechTreeAnalysis() = default;

// Linux XP2 RVA 0x2184070
AutoVariableString TechTreeAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Goal: %d, Next: %d, Value: %3.1f, Full Value: %3.1f, Turns: %d",
        m_tech, m_nextTech, m_value.AsFloat(), m_fullValue.AsFloat(), m_turnsToResearch);
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2184020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TechTreeAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
