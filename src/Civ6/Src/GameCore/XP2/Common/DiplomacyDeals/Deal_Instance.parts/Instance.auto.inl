#pragma once
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
namespace GameCore::Diplomacy::Deal {
inline ItemArray& Instance::EditItems() { return m_Items; }
}
namespace GameCore::Diplomacy::Deal {
inline uint Instance::GetItemCount() const { return m_Items.size(); }
}
namespace GameCore::Diplomacy::Deal {
inline void Instance::SetUnacceptableItem(int index) { if (index >= 0 && index < static_cast<int>(m_Items.size())) m_Items[index]->SetUnacceptable(true); }
}
namespace GameCore::Diplomacy::Deal {
inline void Instance::SetUnacceptableItemByID(uint uiID) {
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        if ((*it)->GetID() == uiID) {
            (*it)->SetUnacceptable(true);
            break;
        }
    }
}
}
namespace GameCore::Diplomacy::Deal {
inline bool Instance::FindAssociatedItems(const Item::Instance& item, ItemPtrArray& associated) {
    associated.clear();
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        Item::Instance* candidate = it->get();
        if (candidate && candidate != &item && item.IsAssociatedWith(*candidate))
            associated.push_back(candidate);
    }
    return associated.size() != 0;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Diplomacy::Deal {
inline void Instance::SetID(uint uiID) { m_id = uiID; }
}
namespace GameCore::Diplomacy::Deal {
inline Instance::Instance(const Instance& rhs) { *this = rhs; }
}
namespace GameCore::Diplomacy::Deal {
inline uint Instance::GetNextItemID() {
    if (!m_Items.size()) return 1;
    uint maximum = 1;
    for (const auto& item : m_Items) {
        if (item->GetID() > maximum) maximum = item->GetID();
    }
    return maximum + 1;
}
}
namespace GameCore::Diplomacy::Deal {
inline const Item::Instance* Instance::GetItemParent(const Item::Instance* pkChildItem) const { return pkChildItem && pkChildItem->IsChild() ? GetItemByID(pkChildItem->GetParentID()) : nullptr; }
}
namespace GameCore::Diplomacy::Deal {
inline bool Instance::RemoveMutuallyExclusiveItems(const Item::Instance& item) {
    bool removed = false;
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        if (it->get() != &item && (*it)->IsMutuallyExclusiveWith(item)) {
            it = RemoveItem(it);
            removed = true;
        } else {
            ++it;
        }
    }
    return removed;
}
}
namespace GameCore::Diplomacy::Deal {
inline void Instance::AddItems(ItemArray& items) {
    for (auto& item : items) AddItem(item.release());
    items.clear();
}
}
namespace GameCore::Diplomacy::Deal {
inline const Item::Instance* Instance::FindItemByValue(PlayerTypes from, PlayerTypes to, Item::Types type,
                                                 uint subtype, uint value) const {
    for (const auto& item : GetItems()) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        if (static_cast<uint>(item->GetValueType()) != value) continue;
        return item.get();
    }
    return nullptr;
}
}
namespace GameCore::Diplomacy::Deal {
inline const Item::Instance* Instance::FindEnactedItemByValue(PlayerTypes from, PlayerTypes to, Item::Types type,
                                                        uint subtype, uint value) const {
    for (const auto& item : GetItems()) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (!item->IsEnacted() || item->IsExpired()) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        if (static_cast<uint>(item->GetValueType()) != value) continue;
        return item.get();
    }
    return nullptr;
}
}
namespace GameCore::Diplomacy::Deal {
inline uint Instance::GetItemIDs(ItemIDArray& ids) const {
    ids.clear();
    ids.reserve(m_Items.size());
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) ids.push_back((*it)->GetID());
    return ids.size();
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
namespace GameCore::Diplomacy::Deal {
inline Item::Instance* Instance::AddItem(Item::Types type) {
    ItemRef item = Manager::CreateDealItem(type);
    Item::Instance* result = item.get();
    AddItem(item);
    return result;
}
}
