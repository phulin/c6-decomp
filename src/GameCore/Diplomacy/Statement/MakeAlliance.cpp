#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a6f0
MakeAlliance::MakeAlliance(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291a710
MakeAlliance::MakeAlliance(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Action::SetAllied::CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291a7a0
void MakeAlliance::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = Action::SetAllied::CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291a7f0
std::unique_ptr<Instance> MakeAlliance::Create(Simulation::Diplomacy::Id id) { return std::make_unique<MakeAlliance>(id); }

// Linux XP2 RVA 0x291a860
MakeAlliance MakeAlliance::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return MakeAlliance{statement_type, from, to}; }

// Linux XP2 RVA 0x291a8f0
void MakeAlliance::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// XP2 pending 0x291a780
bool MakeAlliance::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291a780: mov    r8,rdx
    0x291a783: mov    rcx,rsi
    0x291a786: mov    rdx,QWORD PTR [rdi]
    0x291a789: mov    rax,QWORD PTR [rdx+0x68]
    0x291a78d: lea    rsi,[rip+0x615dd5]        # 2f30569 <typeinfo name for GameCore::Diplomacy::Statement::Greeting+0x29>
    0x291a794: mov    rdx,rcx
    0x291a797: mov    rcx,r8
    0x291a79a: jmp    rax
    */
    xp2::unimplemented(0x291a780);
}

// Linux XP2 RVA 0x291a910
MakeAlliance::~MakeAlliance() = default;

void MakeAlliance::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(*this, fields, wars);
}

} // namespace GameCore::Diplomacy::Statement
