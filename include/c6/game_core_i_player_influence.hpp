#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerInfluence1
namespace GameCore::Interfaces {
class IPlayerInfluence1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8fec0
    IPlayerInfluence1();
    // XP2 declaration 0x2c8fee0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanGiveInfluence() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::FixedPoint GetPointsEarned() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::FixedPoint GetPointsPerTurn() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetPointsThreshold() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetTokensPerThreshold() const = 0;  // virtual slot 6
    // No separate body
    virtual int GetTokensToGive() const = 0;  // virtual slot 7
    // No separate body
    virtual bool CanReceiveInfluence() const = 0;  // virtual slot 8
    // No separate body
    virtual GameCore::PlayerTypes GetSuzerain() const = 0;  // virtual slot 9
    // No separate body
    virtual int GetTokensReceived(GameCore::PlayerTypes) const = 0;  // virtual slot 10
    // No separate body
    virtual int GetMostTokensReceived() const = 0;  // virtual slot 11
    // No separate body
    virtual void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 *) = 0;  // virtual slot 12
};
}
#endif // XP2 scaffold
