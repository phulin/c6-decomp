#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c964a0
// Linux XP2 RVA 0x2c96500
ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2c96520
void ConvertCapitalToReligion::WriteParameterData(Serialization::OStream& out, const QuestData& data) {
    Simulation::MessageStream::Write(out.bytes, 1);
    Simulation::MessageStream::Write(out.bytes, data.m_iPrimaryParameter);
}

// Linux XP2 RVA 0x2c96560
void ConvertCapitalToReligion::ReadParameterData(Serialization::IStream& in, QuestData& data) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    Simulation::MessageStream::Read(in.bytes, data.m_iPrimaryParameter);
}

// Linux XP2 RVA 0x2c966f0
bool ConvertCapitalToReligion::IsValidToStartQuest_Impl(PlayerTypes client, PlayerTypes actor) const {
    const auto& players = GetManager().players;
    const auto& player = players.at(int(actor));
    const auto& capital = players.at(int(client)).capital;
    return player.created_religion && player.religion != Simulation::Quests::none &&
           capital && capital->majority != player.religion;
}

// Linux XP2 RVA 0x2c96770
void ConvertCapitalToReligion::StartQuest_Impl(QuestData& q, PlayerTypes, PlayerTypes actor) {
    const auto religion = GetManager().players.at(int(actor)).religion;
    if (religion != Simulation::Quests::none) q.m_iPrimaryParameter = religion;
}

// Linux XP2 RVA 0x2c967a0
void ConvertCapitalToReligion::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::GetPlayer(q.m_eActor), q.m_eClient);
}

// Linux XP2 RVA 0x2c967c0
void ConvertCapitalToReligion::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96810
const char * ConvertCapitalToReligion::GetTypeName() const {
    return "QUEST_CONVERT_CAPITAL_TO_RELIGION";
}

} // namespace GameCore::Quests::Logic
