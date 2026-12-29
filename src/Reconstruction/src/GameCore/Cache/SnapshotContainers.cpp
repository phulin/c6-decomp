#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "au/GameCore/Cache/SnapshotContainers.cpp.h"

using Heap = ::Types::LinearAlloc::Default<1, 0>;
using VisibilityList = ::Types::Vector<GameCore::DiplomaticVisibilityTypes, Heap>;
using CityResourceList = ::Types::Vector<GameCore::Player::CityResource, Heap>;

template class ::Types::LinearAlloc::DefaultInline<unsigned int, 256, 1, 0>;

template class ::Types::LinearAlloc::DefaultInlineStatic<unsigned int, 256, Platform::StaticHeapAllocator<1, 0>>;

template GameCore::DiplomaticVisibilityTypes& Types::StaticArray<GameCore::DiplomaticVisibilityTypes, 64>::operator[](size_t);
template GameCore::AI::DiplomaticTrust& Types::StaticArray<GameCore::AI::DiplomaticTrust, 64>::operator[](size_t);
template GameCore::AI::DiplomaticThreat& Types::StaticArray<GameCore::AI::DiplomaticThreat, 64>::operator[](size_t);

template GameCore::DiplomaticVisibilityTypes& VisibilityList::operator[](size_t);
template const GameCore::DiplomaticVisibilityTypes& VisibilityList::at(size_t) const;
template const GameCore::AgendaTypes& ::Types::Vector<GameCore::AgendaTypes, Heap>::at(size_t) const;

template GameCore::Player::CityResource* CityResourceList::data();
template const GameCore::Player::CityResource* CityResourceList::data() const;
template void CityResourceList::resize(size_t);
