#include "Simulation/QuestInstanceText.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96940
// Linux XP2 RVA 0x2c969a0
RecruitGreatPersonClass::~RecruitGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
}

// Linux XP2 RVA 0x2c969c0
void RecruitGreatPersonClass::WriteParameterData(Serialization::OStream& out, const QuestData& data) {
    Simulation::MessageStream::Write(out.bytes, 1);
    Serialization::WriteIndexToHash(out.bytes, data.m_iPrimaryParameter, Definitions::GetGreatPersonClassDefinitions());
}

// Linux XP2 RVA 0x2c96a10
void RecruitGreatPersonClass::ReadParameterData(Serialization::IStream& in, QuestData& data) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in.bytes, Definitions::GetGreatPersonClassDefinitions());
}

// Linux XP2 RVA 0x2c96a50
void RecruitGreatPersonClass::GetName(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceName, Definitions::GetGreatPersonClassDefinitions,
        [](Localization::String& label, const Definition::GreatPersonClass& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c96b40
void RecruitGreatPersonClass::GetDescription(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceDescription, Definitions::GetGreatPersonClassDefinitions,
        [](Localization::String& label, const Definition::GreatPersonClass& target) {
            label << target.GetIconString();
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c96dc0
bool RecruitGreatPersonClass::IsValidToStartQuest_Impl(PlayerTypes, PlayerTypes actor) const {
    return GetManager().IsAnyClassValid(int(actor));
}

// Linux XP2 RVA 0x2c96e30
void RecruitGreatPersonClass::StartQuest_Impl(QuestData& q, PlayerTypes, PlayerTypes actor) {
    auto& manager = GetManager();
    q.m_iPrimaryParameter = Simulation::Quests::SelectTarget(manager.FindValidClasses(int(actor)), manager.gameplay);
}

// Linux XP2 RVA 0x2c96f70
void RecruitGreatPersonClass::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::GetPlayer(q.m_eActor), q.m_eClient);
}

// Linux XP2 RVA 0x2c96f90
void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97060
const char * RecruitGreatPersonClass::GetTypeName() const {
    return "QUEST_RECRUIT_GREAT_PERSON_CLASS";
}

} // namespace GameCore::Quests::Logic
