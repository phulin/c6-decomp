#include "EASTL/fixed_vector.h"
#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/TeamTypes.hpp"
#include "GameCore/Trade/PathfinderCachingJob.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Platform/StaticHeapAllocator.inl"
#include "String/BasicT.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/FixedBuffer.inl"
#include "Types/StaticArray.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorEraseRange.inl"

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

// Linux XP2 RVA 0x2ab6b30
template GameCore::Player::CasusBelliData& StaticArray<GameCore::Player::CasusBelliData, 64>::operator[](size_t);

} // namespace Types

// Linux XP2 RVA 0x2ab6b40
template GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>& Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>::operator[](unsigned long);
// Linux XP2 RVA 0x2ab6b90
template void Types::StaticArray<int, 64ul>::fill(int const&);

// Linux XP2 RVA 0x2a0d770
template AutoVariableString& operator<<(AutoVariableString&, const eastl::fixed_vector<GameCore::PlayerTypes, 65, true>&);
// Linux XP2 RVA 0x2b54140
template struct eastl::hash<GameCore::TeamTypes>;

// These copy constructors are inline. Using them here emits them for other files.
[[gnu::used]] static void EmitCopies(void* memory, const GameCore::Player::ComponentID& id,
                                     const GameCore::Game::Gossip::TurnVisibility& visibility) {
    new (memory) GameCore::Player::ComponentID(id);
    new (memory) GameCore::Game::Gossip::TurnVisibility(visibility);
}
