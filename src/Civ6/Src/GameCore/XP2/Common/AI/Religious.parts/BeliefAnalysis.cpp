#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/BeliefAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2171680
OStream& operator<<(OStream& stream, const GameCore::AI::BeliefAnalysis& value) {
    const int version = 1;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_belief),
                     GameCore::Definitions::GetBeliefDefinitions());
    EnumToStream(stream, value.m_beliefClass);
    stream << value.m_isTaken;
    stream << value.m_expectedBonusValue;
    return stream;
}

// Linux XP2 RVA 0x2171710
IStream& operator>>(IStream& stream, GameCore::AI::BeliefAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    value.m_belief = static_cast<GameCore::BeliefTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBeliefDefinitions()));
    EnumFromStream(stream, value.m_beliefClass);
    stream >> value.m_isTaken;
    stream >> value.m_expectedBonusValue;
    if (value.m_belief != GameCore::BeliefTypes(-1))
        value.Initialize(value.m_belief, value.m_player);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameCore/AI/BeliefAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2171790
void BeliefAnalysis::Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player) {
    m_belief = belief;
    m_player = player;

    const GameCore::Definition::Belief * const & beliefDef =
        Definitions::GetBeliefDefinitions().At(static_cast<uint>(m_belief));
    if (!beliefDef) return;

    m_beliefClass = static_cast<GameCore::BeliefClassTypes>(
        beliefDef->GetBeliefClassTypeReference()->GetCollectionIndex());

    if (m_modAnalyzers.size() != 0) return;

    GameEffects::DatabaseUtility & databaseUtility =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = GameEffects::DatabaseUtility::GetBeliefModifiersSql();
    auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, beliefDef->GetBeliefType());
    m_modAnalyzers.reserve(static_cast<uint>(modifiers.size()));
    for (auto & mod : modifiers) {
        m_modAnalyzers.push_back();
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
            .InitializeModifierAnalysis(mod, m_modAnalyzers.back());
    }
}

// Linux XP2 RVA 0x2172170
BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs)
    : m_player(nullptr), m_belief(static_cast<decltype(m_belief)>(-1)), m_beliefClass(static_cast<decltype(m_beliefClass)>(-1)), m_isTaken(false), m_expectedBonusValue(static_cast<decltype(m_expectedBonusValue)>(-1)) {
    std::swap(m_player, rhs.m_player);
    std::swap(m_belief, rhs.m_belief);
    std::swap(m_beliefClass, rhs.m_beliefClass);
    std::swap(m_isTaken, rhs.m_isTaken);
    std::swap(m_expectedBonusValue, rhs.m_expectedBonusValue);
    std::swap(m_modAnalyzers, rhs.m_modAnalyzers);
}

// Linux XP2 RVA 0x2172270
void BeliefAnalysis::Execute(const uint32 threadId) {
    if (!m_player || m_belief == BeliefTypes::NO_BELIEF) return;

    const auto& religion = Game::Religion::Get();
    m_isTaken = false;
    if (religion.IsInSomePantheon(m_belief) || religion.IsInSomeReligion(m_belief)) {
        m_isTaken = true;
        m_expectedBonusValue = -1;
        return;
    }

    const auto* myReligion = religion.GetReligionCreatedByPlayer(m_player->GetID());
    if (myReligion) {
        for (const auto& belief : myReligion->m_Beliefs) {
            const auto* beliefDef = Definitions::GetBeliefDefinitions().At(uint(belief));
            if (beliefDef && BeliefClassTypes(beliefDef->GetBeliefClassTypeReference()->GetCollectionIndex()) == m_beliefClass) {
                m_isTaken = true;
                m_expectedBonusValue = -1;
                return;
            }
        }
    }

    m_expectedBonusValue = 0;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_expectedBonusValue = ValueManager::Value(m_belief, discount, 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::LONG), *m_player, &m_modAnalyzers);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2171f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BeliefAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2172420
void BeliefAnalysisJob::Execute(const uint32 threadId) {
    if (m_evaluations) {
        for (auto& evaluation : *m_evaluations) evaluation.Execute(threadId);
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI
