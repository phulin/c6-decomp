#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c964a0
// Linux XP2 RVA 0x2c96500
ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}

// XP2 pending 0x2c96520
void ConvertCapitalToReligion::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96520: push   r14
    0x2c96522: push   rbx
    0x2c96523: push   rax
    0x2c96524: mov    r14,rdx
    0x2c96527: mov    rbx,rsi
    0x2c9652a: mov    DWORD PTR [rsp+0x4],0x1
    0x2c96532: lea    rsi,[rsp+0x4]
    0x2c96537: mov    rdi,rbx
    0x2c9653a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c9653f: lea    rsi,[r14+0x1c]
    0x2c96543: mov    rdi,rbx
    0x2c96546: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c9654b: add    rsp,0x8
    0x2c9654f: pop    rbx
    0x2c96550: pop    r14
    0x2c96552: ret
    */
    xp2::unimplemented(0x2c96520);
}

// XP2 pending 0x2c96560
void ConvertCapitalToReligion::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96560: push   r14
    0x2c96562: push   rbx
    0x2c96563: push   rax
    0x2c96564: mov    r14,rdx
    0x2c96567: mov    rbx,rsi
    0x2c9656a: lea    rsi,[rsp+0x4]
    0x2c9656f: mov    rdi,rbx
    0x2c96572: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96577: lea    rsi,[r14+0x1c]
    0x2c9657b: mov    rdi,rbx
    0x2c9657e: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96583: add    rsp,0x8
    0x2c96587: pop    rbx
    0x2c96588: pop    r14
    0x2c9658a: ret
    */
    xp2::unimplemented(0x2c96560);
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
