#include "EASTL/fixed_vector.h"
#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Region/AreaContinentPair.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/TeamTypes.hpp"
#include "GameCore/Trade/PathfinderCachingJob.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Platform/StaticHeapAllocator.inl"
#include "RecycledIDContainer.inl"
#include "String/BasicT.inl"
#include "Types/HashTable.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/FixedBuffer.inl"
#include "Types/StaticArray.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorEraseRange.inl"
#include "au/Types/Instances.cpp.h"

namespace Types {

using LinearAlloc::Default;
using LinearAlloc::DefaultInline;
using LinearAlloc::DefaultInlineStatic;
using LinearAlloc::FixedBuffer;
using GameCore::AI::BehaviorTree::BehaviorTreePriority;
using Text = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>;

template void LinearAlloc::Fixed_BaseInternal<FixedPointT<8>>::FreeLinearBlock(const LINEAR_BLOCK&);
template struct LinearAlloc::FixedBuffer<FixedPointT<8>>;
template Vector<FixedPointT<8>, FixedBuffer<FixedPointT<8>>>::Vector(const FixedBuffer<FixedPointT<8>>&);

template DefaultInline<GameCore::BuildingTypes, 3, 1, 0>::DefaultInline();
template DefaultInline<GameCore::PlayerTypes, 64, 51, 0>::DefaultInline();
template struct LinearAlloc::DefaultInlineStatic<GameCore::BuildingTypes, 3, Platform::StaticHeapAllocator<1, 0>>;
template struct LinearAlloc::DefaultInlineStatic<GameCore::PlayerTypes, 64, Platform::StaticHeapAllocator<51, 0>>;
// Linux XP2 RVA 0x2860980
template bool DefaultInlineStatic<GameCore::City::BuildQueueNode, 8, Platform::StaticHeapAllocator<51, 0>>::operator==(DefaultInlineStatic&);
template bool DefaultInlineStatic<FixedPointT<8>, 64, Platform::StaticHeapAllocator<1, 0>>::operator==(DefaultInlineStatic&);
// Linux XP2 RVA 0x29449b0
template bool DefaultInlineStatic<unsigned, 4, Platform::StaticHeapAllocator<1, 51>>::operator==(DefaultInlineStatic&);

// Linux XP2 RVA 0x2a02380
template Text* Vector<Text, Default<1, 0>>::erase(Text*, Text*);
template const Text* Vector<Text, Default<1, 0>>::cbegin() const;
template const Text* Vector<Text, Default<1, 0>>::cend() const;

// Linux XP2 RVA 0x2d31d40
template GameCore::Player::ComponentID* Vector<GameCore::Player::ComponentID, Default<1, 0>>::erase(GameCore::Player::ComponentID*);
// Linux XP2 RVA 0x2d31d30
template GameCore::Player::ComponentID& Vector<GameCore::Player::ComponentID, Default<1, 0>>::operator[](size_t);
// Linux XP2 RVA 0x2bfd3b0
template GameCore::Trade::PathfinderCachingJob::WorkEntry& Vector<GameCore::Trade::PathfinderCachingJob::WorkEntry, Default<1, 0>>::at(size_t);
// Linux XP2 RVA 0x203bcb0
template const int& Vector<int, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x2145260
template const short& Vector<short, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x2a52780
template const GameCore::Pathfinder::ResultNode& Vector<GameCore::Pathfinder::ResultNode, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x293ec60
template const unsigned& Vector<unsigned, DefaultInline<unsigned, 4, 1, 51>>::at(size_t) const;
// Linux XP2 RVA 0x26d4ee0
template const BehaviorTreePriority<GameCore::BuildingTypes>& Vector<BehaviorTreePriority<GameCore::BuildingTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x26d5060
template const BehaviorTreePriority<GameCore::DistrictTypes>& Vector<BehaviorTreePriority<GameCore::DistrictTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x26d7320
template const BehaviorTreePriority<GameCore::UnitTypes>& Vector<BehaviorTreePriority<GameCore::UnitTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x26deb60
template const BehaviorTreePriority<GameCore::ImprovementTypes>& Vector<BehaviorTreePriority<GameCore::ImprovementTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x2849950
template void Vector<GameCore::Message::Handle, Default<1, 0>>::reserve(size_t);
// Linux XP2 RVA 0x2832700
template const GameCore::Barbarian::Instance& Vector<GameCore::Barbarian::Instance, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x214f1c0
template const bool& Vector<bool, DefaultInline<bool, 64, 1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x1fccaa0
template GameCore::AI::BoostManager::BoostManagement* Vector<GameCore::AI::BoostManager::BoostManagement, Default<1, 0>>::erase(
    GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::BoostManagement*);

// Linux XP2 RVA 0x2d06d30
template ArrayWrapper<GameCore::Map::Region::AreaContinentPair> Vector<GameCore::Map::Region::AreaContinentPair, Default<1, 0>>::to_array();
// Linux XP2 RVA 0x2a13440
template unsigned Vector<int, Default<1, 0>>::emplace_back<int&>(int&);
// Linux XP2 RVA 0x2d7f960
template bool Vector<GameCore::Player::ComponentID, DefaultInline<GameCore::Player::ComponentID, 8, 1, 51>>::empty() const;
// Linux XP2 RVA 0x2b9cab0
template std::pair<unsigned, unsigned>* Vector<std::pair<unsigned, unsigned>, Default<1, 0>>::erase(
    std::pair<unsigned, unsigned>*, std::pair<unsigned, unsigned>*);

template struct LinearAlloc::FixedBuffer<unsigned short>;
// Linux XP2 RVA 0x243bcc0
template void LinearAlloc::Fixed_BaseInternal<unsigned short>::FreeLinearBlock(const LINEAR_BLOCK&);
// Linux XP2 RVA 0x2d9b080
template DefaultInline<unsigned, 8, 51, 0>::DefaultInline();
template struct LinearAlloc::DefaultInlineStatic<unsigned, 8, Platform::StaticHeapAllocator<51, 0>>;

// Linux XP2 RVA 0x28e8d60
template uint HashTable<unsigned, 1, 0>::size() const;

// Linux XP2 RVA 0x2a13400
template int& StaticArray<int, 19>::operator[](size_t);
// Linux XP2 RVA 0x2a133f0
template StaticArray<int, 19>& StaticArray<StaticArray<int, 19>, 64>::operator[](size_t);
// Linux XP2 RVA 0x2add530
template const unsigned& StaticArray<unsigned, 64>::operator[](size_t) const;
// Linux XP2 RVA 0x2add4b0
template void StaticArray<unsigned, 64>::fill(const unsigned&);
// Linux XP2 RVA 0x2a13b50
template const int& StaticArray<int, 19>::operator[](size_t) const;
// Linux XP2 RVA 0x2a13b40
template const StaticArray<int, 19>& StaticArray<StaticArray<int, 19>, 64>::operator[](size_t) const;
// Linux XP2 RVA 0x2ab6b30
template GameCore::Player::CasusBelliData& StaticArray<GameCore::Player::CasusBelliData, 64>::operator[](size_t);

} // namespace Types

// Linux XP2 RVA 0x2ab6b40
template GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>& Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>::operator[](unsigned long long);
// Linux XP2 RVA 0x2ab6b90
template void Types::StaticArray<int, 64ul>::fill(int const&);

// Linux XP2 RVA 0x2a0d770
template AutoVariableString& operator<<(AutoVariableString&, const eastl::fixed_vector<GameCore::PlayerTypes, 65, true>&);
// Linux XP2 RVA 0x2b54140
template<class T>
std::size_t eastl::hash<T>::operator()(const T& value) const { return static_cast<std::size_t>(value); }
template struct eastl::hash<GameCore::TeamTypes>;
// Linux XP2 RVA 0x29b5ca0
template struct eastl::hash<GameCore::GossipTypes>;

// These copy constructors are inline. Using them here emits them for other files.
 static void EmitCopies(void* memory, const GameCore::Player::ComponentID& id,
                                     const GameCore::Game::Gossip::TurnVisibility& visibility) {
    new (memory) GameCore::Player::ComponentID(id);
    new (memory) GameCore::Game::Gossip::TurnVisibility(visibility);
}

// Linux XP2 RVA 0x2cedac0
template const GameCore::Map::Area::Instance* RecycledIDContainer<GameCore::Map::Area::Instance, 8, 16>::EndIndex(int*) const;
// Linux XP2 RVA 0x2cedb90
template const GameCore::Map::Area::Instance* RecycledIDContainer<GameCore::Map::Area::Instance, 8, 16>::PrevIndex(int*) const;
// Linux XP2 RVA 0x294d2f0
template RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator RecycledIDContainer<GameCore::City::Instance, 8, 16>::cbegin() const;
