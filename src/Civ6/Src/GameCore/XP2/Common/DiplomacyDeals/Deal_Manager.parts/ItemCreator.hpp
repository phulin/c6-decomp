#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

namespace GameCore::Diplomacy::Deal {

struct ItemCreator {
    GameCore::Diplomacy::Deal::Item::CreateFunc * m_pCreate;
    GameCore::Diplomacy::Deal::Item::CreatePossibleFunc * m_pCreatePossible;
    GameCore::Diplomacy::Deal::Item::TranslateValueTypeFunc * m_pGetValueType;
    ItemCreator();
    // XP2 declaration 0x2c75f20
    ItemCreator(GameCore::Diplomacy::Deal::Item::CreateFunc * pCreate, GameCore::Diplomacy::Deal::Item::CreatePossibleFunc * pCreatePossible, GameCore::Diplomacy::Deal::Item::TranslateValueTypeFunc * pGetValueType);
};

} // namespace GameCore::Diplomacy::Deal
