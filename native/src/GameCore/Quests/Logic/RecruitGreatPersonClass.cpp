#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Hash.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Unit/Instance.hpp"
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

// Linux XP2 RVA 0x2c96f90
void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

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

// Linux XP2 RVA 0x2c97060
const char * RecruitGreatPersonClass::GetTypeName() const {
    return "QUEST_RECRUIT_GREAT_PERSON_CLASS";
}


// Linux XP2 RVA 0x2c96940
// Linux XP2 RVA 0x2c969a0
RecruitGreatPersonClass::~RecruitGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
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
                if (GameCore::Rules::Era::Get().GetMaxEra(era, available) == era) return true;
                if (GameCore::Rules::Era::Get().GetNextEra(era) == available) return true;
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
    out << 1;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetGreatPersonClassDefinitions());
}

// Linux XP2 RVA 0x2c96a10
void RecruitGreatPersonClass::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetGreatPersonClassDefinitions());
}

} // namespace GameCore::Quests::Logic
