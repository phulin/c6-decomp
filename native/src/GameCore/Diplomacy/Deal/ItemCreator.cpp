#include "GameCore/Diplomacy/Deal/ItemCreator.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c75f20
ItemCreator::ItemCreator(Item::CreateFunc* pCreate, Item::CreatePossibleFunc* pCreatePossible, Item::TranslateValueTypeFunc* pGetValueType)
    : m_pCreate(pCreate), m_pCreatePossible(pCreatePossible), m_pGetValueType(pGetValueType) {}

} // namespace GameCore::Diplomacy::Deal
