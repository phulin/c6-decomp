#pragma once
#include "GameCore/Pathfinder/TwoLayer.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::Pathfinder {
inline bool TwoLayer::GeneratePathTo(const GameCore::Formation::Instance* pkFormation,
                              int iXdest, int iYdest, int iInfo, bool bReuse) {
    const int iXstart = pkFormation->GetLocation().x;
    const int iYstart = pkFormation->GetLocation().y;
    return GeneratePath(pkFormation, iXstart, iYstart, iXdest, iYdest, iInfo, bReuse);
}
}
