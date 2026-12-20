#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918c10
DeclareFriend::DeclareFriend(Simulation::Diplomacy::Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x2918c30
DeclareFriend::DeclareFriend(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = Action::SetFriend::CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true, false);
}

// Linux XP2 RVA 0x2918cc0
void DeclareFriend::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = Action::SetFriend::CreateAction(s.initiator, s.GetOtherPlayer(s.initiator),
                                         s.response != 0x164480cd, s.response == 0x8fb405fd);
}

// Linux XP2 RVA 0x2918d40
std::unique_ptr<Instance> DeclareFriend::Create(Simulation::Diplomacy::Id id) { return std::make_unique<DeclareFriend>(id); }

// Linux XP2 RVA 0x2918db0
DeclareFriend DeclareFriend::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return DeclareFriend{statement_type, from, to}; }

// Linux XP2 RVA 0x2918e40
void DeclareFriend::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// XP2 pending 0x2918ca0
bool DeclareFriend::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2918ca0: mov    r8,rdx
    0x2918ca3: mov    rcx,rsi
    0x2918ca6: mov    rdx,QWORD PTR [rdi]
    0x2918ca9: mov    rax,QWORD PTR [rdx+0x68]
    0x2918cad: lea    rsi,[rip+0x61689b]        # 2f2f54f <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x7f>
    0x2918cb4: mov    rdx,rcx
    0x2918cb7: mov    rcx,r8
    0x2918cba: jmp    rax
    */
    xp2::unimplemented(0x2918ca0);
}

// Linux XP2 RVA 0x2918e60
DeclareFriend::~DeclareFriend() = default;

void DeclareFriend::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(*this, fields, wars);
}

} // namespace GameCore::Diplomacy::Statement
