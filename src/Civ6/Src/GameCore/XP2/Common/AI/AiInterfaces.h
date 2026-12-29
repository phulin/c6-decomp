#pragma once

#include <memory>
#include <utility>
#include <vector>

namespace Localization { class String; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::AI {

class IDiplomatic {
public:
    // XP2 declaration 0x206fa90
    // XP2 declaration 0x206faa0
    virtual ~IDiplomatic() = default;
    virtual const char * GetDiplomaticState(GameCore::PlayerTypes) const = 0;
    virtual int GetDiplomaticStateIndex(GameCore::PlayerTypes) const = 0;
    virtual int GetKnownDiplomaticScore(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const = 0;
    virtual void AdjustDiplomaticScore(GameCore::FixedPoint, GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) = 0;
    virtual void AdjustBaseDiplomacy(GameCore::PlayerTypes, int) = 0;
    virtual bool WantsToBefriend(GameCore::PlayerTypes) const = 0;
    virtual std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes) const = 0;
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWatch() const = 0;
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWorry() const = 0;
    virtual int GetDiplomaticScore(GameCore::PlayerTypes) const = 0;
};

} // namespace GameCore::AI

namespace GameCore::AI {

class IReligious {
public:
    // XP2 declaration 0x217a5f0
    // XP2 declaration 0x217a600
    virtual ~IReligious() = default;
};

} // namespace GameCore::AI
