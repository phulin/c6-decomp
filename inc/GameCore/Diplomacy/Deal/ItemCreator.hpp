#pragma once

#include "Libraries.hpp"

#include "GameCore/Diplomacy/Deal/Item/CreateFunc.hpp"
#include "GameCore/Diplomacy/Deal/Item/CreatePossibleFunc.hpp"
#include "GameCore/Diplomacy/Deal/Item/TranslateValueTypeFunc.hpp"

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
