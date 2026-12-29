#pragma once
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
namespace GameCore::Diplomacy::Deal {
inline ItemCreator::ItemCreator(Item::CreateFunc* pCreate, Item::CreatePossibleFunc* pCreatePossible, Item::TranslateValueTypeFunc* pGetValueType)
    : m_pCreate(pCreate), m_pCreatePossible(pCreatePossible), m_pGetValueType(pGetValueType) {}
}
