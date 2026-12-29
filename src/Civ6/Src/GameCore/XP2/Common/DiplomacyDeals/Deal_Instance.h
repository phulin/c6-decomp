#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Diplomacy::Deal {

using ParameterMap = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Diplomacy::Deal { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Diplomacy::Deal::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Diplomacy::Deal::Instance &);
}

namespace GameCore::Diplomacy::Deal {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Diplomacy::Deal::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Diplomacy::Deal::Instance &);
    friend class Manager;
    using IndexArray = eastl::vector<int, eastl::allocator>;
    uint m_id;
    GameCore::PlayerTypes m_ePlayer1;
    GameCore::PlayerTypes m_ePlayer2;
    bool m_bEnacted;
    bool m_bIsDemand;
    bool m_bIsGift;
    GameCore::Diplomacy::Deal::ItemArray m_Items;
public:
    // XP2 declaration 0x2c67ee0
    Instance();
    // XP2 declaration 0x2c67f10
    Instance(const GameCore::Diplomacy::Deal::Instance & rhs);
    // XP2 declaration 0x2c67f50
    GameCore::Diplomacy::Deal::Instance & operator=(const GameCore::Diplomacy::Deal::Instance & rhs);
    // XP2 declaration 0x2c682c0
    uint GetID() const;
    // XP2 declaration 0x206f470
    GameCore::PlayerTypes GetPlayer1() const;
    // XP2 declaration 0x206f480
    GameCore::PlayerTypes GetPlayer2() const;
    // XP2 declaration 0x2c682d0
    GameCore::PlayerTypes GetOtherPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c68350
    GameCore::Diplomacy::Deal::Item::Instance * AddItem(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2c683d0
    GameCore::Diplomacy::Deal::Item::Instance * AddItem(GameCore::Diplomacy::Deal::Item::Instance * pkItem);
    // XP2 declaration 0x2c67ec0
    GameCore::Diplomacy::Deal::Item::Instance * AddItem(GameCore::Diplomacy::Deal::ItemRef & rItem);
    // XP2 declaration 0x2c685c0
    void AddItems(GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c68970
    const GameCore::Diplomacy::Deal::Item::Instance * FindItemByValue(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, uint uiForType) const;
    // XP2 declaration 0x2c68a70
    const GameCore::Diplomacy::Deal::Item::Instance * FindItemByType(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType) const;
    // XP2 declaration 0x2c68b30
    const GameCore::Diplomacy::Deal::Item::Instance * FindEnactedItemByValue(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, uint uiForType) const;
    // XP2 declaration 0x2c68c40
    const GameCore::Diplomacy::Deal::Item::Instance * FindEnactedItemByType(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType) const;
    // XP2 declaration 0x2c68d30
    GameCore::Diplomacy::Deal::Item::Instance * EditItemByValue(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, uint uiForType);
    // XP2 declaration 0x2c68e30
    GameCore::Diplomacy::Deal::Item::Instance * EditItemByType(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType);
    // XP2 declaration 0x2c68ef0
    GameCore::Diplomacy::Deal::Item::Instance * EditItemByID(uint uiID);
    // XP2 declaration 0x2c68f50
    const GameCore::Diplomacy::Deal::Item::Instance * GetItemByID(uint uiID) const;
    // XP2 declaration 0x2c68fb0
    GameCore::Diplomacy::Deal::Item::Instance * EditItemParent(GameCore::Diplomacy::Deal::Item::Instance * pkChildItem);
    // XP2 declaration 0x2c68ff0
    const GameCore::Diplomacy::Deal::Item::Instance * GetItemParent(const GameCore::Diplomacy::Deal::Item::Instance * pkChildItem) const;
    // XP2 declaration 0x2c68120
    const GameCore::Diplomacy::Deal::Item::Instance * FindEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem, GameCore::Diplomacy::Deal::ConstItemPtrArray * pkSkip) const;
    // XP2 declaration 0x206f070
    const GameCore::Diplomacy::Deal::ItemArray & GetItems() const;
    // XP2 declaration 0x2ca9930
    GameCore::Diplomacy::Deal::ItemArray & EditItems();
    // XP2 declaration 0x208ea60
    uint GetItemCount() const;
    // XP2 declaration 0x2c68880
    uint GetItemCount(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiForType) const;
    // XP2 declaration 0x2c67ea0
    void ClearItems();
    // XP2 declaration 0x2c69030
    void ClearItemsByValue(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType, uint uiForType);
    // XP2 declaration 0x2c69140
    void ClearItemsByType(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType);
    // XP2 declaration 0x2c68620
    bool RemoveItem(GameCore::Diplomacy::Deal::Item::Instance * pkItem);
    // XP2 declaration 0x2c687a0
    bool RemoveItemIndex(uint uiIndex);
    // XP2 declaration 0x2c684d0
    bool RemoveItemByID(uint uiID);
    // XP2 declaration 0x2c681e0
    bool RemoveMutuallyExclusiveItems(const GameCore::Diplomacy::Deal::Item::Instance & kItem);
    // XP2 declaration 0x2c68700
    bool FindAssociatedItems(const GameCore::Diplomacy::Deal::Item::Instance & kItem, GameCore::Diplomacy::Deal::ItemPtrArray & kItems);
    // XP2 declaration 0x2c69230
    GameCore::Diplomacy::Deal::ValidationResult IsValid(GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c696b0
    bool IsExpired() const;
    // XP2 declaration 0x206f800
    void SetIsDemand(bool demand);
    // XP2 declaration 0x206f7d0
    bool IsDemand() const;
    // XP2 declaration 0x206f810
    void SetIsGift(bool gift);
    // XP2 declaration 0x206f820
    bool IsGift() const;
    // XP2 declaration 0x2c69710
    void SetUnacceptableItem(int index);
    // XP2 declaration 0x2c69760
    void SetUnacceptableItemByID(uint uiID);
    // XP2 declaration 0x2c697c0
    void SetUnacceptableItems(const GameCore::Diplomacy::Deal::Instance::IndexArray & indices);
    // XP2 declaration 0x2c69840
    bool HasUnacceptableItems() const;
    // XP2 declaration 0x2c69de0
    void DoTurn(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c698a0
    void Enact();
    // XP2 declaration 0x2c68040
    bool IsEquivalent(const GameCore::Diplomacy::Deal::Instance & rhs) const;
    // XP2 declaration 0x2c69e90
    void ToVariants(GameCore::Diplomacy::Deal::ParameterMap & kMap) const;
    // XP2 declaration 0x2c69fb0
    void FromVariants(const GameCore::Diplomacy::Deal::ParameterMap & kMap);
    // XP2 declaration 0x2c69320
    GameCore::Diplomacy::Deal::ValidationResult Validate();
    // XP2 declaration 0x2c694f0
    bool RemoveInvalidItems(const GameCore::Diplomacy::Deal::ItemPtrArray * pkIgnoreItems);
    // XP2 declaration 0x2c69620
    uint GetItemIDs(GameCore::Diplomacy::Deal::ItemIDArray & kItemIDArray) const;
private:
    // XP2 declaration 0x2c69e80
    void SetID(uint uiID);
    // XP2 declaration 0x2c69b30
    void RemoveExpiredItems();
    // XP2 declaration 0x2c682e0
    uint GetNextItemID();
    // XP2 declaration 0x2c68270
    eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::iterator RemoveItem(eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::iterator itr);
};

// Linux XP2 RVA 0x206f470
inline PlayerTypes Instance::GetPlayer1() const { return m_ePlayer1; }

// Linux XP2 RVA 0x206f480
inline PlayerTypes Instance::GetPlayer2() const { return m_ePlayer2; }

// Linux XP2 RVA 0x206f070
inline const ItemArray& Instance::GetItems() const { return m_Items; }

// Linux XP2 RVA 0x206f800
inline void Instance::SetIsDemand(bool demand) { m_bIsDemand = demand; }

// Linux XP2 RVA 0x206f7d0
inline bool Instance::IsDemand() const { return m_bIsDemand; }

// Linux XP2 RVA 0x206f810
inline void Instance::SetIsGift(bool gift) { m_bIsGift = gift; }

// Linux XP2 RVA 0x206f820
inline bool Instance::IsGift() const { return m_bIsGift; }

inline ItemArray& Instance::EditItems() { return m_Items; }

inline uint Instance::GetItemCount() const { return m_Items.size(); }

} // namespace GameCore::Diplomacy::Deal
