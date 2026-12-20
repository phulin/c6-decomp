#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b6c0
OpenBorders::OpenBorders(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291b6e0
OpenBorders::OpenBorders(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Action::SetOpenBorders::CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291b770
void OpenBorders::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = Action::SetOpenBorders::CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291b7c0
std::unique_ptr<Instance> OpenBorders::Create(Simulation::Diplomacy::Id id) { return std::make_unique<OpenBorders>(id); }

// Linux XP2 RVA 0x291b830
OpenBorders OpenBorders::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return OpenBorders{statement_type, from, to}; }

// Linux XP2 RVA 0x291b8c0
void OpenBorders::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// XP2 pending 0x291b750
bool OpenBorders::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291b750: mov    r8,rdx
    0x291b753: mov    rcx,rsi
    0x291b756: mov    rdx,QWORD PTR [rdi]
    0x291b759: mov    rax,QWORD PTR [rdx+0x68]
    0x291b75d: lea    rsi,[rip+0x614d50]        # 2f304b4 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0x84>
    0x291b764: mov    rdx,rcx
    0x291b767: mov    rcx,r8
    0x291b76a: jmp    rax
    */
    xp2::unimplemented(0x291b750);
}

// Linux XP2 RVA 0x291b8e0
OpenBorders::~OpenBorders() = default;

void OpenBorders::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(*this, fields, wars);
}

} // namespace GameCore::Diplomacy::Statement
