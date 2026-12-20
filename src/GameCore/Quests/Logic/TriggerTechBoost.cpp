#include "Simulation/QuestInstanceText.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c995f0
// Linux XP2 RVA 0x2c99660
TriggerTechBoost::~TriggerTechBoost() {
    m_OnTechnologyResearched.Unsubscribe();
    m_OnTechnologyBoosted.Unsubscribe();
}

// Linux XP2 RVA 0x2c99680
void TriggerTechBoost::WriteParameterData(Serialization::OStream& out, const QuestData& data) {
    Simulation::MessageStream::Write(out.bytes, 1);
    Serialization::WriteIndexToHash(out.bytes, data.m_iPrimaryParameter, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c996d0
void TriggerTechBoost::ReadParameterData(Serialization::IStream& in, QuestData& data) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in.bytes, Definitions::GetTechnologyDefinitions());
}

// Linux XP2 RVA 0x2c99710
void TriggerTechBoost::GetName(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceName, Definitions::GetTechnologyDefinitions,
        [](Localization::String& label, const Definition::Technology& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c99800
void TriggerTechBoost::GetDescription(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceDescription, Definitions::GetTechnologyDefinitions,
        [](Localization::String& label, const Definition::Technology& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c99b40
bool TriggerTechBoost::IsValidToStartQuest_Impl(PlayerTypes, PlayerTypes actor) const {
    return GetManager().IsAnyTechBoostValid(int(actor));
}

// Linux XP2 RVA 0x2c99bb0
void TriggerTechBoost::StartQuest_Impl(QuestData& q, PlayerTypes, PlayerTypes actor) {
    auto& manager = GetManager();
    q.m_iPrimaryParameter = Simulation::Quests::SelectTarget(manager.FindValidTechBoosts(int(actor)), manager.gameplay);
}

// Linux XP2 RVA 0x2c99ce0
void TriggerTechBoost::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::EditPlayer(q.m_eActor), q.m_eClient);
}

// Linux XP2 RVA 0x2c99d00
void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c99da0
const char * TriggerTechBoost::GetTypeName() const {
    return "QUEST_TRIGGER_TECH_BOOST";
}

} // namespace GameCore::Quests::Logic
