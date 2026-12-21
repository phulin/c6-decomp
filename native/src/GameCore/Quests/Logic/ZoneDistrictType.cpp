#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Hash.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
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

// Linux XP2 RVA 0x2c9a540
void ZoneDistrictType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c9a640
const char * ZoneDistrictType::GetTypeName() const {
    return "QUEST_ZONE_DISTRICT_TYPE";
}

// Linux XP2 RVA 0x2c9a060
void ZoneDistrictType::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(ZoneDistrictType::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * district = Definitions::GetDistrictDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (district) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << district->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c9a150
void ZoneDistrictType::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(ZoneDistrictType::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * district = Definitions::GetDistrictDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (district) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << district->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c9a240
void ZoneDistrictType::SubscribeToSignals_Impl() {
    m_OnDistrictConstructed = Context::Globals::GetGame()->GetSignals().OnDistrictConstructed.Subscribe(
        Message::Slot(this, &ZoneDistrictType::OnDistrictConstructed));
}


// Linux XP2 RVA 0x2c99f50
// Linux XP2 RVA 0x2c99fb0
ZoneDistrictType::~ZoneDistrictType() {
    m_OnDistrictConstructed.Unsubscribe();
}

// Linux XP2 RVA 0x2c9a520
void ZoneDistrictType::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c9a3f0
void ZoneDistrictType::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int choice = -1;
    Utilities::WeightedVector<DistrictTypes, 1> candidates;
    FindValidDistricts(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        choice = int(candidates.RemoveAtRandom(&roll, "Choosing random district type for Zone District quest"));
    }
    kQuestData.m_iPrimaryParameter = choice;
}

// Linux XP2 RVA 0x2c9a380
bool ZoneDistrictType::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyDistrictValid(eActor);
}

// Linux XP2 RVA 0x2c9a390
bool ZoneDistrictType::IsAnyDistrictValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetDistrictDefinitions()) {
        const auto type = DistrictTypes(info->GetCollectionIndex());
        if (IsDistrictValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c9a490
void ZoneDistrictType::FindValidDistricts(PlayerTypes eActor, Utilities::WeightedVector<DistrictTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetDistrictDefinitions()) {
        const auto type = DistrictTypes(info->GetCollectionIndex());
        if (IsDistrictValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c9a2e0
void ZoneDistrictType::OnDistrictConstructed(District::Instance * pDistrict, bool bOriginalConstruction) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pDistrict->GetOwner() == q.m_eActor &&
            int(pDistrict->GetType()) == q.m_iPrimaryParameter)
            CompleteQuest(q);
    }
}

// Linux XP2 RVA 0x2c9a550
bool ZoneDistrictType::IsDistrictValid(PlayerTypes eActor, DistrictTypes eDistrict) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    if (!player.GetDistricts().CanEverZone(eDistrict) || !Rules::Economic::Get().IsSpecialtyDistrict(eDistrict))
        return false;
    const auto required = Rules::Era::Get().GetEraOfPrereqs(eDistrict);
    const auto era = player.GetEra();
    if (int(required) == -1 || Rules::Era::Get().GetMaxEra(required, era) != era) return false;
    const auto* info = Definitions::GetDistrictDefinitions().Find(uint(eDistrict));
    if (info->GetMaxPerPlayer() < 0) return true;
    const int count = player.GetStats().GetNumDistrictsOfType(eDistrict, true, true, true);
    return count < info->GetMaxPerPlayer();
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99fd0
void ZoneDistrictType::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    out << 1;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetDistrictDefinitions());
}

// Linux XP2 RVA 0x2c9a020
void ZoneDistrictType::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetDistrictDefinitions());
}

} // namespace GameCore::Quests::Logic
