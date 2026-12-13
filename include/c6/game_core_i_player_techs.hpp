#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerTechs1
namespace GameCore::Interfaces {
class IPlayerTechs1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90b50
    IPlayerTechs1();
    // XP2 declaration 0x2c90b70
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetTurnsLeft(GameCore::TechTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual int CanResearch(GameCore::TechTypes) const = 0;  // virtual slot 3
    // No separate body
    virtual int GetResearchCost(GameCore::TechTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual uint GetResearchQueueSize() const = 0;  // virtual slot 5
    // No separate body
    virtual void GetResearchQueue(GameCore::TechTypes *, uint) const = 0;  // virtual slot 6
    // No separate body
    virtual bool HasTech(GameCore::TechTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual uint GetBoostListSize() const = 0;  // virtual slot 8
    // No separate body
    virtual void GetBoostList(bool *, uint) const = 0;  // virtual slot 9
    // No separate body
    virtual void GetCanTriggerBoostList(bool *, uint) const = 0;  // virtual slot 10
    // No separate body
    virtual uint GetResearchedListSize() const = 0;  // virtual slot 11
    // No separate body
    virtual void GetResearchedList(bool *, uint) const = 0;  // virtual slot 12
    // No separate body
    virtual uint GetResearchProgressListSize() const = 0;  // virtual slot 13
    // No separate body
    virtual void GetResearchProgressList(GameCore::FixedPoint *, uint) const = 0;  // virtual slot 14
    // No separate body
    virtual void FillCache(GameCore::PlayerTechs::Reflection::Variants1 *) const = 0;  // virtual slot 15
};
}
#endif // XP2 scaffold
