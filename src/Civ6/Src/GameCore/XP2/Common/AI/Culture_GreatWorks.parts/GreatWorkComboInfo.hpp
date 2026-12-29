#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

struct GreatWorkComboInfo {
    int Index;
    ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > GreatWorkListIndices;
    ::Types::Vector<GameCore::GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0> > ObjectTypes;
    ::Types::Vector<GameCore::GreatPersonIndividualTypes, ::Types::LinearAlloc::Default<1, 0> > Creators;
    ::Types::Vector<GameCore::EraTypes, ::Types::LinearAlloc::Default<1, 0> > Eras;
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > Civilizations;
    int Building;
    int OriginalSlot;
    bool ThemedByCreator;
    bool ThemedByEra;
    uint DuplicateCreators;
    uint DuplicateEras;
    GameCore::FixedPoint BaseYieldScore;
    GameCore::FixedPoint BaseTourismScore;
    GameCore::FixedPoint WorkingScore;
    GameCore::FixedPoint AssignedScore;
    int GoalBuilding;
    // XP2 declaration 0x20542d0
    GreatWorkComboInfo();
    // XP2 declaration 0x20543e0
    GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, uint slot, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2054730
    bool CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const;
    // XP2 declaration 0x20548a0
    GameCore::AI::GreatWorkComboInfo operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const;
};

} // namespace GameCore::AI
