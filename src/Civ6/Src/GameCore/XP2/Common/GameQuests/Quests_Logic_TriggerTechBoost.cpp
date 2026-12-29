#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.parts/TriggerTechBoost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "au/GameCore/Quests/Logic/TriggerTechBoost.cpp.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99710
void TriggerTechBoost::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TriggerTechBoost::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * technology = Definitions::GetTechnologyDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (technology) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << technology->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c99800
void TriggerTechBoost::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TriggerTechBoost::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * technology = Definitions::GetTechnologyDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (technology) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << technology->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c998f0
void TriggerTechBoost::SubscribeToSignals_Impl() {
    auto * signals = &Context::Globals::GetGame()->GetSignals();
    m_OnTechnologyResearched = signals->OnTechnologyResearched.Subscribe(
        Message::Slot(this, &TriggerTechBoost::OnTechnologyResearched));
    m_OnTechnologyBoosted = signals->OnTechnologyBoostTriggered.Subscribe(
        Message::Slot(this, &TriggerTechBoost::OnTechnologyBoosted));
}

// Linux XP2 RVA 0x2c99ce0
void TriggerTechBoost::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c99bb0
void TriggerTechBoost::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int choice = -1;
    Utilities::WeightedVector<TechTypes, 1> candidates;
    FindValidBoosts(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        choice = int(candidates.RemoveAtRandom(&roll, "Choosing random tech type for Trigger Tech Boost quest"));
    }
    kQuestData.m_iPrimaryParameter = choice;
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
    if (!player.GetTechs().HasTech(eTech) &&
        !player.GetTechs().HasBoostBeenTriggered(eTech)) {
        const auto* const info = Definitions::GetTechnologyDefinitions().At(uint(eTech));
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

// Linux XP2 RVA 0x2c999f0
void TriggerTechBoost::OnTechnologyResearched(Player::Instance * pPlayer, TechTypes eTech) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer->GetID() == q.m_eActor && int(eTech) == q.m_iPrimaryParameter)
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
                int(eTech) == q.m_iPrimaryParameter && CompleteQuest(q)) {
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
    const int version = 1;
    out << version;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c996d0
void TriggerTechBoost::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetTechnologyDefinitions());
}

} // namespace GameCore::Quests::Logic
