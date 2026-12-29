#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_RecruitGreatPersonClass.parts/RecruitGreatPersonClass.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "au/GameCore/Quests/Logic/RecruitGreatPersonClass.cpp.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96a50
void RecruitGreatPersonClass::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(RecruitGreatPersonClass::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * greatPersonClass = Definitions::GetGreatPersonClassDefinitions().At(
            kQuestData.m_iPrimaryParameter);
        if (greatPersonClass) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << greatPersonClass->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c96b40
void RecruitGreatPersonClass::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(RecruitGreatPersonClass::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * greatPersonClass = Definitions::GetGreatPersonClassDefinitions().At(
            kQuestData.m_iPrimaryParameter);
        if (greatPersonClass) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << greatPersonClass->GetIconString();
            text << greatPersonClass->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c96f70
void RecruitGreatPersonClass::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::GetPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c96c40
void RecruitGreatPersonClass::SubscribeToSignals_Impl() {
    m_OnGreatPersonCreated = Context::Globals::GetGame()->GetSignals().OnGreatPersonCreated.Subscribe(
        Message::Slot(this, &RecruitGreatPersonClass::OnGreatPersonCreated));
}

// Linux XP2 RVA 0x2c96e30
void RecruitGreatPersonClass::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int choice = -1;
    Utilities::WeightedVector<GreatPersonClassTypes, 1> candidates;
    FindValidClasses(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        choice = int(candidates.RemoveAtRandom(&roll, "Choosing random class type for Recruit Great Person Class quest"));
    }
    kQuestData.m_iPrimaryParameter = choice;
}

// Linux XP2 RVA 0x2c96dc0
bool RecruitGreatPersonClass::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyClassValid(eActor);
}

// Linux XP2 RVA 0x2c96dd0
bool RecruitGreatPersonClass::IsAnyClassValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetGreatPersonClassDefinitions()) {
        if (!info) continue;
        const auto type = GreatPersonClassTypes(info->GetCollectionIndex());
        if (IsClassValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c96ed0
void RecruitGreatPersonClass::FindValidClasses(PlayerTypes eActor, Utilities::WeightedVector<GreatPersonClassTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetGreatPersonClassDefinitions()) {
        if (!info) continue;
        const auto type = GreatPersonClassTypes(info->GetCollectionIndex());
        if (IsClassValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c96fa0
bool RecruitGreatPersonClass::IsClassValid(PlayerTypes eActor, GreatPersonClassTypes eClass) const {
    const auto* info = GameCore::Definitions::GetGreatPersonClassDefinitions().At(uint(eClass));
    GameCore::Game::Instance* game = GameCore::Context::Globals::GetGame();
    if (info && game) {
        const auto& people = Game::GreatPeople::Get();
        if (people.CanEverEarnClass(eActor, eClass, true, nullptr)) {
            const GameCore::EraTypes era = GameCore::Context::Globals::GetPlayer(eActor).GetEra();
            const GameCore::EraTypes available = people.GetAvailablePersonEraByClass(eClass);
            if (int(era) != -1 && int(available) != -1) {
                if (GameCore::Rules::Era::Get().GetMaxEra(era, available) == era || GameCore::Rules::Era::Get().GetNextEra(era) == available) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c96ce0
void RecruitGreatPersonClass::OnGreatPersonCreated(Unit::Instance * pkUnit, GreatPersonIndividualTypes eIndividual, YieldTypes ePatronageYield, int iPatronagePercent) {
    if (!pkUnit || !pkUnit->IsGreatPerson() || !Context::Globals::EditGame()) return;
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType != GetType()) continue;
        const auto type = GreatPersonClassTypes(q.m_iPrimaryParameter);
        if (pkUnit->GetOwner() == q.m_eActor && pkUnit->GetGreatPerson().GetClass() == type)
            CompleteQuest(q);
        else if (!Game::GreatPeople::Get().IsClassAvailable(type))
            CancelQuest(q);
    }
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c969c0
void RecruitGreatPersonClass::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    const int version = 1;
    out << version;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetGreatPersonClassDefinitions());
}

// Linux XP2 RVA 0x2c96a10
void RecruitGreatPersonClass::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetGreatPersonClassDefinitions());
}

} // namespace GameCore::Quests::Logic
