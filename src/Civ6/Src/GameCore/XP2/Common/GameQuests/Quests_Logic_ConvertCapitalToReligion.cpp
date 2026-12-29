#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ConvertCapitalToReligion.parts/ConvertCapitalToReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Quests/Logic/ConvertCapitalToReligion.cpp.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96590
void ConvertCapitalToReligion::SubscribeToSignals_Impl() {
    m_OnCityChangesReligionHandle = Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Subscribe(
        Message::Slot(this, &ConvertCapitalToReligion::OnCityChangesReligion));
}

// Linux XP2 RVA 0x2c967a0
void ConvertCapitalToReligion::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::GetPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c96520
void ConvertCapitalToReligion::WriteParameterData(::Serialization::OStream & writeTo, const Quests::QuestData & data) {
    const int version = 1;
    writeTo << version;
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
    if (!capital) return false;
    if (capital->GetReligion().GetMajorityReligion() != religion) return true;
    return false;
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
            int(eNewReligion) == q.m_iPrimaryParameter)
            CompleteQuest(q);
    }
}

} // namespace GameCore::Quests::Logic
