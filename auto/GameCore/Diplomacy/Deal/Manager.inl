#pragma once
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Diplomacy/Deal/ItemCreator.hpp"
#include "GameCore/Diplomacy/Deal/ItemCreatorArray.hpp"
#include "GameCore/Diplomacy/Deal/ItemCreatorMap.hpp"
#include "GameCore/Diplomacy/Deal/MasterDealArray.hpp"
#include "GameCore/Diplomacy/Deal/PendingDeal.hpp"
#include "GameCore/Diplomacy/Deal/PendingDealList.hpp"
#include "GameCore/Diplomacy/Deal/PlayerDeals.hpp"
#include "GameCore/Diplomacy/Deal/PlayerDealsArray.hpp"
#include "GameCore/Diplomacy/Deal/PlayerWorkingDeals.hpp"
#include "GameCore/Diplomacy/Deal/PlayerWorkingDealsArray.hpp"
#include "GameCore/Diplomacy/Deal/WorkingDeal.hpp"
#include "GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Captive.hpp"
#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "GameCore/Diplomacy/Deal/Item/Favor.hpp"
#include "GameCore/Diplomacy/Deal/Item/Gold.hpp"
#include "GameCore/Diplomacy/Deal/Item/GreatWork.hpp"
#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/MakeDeal.hpp"
#include "GameCore/Diplomacy/Statement/MakeDemand.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "FixedPointT.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::Diplomacy::Deal {
inline void Manager::ClearWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) { if (auto* deal = GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer)) deal->ClearItems(); }
}
namespace GameCore::Diplomacy::Deal {
inline bool Manager::PlayersHaveDeal(PlayerTypes ePlayer, PlayerTypes otherPlayer) {
    const DealArray& deals = GetPlayerDeals(ePlayer);
    for (const Instance* kPlayerDeal : deals) {
        if (kPlayerDeal->GetOtherPlayer(ePlayer) == otherPlayer) return true;
    }
    return false;
}
}
namespace GameCore::Diplomacy::Deal {
inline void Manager::RemoveDeal(Instance* pkDeal) {
    _INTERNAL::RemoveDeal(pkDeal);
}
}
namespace GameCore::Diplomacy::Deal {
inline ProposalAction Manager::CreateDiplomacySession(ProposalAction eAction, const Instance& kDeal,
                                               PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    Statement::MakeDeal* pkStatement = Statement::MakeDeal::Create(eFromPlayer, eToPlayer, kDeal, eAction, ProposalAction::NONE);
    if (!Diplomacy::Manager::RequestSession(pkStatement))
        Reporting::Event::Send(0x34ef1bb7, static_cast<int>(eFromPlayer),
                              static_cast<int>(eToPlayer), static_cast<int>(eAction));
    return ProposalAction::PENDING;
}
}
