#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/DiplomaticActionHandler.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/DiplomaticActionHandler.cpp.h"
#include "au/Serialization/GameCore/AI/ActionEvalVector.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "au/GameCore/AI/DiplomaticActionHandlerText.cpp.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "au/GameCore/AI/ActionEvalVector.cpp.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ResearchAgreementEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DefensivePactEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DeclareFriendEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DemandTributeEvaluator.hpp"
#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticDelegationEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticEmbassyEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontConvertEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSpyEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/MakeAllianceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/OpenBordersEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ThirdPartyWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include <algorithm>
#include <cmath>
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "au/GameCore/AI/DiplomaticActions.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DeclareWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DefaultDiplomaticActionEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/GrantInfluenceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/JointWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/MinorCivWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeAllianceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposePeaceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/RequestAssistanceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/SurpriseWarEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "au/GameCore/AI/DiplomaticActionEvaluators.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "au/GameCore/AI/DeclareWarEvaluator.cpp.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "au/GameCore/AI/ProposePeaceEvaluator.cpp.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "au/GameCore/AI/ProposeAllianceEvaluator.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "au/GameCore/AI/ProposeDealEvaluator.cpp.h"
#include "au/GameCore/AI/RequestAssistanceEvaluator.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "au/GameCore/AI/MinorCivWarEvaluator.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/AI/GrantInfluenceEvaluator.cpp.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "au/GameCore/AI/DefaultDiplomaticActionEvaluator.cpp.h"
#include "au/GameCore/AI/JointWarEvaluator.cpp.h"
#include "au/GameCore/AI/KeepPromiseDontConvertEvaluator.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/SurpriseWarEvaluator.hpp"
#include "au/GameCore/AI/SurpriseWarEvaluator.cpp.h"
#include "au/GameCore/AI/ThirdPartyWarEvaluator.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2083de0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticActionHandler& value) {
    const int version = 5;
    stream << version;
    EnumToStream(stream, value.m_owner);
    EnumToStream(stream, value.m_opponent);
    if (value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER) {
        WriteIndexHashArray(stream, value.m_desirability.data(), GameCore::Definitions::GetDiplomaticActionDefinitions());
        WriteIndexHashArray(stream, value.m_cost.data(), GameCore::Definitions::GetDiplomaticActionDefinitions());
    }
    stream << value.m_allianceValue;
    stream << value.m_warValue;
    stream << value.m_warValuePenalties;
    stream << value.m_isInitialized;
    return stream;
}

// Linux XP2 RVA 0x2083eb0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticActionHandler& value) {
    int version;
    stream >> version;
    value.m_isInitialized = false;
    EnumFromStream(stream, value.m_owner);
    EnumFromStream(stream, value.m_opponent);
    if (value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER) {
        value.Initialize(value.m_owner, value.m_opponent);
        ReadIndexHashArrayVersioned(stream, value.m_desirability.data(),
                                    GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 2,
                                    GameCore::FixedPoint(0));
        ReadIndexHashArrayVersioned(stream, value.m_cost.data(),
                                    GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 2,
                                    GameCore::FixedPoint(0));
    }
    if (version <= 1) {
        value.m_desirability.resize(GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
        stream >> value.m_desirability;
        value.m_cost.resize(GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
        stream >> value.m_cost;
    }
    ReadVersioned(stream, value.m_allianceValue, version, 5, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_warValue, version, 4, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_warValuePenalties, version, 4, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_isInitialized, version, 3,
                  value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;

// Linux XP2 RVA 0x20840e0
void DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    m_evaluators = &Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticActionEvaluators();
    m_owner = owner;
    m_opponent = opponent;
    if (!m_isInitialized) {
        m_desirability.assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), FixedPoint{0});
        m_cost.assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), FixedPoint{1000});
    }
    m_desirabilityEvaluators.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    for (unsigned i = 0; i < Definitions::GetDiplomaticActionDefinitions().GetCount(); ++i)
        m_desirabilityEvaluators[i].Initialize(this, static_cast<DiplomaticActions>(i));
    m_isInitialized = true;
}

// Linux XP2 RVA 0x20858e0
DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs)
    : m_isInitialized(false),
      m_evaluators(nullptr),
      m_owner(static_cast<PlayerTypes>(-1)),
      m_opponent(static_cast<PlayerTypes>(-1)),
      m_allianceValue(0),
      m_warValue(0),
      m_warValuePenalties(0) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2085aa0
void DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    m_parent = parent;
    m_action = action;
}

// Linux XP2 RVA 0x2085ab0
void DiplomaticActionHandler::Uninitialize() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = static_cast<PlayerTypes>(-1);
    m_desirabilityEvaluators.clear();
}

// Linux XP2 RVA 0x2085cc0
void DiplomaticActionHandler::ChangeDesirability(DiplomaticActions action, FixedPoint value) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirability.size());
    if (index >= 0 && size > index)
        m_desirability[static_cast<unsigned>(index)] += value;

    if (action != INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) return;
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_HOLY_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, value);
}

// Linux XP2 RVA 0x2085ec0
void DiplomaticActionHandler::ChangeCost(DiplomaticActions action, FixedPoint value) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_cost.size());
    if (index >= 0 && size > index)
        m_cost[static_cast<unsigned>(index)] += value;

    if (action != INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) return;
    ChangeCost(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_HOLY_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, value);
}

// Linux XP2 RVA 0x2085ad0
void DiplomaticActionHandler::Execute(const uint32 nThreadID) {
    if (m_owner == static_cast<PlayerTypes>(-1) || m_opponent == static_cast<PlayerTypes>(-1)) return;

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    m_allianceValue = ValueManager::AllianceValue(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    m_warValue = ValueManager::WarValue(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    m_warValuePenalties = ValueManager::WarCost(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    for (auto& evaluator : m_desirabilityEvaluators) evaluator.Evaluate();
}

// Linux XP2 RVA 0x20860c0
GameCore::FixedPoint DiplomaticActionHandler::Desirability(
    GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam,
    GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return GameCore::FixedPoint{0};
    if (!m_evaluators->MustReevaluate(action) && action != static_cast<DiplomaticActions>(-1))
        return m_desirability[unsigned(action)];

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    int dummyVal = -1;
    if (!dealInfo) dealInfo = &dummyVal;
    uint otherDummy = ~uint{0};
    if (!secondParam) secondParam = &otherDummy;
    return m_evaluators->EvaluateDeal(action, owner, opponent, *dealInfo, *secondParam, direction);
}

// Linux XP2 RVA 0x20861a0
GameCore::FixedPoint DiplomaticActionHandler::Cost(
    GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam,
    GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return GameCore::FixedPoint{0};
    if (!m_evaluators->MustReevaluate(action) && action != static_cast<DiplomaticActions>(-1))
        return m_cost[unsigned(action)];

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    int dummyVal = -1;
    if (!dealInfo) dealInfo = &dummyVal;
    uint otherDummy = ~uint{0};
    if (!secondParam) secondParam = &otherDummy;
    return m_evaluators->EvaluateDeal(action, owner, opponent, *dealInfo, *secondParam, direction);
}

// Linux XP2 RVA 0x2086280
bool DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    if (!IsInitialized()) return false;
    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    if (owner.GetDiplomaticAI().GetPartnerActionClosed(m_opponent, action)) return false;
    return m_evaluators->IsReady(action, owner, opponent, isPrepped);
}

// Linux XP2 RVA 0x20862f0
void DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    if (!IsInitialized()) return;
    auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    m_evaluators->PrepareForAction(action, owner, opponent);
}

// Linux XP2 RVA 0x2086330
void DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    if (!IsInitialized()) return;
    auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    m_evaluators->TakeAction(action, owner, opponent);
}

// Linux XP2 RVA 0x2086370
DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    m_parent = nullptr;
    m_action = static_cast<DiplomaticActions>(-1);
}

// Linux XP2 RVA 0x2085c00
void DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    const auto& owner = Context::Globals::GetPlayer(m_parent->m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_parent->m_opponent);
    const auto& ownerDiplomacy = owner.GetDiplomaticAI();
    m_parent->m_cost[unsigned(m_action)] =
        m_parent->m_evaluators->Cost(m_action, owner, opponent, &ownerDiplomacy);
    m_parent->m_desirability[unsigned(m_action)] =
        m_parent->m_evaluators->Desirability(m_action, owner, opponent, &ownerDiplomacy);
}

// Linux XP2 RVA 0x2085990
GameCore::AI::DiplomaticActionHandler & DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    std::swap(m_isInitialized, rhs.m_isInitialized);
    std::swap(m_evaluators, rhs.m_evaluators);
    std::swap(m_owner, rhs.m_owner);
    std::swap(m_opponent, rhs.m_opponent);
    std::swap(m_allianceValue, rhs.m_allianceValue);
    std::swap(m_warValue, rhs.m_warValue);
    std::swap(m_warValuePenalties, rhs.m_warValuePenalties);
    eastl::swap(m_desirabilityEvaluators, rhs.m_desirabilityEvaluators);
    eastl::swap(m_desirability, rhs.m_desirability);
    eastl::swap(m_cost, rhs.m_cost);
    return *this;
}

DiplomaticActionHandler::~DiplomaticActionHandler() = default;
}

namespace Serialization {

// Linux XP2 RVA 0x20841f0
OStream& operator<<(OStream& stream, const GameCore::AI::ActionEvalVector& value) {
    const int version = 2;
    stream << version;
    stream << value.m_actions;
    stream << value.m_isUpdated;
    return stream;
}

// Linux XP2 RVA 0x2084240
IStream& operator>>(IStream& stream, GameCore::AI::ActionEvalVector& value) {
    int version;
    stream >> version;
    stream >> value.m_actions;
    ReadVersioned(stream, value.m_isUpdated, version, 2, false);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2084330
AutoVariableString DiplomaticActionHandler::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Diplo Actions %i to %i, Init=%i, Alliance=%3.2f, War=%3.2f, War Penalty=%3.2f, Desired=",
        m_owner, m_opponent, m_isInitialized, m_allianceValue.AsFloat(), m_warValue.AsFloat(),
        m_warValuePenalties.AsFloat());
    text << m_desirability;
    text.append(", Cost=");
    text << m_cost;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20842e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticActionHandler & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20863d0
void ActionEvalVector::Initialize(int numPlayers) {
    m_actions.resize(numPlayers);
}

// Linux XP2 RVA 0x20863e0
void ActionEvalVector::Execute(const uint32 nThreadID) {
    [[maybe_unused]] auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (auto& actionEval : m_actions) {
        if (actionEval.m_owner != PlayerTypes::NO_PLAYER && actionEval.m_opponent != PlayerTypes::NO_PLAYER)
            actionEval.Execute(nThreadID);
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2086380
ActionEvalVector::ActionEvalVector() : m_isUpdated(false) {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2084410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ActionEvalVector & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI::DiploActions {

// Linux XP2 RVA 0x20844d0
GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a,
                                  const GameCore::Player::Instance & b,
                                  const GameCore::AI::Diplomatic * diplo,
                                  GameCore::AI::DiplomaticActions action) {
    FixedPoint cost{0};
    const int stateIndex = diplo->GetDiplomaticStateIndex(static_cast<PlayerTypes>(b.GetID()));
    if (stateIndex < 0) return FixedPoint{10000};

    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    const auto & stateDef = Definitions::GetDiplomaticStateDefinitions().At(
        static_cast<unsigned>(stateIndex));
    for (const auto * const & stateAction : stateDef->GetValidActions()) {
        if (!stateAction || !stateAction->GetDiplomaticActionReference()) continue;
        if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() !=
            static_cast<unsigned>(action))
            continue;

        cost = stateAction->GetCost();
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            cost = zero < cost ? zero : cost;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            cost = cost < zero ? zero : cost;
        }
        auto payment = ValueManager::NormalizeYields(
            FixedPoint{Rules::Economic::Get().GetDiplomaticActionCost(
                stateAction->GetDiplomaticActionReference()->GetDiplomaticActionTypeHash())},
            YIELD_GOLD, &a);
        if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            payment = payment < zero ? zero : payment;
        } else if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            payment = zero < payment ? zero : payment;
        }
        cost -= payment;
    }
    return cost;
}

// Linux XP2 RVA 0x2084750
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a,
                                   const GameCore::Player::Instance & b,
                                   const GameCore::AI::Diplomatic * diplo,
                                   GameCore::AI::DiplomaticActions action) {
    FixedPoint worth{0};
    const int stateIndex = diplo->GetDiplomaticStateIndex(static_cast<PlayerTypes>(b.GetID()));
    if (stateIndex < 0) return FixedPoint{10000};

    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    const auto & stateDef = Definitions::GetDiplomaticStateDefinitions().At(
        static_cast<unsigned>(stateIndex));
    for (const auto * const & stateAction : stateDef->GetValidActions()) {
        if (!stateAction || !stateAction->GetDiplomaticActionReference()) continue;
        if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() !=
            static_cast<unsigned>(action))
            continue;

        worth = stateAction->GetWorth();
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            worth = worth < zero ? zero : worth;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            worth = zero < worth ? zero : worth;
        }
        auto payment = ValueManager::NormalizeYields(
            FixedPoint{Rules::Economic::Get().GetDiplomaticActionCost(
                stateAction->GetDiplomaticActionReference()->GetDiplomaticActionTypeHash())},
            YIELD_GOLD, &a);
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            payment = zero < payment ? zero : payment;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            payment = payment < zero ? zero : payment;
        }
        worth -= payment;
    }
    worth += diplo->GetPartnerActionWorth(static_cast<PlayerTypes>(b.GetID()), action);
    return worth;
}

} // namespace GameCore::AI::DiploActions

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;

bool ms_bForceDelegationWithHuman = false;
bool ms_bForceDelegationWithAI = false;

// Linux XP2 RVA 0x2086450
GameCore::FixedPoint DeclareFriendEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    cost -= GameCore::FixedPoint(
        diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())) ? 20 : 0);

    if (owner.GetMilitaryAI().HasOperationAgainst(
            static_cast<GameCore::PlayerTypes>(other.GetID()), false, 0,
            GameCore::AI::Operation::OP_NO_POSITION))
        cost += GameCore::FixedPoint(30);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            cost -= GameCore::FixedPoint(5);
    }
    return cost;
}

// Linux XP2 RVA 0x2086640
GameCore::FixedPoint DeclareFriendEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return GameCore::FixedPoint(0);

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, action);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    worth += GameCore::FixedPoint(
        diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())) ? 20 : 0);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            worth += GameCore::FixedPoint(20);
    }
    return worth;
}

// Linux XP2 RVA 0x2087ed0
GameCore::FixedPoint DemandTributeEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return cost;
}

// Linux XP2 RVA 0x2087f40
GameCore::FixedPoint DemandTributeEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, action);
    worth += GameCore::FixedPoint{
        diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())) ? -10 : 0};

    if (owner.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true) <= 2 * other.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true)) {
        if (owner.GetEra() == other.GetEra()) return worth;
        if (GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(owner.GetEra()))
                ->GetChronologyIndex() <=
            GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(other.GetEra()))
                ->GetChronologyIndex())
            return worth;
    }
    worth += GameCore::FixedPoint{20} - DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

// Linux XP2 RVA 0x20881d0
GameCore::FixedPoint DiplomaticDelegationEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x2088230
GameCore::FixedPoint DiplomaticDelegationEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
        DiploActions::ActionScaling::MINOR, true);

    if (ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});
    if (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{diplo->WantsToBefriend(other.GetID()) ? 20 : 0};
    return worth;
}

// Linux XP2 RVA 0x20885b0
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x2088610
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);

    if (ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});
    if (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{diplo->WantsToBefriend(other.GetID()) ? 20 : 0};
    return worth;
}

// Linux XP2 RVA 0x2089720
GameCore::FixedPoint MakeAllianceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_ALLIANCE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);

    const int bestThreat = std::min(
        diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())), diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID())));
    cost -= GameCore::FixedPoint{5 * (diplo->GetNumMajorsMet() + 1 - bestThreat)};
    return cost;
}

// Linux XP2 RVA 0x2089830
GameCore::FixedPoint MakeAllianceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return GameCore::FixedPoint{0};

    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, INDEX_DIPLOACTION_ALLIANCE);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, INDEX_DIPLOACTION_ALLIANCE, DiploActions::ActionScaling::MODERATE, true);

    int bestThreat = std::min(
        diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())),
        diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID())));
    worth += GameCore::FixedPoint{5 * (diplo->GetNumMajorsMet() + 1 - bestThreat)};
    return worth;
}

bool ms_bForceOpenBordersWithHuman = false;

// Linux XP2 RVA 0x208a200
GameCore::FixedPoint OpenBordersEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x208a2a0
GameCore::FixedPoint OpenBordersEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MODERATE, false);

    if (ms_bForceOpenBordersWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(worth + GameCore::FixedPoint{20}, GameCore::FixedPoint{20});

    int minDistanceToBorders = -1;
    const auto * map = Context::Globals::GetMap();
    for (const auto & knownCity : owner.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (knownCity.GetOwner() != static_cast<GameCore::PlayerTypes>(other.GetID())) continue;

        const GameCore::PlotCoord & loc = knownCity.GetLocation();
        for (const GameCore::City::Instance & myCity : owner.GetCities()) {
            if (minDistanceToBorders < 0 ||
                map->GetPlotDistance(loc, myCity.GetLocation()) < minDistanceToBorders) {
                minDistanceToBorders = map->GetPlotDistance(loc, myCity.GetLocation());
            }
        }
    }

    if (minDistanceToBorders > 0 && minDistanceToBorders < 40)
        worth += GameCore::FixedPoint{(40 - minDistanceToBorders) >> 1};
    if (diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())))
        worth += GameCore::FixedPoint{10};
    return worth;
}

// Linux XP2 RVA 0x208a6f0
GameCore::FixedPoint ResearchAgreementEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance & b,
    int & dealData, uint &, GameCore::AI::DealDirection direction) {
    const GameCore::TechTypes tech =
        GameCore::Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(dealData))
            ? static_cast<GameCore::TechTypes>(
                  GameCore::Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(dealData))->GetCollectionIndex())
            : static_cast<GameCore::TechTypes>(-1);
    if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) {
        GameCore::FixedPoint cost = Cost(a, b, &a.GetDiplomaticAI());
        if (tech == static_cast<GameCore::TechTypes>(-1)) {
            cost = -GameCore::AI::ValueManager::INVALID_PV;
        } else {
            if (!a.GetTechs().CanResearch(tech)) cost += GameCore::FixedPoint(50);
        }
        return cost;
    }
    GameCore::FixedPoint desirability = Desirability(a, b, &a.GetDiplomaticAI());
    if (tech == static_cast<GameCore::TechTypes>(-1)) {
        const GameCore::TechTypes best = a.GetResearchAI().GetBestResearchAgreementTech(b.GetID());
        if (best != static_cast<GameCore::TechTypes>(-1)) {
            dealData = static_cast<int>(best);
            return desirability + GameCore::FixedPoint(a.GetTechs().CanResearch(best) ? 50 : 0);
        }
    } else {
        if (!a.GetTechs().CanResearch(tech)) desirability += GameCore::FixedPoint(50);
    }
    return desirability;
}

// Linux XP2 RVA 0x208bff0
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208c0f0
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208c1f0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208bef0
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x20892b0
GameCore::FixedPoint ThirdPartyWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (owner.GetDiplomacy().NumMajorCivWars() == 0 ||
        owner.GetDiplomacy().IsAtWarWith(other.GetID()))
        return GameCore::AI::ValueManager::INVALID_PV;

    const int VALUE_PER_MAJOR_WAR = 50;
    const GameCore::AI::DiplomaticActions * const action =
        &INDEX_DIPLOACTION_THIRD_PARTY_WAR;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, *action);
    worth += GameCore::FixedPoint{
        owner.GetDiplomacy().NumMajorCivWars() * VALUE_PER_MAJOR_WAR};
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MAJOR, true);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

// Linux XP2 RVA 0x20867d0
bool DeclareFriendEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, other.GetID(), false, false, false, nullptr, true)) return false;
    if (other.IsMajor()) {
        if (owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) +
            Context::Globals::GetParameters()->AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() > Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2086890
void DeclareFriendEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetFriend::Create(owner.GetID(), other.GetID(), true, false));
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
}

// Linux XP2 RVA 0x2087d30
GameCore::FixedPoint DefensivePactEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEFENSIVE_PACT;
    GameCore::FixedPoint value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2087dd0
GameCore::FixedPoint DefensivePactEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEFENSIVE_PACT;
    GameCore::FixedPoint value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2087e70
bool DefensivePactEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DEFENSIVE_PACT, other.GetID(), false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x20880b0
bool DemandTributeEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DEMAND_TRIBUTE, other.GetID(), false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x2088390
bool DiplomaticDelegationEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    auto&& v_ = Definitions::GetDiplomaticActionDefinitions();
    const auto * definition = v_.At(
        static_cast<unsigned int>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION));
    if (owner.GetDiplomacy().HasDelegationAt(other.GetID())) return false;
    if (!owner.GetEconomicAI().CanAfford(
            FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(definition->GetDiplomaticActionTypeHash())),
            Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f)))
        return false;
    if (owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION, other.GetID(), false, false, false, nullptr, true)) return owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) +
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS() <
        Context::Globals::GetGame()->GetCurrentGameTurn();
    return false;
}

// Linux XP2 RVA 0x20884e0
void DiplomaticDelegationEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetDelegation::Create(owner.GetID(), other.GetID(), true));
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
    owner.GetEconomicAI().Spend(
        FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(
            Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION))->GetDiplomaticActionTypeHash())),
        Economic::SAVINGS_TYPE::PURCHASE_SAVING);
}

// Linux XP2 RVA 0x2088770
bool DiplomaticEmbassyEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    auto&& v_ = Definitions::GetDiplomaticActionDefinitions();
    const auto * definition = v_.At(
        static_cast<unsigned int>(INDEX_DIPLOACTION_RESIDENT_EMBASSY));
    if (owner.GetDiplomacy().HasEmbassyAt(other.GetID())) return false;
    if (!owner.GetEconomicAI().CanAfford(
            FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(definition->GetDiplomaticActionTypeHash())),
            Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f)))
        return false;
    if (owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_RESIDENT_EMBASSY, other.GetID(), false, false, false, nullptr, true)) return owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) +
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS() <
        Context::Globals::GetGame()->GetCurrentGameTurn();
    return false;
}

// Linux XP2 RVA 0x20888c0
void DiplomaticEmbassyEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetEmbassy::Create(owner.GetID(), other.GetID(), true));
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
    owner.GetEconomicAI().Spend(
        FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(
            Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(INDEX_DIPLOACTION_RESIDENT_EMBASSY))->GetDiplomaticActionTypeHash())),
        Economic::SAVINGS_TYPE::PURCHASE_SAVING);
}

// Linux XP2 RVA 0x2089940
bool MakeAllianceEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x208a570
bool OpenBordersEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x208a590
GameCore::FixedPoint ResearchAgreementEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
    GameCore::FixedPoint value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    return value;
}

// Linux XP2 RVA 0x208a630
GameCore::FixedPoint ResearchAgreementEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
    GameCore::FixedPoint value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    return value;
}

// Linux XP2 RVA 0x208a6d0
bool ResearchAgreementEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20947d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticActions & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
extern DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
extern DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
extern DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;

// Linux XP2 RVA 0x2084d70
DiplomaticActionEvaluators::DiplomaticActionEvaluators()
    : m_isInitialized(false) {}

// Linux XP2 RVA 0x208c880 0x208c9a0 0x208cac0 0x208cbe0 0x208cd00 0x208ce20 0x208cf40 0x208d060 0x208d180 0x208d4e0 0x208d600 0x208d720 0x208d840 0x208d960 0x208dbb0 0x208dcd0 0x208ddf0 0x208df10 0x208e030 0x208e150
template<class Evaluator>
void DiplomaticActionEvaluators::Associate(DiplomaticActions action,
                                           bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size || index < 0) return;
    m_costs[index] = &Evaluator::Cost;
    m_desirabilities[index] = &Evaluator::Desirability;
    m_isReadies[index] = &Evaluator::IsReady;
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = &Evaluator::TakeAction;
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x208d2a0 0x208d3c0
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithWarType(
    DiplomaticActions action, WarTypes warType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size || index < 0) return;
    m_costs[index] = [warType](const Player::Instance & owner,
                               const Player::Instance & other,
                               const Diplomatic * diplomatic) {
        return Evaluator::Cost(owner, other, diplomatic, warType);
    };
    m_desirabilities[index] = [warType](const Player::Instance & owner,
                                        const Player::Instance & other,
                                        const Diplomatic * diplomatic) {
        return Evaluator::Desirability(owner, other, diplomatic, warType);
    };
    m_isReadies[index] = [warType](const Player::Instance & owner,
                                   const Player::Instance & other, bool isPrep) {
        return Evaluator::IsReady(owner, other, isPrep, warType);
    };
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = [warType](Player::Instance & owner,
                                     const Player::Instance & other) {
        Evaluator::TakeAction(owner, other, warType);
    };
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x208da80
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithAllianceType(
    DiplomaticActions action, AllianceTypes allianceType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size) return;
    if (index < 0 || allianceType == static_cast<AllianceTypes>(-1)) return;
    m_costs[index] = [allianceType](const Player::Instance & owner,
                                    const Player::Instance & other,
                                    const Diplomatic * diplomatic) {
        return Evaluator::Cost(owner, other, diplomatic, allianceType);
    };
    m_desirabilities[index] = [allianceType](const Player::Instance & owner,
                                             const Player::Instance & other,
                                             const Diplomatic * diplomatic) {
        return Evaluator::Desirability(owner, other, diplomatic, allianceType);
    };
    m_isReadies[index] = [allianceType](const Player::Instance & owner,
                                        const Player::Instance & other, bool isPrep) {
        return Evaluator::IsReady(owner, other, isPrep, allianceType);
    };
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = [allianceType](Player::Instance & owner,
                                          const Player::Instance & other) {
        Evaluator::TakeAction(owner, other, allianceType);
    };
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x2084ea0
void DiplomaticActionEvaluators::Initialize() {
    m_isInitialized = true;
    const unsigned int actionCount =
        Definitions::GetDiplomaticActionDefinitions().GetCount();
    m_costs.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_desirabilities.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_isReadies.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_prepareActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_takeActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_dealEvaluatorActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_reevaluateForDeals.assign(
        Definitions::GetDiplomaticActionDefinitions().GetCount(), false);
    if (m_costs.size() != actionCount || m_reevaluateForDeals.size() != actionCount)
        return;

    const auto getAllianceType = [](DiplomaticActions action) {
        if (action != static_cast<DiplomaticActions>(-1)) {
            const auto * row = Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(action));
            if (row) {
                const auto * extension =
                    Definitions::GetDiplomaticAction_XP1Definitions().Find(
                        row->GetTypeHash());
                if (extension) {
                    const auto * alliance = extension->GetAllianceReference();
                    if (alliance)
                        return static_cast<AllianceTypes>(alliance->GetCollectionIndex());
                }
            }
        }
        return static_cast<AllianceTypes>(-1);
    };

    Associate<DiplomaticEmbassyEvaluator>(INDEX_DIPLOACTION_RESIDENT_EMBASSY, false);
    Associate<DemandTributeEvaluator>(INDEX_DIPLOACTION_DEMAND_TRIBUTE, false);
    Associate<OpenBordersEvaluator>(INDEX_DIPLOACTION_OPEN_BORDERS, false);
    Associate<DefensivePactEvaluator>(INDEX_DIPLOACTION_DEFENSIVE_PACT, false);
    Associate<JointWarEvaluator>(INDEX_DIPLOACTION_JOINT_WAR, true);
    Associate<ThirdPartyWarEvaluator>(INDEX_DIPLOACTION_THIRD_PARTY_WAR, true);
    Associate<ResearchAgreementEvaluator>(INDEX_DIPLOACTION_RESEARCH_AGREEMENT, true);
    Associate<RequestAssistanceEvaluator>(INDEX_DIPLOACTION_REQUEST_ASSISTANCE, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_DENOUNCE, false);
    AssociateWithWarType<SurpriseWarEvaluator>(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR,
                                               WarTypes::SURPRISE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR,
                                              WarTypes::FORMAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_HOLY_WAR,
                                              WarTypes::HOLY_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR,
                                              WarTypes::LIBERATION_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR,
                                              WarTypes::RECONQUEST_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR,
                                              WarTypes::PROTECTORATE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR,
                                              WarTypes::COLONIAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR,
                                              WarTypes::TERRITORIAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR,
                                              WarTypes::GOLDEN_AGE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(
        INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, WarTypes::WAR_OF_RETRIBUTION, false);
    AssociateWithWarType<DeclareWarEvaluator>(
        INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, WarTypes::IDEOLOGICAL_WAR, false);
    Associate<ProposePeaceEvaluator>(INDEX_DIPLOACTION_MAKE_PEACE, false);
    Associate<DiplomaticDelegationEvaluator>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
                                             false);
    Associate<MakeAllianceEvaluator>(INDEX_DIPLOACTION_ALLIANCE, false);
    Associate<DeclareFriendEvaluator>(INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, false);
    Associate<ProposeDealEvaluator>(INDEX_DIPLOACTION_PROPOSE_TRADE, false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_RESEARCH,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_RESEARCH), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_MILITARY,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_MILITARY), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_ECONOMIC,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_ECONOMIC), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_CULTURAL,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_CULTURAL), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_TEAMUP,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_TEAMUP), false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_VIEW_TRADE, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_VIEW_DEMAND, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_LIBERATE_CITY, false);
    Associate<KeepPromiseDontSpyEvaluator>(INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY, false);
    Associate<KeepPromiseDontConvertEvaluator>(INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT,
                                               false);
    Associate<KeepPromiseDontDigArtifactsEvaluator>(
        INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS, false);
    Associate<KeepPromiseDontSettleTooNearEvaluator>(
        INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR, false);
    Associate<GrantInfluenceEvaluator>(INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_GIFT_UNIT, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_MILITARY_REQUEST, false);
    Associate<MinorCivWarEvaluator>(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, false);
}

// Linux XP2 RVA 0x20853e0
void DiplomaticActionEvaluators::Uninitialize() {
    m_isInitialized = false;
    // XP2 retains the cost callbacks until destruction.
    m_desirabilities.clear();
    m_isReadies.clear();
    m_prepareActions.clear();
    m_takeActions.clear();
    m_dealEvaluatorActions.clear();
    m_reevaluateForDeals.clear();
}

// Linux XP2 RVA 0x2085430
GameCore::FixedPoint DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    auto pFunc = m_costs[i];
    if (pFunc) {
        FixedPoint baseCost = pFunc(a, b, c);
        switch (c->GetActionDesirability(action)) {
        case DiplomaticPreference::FAVORED:
            baseCost = baseCost < 0 ? baseCost * 2 : 0;
            break;
        case DiplomaticPreference::DISFAVORED:
            baseCost = baseCost > 0 ? baseCost * 2 : 0;
            break;
        default:
            break;
        }
        return baseCost;
    }
    return FixedPoint{0};
}

// Linux XP2 RVA 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    auto pFunc = m_desirabilities[i];
    if (pFunc) {
        FixedPoint baseDesire = pFunc(a, b, c);
        switch (c->GetActionDesirability(action)) {
        case DiplomaticPreference::FAVORED:
            baseDesire = baseDesire > 0 ? baseDesire * 2 : 0;
            break;
        case DiplomaticPreference::DISFAVORED:
            baseDesire = baseDesire < 0 ? baseDesire * 2 : 0;
            break;
        default:
            break;
        }
        return baseDesire;
    }
    return FixedPoint{0};
}

// Linux XP2 RVA 0x2085750
GameCore::FixedPoint DiplomaticActionEvaluators::EvaluateDeal(
    GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a,
    const GameCore::Player::Instance & b, int & extra, uint & secondExtra,
    GameCore::AI::DealDirection direction) const {
    const int index = static_cast<int>(action);
    if (index < 0 || index >= static_cast<int>(m_costs.size()))
        return FixedPoint{0};
    const auto evaluate = m_dealEvaluatorActions[index];
    if (!evaluate) return FixedPoint{0};
    return m_dealEvaluatorActions[index](a, b, extra, secondExtra, direction);
}

DiplomaticActionEvaluators::~DiplomaticActionEvaluators() = default;
}

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;

bool ms_bForceDeclarWarWithHuman = false;

// Linux XP2 RVA 0x2086900
GameCore::FixedPoint DeclareWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (ms_bForceDeclarWarWithHuman && !owner.IsHuman() && other.IsHuman())
        return GameCore::FixedPoint{20};

    GameCore::AI::DiplomaticActions warAction =
        GameCore::AI::DiplomaticActions::NO_DIPLOMATIC_ACTION;
    switch (warType) {
    case GameCore::WarTypes::FORMAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case GameCore::WarTypes::HOLY_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
        break;
    case GameCore::WarTypes::RECONQUEST_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
        break;
    case GameCore::WarTypes::LIBERATION_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
        break;
    case GameCore::WarTypes::PROTECTORATE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
        break;
    case GameCore::WarTypes::COLONIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
        break;
    case GameCore::WarTypes::TERRITORIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
        break;
    case GameCore::WarTypes::GOLDEN_AGE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
        break;
    case GameCore::WarTypes::WAR_OF_RETRIBUTION:
        warAction = INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
        break;
    case GameCore::WarTypes::IDEOLOGICAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }

    auto actionFavorability = diplo->GetActionDesirability(warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(other.GetID(), warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    GameCore::FixedPoint warValue =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarValue();
    GameCore::FixedPoint warCost =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarCost();
    if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
        const GameCore::FixedPoint zero{0};
        warCost = warCost < zero ? zero : warCost;
        warValue += warCost;
    } else {
        warValue += warCost;
        if (!diplo->IsMajorThreat(other.GetID()))
            warValue += GameCore::AI::ValueManager::WarmongerCost(
                warType, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner,
                other.GetID());
    }

    return warValue;
}

// Linux XP2 RVA 0x2086ba0
bool DeclareWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes warType) {
    if (owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), warType, false, false, -1, nullptr)) {
        if (isPrepped)
            return owner.GetMilitaryAI().HasOperationAgainst(
                other.GetID(), true, 0, GameCore::AI::Operation::OP_NO_POSITION);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2086c40
void DeclareWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    const int majorCount = Player::Manager::GetInstance().GetAliveMajorsCount();
    int warCount = 0;
    for (const PlayerTypes majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (majorId != owner.GetID() &&
            (owner.GetDiplomacy().IsAtWarWith(majorId) || owner.GetMilitaryAI().IsPreparingForWarWith(majorId)))
            ++warCount;
    }
    if (warCount > majorCount >> 1) return;
    if (owner.GetDiplomacy().HasDeclaredFriendship(other.GetID())) return;
    if (owner.GetDiplomacy().HasAllied(other.GetID())) return;
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo) * FixedPoint(-1);
}

// Linux XP2 RVA 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo);
}

// Linux XP2 RVA 0x2087810
bool ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Types;

    if (other.IsMajor()) {
        const int delay = Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS();
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if ((owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) + delay) > currentTurn) return false;
        if (owner.GetDiplomaticAI().IsItemExcluded(other.GetID(),
                                                   static_cast<uint>(Types::AGREEMENTS),
                                                   static_cast<uint>(ActionTypes::MAKE_PEACE)))
            return false;

        for (const auto majorCiv : Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (majorCiv == owner.GetID()) continue;
            if (majorCiv == other.GetID()) continue;
            if (!Diplomacy::Deal::Manager::HasPendingDeal(owner.GetID(), majorCiv)) continue;
            if (other.GetTeam() != Player::Manager::GetInstance().GetPlayer(majorCiv).GetTeam()) continue;
            return false;
        }
    } else if (other.IsMajor()) return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    if (other.IsBarbarian() ||
               Game::DiplomaticRelations::Get().GetWarType(owner.GetID(), other.GetID()) !=
                   WarTypes::SUZERAIN_WAR) return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    return false;

    return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
}

// Linux XP2 RVA 0x20879d0
void ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    using GameCore::Diplomacy::Deal::Direction;
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Agreements;
    using GameCore::Diplomacy::Deal::Item::Types;
    using GameCore::Diplomacy::Deal::ProposalAction;

    const auto opponentCivLevel = Context::Globals::GetConfiguration()
        ->GetPlayerConfiguration(static_cast<uint>(opponent.GetID())).GetCivilizationLevelTypeID();
    if (opponentCivLevel == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
        Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(), WarTypes::NO_WAR, false));
        return;
    } else {
        auto *deal = Diplomacy::Deal::Manager::GetWorkingDeal(
            Direction::OUTGOING, owner.GetID(), opponent.GetID());
        if (deal) {
            deal->ClearItems();
            Diplomacy::Deal::ItemArray agreements;
            Diplomacy::Deal::Manager::GetPossibleDealItems(
                deal, owner.GetID(), opponent.GetID(), Types::AGREEMENTS, agreements);
            for (auto &agreement : agreements) {
                auto *item = static_cast<Agreements *>(agreement.get());
                if (item->GetAgreementType() != ActionTypes::MAKE_PEACE) continue;
                deal->AddItem(agreement)->SetLocked(true);
                deal->Validate();
                break;
            }
            if (deal->GetItemCount() != 0) {
                FixedPoint warTrack = owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(opponent.GetID()).CurrentWarScore();
                bool isEmergency = warTrack < FixedPoint{0} &&
                    warTrack.Abs() > Desirability(owner, opponent, nullptr) / FixedPoint{2};
                FixedPoint worth = DiploActions::GetActionWorth(
                    owner, opponent, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_MAKE_PEACE);
                if (owner.GetDiplomaticAI().TryBuildDeal(
                        *deal, Desirability(owner, opponent, nullptr) / FixedPoint{2}, worth,
                        isEmergency, static_cast<PlayerTypes>(-1), false)) {
                    deal->Validate();
                    Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                        &owner, &opponent, ProposalAction::PROPOSED, *deal);
                    Diplomacy::Deal::Manager::SendWorkingDeal(
                        ProposalAction::PROPOSED, owner.GetID(), opponent.GetID(), ProposalAction::NONE, nullptr);
                    owner.EditDiplomacy().SetLastTurnOfferedDeal(
                        opponent.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
                    if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
                }
            }
        }
    }
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2089960
GameCore::FixedPoint ProposeAllianceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::AllianceTypes allianceType) {
    GameCore::FixedPoint cost{0};
    const auto actionFavorability = diplo->GetAllianceDesirability(allianceType);
    if (actionFavorability == DiplomaticPreference::FAVORED)
        return GameCore::FixedPoint{0};

    if (allianceType != static_cast<GameCore::AllianceTypes>(-1)) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        if (allianceDef) {
            for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
                const auto allianceAction = static_cast<GameCore::AI::DiplomaticActions>(
                    actionDef->GetCollectionIndex());
                if (allianceAction == static_cast<GameCore::AI::DiplomaticActions>(-1)) return cost;

                cost = GameCore::AI::DiploActions::GetActionCost(
                    owner, other, diplo, allianceAction);
                cost -= diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())]
                    .GetAllianceValue();

                const int currentAllianceLevel = owner.GetDiplomacy().GetAllianceLevelWithPlayer(
                    static_cast<GameCore::PlayerTypes>(static_cast<int>(other.GetID()) - 1));
                if (currentAllianceLevel < 0) return -GameCore::AI::ValueManager::INVALID_PV;

                const auto & modifierLists = GameCore::Context::Globals::GetGame()
                    ->GetGlobalAi().GetAllianceModifierAnalyzers(currentAllianceLevel - 1);
                const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
                cost -= GameCore::AI::ValueManager::AllianceBenefits(
                    allianceType, discount, 0, owner, other.GetID(),
                    &modifierLists.at(static_cast<std::size_t>(static_cast<int>(allianceType))));

                if (GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(
                        owner.GetID(), other.GetID()) != static_cast<GameCore::SecretSocietyTypes>(-1))
                    cost *= GameCore::FixedPoint{0.5f};
                break;
            }
        }
    }
    return cost;
}

// Linux XP2 RVA 0x2089ba0
GameCore::FixedPoint ProposeAllianceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::AllianceTypes allianceType) {
    GameCore::FixedPoint worth{0};
    const auto actionFavorability = diplo->GetAllianceDesirability(allianceType);
    if (actionFavorability == DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    if (allianceType != static_cast<GameCore::AllianceTypes>(-1)) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        if (allianceDef) {
            for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
                const auto allianceAction = static_cast<GameCore::AI::DiplomaticActions>(
                    actionDef->GetCollectionIndex());
                if (allianceAction == static_cast<GameCore::AI::DiplomaticActions>(-1)) return worth;

                worth = GameCore::AI::DiploActions::GetActionWorth(
                    owner, other, diplo, allianceAction);
                worth += diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())]
                    .GetAllianceValue();

                const int currentAllianceLevel = owner.GetDiplomacy().GetAllianceLevelWithPlayer(
                    static_cast<GameCore::PlayerTypes>(static_cast<int>(other.GetID()) - 1));
                if (currentAllianceLevel < 0) return GameCore::FixedPoint{0};

                const auto & modifierLists = GameCore::Context::Globals::GetGame()
                    ->GetGlobalAi().GetAllianceModifierAnalyzers(currentAllianceLevel - 1);
                const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
                worth += GameCore::AI::ValueManager::AllianceBenefits(
                    allianceType, discount, 0, owner, other.GetID(),
                    &modifierLists.at(static_cast<std::size_t>(static_cast<int>(allianceType))));

                if (GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(
                        owner.GetID(), other.GetID()) != static_cast<GameCore::SecretSocietyTypes>(-1))
                    worth *= GameCore::FixedPoint{2};
                break;
            }
        }
    }
    return worth;
}

// Linux XP2 RVA 0x2089df0
void ProposeAllianceEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::AllianceTypes allianceType) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;

    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), opponent.GetID());
    if (!deal) return;

    deal->ClearItems();
    Deal::ItemArray agreements;
    Deal::Manager::GetPossibleDealItems(
        deal, owner.GetID(), opponent.GetID(), Item::Types::AGREEMENTS,
        static_cast<unsigned int>(Item::ActionTypes::ALLIANCE), agreements);

    bool hasAlliance = false;
    unsigned int allianceHash = GameCore::Definitions::GetAllianceDefinitions().At(
        static_cast<unsigned int>(allianceType))
        ? GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType))->GetAllianceTypeHash()
        : static_cast<unsigned int>(-1);

    for (auto & agreement : agreements) {
        if (static_cast<unsigned int>(agreement->GetValueType()) != allianceHash) continue;
        auto * pkItem = deal->AddItem(agreement);
        pkItem->SetValueType(Data::TypedVariant(static_cast<int>(allianceType)));
        pkItem->SetLocked(true);
        deal->Validate();
        hasAlliance = true;
        break;
    }

    if (!hasAlliance) return;
    if (opponent.IsAI()) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        auto allianceAction = static_cast<DiplomaticActions>(-1);
        for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
            allianceAction = static_cast<DiplomaticActions>(actionDef->GetCollectionIndex());
            break;
        }

        if (allianceAction != static_cast<DiplomaticActions>(-1)) {
            const auto costNeeded = opponent.GetDiplomaticAI().GetDiploActionEvaluators()
                [static_cast<int>(owner.GetID())].Cost(
                    allianceAction, nullptr, nullptr, GameCore::AI::DealDirection::FROM_B_TO_A);
            const auto goldValue = GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint{1}, GameCore::YIELD_GOLD, nullptr);
            const auto goldNeeded = costNeeded / goldValue;
            if (goldNeeded > GameCore::FixedPoint{0}) {
                Deal::ItemArray gold;
                Deal::Manager::GetPossibleDealItems(
                    deal, owner.GetID(), opponent.GetID(), Item::Types::GOLD, gold);
                for (auto & goldItem : gold) {
                    if (goldItem->GetDuration() != 0 ||
                        goldItem->GetAmount() < goldNeeded.AsInt())
                        continue;
                    auto * pkItem = deal->AddItem(goldItem);
                    pkItem->SetAmount(goldNeeded.AsInt());
                    deal->Validate();
                    break;
                }
            }
        }
    }

    GameCore::Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
        &owner, &opponent, Deal::ProposalAction::PROPOSED, *deal);
    Deal::Manager::SendWorkingDeal(
        Deal::ProposalAction::PROPOSED, owner.GetID(), opponent.GetID(),
        Deal::ProposalAction::NONE, nullptr);
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        opponent.GetID(), GameCore::Context::Globals::GetGame()->GetCurrentGameTurn());
    if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
}

} // namespace GameCore::AI

// Both by-value copies in IsReady have unwind edges in XP2.

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x208a8b0
GameCore::FixedPoint ProposeDealEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;

    Deal::ItemArray items;
    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), other.GetID());
    Deal::Manager::GetPossibleDealItems(
        deal, other.GetID(), owner.GetID(), Item::Types::ALL, items);

    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman())
        return -ValueManager::INVALID_PV;

    FixedPoint bestValue(0);
    for (const auto & item : items) {
        FixedPoint itemValue(0);
        if (!item)
            continue;

        switch (static_cast<Item::Types>(item->GetType())) {
        case Item::Types::GOLD:
        case Item::Types::CITIES:
            break;
        case Item::Types::RESOURCES:
            if (GameCore::Player::Manager::GetInstance().GetPlayer(other.GetID())
                    .GetResources().GetResourceAmount(
                        static_cast<GameCore::ResourceTypes>(static_cast<uint>(item->GetValueType())),
                        GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) > 1) {
                const int MAX_RESOURCE_PURCHASE_VALUE = 1;
                item->SetAmount(MAX_RESOURCE_PURCHASE_VALUE);
                itemValue = diplo->EvaluateDealItem(*item, false);
            }
            break;
        default:
            itemValue = diplo->EvaluateDealItem(*item, false);
            break;
        }
        bestValue = std::max(bestValue, itemValue);
    }

    bestValue -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_PROPOSE_TRADE,
        DiploActions::ActionScaling::MODERATE, true);
    return bestValue + DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
}

// Linux XP2 RVA 0x208ab70
bool ProposeDealEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool) {
    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman()) return true;

    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
    const int AI_MIN_TURNS_BETWEEN_ANY_OFFERS =
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_TRADES();
    (void)(worth > FixedPoint(0));
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int minTurnsSinceLastDeal = owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID());
    if (minTurnsSinceLastDeal + AI_MIN_TURNS_BETWEEN_ANY_OFFERS >= gameTurn) return false;

    if (other.IsHuman() &&
        GameCore::Game::DiplomaticRelations::Get().GetLastTurnPlayerWasOfferedDeal(other.GetID()) + 2 >= gameTurn)
        return false;

    auto * deal = GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(
        GameCore::Diplomacy::Deal::Direction::OUTGOING, owner.GetID(), other.GetID());
    if (!deal) return false;
    deal->ClearItems();

    FixedPoint allowedDelta(20);
    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman())
        allowedDelta = 5000;

    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requestedItems;
    const bool canMakeDeal = owner.GetDiplomaticAI().CanBuildDeal(
        *deal, allowedDelta, requestedItems, worth, false, static_cast<GameCore::PlayerTypes>(-1), false);
    deal->ClearItems();
    return canMakeDeal;
}

// Linux XP2 RVA 0x208ad70
void ProposeDealEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent) {
    namespace Deal = GameCore::Diplomacy::Deal;
    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), opponent.GetID());
    if (!deal) return;

    deal->ClearItems();
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, opponent, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
    FixedPoint allowedDelta(20);
    if (opponent.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman()) {
        allowedDelta = 5000;
        owner.GetDiplomaticAI().ClearRequestedItems();
    }

    if (!owner.GetDiplomaticAI().TryBuildDeal(
            *deal, allowedDelta, worth, false, static_cast<GameCore::PlayerTypes>(-1), worth > FixedPoint(0)))
        return;

    deal->Validate();
    Deal::ProposalAction dealType = Deal::ProposalAction::PROPOSED;
    if (worth < FixedPoint(0)) {
        dealType = Deal::ProposalAction::DEMANDED;
        for (const auto & dealItem : deal->GetItems()) {
            if (dealItem->GetFromPlayer() == owner.GetID())
                dealType = Deal::ProposalAction::PROPOSED;
        }

        if (dealType == Deal::ProposalAction::DEMANDED) {
            bool recheckDeal = true;
            if (owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(static_cast<GameCore::PlayerTypes>(opponent.GetID())).CurrentWarScore() <=
                FixedPoint(-50)) {
                recheckDeal = false;
                deal->ClearItems();
            } else if (static_cast<int>(
                           static_cast<unsigned>(owner.GetStats().GetMilitaryStrength(
                               static_cast<GameCore::DomainTypes>(-1), false)) -
                           static_cast<unsigned>(opponent.GetStats().GetMilitaryStrength(
                               static_cast<GameCore::DomainTypes>(-1), false))) <= -20) {
                recheckDeal = false;
                deal->ClearItems();
            }

            while (recheckDeal) {
                recheckDeal = false;
                for (auto dealIt = deal->GetItems().begin(); dealIt != deal->GetItems().end(); ++dealIt) {
                    if ((*dealIt)->GetDuration() == 0) {
                        deal->RemoveItem(dealIt->get());
                        recheckDeal = true;
                        break;
                    }
                }
            }
        }
    } else if (worth > FixedPoint(0)) {
        dealType = Deal::ProposalAction::GIFTED;
        for (const auto & dealItem : deal->GetItems()) {
            if (dealItem->GetFromPlayer() != owner.GetID())
                dealType = Deal::ProposalAction::PROPOSED;
        }
    }

    if (deal->GetItemCount()) {
        Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
            &owner, &opponent, dealType, *deal);
        Deal::Manager::SendWorkingDeal(
            dealType, owner.GetID(), opponent.GetID(), Deal::ProposalAction::NONE, nullptr);
        owner.EditDiplomacy().SetLastTurnOfferedDeal(
            opponent.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
        if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
    }
}

extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;

// Linux XP2 RVA 0x208b2e0
GameCore::FixedPoint RequestAssistanceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);

    const int numWars = owner.GetDiplomacy().NumMajorCivWars();
    worth *= GameCore::FixedPoint{numWars} /
        GameCore::FixedPoint{std::max(GameCore::Player::Manager::GetInstance().GetAliveMajorsCount(), 1)};

    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = std::min(diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())), otherThreat);
    worth += GameCore::FixedPoint{bestThreat * 10 - 10};
    return worth;
}

// Linux XP2 RVA 0x208b1d0
GameCore::FixedPoint RequestAssistanceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);

    const auto & aliveMajorIDs = GameCore::Player::Manager::GetInstance().GetAliveMajorIDs();
    auto begin = aliveMajorIDs.begin();
    const auto end = aliveMajorIDs.end();
    int numWars;
    if (begin != end) {
        numWars = 0;
        do {
            const GameCore::PlayerTypes & civId = *begin;
            if (owner.GetDiplomacy().IsAtWarWith(civId)) ++numWars;
            ++begin;
        } while (begin != end);
        ++numWars;
    } else {
        numWars = 1;
    }

    GameCore::FixedPoint warCount{numWars};
    cost *= warCount;

    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = (diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())) > otherThreat ? otherThreat : diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())));
    cost -= GameCore::FixedPoint{bestThreat * 10 - 10};
    return cost;
}

// Linux XP2 RVA 0x208b3d0
bool RequestAssistanceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_REQUEST_ASSISTANCE, other.GetID(), false, false, false, nullptr, true);
}

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;

// Linux XP2 RVA 0x208b430
GameCore::FixedPoint MinorCivWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::AI::DiplomaticPreference actionFavorability =
        diplo->GetActionDesirability(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL) {
        actionFavorability = diplo->GetPartnerActionPreference(
            other.GetID(), INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    }
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED) {
        return GameCore::AI::ValueManager::INVALID_PV;
    }
    if (other.IsMajor() || other.IsBarbarian()) return 0;

    const GameCore::Player::Influence & minorCivInfluence = other.GetInfluence();
    const int tokensIveGiven = minorCivInfluence.GetTokensReceived(owner.GetID());
    GameCore::FixedPoint baseWarValue = GameCore::AI::ValueManager::Value(
        GameCore::WarTypes::SURPRISE_WAR, owner.GetGrandStrategicAI().GetPlayerDiscount(),
        5, owner, other.GetID(),
        actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED);
    GameCore::FixedPoint minorCivWarCost{0};

    if (actionFavorability != GameCore::AI::DiplomaticPreference::FAVORED) {
        minorCivWarCost = GameCore::AI::ValueManager::InfluenceValue(
            tokensIveGiven, owner.GetGrandStrategicAI().GetPlayerDiscount(), 5,
            GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                GameCore::AI::ValueHorizon::STANDARD),
            owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers());

        const int DECLARED_FRIEND_SUZERAIN = 200;
        const int ALLY_SUZERAIN = 800;
        const GameCore::PlayerTypes suzerain = other.GetInfluence().GetSuzerain();
        if (suzerain != GameCore::PlayerTypes::NO_PLAYER) {
            if (owner.GetDiplomacy().HasAllied(suzerain)) {
                baseWarValue = 0;
                minorCivWarCost += ALLY_SUZERAIN;
            } else if (owner.GetDiplomacy().HasDeclaredFriendship(suzerain)) {
                minorCivWarCost += DECLARED_FRIEND_SUZERAIN;
            }
        }
    }

    if (tokensIveGiven > 1) {
        const int excessTokensNeeded =
            actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED ? 0 : 2;
        if (minorCivInfluence.GetMostTokensReceived() > tokensIveGiven + excessTokensNeeded) {
            if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
                return baseWarValue;
            }

            for (GameCore::Player::Instance * const & majorCiv :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (minorCivInfluence.GetSuzerain() == majorCiv->GetID() &&
                    (owner.GetDiplomaticAI().GetDiplomaticScore(majorCiv->GetID()) < -5 ||
                     owner.GetDiplomacy().IsAtWarWith(majorCiv->GetID()))) {
                    return baseWarValue;
                }
            }
        }
        return 0;
    }
    return baseWarValue - minorCivWarCost;
}

// Linux XP2 RVA 0x208b740
bool MinorCivWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().CanDeclareWarOn(other.GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr) && owner.GetMilitaryAI().HasOperationAgainst(
        other.GetID(), true, 2, static_cast<Operation::OPERATION_POINTS>(5));
}

// Linux XP2 RVA 0x208b7d0
void MinorCivWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

// Linux XP2 RVA 0x208b800
void MinorCivWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), WarTypes::SURPRISE_WAR, false));
}

// Linux XP2 RVA 0x208bbc0
GameCore::FixedPoint GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    if (!other.IsMinor() || !other.IsAlive()) return 0;

    const GameCore::Player::Influence & ownerInfluence = owner.GetInfluence();
    int numTokens = ownerInfluence.GetTokensToGive();
    numTokens += ownerInfluence.GetTokensPerThreshold();

    GameCore::FixedPoint currentValue = GameCore::AI::ValueManager::InfluenceValue(
        0, owner.GetGrandStrategicAI().GetPlayerDiscount(),
        0, GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(GameCore::AI::ValueHorizon::STANDARD),
        owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers());

    if (!other.GetInfluence().HasSuzerain()) {
        currentValue -= GameCore::FixedPoint{50};
    } else if (other.GetInfluence().GetSuzerain() != owner.GetID() &&
               other.GetInfluence().GetMostTokensReceived() -
                       other.GetInfluence().GetTokensReceived(owner.GetID()) < numTokens) {
        currentValue -= GameCore::FixedPoint{75};
    }

    if (owner.GetInfluence().GetDuplicateTokensWhenSameReligion() > 0 &&
        owner.GetReligion().GetReligionTypeCreated() != GameCore::ReligionTypes(-1)) {
        const GameCore::City::Instance *const minorCivCity = other.GetCities().GetOriginalCapitalCity();
        if (minorCivCity != nullptr &&
            minorCivCity->GetReligion().GetMajorityReligion() == owner.GetReligion().GetReligionTypeCreated()) {
            numTokens *= owner.GetInfluence().GetDuplicateTokensWhenSameReligion() + 1;
        }
    }

    return GameCore::AI::ValueManager::InfluenceValue(
               numTokens, owner.GetGrandStrategicAI().GetPlayerDiscount(),
               0, GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(GameCore::AI::ValueHorizon::STANDARD),
               owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers()) -
           currentValue;
}

// Linux XP2 RVA 0x208be20
bool GrantInfluenceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    const Player::Influence & influence = owner.GetInfluence();
    return influence.CanGiveInfluence() && influence.GetTokensToGive() > 0 &&
        influence.CanGiveTokensToPlayer(other.GetID());
}

// Linux XP2 RVA 0x208be80
void GrantInfluenceEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Player::Influence & influence = owner.EditInfluence();
    const int tokens = std::min(other.GetInfluence().GetMostTokensReceived() + 1, influence.GetTokensToGive());
    for (int i = 0; i < tokens; ++i) influence.GiveTokenToPlayer(other.GetID());
}

// Linux XP2 RVA 0x2092370
bool DefaultDiplomaticActionEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;

// Linux XP2 RVA 0x20889a0
GameCore::FixedPoint JointWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const GameCore::Player::Diplomacy & ownerDiplomacy = owner.GetDiplomacy();
    const int hasDenouncedByTurn =
        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - 5;

    GameCore::PlayerTypes highestThreatPlayer = static_cast<GameCore::PlayerTypes>(-1);
    for (int threat = 1;
         highestThreatPlayer == static_cast<GameCore::PlayerTypes>(-1) &&
         threat <= GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
         ++threat) {
        for (const GameCore::PlayerTypes & playerId :
             GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (diplo->GetThreatRanking(playerId) != threat) continue;
            if (ownerDiplomacy.HasBeenDenouncedBy(playerId) ||
                ownerDiplomacy.GetDenouncedTurn(playerId) < hasDenouncedByTurn) {
                highestThreatPlayer = playerId;
                break;
            }
        }
    }

    const GameCore::Game::DiplomaticRelations & gameDiplomacy =
        GameCore::Game::DiplomaticRelations::Get();
    if (highestThreatPlayer != static_cast<GameCore::PlayerTypes>(-1) &&
        highestThreatPlayer != other.GetID()) {
        GameCore::FixedPoint warValue =
            diplo->GetDiploActionEvaluators()[static_cast<int>(highestThreatPlayer)].GetWarValue();
        warValue +=
            diplo->GetDiploActionEvaluators()[static_cast<int>(highestThreatPlayer)].GetWarCost();
        warValue += GameCore::AI::ValueManager::WarmongerCost(
            GameCore::WarTypes::JOINT_WAR, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0,
            owner, highestThreatPlayer);
        if (warValue < GameCore::FixedPoint{0})
            warValue *= 0.5f;
        else
            warValue *= 1.5f;
        return warValue;
    }
    return 0;
}

// Linux XP2 RVA 0x2088bb0
bool JointWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x2088bd0
GameCore::FixedPoint JointWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance & b,
    int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    GameCore::PlayerTypes target = static_cast<GameCore::PlayerTypes>(dealData);
    if (target == static_cast<GameCore::PlayerTypes>(-1)) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;

        // Pick the most threatening player that the evaluating player is already hostile to.
        const auto & diplomacy = a.GetDiplomacy();
        const auto & diplomaticAI = a.GetDiplomaticAI();
        const int oldestDenouncement = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - 5;
        for (int rank = 1; target == static_cast<GameCore::PlayerTypes>(-1) &&
                           rank <= GameCore::Player::Manager::GetInstance().GetAliveMajorsCount(); ++rank) {
            for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                if (diplomaticAI.GetThreatRanking(player) == rank &&
                    (diplomacy.HasBeenDenouncedBy(player) ||
                     (diplomacy.HasDenounced(player) && diplomacy.GetDenouncedTurn(player) < oldestDenouncement))) {
                    target = player;
                    break;
                }
            }
        }

        if (target == static_cast<GameCore::PlayerTypes>(-1) ||
            GameCore::Game::DiplomaticRelations::Get().IsAtWar(target, a.GetID()) ||
            GameCore::Game::DiplomaticRelations::Get().IsAtWar(target, b.GetID()))
            return GameCore::AI::ValueManager::INVALID_PV;
        const bool canDeclare =
            (a.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, true, false, -1, nullptr) &&
             b.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, true, false, -1, nullptr)) ||
            a.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, false, false, -1, nullptr) ||
            b.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, false, false, -1, nullptr);
        if (!canDeclare || GameCore::Game::DiplomaticRelations::Get().IsAllied(target, b.GetID()) || target == a.GetID() ||
            target == b.GetID()) return GameCore::AI::ValueManager::INVALID_PV;
        dealData = static_cast<int>(target);
    }

    if (!a.GetDiplomacy().HasMet(target)) return GameCore::AI::ValueManager::INVALID_PV;

    bool knowsCity = false;
    for (const auto & city : a.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (city.GetOwner() == target) {
            knowsCity = true;
            break;
        }
    }
    if (!knowsCity) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A)
            return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
        return GameCore::AI::ValueManager::INVALID_PV;
    }

    if (direction == GameCore::AI::DealDirection::FROM_A_TO_B) {
        const GameCore::FixedPoint value =
            std::min(GameCore::AI::ValueManager::Value(GameCore::WarTypes::JOINT_WAR,
                                                       a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false),
                     GameCore::FixedPoint(100));
        return value * GameCore::FixedPoint(-1);
    }
    if (secondData == static_cast<uint>(GameCore::WarTypes::NO_WAR)) {
        ::Types::Vector<GameCore::AI::DiplomaticActions, ::Types::LinearAlloc::Default<1, 0>> actions;
        actions.reserve(20);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
        GameCore::FixedPoint bestScore(0);
        const auto best = a.GetDiplomaticAI().GetBestAction(actions, target, true, false, &bestScore);
        if (best == INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::SURPRISE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_FORMAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::FORMAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_HOLY_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::HOLY_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::LIBERATION_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::RECONQUEST_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::PROTECTORATE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::COLONIAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::TERRITORIAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::GOLDEN_AGE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION)
            secondData = static_cast<uint>(GameCore::WarTypes::WAR_OF_RETRIBUTION);
        else if (best == INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::IDEOLOGICAL_WAR);
        return bestScore;
    }
    return std::min(GameCore::AI::ValueManager::Value(GameCore::WarTypes::JOINT_WAR,
                                                      a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target,
                                                      false),
                    GameCore::FixedPoint(100));
}

// Linux XP2 RVA 0x208c090
bool KeepPromiseDontConvertEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, &turnPromiseMade, nullptr, nullptr);
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontDigArtifactsEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontDigArtifactsEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x208c190
bool KeepPromiseDontDigArtifactsEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, &turnPromiseMade, nullptr, nullptr);
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSettleTooNearEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontSettleTooNearEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x208c290
bool KeepPromiseDontSettleTooNearEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, &turnPromiseMade, nullptr, nullptr);
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/KeepPromiseDontSpyEvaluator.hpp"
#include "au/GameCore/AI/KeepPromiseDontSpyEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x208bf90
bool KeepPromiseDontSpyEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SPY_ON_ME, &turnPromiseMade, nullptr, nullptr);
}

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;

// Linux XP2 RVA 0x208b840
GameCore::FixedPoint SurpriseWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (other.IsMajor()) {
        const int numCurrentWars = owner.GetDiplomacy().NumMajorCivWars();
        if (numCurrentWars > 1) return GameCore::FixedPoint(-1);
    }

    GameCore::AI::DiplomaticPreference actionFavorability =
        diplo->GetActionDesirability(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL) {
        actionFavorability = diplo->GetPartnerActionPreference(
            other.GetID(), INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    }
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED) {
        return GameCore::AI::ValueManager::INVALID_PV;
    }

    GameCore::FixedPoint warValue = GameCore::AI::ValueManager::Value(
        GameCore::WarTypes::SURPRISE_WAR,
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 5, owner, other.GetID(),
        actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED);
    const int opponentThreat = diplo->GetThreatRanking(other.GetID());
    if (opponentThreat == 1 || opponentThreat <= diplo->GetNumMajorsMet() * 0.25f) {
        warValue = std::max(warValue, GameCore::FixedPoint{5});
    }
    return warValue;
}

// Linux XP2 RVA 0x208b9c0
bool SurpriseWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes) {
    if (owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), GameCore::WarTypes::SURPRISE_WAR,
            false, false, -1, nullptr)) {
        if (!isPrepped || owner.GetMilitaryAI().HasOperationAgainst(
                other.GetID(), true, 2,
                GameCore::AI::Operation::OP_NONWAR_TARGET_POSITION))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x208ba50
void SurpriseWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    const int majorCount = Player::Manager::GetInstance().GetAliveMajorsCount();
    int warCount = 0;
    for (const PlayerTypes majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (majorId != owner.GetID() &&
            (owner.GetDiplomacy().IsAtWarWith(majorId) || owner.GetMilitaryAI().IsPreparingForWarWith(majorId)))
            ++warCount;
    }
    if (warCount > majorCount >> 1) return;
    if (owner.GetDiplomacy().HasDeclaredFriendship(other.GetID())) return;
    if (owner.GetDiplomacy().HasAllied(other.GetID())) return;
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

// Linux XP2 RVA 0x20893e0
bool ThirdPartyWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x2089400
GameCore::FixedPoint ThirdPartyWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance &,
    int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    const GameCore::PlayerTypes target = static_cast<GameCore::PlayerTypes>(dealData);
    const GameCore::WarTypes warType = static_cast<GameCore::WarTypes>(secondData);
    if (target == static_cast<GameCore::PlayerTypes>(-1) || warType == GameCore::WarTypes::NO_WAR) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;
        return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
    }
    bool knowsCity = false;
    for (const auto & city : a.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (city.GetOwner() == target) {
            knowsCity = true;
            break;
        }
    }
    if (knowsCity || a.GetDiplomacy().IsAtWarWith(target)) {
        const GameCore::FixedPoint formalValue = GameCore::AI::ValueManager::Value(
            GameCore::WarTypes::FORMAL_WAR, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
        if (direction == GameCore::AI::DealDirection::FROM_A_TO_B) {
            const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
                warType, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
            if (formalValue < GameCore::FixedPoint(0)) return -value;
            return std::max(formalValue * GameCore::FixedPoint(0.5f) - value,
                            GameCore::FixedPoint(100) * GameCore::FixedPoint(-1));
        }
        const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
            warType, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
        if (formalValue < GameCore::FixedPoint(0))
            return std::max(value, GameCore::FixedPoint(100) * GameCore::FixedPoint(-1));
        return value - formalValue;
    }
    if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;
    return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
}

} // namespace GameCore::AI
