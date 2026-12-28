#pragma once
#include "GameCore/Diplomacy/Statement/MakeDeal.hpp"
#include "GameCore/Diplomacy/Statement/MakeDeal.inl"
#include "Data/TypedVariantVectorMap.hpp"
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
