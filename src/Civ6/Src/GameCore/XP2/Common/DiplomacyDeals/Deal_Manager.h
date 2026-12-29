#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal {

using DealArray = eastl::vector<GameCore::Diplomacy::Deal::Instance *, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal {

using DealRef = std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal {

using MasterDealArray = eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal

namespace Data { class TypedVariantManager; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Reporting::Notification { class DiplomacySession; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Diplomacy::Deal {

class Manager {
    using ILogFile = GameCore::Interfaces::ILogFile1;
public:
    // XP2 declaration 0x2c73b80
    static void Initialize(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2c73e50
    static void Uninitialize();
    // XP2 declaration 0x2c74090
    static const GameCore::Diplomacy::Deal::DealArray & GetPlayerDeals(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c740f0
    static bool PlayersHaveDeal(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes otherPlayer);
    // XP2 declaration 0x2c74210
    static GameCore::Diplomacy::Deal::Instance * GetWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c74700
    static GameCore::Diplomacy::Deal::Instance * SetWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, const GameCore::Diplomacy::Deal::Instance & kDeal);
    // XP2 declaration 0x2c743e0
    static void CopyIncomingToOutgoingWorkingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c74730
    static GameCore::Diplomacy::Deal::ValidationResult EnactWorkingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::ResultsType * pkResults);
    // XP2 declaration 0x2c74aa0
    static GameCore::Diplomacy::Deal::ValidationResult SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction, GameCore::Diplomacy::Deal::ResultsType * pkResults);
    // XP2 declaration 0x2c74460
    static void ClearWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c74480
    static bool AreWorkingDealsEqual(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c74350
    static GameCore::Diplomacy::Deal::DealRef CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2c744d0
    static void AddDeal(GameCore::Diplomacy::Deal::DealRef & kDeal);
    // XP2 declaration 0x2c745b0
    static void RemoveDeal(GameCore::Diplomacy::Deal::Instance * pkDeal);
    // XP2 declaration 0x2c745c0
    static GameCore::Diplomacy::Deal::ItemRef CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2c75470
    static void DoTurn(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c74fb0
    static GameCore::Diplomacy::Deal::ProposalAction ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation);
    // XP2 declaration 0x2c751f0
    static void PrepareDealFromStatement(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::Deal::ParameterMap & kDealParameters);
    // XP2 declaration 0x2c75270
    static void GetPossibleDealItems(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c75370
    static void GetPossibleDealItems(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c754d0
    static const GameCore::Diplomacy::Deal::Item::Instance * FindDealItemByType(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType);
    // XP2 declaration 0x2c73ee0
    static uint GetItemValueType(GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, uint eValueType);
    // XP2 declaration 0x2c73f70
    static const GameCore::Diplomacy::Deal::Instance * GetDealByID(uint dealId);
    // XP2 declaration 0x2c73fd0
    static const GameCore::Diplomacy::Deal::Item::Instance * GetDealItemByID(uint dealId, uint dealItemId);
    // XP2 declaration 0x2c757c0
    static bool HasPendingDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2c75900
    static void OnNotificationAdded(GameCore::Reporting::Notification::DiplomacySession * pkNotification);
    // XP2 declaration 0x2c750a0
    static void RemoveNotifications(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2c755b0
    static bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2c75720
    static bool Write(::Serialization::OStream & writeTo);
    // XP2 declaration 0x2c75ae0
    static void Log(const char * pszMessage);
    // XP2 declaration 0x2c75b30
    static bool IsLoggingEnabledA();
    // XP2 declaration 0x2c75b60
    static GameCore::Diplomacy::Deal::Manager::ILogFile * GetLogFile();
    // XP2 declaration 0x2c73ed0
    static ::Data::TypedVariantManager & GetParameterManager();
private:
    // XP2 declaration 0x2c75160
    static void RemovePendingDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2c74420
    static GameCore::Diplomacy::Deal::DealRef RemoveWorkingDeal(GameCore::Diplomacy::Deal::Direction eDirection, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c74150
    static GameCore::Diplomacy::Deal::DealArray * EditPlayerDeals(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c74640
    static void CreatePossibleDealItems(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c749e0
    static void RemoveExpiredDeals();
    // XP2 declaration 0x2c748c0
    static void UpdateDiploModifiers(GameCore::Diplomacy::Deal::Instance * pkDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2c75550
    static GameCore::Diplomacy::Deal::ProposalAction CreateDiplomacySession(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
};

// XP2 declaration 0x2c75a60
void Test();

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal::_INTERNAL {

// XP2 declaration 0x2c73b10
eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>::iterator RemoveDeal(GameCore::Diplomacy::Deal::Instance * pkDeal);
// XP2 declaration 0x2c73af0
eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>::iterator RemoveDeal(eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Instance, std::default_delete<GameCore::Diplomacy::Deal::Instance> >, eastl::allocator>::iterator itr);
// XP2 declaration 0x2c73a50
void RemoveDealFromPlayers(GameCore::Diplomacy::Deal::Instance * pkDeal);

} // namespace GameCore::Diplomacy::Deal::_INTERNAL
