#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Hash.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "fastdelegate/FastDelegate2.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace fastdelegate {

template<class MethodType, class ObjectType, class A, class B, class R>
FastDelegate2<A, B, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B)) {
    return FastDelegate2<A, B, R>(object, method);
}

} // namespace fastdelegate

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99d00
void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c99da0
const char * TriggerTechBoost::GetTypeName() const {
    return "QUEST_TRIGGER_TECH_BOOST";
}


// Linux XP2 RVA 0x2c995f0
// Linux XP2 RVA 0x2c99660
TriggerTechBoost::~TriggerTechBoost() {
    m_OnTechnologyResearched.Unsubscribe();
    m_OnTechnologyBoosted.Unsubscribe();
}

// Linux XP2 RVA 0x2c99ce0
void TriggerTechBoost::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c99b40
bool TriggerTechBoost::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyBoostValid(eActor);
}

// Linux XP2 RVA 0x2c99b50
bool TriggerTechBoost::IsAnyBoostValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetTechnologyDefinitions()) {
        const auto type = TechTypes(info->GetCollectionIndex());
        if (IsBoostValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c99c50
void TriggerTechBoost::FindValidBoosts(PlayerTypes eActor, Utilities::WeightedVector<TechTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetTechnologyDefinitions()) {
        const auto type = TechTypes(info->GetCollectionIndex());
        if (IsBoostValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c99d10
bool TriggerTechBoost::IsBoostValid(PlayerTypes eActor, TechTypes eTech) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    if (player.GetTechs().HasTech(eTech) || player.GetTechs().HasBoostBeenTriggered(eTech)) return false;
    const auto* info = Definitions::GetTechnologyDefinitions().At(uint(eTech));
    if (!info || !Boost::Manager::HasBoost(info)) return false;
    const auto* era = info->GetEraReference();
    return era && EraTypes(era->GetCollectionIndex()) == player.GetEra();
}

// Linux XP2 RVA 0x2c999f0
void TriggerTechBoost::OnTechnologyResearched(Player::Instance * pPlayer, TechTypes eTech) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && q.m_iPrimaryParameter == int(eTech))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99a80
void TriggerTechBoost::OnTechnologyBoosted(Player::Instance * pPlayer, TechTypes eTech) {
    auto& manager = Manager::Edit();
    bool completed;
    do {
        completed = false;
        for (auto& q : manager.GetCurrentQuestData()) {
            if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor &&
                q.m_iPrimaryParameter == int(eTech) && CompleteQuest(q)) {
                completed = true;
                break;
            }
        }
    } while (completed);
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99680
void TriggerTechBoost::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    out << 1;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c996d0
void TriggerTechBoost::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c99bb0
void TriggerTechBoost::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    Utilities::WeightedVector<TechTypes, 1> candidates;
    FindValidBoosts(eActor, candidates);
    if (candidates.size() <= 0) {
        kQuestData.m_iPrimaryParameter = -1;
        return;
    }
    auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    kQuestData.m_iPrimaryParameter = int(candidates.RemoveAtRandom(&roll, "Choosing random tech type for Trigger Tech Boost quest"));
}

} // namespace GameCore::Quests::Logic
