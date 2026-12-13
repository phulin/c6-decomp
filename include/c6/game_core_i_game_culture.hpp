#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameCulture1
namespace GameCore::Interfaces {
class IGameCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88170
    IGameCulture1();
    // XP2 declaration 0x2c86b40
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool HasCivic(GameCore::CivicTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual uint GetNumCivics() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetCivicCost(GameCore::CivicTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual int GetActiveCivics(GameCore::Interfaces::CivicList *) const = 0;  // virtual slot 5
    // No separate body
    virtual int GetCivicPrerequisites(GameCore::CivicTypes, GameCore::Interfaces::CivicList *) const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
