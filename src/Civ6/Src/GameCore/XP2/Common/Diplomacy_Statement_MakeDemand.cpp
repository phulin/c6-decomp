#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/MakeDemand.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b330
Instance* MakeDemand::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_MakeDemand.cpp"),
        32, 51, 0) MakeDemand(eStatementTypeID);
}

// Linux XP2 RVA 0x291b440
void MakeDemand::Register() { Manager::Register(Types::Type::MAKE_DEMAND, &MakeDemand::Create); }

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

namespace GameCore::Diplomacy::Statement {

MakeDemand::MakeDemand(Types::Type eType)
    : MakeDeal(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakeDemand* MakeDemand::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<MakeDemand*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

} // namespace GameCore::Diplomacy::Statement
