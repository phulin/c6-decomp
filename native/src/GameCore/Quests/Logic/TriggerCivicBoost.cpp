#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Hash.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Quests/Logic/TriggerCivicBoost.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "fastdelegate/MakeDelegate.inl"

namespace Localization {
String Lookup(const char * key);
}

template <typename T>
Localization::String & operator<<(Localization::String & text, T value);

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c993a0
void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}


// Linux XP2 RVA 0x2c98de0
void TriggerCivicBoost::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TriggerCivicBoost::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * civic = Definitions::GetCivicDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (civic) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << civic->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c98ed0
void TriggerCivicBoost::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TriggerCivicBoost::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * civic = Definitions::GetCivicDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (civic) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << civic->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c98fc0
void TriggerCivicBoost::SubscribeToSignals_Impl() {
    auto& signals = Context::Globals::GetGame()->GetSignals();
    m_OnCivicCulturevated = signals.OnCivicCulturevated.Subscribe(
        Message::Slot(this, &TriggerCivicBoost::OnCivicCulturevated));
    m_OnCivicBoosted = signals.OnCivicBoostTriggered.Subscribe(
        Message::Slot(this, &TriggerCivicBoost::OnCivicBoosted));
}


// Linux XP2 RVA 0x2c98cc0
// Linux XP2 RVA 0x2c98d30
TriggerCivicBoost::~TriggerCivicBoost() {
    m_OnCivicCulturevated.Unsubscribe();
    m_OnCivicBoosted.Unsubscribe();
}

// Linux XP2 RVA 0x2c99380
void TriggerCivicBoost::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c99250
void TriggerCivicBoost::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int choice = -1;
    Utilities::WeightedVector<CivicTypes, 1> candidates;
    FindValidBoosts(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        choice = int(candidates.RemoveAtRandom(&roll, "Choosing random civic type for Trigger Civic Boost quest"));
    }
    kQuestData.m_iPrimaryParameter = choice;
}

// Linux XP2 RVA 0x2c991e0
bool TriggerCivicBoost::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyBoostValid(eActor);
}

// Linux XP2 RVA 0x2c991f0
bool TriggerCivicBoost::IsAnyBoostValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetCivicDefinitions()) {
        const auto type = CivicTypes(info->GetCollectionIndex());
        if (IsBoostValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c992f0
void TriggerCivicBoost::FindValidBoosts(PlayerTypes eActor, Utilities::WeightedVector<CivicTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetCivicDefinitions()) {
        const auto type = CivicTypes(info->GetCollectionIndex());
        if (IsBoostValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c993b0
bool TriggerCivicBoost::IsBoostValid(PlayerTypes eActor, CivicTypes eCivic) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    if (player.GetCulture().HasCivic(eCivic) || player.GetCulture().HasBoostBeenTriggered(eCivic)) return false;
    const auto* info = Definitions::GetCivicDefinitions().At(uint(eCivic));
    if (!info || !Boost::Manager::HasBoost(info)) return false;
    const auto* era = info->GetEraReference();
    return era && EraTypes(era->GetCollectionIndex()) == player.GetEra();
}

// Linux XP2 RVA 0x2c990c0
void TriggerCivicBoost::OnCivicCulturevated(Player::Instance * pPlayer, CivicTypes eCivic) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && q.m_iPrimaryParameter == int(eCivic))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99150
void TriggerCivicBoost::OnCivicBoosted(Player::Instance * pPlayer, CivicTypes eCivic) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && q.m_iPrimaryParameter == int(eCivic))
            CompleteQuest(q);
    }
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c98d50
void TriggerCivicBoost::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    out << 1;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetCivicDefinitions());
}

// Linux XP2 RVA 0x2c98da0
void TriggerCivicBoost::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetCivicDefinitions());
}

} // namespace GameCore::Quests::Logic
