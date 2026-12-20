#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919060
Action::Types::Type DeclareWar::GetActionType() const { return Action::Types::Type::SET_WAR_STATE; }

// Linux XP2 RVA 0x2919070
bool DeclareWar::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919080
bool DeclareWar::IsValid() const { return true; }

// Linux XP2 RVA 0x2919100
DeclareWar* DeclareWar::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<DeclareWar*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x2919130
void DeclareWar::Register() {
    Manager::Register(Types::Type::DECLARE_SURPRISE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_FORMAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_HOLY_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_RECONQUEST_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_LIBERATION_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_PROTECTORATE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_COLONIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_TERRITORIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_GOLDEN_AGE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_EMERGENCY_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_WAR_OF_RETRIBUTION, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_IDEOLOGICAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_FORMAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_HOLY_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_RECONQUEST_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_LIBERATION_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_PROTECTORATE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_COLONIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_TERRITORIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_GOLDEN_AGE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_WAR_OF_RETRIBUTION, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_IDEOLOGICAL_WAR, &DeclareWar::Create);
}

// Linux XP2 RVA 0x2918e80
DeclareWar::DeclareWar(Types::Type eType)
    : Instance(eType) {}

} // namespace GameCore::Diplomacy::Statement
