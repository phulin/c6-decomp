#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.parts/TriggerCivicBoost.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "au/GameCore/Quests/Logic/TriggerCivicBoost.cpp.h"

namespace GameCore::Quests::Logic {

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
    if (!player.GetCulture().HasCivic(eCivic) &&
        !player.GetCulture().HasBoostBeenTriggered(eCivic)) {
        const auto* const info = Definitions::GetCivicDefinitions().At(uint(eCivic));
        if (info && Boost::Manager::HasBoost(info)) {
            const auto* const era = info->GetEraReference();
            if (era) {
                const auto eraType = EraTypes(era->GetCollectionIndex());
                if (eraType == player.GetEra()) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c990c0
void TriggerCivicBoost::OnCivicCulturevated(Player::Instance * pPlayer, CivicTypes eCivic) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && int(eCivic) == q.m_iPrimaryParameter)
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99150
void TriggerCivicBoost::OnCivicBoosted(Player::Instance * pPlayer, CivicTypes eCivic) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && int(eCivic) == q.m_iPrimaryParameter)
            CompleteQuest(q);
    }
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c98d50
void TriggerCivicBoost::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    const int version = 1;
    out << version;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetCivicDefinitions());
}

// Linux XP2 RVA 0x2c98da0
void TriggerCivicBoost::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetCivicDefinitions());
}

} // namespace GameCore::Quests::Logic
