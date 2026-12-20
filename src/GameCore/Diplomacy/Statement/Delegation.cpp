#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29194e0
Delegation::Delegation(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x2919500
Delegation::Delegation(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Action::SetDelegation::CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x2919590
void Delegation::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = Action::SetDelegation::CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x29195e0
std::unique_ptr<Instance> Delegation::Create(Simulation::Diplomacy::Id id) { return std::make_unique<Delegation>(id); }

// Linux XP2 RVA 0x2919650
Delegation Delegation::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return Delegation{statement_type, from, to}; }

// Linux XP2 RVA 0x29196e0
void Delegation::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// XP2 pending 0x2919570
bool Delegation::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2919570: mov    r8,rdx
    0x2919573: mov    rcx,rsi
    0x2919576: mov    rdx,QWORD PTR [rdi]
    0x2919579: mov    rax,QWORD PTR [rdx+0x68]
    0x291957d: lea    rsi,[rip+0x616c33]        # 2f301b7 <typeinfo name for GameCore::Diplomacy::Statement::Defeat+0x27>
    0x2919584: mov    rdx,rcx
    0x2919587: mov    rcx,r8
    0x291958a: jmp    rax
    */
    xp2::unimplemented(0x2919570);
}

// Linux XP2 RVA 0x2919700
Delegation::~Delegation() = default;

void Delegation::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(*this, fields, wars);
}

} // namespace GameCore::Diplomacy::Statement
