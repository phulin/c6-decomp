#include "GameCore/Diplomacy/Statement/MakeDemand.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b410
MakeDemand* MakeDemand::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<MakeDemand*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291b440
void MakeDemand::Register() { Manager::Register(Types::Type::MAKE_DEMAND, &MakeDemand::Create); }

// Linux XP2 RVA 0x291b310
MakeDemand::MakeDemand(Types::Type eType)
    : MakeDeal(eType) {}

// Linux XP2 RVA 0x291b3a0
MakeDemand* MakeDemand::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const Deal::Instance& kDeal, Deal::ProposalAction eAction, Deal::ProposalAction eRespondingToAction) {
    auto* statement = static_cast<MakeDemand*>(Create(Types::Type::MAKE_DEMAND));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    statement->SetDeal(kDeal);
    statement->SetDealAction(eAction);
    statement->SetRespondingToDealAction(eRespondingToAction);
    return statement;
}

} // namespace GameCore::Diplomacy::Statement
