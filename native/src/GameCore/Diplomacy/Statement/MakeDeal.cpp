#include "GameCore/Diplomacy/Statement/MakeDeal.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291af10
Action::Types::Type MakeDeal::GetActionType() const { return Action::Types::Type::MAKE_DEAL; }

// Linux XP2 RVA 0x291af70
bool MakeDeal::IsValid() const { return true; }

// Linux XP2 RVA 0x291b200
MakeDeal* MakeDeal::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<MakeDeal*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291a930
MakeDeal::MakeDeal(Types::Type eType)
    : Instance(eType), m_eAction(Deal::ProposalAction::NONE),
      m_eRespondingToAction(Deal::ProposalAction::NONE) {}

// Linux XP2 RVA 0x291aee0
void MakeDeal::SetDeal(const Deal::Instance& kDeal) { kDeal.ToVariants(m_kDeal); }

// Linux XP2 RVA 0x291aef0
void MakeDeal::SetDealAction(Deal::ProposalAction eAction) { m_eAction = eAction; }

// Linux XP2 RVA 0x291af00
void MakeDeal::SetRespondingToDealAction(Deal::ProposalAction eAction) { m_eRespondingToAction = eAction; }

// Linux XP2 RVA 0x2722df0
Deal::ProposalAction MakeDeal::GetDealAction() const { return m_eAction; }

// Linux XP2 RVA 0x291b100
bool MakeDeal::HasDealItems() const { return m_kDeal.GetSize() != 0; }

// Linux XP2 RVA 0x2722de0
const ::Data::TypedVariantVectorMap& MakeDeal::GetDealData() const { return m_kDeal; }

// Linux XP2 RVA 0x291af80
void MakeDeal::SendNotification(const Session::Instance* pkSession, bool bIsProcessing) const {
    if (bIsProcessing) Deal::Manager::RemoveNotifications(GetFromPlayer(), GetToPlayer());
    else Instance::SendNotification(pkSession, bIsProcessing);
}

// Linux XP2 RVA 0x291b190
MakeDeal* MakeDeal::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const Deal::Instance& kDeal, Deal::ProposalAction eAction, Deal::ProposalAction eRespondingToAction) {
    auto* statement = static_cast<MakeDeal*>(Create(Types::Type::MAKE_DEAL));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    statement->SetDeal(kDeal);
    statement->SetDealAction(eAction);
    statement->SetRespondingToDealAction(eRespondingToAction);
    return statement;
}

// Linux XP2 RVA 0x291b230
void MakeDeal::Register() {
    Manager::Register(Types::Type::MAKE_DEAL, &MakeDeal::Create);
    auto& manager = *::Data::TypedVariantManager::GetDefault();
    manager.RegisterKey("DealAction", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("RespondingToDealAction", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("DealParameters", ::Data::VariantValueType::dvt_char8, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Statement
