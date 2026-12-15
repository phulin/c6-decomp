#pragma once

#include "Localization/String.hpp"
#include "XP2/Types.hpp"

#include <utility>
#include <vector>

namespace GameCore::AI {

class IDiplomatic {
public:
    IDiplomatic();
    // XP2 declaration 0x206faa0
    virtual ~IDiplomatic();
    virtual const char * GetDiplomaticState(GameCore::PlayerTypes) const = 0;
    virtual int GetDiplomaticStateIndex(GameCore::PlayerTypes) const = 0;
    virtual int GetKnownDiplomaticScore(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const = 0;
    virtual void AdjustDiplomaticScore(GameCore::FixedPoint, GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) = 0;
    virtual void AdjustBaseDiplomacy(GameCore::PlayerTypes, int) = 0;
    virtual bool WantsToBefriend(GameCore::PlayerTypes) const = 0;
    virtual std::vector<std::pair<::FixedPointT<8>, Localization::String>> GetDiplomaticModifiers(GameCore::PlayerTypes) const = 0;
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWatch() const = 0;
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWorry() const = 0;
    virtual int GetDiplomaticScore(GameCore::PlayerTypes) const = 0;
};

} // namespace GameCore::AI
