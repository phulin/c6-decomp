#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96590
void ConvertCapitalToReligion::SubscribeToSignals_Impl() {
    m_OnCityChangesReligionHandle = Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Subscribe(
        Message::Slot(this, &ConvertCapitalToReligion::OnCityChangesReligion));
}

// Linux XP2 RVA 0x2c967c0
void ConvertCapitalToReligion::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96810
const char * ConvertCapitalToReligion::GetTypeName() const {
    return "QUEST_CONVERT_CAPITAL_TO_RELIGION";
}


// Linux XP2 RVA 0x2c964a0
// Linux XP2 RVA 0x2c96500
ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2c967a0
void ConvertCapitalToReligion::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::GetPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c96520
void ConvertCapitalToReligion::WriteParameterData(::Serialization::OStream & writeTo, const Quests::QuestData & data) {
    writeTo << 1;
    writeTo << data.m_iPrimaryParameter;
}

// Linux XP2 RVA 0x2c96560
void ConvertCapitalToReligion::ReadParameterData(::Serialization::IStream & loadFrom, Quests::QuestData & data) {
    int version;
    loadFrom >> version;
    loadFrom >> data.m_iPrimaryParameter;
}

// Linux XP2 RVA 0x2c966f0
bool ConvertCapitalToReligion::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    const auto& client = Context::Globals::GetPlayer(eClient);
    const auto& actor = Context::Globals::GetPlayer(eActor);
    if (!actor.GetReligion().HasCreatedReligion()) return false;
    const auto religion = actor.GetReligion().GetReligionTypeCreated();
    if (int(religion) == -1) return false;
    const auto* capital = client.GetCities().GetCapitalCity();
    return capital && capital->GetReligion().GetMajorityReligion() != religion;
}

// Linux XP2 RVA 0x2c96770
void ConvertCapitalToReligion::StartQuest_Impl(Quests::QuestData & kQuestData, PlayerTypes eClient, PlayerTypes eActor) {
    const auto religion = Context::Globals::GetPlayer(eActor).GetReligion().GetReligionTypeCreated();
    if (int(religion) != -1) kQuestData.m_iPrimaryParameter = int(religion);
}

// Linux XP2 RVA 0x2c96650
void ConvertCapitalToReligion::OnCityChangesReligion(const City::Instance * pCity, ReligionTypes eOldReligion, ReligionTypes eNewReligion) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pCity->GetOwner() == q.m_eClient && pCity->IsCapital() &&
            q.m_iPrimaryParameter == int(eNewReligion))
            CompleteQuest(q);
    }
}

} // namespace GameCore::Quests::Logic
