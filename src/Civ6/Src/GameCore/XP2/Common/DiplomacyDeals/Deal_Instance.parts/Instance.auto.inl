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

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::Diplomacy::Deal {
inline Instance::Instance(const Instance& rhs) { *this = rhs; }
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
