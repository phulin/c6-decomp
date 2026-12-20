#include "Simulation/QuestInstanceText.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Quests/Logic/TrainUnitType.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97c30
// Linux XP2 RVA 0x2c97cd0
TrainUnitType::~TrainUnitType() {
    m_OnUnitCreated.Unsubscribe();
    m_OnTechnologyResearched.Unsubscribe();
    m_OnCivicCulturevated.Unsubscribe();
}

// Linux XP2 RVA 0x2c97cf0
void TrainUnitType::WriteParameterData(Serialization::OStream& out, const QuestData& data) {
    Simulation::MessageStream::Write(out.bytes, 1);
    Serialization::WriteIndexToHash(out.bytes, data.m_iPrimaryParameter, Definitions::GetUnitDefinitions());
}

// Linux XP2 RVA 0x2c97d40
void TrainUnitType::ReadParameterData(Serialization::IStream& in, QuestData& data) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in.bytes, Definitions::GetUnitDefinitions());
}

// Linux XP2 RVA 0x2c97d80
void TrainUnitType::GetName(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceName, Definitions::GetUnitDefinitions,
        [](Localization::String& label, const Definition::Unit& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c97e70
void TrainUnitType::GetDescription(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceDescription, Definitions::GetUnitDefinitions,
        [](Localization::String& label, const Definition::Unit& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c982e0
bool TrainUnitType::IsValidToStartQuest_Impl(PlayerTypes, PlayerTypes actor) const {
    return GetManager().IsAnyUnitValid(int(actor));
}

// Linux XP2 RVA 0x2c98350
void TrainUnitType::StartQuest_Impl(QuestData& q, PlayerTypes, PlayerTypes actor) {
    auto& manager = GetManager();
    q.m_iPrimaryParameter = Simulation::Quests::SelectTarget(manager.FindValidUnits(int(actor)), manager.gameplay);
}

// Linux XP2 RVA 0x2c98480
void TrainUnitType::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::EditPlayer(q.m_eActor), q.m_eClient);
}

// Linux XP2 RVA 0x2c984a0
void TrainUnitType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c986e0
const char * TrainUnitType::GetTypeName() const {
    return "QUEST_TRAIN_UNIT_TYPE";
}

} // namespace GameCore::Quests::Logic
