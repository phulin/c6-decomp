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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"

// Linux XP2 RVA 0x2189db0
int GameCore::AI::TechTreeAnalysis::GetNumTurns() const {
    return m_turnsToResearch;
}

// Linux XP2 RVA 0x2189dc0
bool GameCore::AI::TechTreeAnalysis::HasBoost() const {
    return m_hasBoost;
}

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
                m_units.push_back(GameCore::UnitTypes{
                    static_cast<int>(unit->GetCollectionIndex())});
            }
        }
    }

    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (const auto& building : buildings) {
        if (building->GetPrereqTechReference() != nullptr) {
            if (building->GetPrereqTechReference()->GetCollectionIndex() ==
                static_cast<unsigned>(m_tech)) {
                m_buildings.push_back(GameCore::BuildingTypes{
                    static_cast<int>(building->GetPrereqTechReference()
                                         ->GetCollectionIndex())});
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

// Linux XP2 RVA 0x218a000
void TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    if (!m_hasTech) m_fullValue += amount;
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

    for (int currentDepth = 0; currentDepth < ALLOWED_DEPTH; ++currentDepth) {
        if (neededTechs.size() == 0) break;
        ::Types::Vector<GameCore::TechTypes,
                        ::Types::LinearAlloc::Default<1, 0> > depthTechs;
        for (const GameCore::TechTypes tech : neededTechs) {
            if (tech != m_tech) {
                const GameCore::FixedPoint& value =
                    techAnalysis[static_cast<int>(tech)].m_value;
                const GameCore::FixedPoint zero(0);
                m_fullValue += value < zero ? zero : value;
            }

            for (const GameCore::TechTypes prereq :
                 gameTechs.GetTechPrerequisites(tech)) {
                if (m_player->GetTechs().HasTech(prereq)) continue;
                if (std::find(depthTechs.begin(), depthTechs.end(), prereq) ==
                    depthTechs.end()) {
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
    : m_tech{-1}, m_nextTech{-1}, m_player(nullptr),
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
        currentResearch ? *currentResearch : GameCore::TechTypes{-1};

    if (!m_hasBoost)
        m_hasBoost = playerTechs.HasBoostBeenTriggered(m_tech);

    if (!m_isRepeatable &&
        (m_hasTech || playerTechs.HasTech(m_tech))) {
        m_hasTech = true;
        m_value = 0;
    } else {
        int estimatedTurns;
        ::Types::Vector<GameCore::TechTypes,
                        ::Types::LinearAlloc::Default<1, 0> > neededTechs;
        neededTechs.push_back(m_tech);
        estimatedTurns = 0;

        for (int currentDepth = 0; currentDepth < ALLOWED_DEPTH; ++currentDepth) {
            if (neededTechs.size() == 0) break;
            ::Types::Vector<GameCore::TechTypes,
                            ::Types::LinearAlloc::Default<1, 0> > depthTechs;

            for (const GameCore::TechTypes tech : neededTechs) {
                int numTurnsLeft = m_player->GetTechs().GetTurnsLeft(tech);
                if (numTurnsLeft <= 0)
                    numTurnsLeft = gameTechs.GetTechCost(tech, false);
                estimatedTurns += numTurnsLeft;

                if (m_player->GetTechs().CanResearch(tech)) continue;

                for (const GameCore::TechTypes prereq :
                     gameTechs.GetTechPrerequisites(tech)) {
                    if (playerTechs.HasTech(prereq)) continue;

                    const auto found = std::find(
                        depthTechs.begin(), depthTechs.end(), prereq);
                    if (found == depthTechs.end()) {
                        depthTechs.push_back(prereq);
                        if (prereq != researchType) m_nextTech = prereq;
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
    }

    m_fullValue = m_value;
}

// Linux XP2 RVA 0x21843a0
void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
}

// Linux XP2 RVA 0x2189d00
GameCore::TechTypes TechTreeAnalysis::GoalTech() const { return m_tech; }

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

} // namespace GameCore::AI
