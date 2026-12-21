#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Hash.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Quests/Logic/TrainUnitType.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace Localization {
String Lookup(const char * key);
}

template <typename T>
Localization::String & operator<<(Localization::String & text, T value);

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97d80
void TrainUnitType::GetName(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TrainUnitType::GetTypeName()));
    if (quest && quest->GetInstanceName()) {
        const auto * unit = Definitions::GetUnitDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (unit) {
            Localization::String text = Localization::Lookup(quest->GetInstanceName());
            text << unit->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c97e70
void TrainUnitType::GetDescription(const Quests::QuestData & kQuestData, String::Basic & sText) const {
    sText = "";
    const auto * quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(TrainUnitType::GetTypeName()));
    if (quest && quest->GetInstanceDescription()) {
        const auto * unit = Definitions::GetUnitDefinitions().At(kQuestData.m_iPrimaryParameter);
        if (unit) {
            Localization::String text = Localization::Lookup(quest->GetInstanceDescription());
            text << unit->GetName();
            sText = text.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x2c97f60
void TrainUnitType::SubscribeToSignals_Impl() {
    auto * signals = &Context::Globals::GetGame()->GetSignals();
    m_OnUnitCreated = signals->OnUnitCreated.Subscribe(
        Message::Slot(this, &TrainUnitType::OnUnitCreated));
    m_OnTechnologyResearched = signals->OnTechnologyResearched.Subscribe(
        Message::Slot(this, &TrainUnitType::OnTechnologyResearched));
    m_OnCivicCulturevated = signals->OnCivicCulturevated.Subscribe(
        Message::Slot(this, &TrainUnitType::OnCivicCulturevated));
}

// Linux XP2 RVA 0x2c984a0
void TrainUnitType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}


// Linux XP2 RVA 0x2c97c30
// Linux XP2 RVA 0x2c97cd0
TrainUnitType::~TrainUnitType() {
    m_OnUnitCreated.Unsubscribe();
    m_OnTechnologyResearched.Unsubscribe();
    m_OnCivicCulturevated.Unsubscribe();
}

// Linux XP2 RVA 0x2c98480
void TrainUnitType::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c982e0
bool TrainUnitType::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyUnitValid(eActor);
}

// Linux XP2 RVA 0x2c984b0
bool TrainUnitType::IsUnitUpgradeAvailable(PlayerTypes eActor, UnitTypes eUnit) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    const auto* info = Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (!info) return false;
    for (const auto* link : info->GetUpgradeUnitCollection()) {
        if (!link || !link->GetUpgradeUnitReference()) continue;
        const auto index = link->GetUpgradeUnitReference()->GetCollectionIndex();
        const auto* upgrade = Definitions::GetUnitDefinitions().At(index);
        if (!upgrade) continue;
        const auto* tech = upgrade->GetPrereqTechReference();
        bool hasTech = true;
        if (tech) {
            const auto techType = TechTypes(tech->GetCollectionIndex());
            hasTech = player.GetTechs().HasTech(techType);
        }
        const auto* civic = upgrade->GetPrereqCivicReference();
        bool hasCivic = true;
        if (civic) {
            const auto civicType = CivicTypes(civic->GetCollectionIndex());
            hasCivic = player.GetCulture().HasCivic(civicType);
        }
        if (hasTech && hasCivic && player.GetUnits().CanEverTrain(UnitTypes(index))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c98630
bool TrainUnitType::IsUnitValid(PlayerTypes eActor, UnitTypes eUnit) const {
    const auto& player = Context::Globals::GetPlayer(eActor);
    if (!player.GetUnits().CanEverTrain(eUnit)) return false;
    const auto* info = Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (!info || !info->IsCanTrain()) goto invalid;
    if (info->GetCombat() <= 0 && info->GetRangedCombat() <= 0 && info->GetBombard() <= 0) goto invalid;
    if (IsUnitUpgradeAvailable(eActor, eUnit)) goto invalid;
    if (Rules::Era::Get().GetEraOfPrereqs(eUnit) != player.GetEra()) goto invalid;
    return true;

invalid:
    return false;
}

// Linux XP2 RVA 0x2c982f0
bool TrainUnitType::IsAnyUnitValid(PlayerTypes eActor) const {
    for (const auto* info : Definitions::GetUnitDefinitions()) {
        const auto type = UnitTypes(info->GetCollectionIndex());
        if (IsUnitValid(eActor, type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c983f0
void TrainUnitType::FindValidUnits(PlayerTypes eActor, Utilities::WeightedVector<UnitTypes, 1> & vCandidates) {
    vCandidates.clear();
    for (const auto* info : Definitions::GetUnitDefinitions()) {
        const auto type = UnitTypes(info->GetCollectionIndex());
        if (IsUnitValid(eActor, type)) vCandidates.push_back(type, 1);
    }
}

// Linux XP2 RVA 0x2c980e0
void TrainUnitType::OnUnitCreated(Unit::Instance * pUnit, const City::Instance * pCity) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pUnit->GetOwner() == q.m_eActor && int(pUnit->GetType()) == q.m_iPrimaryParameter)
            CompleteQuest(q);
    }
}

// Linux XP2 RVA 0x2c98180
void TrainUnitType::OnTechnologyResearched(Player::Instance * pPlayer, TechTypes eTech) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer && pPlayer->GetID() == q.m_eActor &&
            IsUnitUpgradeAvailable(pPlayer->GetID(), UnitTypes(q.m_iPrimaryParameter)))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c98230
void TrainUnitType::OnCivicCulturevated(Player::Instance * pPlayer, CivicTypes eCivic) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && pPlayer && pPlayer->GetID() == q.m_eActor &&
            IsUnitUpgradeAvailable(pPlayer->GetID(), UnitTypes(q.m_iPrimaryParameter)))
            CancelQuest(q);
    }
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97cf0
void TrainUnitType::WriteParameterData(::Serialization::OStream & out, const GameCore::Quests::QuestData & data) {
    out << 1;
    Serialization::WriteIndexToHash(out, data.m_iPrimaryParameter, Definitions::GetUnitDefinitions());
}

// Linux XP2 RVA 0x2c97d40
void TrainUnitType::ReadParameterData(::Serialization::IStream & in, GameCore::Quests::QuestData & data) {
    int version;
    in >> version;
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in, Definitions::GetUnitDefinitions());
}

} // namespace GameCore::Quests::Logic
