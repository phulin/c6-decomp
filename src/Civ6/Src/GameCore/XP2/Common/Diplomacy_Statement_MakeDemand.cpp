#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b330
Instance* MakeDemand::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_MakeDemand.cpp)", "XP2/Common/Diplomacy_Statement_MakeDemand.cpp"),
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
