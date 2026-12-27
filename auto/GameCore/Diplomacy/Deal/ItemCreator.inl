#pragma once
#include "GameCore/Diplomacy/Deal/ItemCreator.hpp"
namespace GameCore::Diplomacy::Deal {
inline ItemCreator::ItemCreator(Item::CreateFunc* pCreate, Item::CreatePossibleFunc* pCreatePossible, Item::TranslateValueTypeFunc* pGetValueType)
    : m_pCreate(pCreate), m_pCreatePossible(pCreatePossible), m_pGetValueType(pGetValueType) {}
}
