#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29199e0
Embassy::Embassy(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x2919a00
Embassy::Embassy(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Action::SetEmbassy::CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x2919a90
void Embassy::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = Action::SetEmbassy::CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x2919ae0
std::unique_ptr<Instance> Embassy::Create(Simulation::Diplomacy::Id id) { return std::make_unique<Embassy>(id); }

// Linux XP2 RVA 0x2919b50
Embassy Embassy::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return Embassy{statement_type, from, to}; }

// Linux XP2 RVA 0x2919be0
void Embassy::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// XP2 pending 0x2919a70
bool Embassy::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2919a70: mov    r8,rdx
    0x2919a73: mov    rcx,rsi
    0x2919a76: mov    rdx,QWORD PTR [rdi]
    0x2919a79: mov    rax,QWORD PTR [rdx+0x68]
    0x2919a7d: lea    rsi,[rip+0x625edb]        # 2f3f95f <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2df>
    0x2919a84: mov    rdx,rcx
    0x2919a87: mov    rcx,r8
    0x2919a8a: jmp    rax
    */
    xp2::unimplemented(0x2919a70);
}

// Linux XP2 RVA 0x2919c00
Embassy::~Embassy() = default;

void Embassy::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(*this, fields, wars);
}

} // namespace GameCore::Diplomacy::Statement
