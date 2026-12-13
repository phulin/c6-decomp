#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::IDiplomatic
namespace GameCore::AI {
class IDiplomatic {
public:
    // XP2 declaration 0x206c530
    IDiplomatic();
    // XP2 declaration 0x206fa90
    // XP2 declaration 0x206faa0
    virtual ~IDiplomatic();  // virtual slot 0
    // No separate body
    virtual const char * GetDiplomaticState(GameCore::PlayerTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual int GetDiplomaticStateIndex(GameCore::PlayerTypes) const = 0;  // virtual slot 3
    // No separate body
    virtual int GetKnownDiplomaticScore(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual void AdjustDiplomaticScore(GameCore::FixedPoint, GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) = 0;  // virtual slot 5
    // No separate body
    virtual void AdjustBaseDiplomacy(GameCore::PlayerTypes, int) = 0;  // virtual slot 6
    // No separate body
    virtual bool WantsToBefriend(GameCore::PlayerTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWatch() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWorry() const = 0;  // virtual slot 10
    // No separate body
    virtual int GetDiplomaticScore(GameCore::PlayerTypes) const = 0;  // virtual slot 11
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::IReligious
namespace GameCore::AI {
class IReligious {
public:
    // XP2 declaration 0x21796f0
    IReligious();
    // XP2 declaration 0x217a5f0
    // XP2 declaration 0x217a600
    virtual ~IReligious();  // virtual slot 0
};
}
#endif // XP2 scaffold
