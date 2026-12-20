#include "Simulation/QuestInstanceText.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c98cc0
// Linux XP2 RVA 0x2c98d30
TriggerCivicBoost::~TriggerCivicBoost() {
    m_OnCivicCulturevated.Unsubscribe();
    m_OnCivicBoosted.Unsubscribe();
}

// Linux XP2 RVA 0x2c98d50
void TriggerCivicBoost::WriteParameterData(Serialization::OStream& out, const QuestData& data) {
    Simulation::MessageStream::Write(out.bytes, 1);
    Serialization::WriteIndexToHash(out.bytes, data.m_iPrimaryParameter, Definitions::GetCivicDefinitions());
}

// Linux XP2 RVA 0x2c98da0
void TriggerCivicBoost::ReadParameterData(Serialization::IStream& in, QuestData& data) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in.bytes, Definitions::GetCivicDefinitions());
}

// Linux XP2 RVA 0x2c98de0
void TriggerCivicBoost::GetName(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceName, Definitions::GetCivicDefinitions,
        [](Localization::String& label, const Definition::Civic& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c98ed0
void TriggerCivicBoost::GetDescription(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceDescription, Definitions::GetCivicDefinitions,
        [](Localization::String& label, const Definition::Civic& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c991e0
bool TriggerCivicBoost::IsValidToStartQuest_Impl(PlayerTypes, PlayerTypes actor) const {
    return GetManager().IsAnyCivicBoostValid(int(actor));
}

// Linux XP2 RVA 0x2c99250
void TriggerCivicBoost::StartQuest_Impl(QuestData& q, PlayerTypes, PlayerTypes actor) {
    auto& manager = GetManager();
    q.m_iPrimaryParameter = Simulation::Quests::SelectTarget(manager.FindValidCivicBoosts(int(actor)), manager.gameplay);
}

// Linux XP2 RVA 0x2c99380
void TriggerCivicBoost::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::EditPlayer(q.m_eActor), q.m_eClient);
}

// Linux XP2 RVA 0x2c993a0
void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c99440
const char * TriggerCivicBoost::GetTypeName() const {
    return "QUEST_TRIGGER_CIVIC_BOOST";
}

} // namespace GameCore::Quests::Logic
