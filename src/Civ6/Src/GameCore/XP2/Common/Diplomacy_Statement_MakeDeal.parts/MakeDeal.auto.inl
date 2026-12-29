#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
namespace GameCore::Diplomacy::Statement {
inline const ::Data::TypedVariantVectorMap& MakeDeal::GetDealData() const { return m_kDeal; }
}
namespace GameCore::Diplomacy::Statement {
inline MakeDeal* MakeDeal::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<MakeDeal*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
