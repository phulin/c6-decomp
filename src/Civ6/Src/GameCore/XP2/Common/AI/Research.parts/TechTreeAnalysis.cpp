#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/TechTreeAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2183b10
OStream& operator<<(OStream& stream, const GameCore::AI::TechTreeAnalysis& value) {
    const int version = 3;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_tech),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_nextTech),
                     GameCore::Definitions::GetTechnologyDefinitions());
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_turnsToResearch;
    stream << value.m_value;
    stream << value.m_fullValue;
    stream << value.m_hasTech;
    stream << value.m_isRepeatable;
    stream << value.m_hasBoost;
    stream << value.m_isLeaf;
    return stream;
}

// Linux XP2 RVA 0x2183be0
IStream& operator>>(IStream& stream, GameCore::AI::TechTreeAnalysis& value) {
    int version;
    stream >> version;
    value.m_tech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    value.m_nextTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    stream >> value.m_turnsToResearch;
    stream >> value.m_value;
    stream >> value.m_fullValue;
    stream >> value.m_hasTech;
    ReadVersioned(stream, value.m_isRepeatable, version, 3,
                  value.m_tech != GameCore::TechTypes(-1) &&
                      GameCore::Definitions::GetTechnologyDefinitions().At(
                          static_cast<unsigned int>(value.m_tech))->IsRepeatable());
    stream >> value.m_hasBoost;
    ReadVersioned(stream, value.m_isLeaf, version, 2, false);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    return stream;
}

} // namespace Serialization

#include <algorithm>

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "au/GameCore/AI/TechTreeAnalysis.cpp.h"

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
            m_turnsToResearch = std::max(0, estimatedTurns);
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

} // namespace GameCore::AI

// Linux XP2 RVA 0x2184020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TechTreeAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
