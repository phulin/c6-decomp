#pragma once
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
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
