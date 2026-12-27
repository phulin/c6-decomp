#pragma once
#include "GameCore/Diplomacy/Statement/MakeDeal.hpp"
#include "GameCore/Diplomacy/Statement/MakeDeal.inl"
#include "Data/TypedVariantVectorMap.hpp"
namespace GameCore::Diplomacy::Statement {
inline const ::Data::TypedVariantVectorMap& MakeDeal::GetDealData() const { return m_kDeal; }
}
