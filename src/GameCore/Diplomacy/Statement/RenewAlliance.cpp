#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291be00
RenewAlliance::RenewAlliance(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291be20
RenewAlliance::RenewAlliance(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Action::RenewAlliance::CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291beb0
void RenewAlliance::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = Action::RenewAlliance::CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291bf00
std::unique_ptr<Instance> RenewAlliance::Create(Simulation::Diplomacy::Id id) { return std::make_unique<RenewAlliance>(id); }

// Linux XP2 RVA 0x291bf70
RenewAlliance RenewAlliance::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return RenewAlliance{statement_type, from, to}; }

// Linux XP2 RVA 0x291c000
void RenewAlliance::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// XP2 pending 0x291be90
bool RenewAlliance::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291be90: mov    r8,rdx
    0x291be93: mov    rcx,rsi
    0x291be96: mov    rdx,QWORD PTR [rdi]
    0x291be99: mov    rax,QWORD PTR [rdx+0x68]
    0x291be9d: lea    rsi,[rip+0x614634]        # 2f304d8 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0xa8>
    0x291bea4: mov    rdx,rcx
    0x291bea7: mov    rcx,r8
    0x291beaa: jmp    rax
    */
    xp2::unimplemented(0x291be90);
}

// Linux XP2 RVA 0x291c020
RenewAlliance::~RenewAlliance() = default;

void RenewAlliance::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(*this, fields, wars);
}

} // namespace GameCore::Diplomacy::Statement
