#pragma once

#include "Libraries.hpp"

namespace Localization { class String; }

#include "FixedPointT.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"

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
