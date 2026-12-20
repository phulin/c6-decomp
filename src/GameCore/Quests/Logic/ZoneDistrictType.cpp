#include "Simulation/QuestInstanceText.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99f50
// Linux XP2 RVA 0x2c99fb0
ZoneDistrictType::~ZoneDistrictType() {
    m_OnDistrictConstructed.Unsubscribe();
}

// Linux XP2 RVA 0x2c99fd0
void ZoneDistrictType::WriteParameterData(Serialization::OStream& out, const QuestData& data) {
    Simulation::MessageStream::Write(out.bytes, 1);
    Serialization::WriteIndexToHash(out.bytes, data.m_iPrimaryParameter, Definitions::GetDistrictDefinitions());
}

// Linux XP2 RVA 0x2c9a020
void ZoneDistrictType::ReadParameterData(Serialization::IStream& in, QuestData& data) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    data.m_iPrimaryParameter = Serialization::ReadHashToIndex(in.bytes, Definitions::GetDistrictDefinitions());
}

// Linux XP2 RVA 0x2c9a060
void ZoneDistrictType::GetName(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceName, Definitions::GetDistrictDefinitions,
        [](Localization::String& label, const Definition::District& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c9a150
void ZoneDistrictType::GetDescription(const QuestData& data, String::Basic& output) const {
    Simulation::Quests::InstanceText(*this, data, output,
        &Definition::Quest::GetInstanceDescription, Definitions::GetDistrictDefinitions,
        [](Localization::String& label, const Definition::District& target) {
            label << target.GetName();
        });
}

// Linux XP2 RVA 0x2c9a380
bool ZoneDistrictType::IsValidToStartQuest_Impl(PlayerTypes, PlayerTypes actor) const {
    return GetManager().IsAnyDistrictValid(int(actor));
}

// Linux XP2 RVA 0x2c9a3f0
void ZoneDistrictType::StartQuest_Impl(QuestData& q, PlayerTypes, PlayerTypes actor) {
    auto& manager = GetManager();
    q.m_iPrimaryParameter = Simulation::Quests::SelectTarget(manager.FindValidDistricts(int(actor)), manager.gameplay);
}

// Linux XP2 RVA 0x2c9a520
void ZoneDistrictType::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::EditPlayer(q.m_eActor), q.m_eClient);
}

// Linux XP2 RVA 0x2c9a540
void ZoneDistrictType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c9a640
const char * ZoneDistrictType::GetTypeName() const {
    return "QUEST_ZONE_DISTRICT_TYPE";
}

} // namespace GameCore::Quests::Logic
