#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Types/StaticArrayIterators.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Pair.parts/pair.inl"
#include "au/Types/ArrayInstances.cpp.h"

namespace Types {

using Discussions = GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>;

// Linux XP2 RVA 0x2ab4490
template bool* StaticArray<bool, 64>::end();
// Linux XP2 RVA 0x2ab4480
template bool* StaticArray<bool, 64>::begin();
// Linux XP2 RVA 0x2adf380
template const FixedPointT<8>* StaticArray<FixedPointT<8>, 64>::end() const;
// Linux XP2 RVA 0x2adf370
template const FixedPointT<8>* StaticArray<FixedPointT<8>, 64>::begin() const;
// Linux XP2 RVA 0x2acc480
template const GameCore::Player::CasusBelliData* StaticArray<GameCore::Player::CasusBelliData, 64>::end() const;
// Linux XP2 RVA 0x2acc470
template const GameCore::Player::CasusBelliData* StaticArray<GameCore::Player::CasusBelliData, 64>::begin() const;
// Linux XP2 RVA 0x2ad6350
template const Discussions* StaticArray<Discussions, 64>::end() const;
// Linux XP2 RVA 0x2ad6340
template const Discussions* StaticArray<Discussions, 64>::begin() const;
// Linux XP2 RVA 0x2ac0fc0
template const bool* StaticArray<bool, 64>::end() const;
// Linux XP2 RVA 0x2ac0fb0
template const bool* StaticArray<bool, 64>::begin() const;
// Linux XP2 RVA 0x2adf4a0
template const unsigned* StaticArray<unsigned, 64>::end() const;
// Linux XP2 RVA 0x2adf490
template const unsigned* StaticArray<unsigned, 64>::begin() const;
// Linux XP2 RVA 0x2af5730
template GameCore::UnitPromotionTypes& Vector<GameCore::UnitPromotionTypes, LinearAlloc::Default<1, 0>>::back();
// Linux XP2 RVA 0x2af5700
template unsigned Vector<GameCore::UnitPromotionTypes, LinearAlloc::Default<1, 0>>::push_back();
// Linux XP2 RVA 0x2131870
template pair<String::Basic, String::Basic>::pair(pair&&);
// Linux XP2 RVA 0x21317c0
template pair<String::Basic, String::Basic>::pair();

} // namespace Types

// Linux XP2 RVA 0x2ae4aa0
template const GameCore::District::Instance* RecycledIDContainer<GameCore::District::Instance, 8, 16>::BeginIndex(int*) const;
// Linux XP2 RVA 0x2ae4ab0
template const GameCore::District::Instance* RecycledIDContainer<GameCore::District::Instance, 8, 16>::NextIndex(int*) const;
// Linux XP2 RVA 0x2b058b0
template const GameCore::Formation::Instance* RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::BeginIndex(int*) const;
// Linux XP2 RVA 0x2b058c0
template const GameCore::Formation::Instance* RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::NextIndex(int*) const;
// Linux XP2 RVA 0x2b058a0
template uint RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::Size() const;
// Linux XP2 RVA 0x2428080
template const RecycledIDContainer<GameCore::Governor::Instance, 8, 16>::const_iterator RecycledIDContainer<GameCore::Governor::Instance, 8, 16>::const_iterator::operator++(int);
