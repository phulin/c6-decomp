#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticDeals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "au/GameCore/Game/DiplomaticDeals.cpp.h"

namespace GameCore::Game {

template const bool DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::AllianceTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::TechTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::WarTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const GameCore::PlayerTypes DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template const int DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> > &) const;

template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &) const;
template int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    const ::Types::Vector<DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> > &) const;

template int & DiplomaticRelations::EditSymmetricDealGameTurn(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &);

template DiplomaticRelationship<bool> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::AllianceTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::TechTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::WarTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<GameCore::PlayerTypes> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> > &);
template DiplomaticRelationship<int> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes, PlayerTypes,
    ::Types::Vector<DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> > &);

// Linux XP2 RVA 0x2985bd0
const GameCore::Game::GrievanceLogItem * DiplomaticRelations::GetGrievanceLogEntryByIndex(int iIndex) const {
    return iIndex < GetNumGrievanceLogEntries() ? &m_GrievanceLog.get()[iIndex] : nullptr;
}

// Linux XP2 RVA 0x2985c00
int DiplomaticRelations::GetNumGrievanceLogEntries() const {
    return static_cast<int>(m_GrievanceLog.get().size());
}

} // namespace GameCore::Game
