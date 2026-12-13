#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameTechs1
namespace GameCore::Interfaces {
class IGameTechs1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c895f0
    IGameTechs1();
    // XP2 declaration 0x2c86b20
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool HasTech(GameCore::TechTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual uint GetNumTechs() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetTechCost(GameCore::TechTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual int GetActiveTechs(GameCore::Interfaces::TechList *) const = 0;  // virtual slot 5
    // No separate body
    virtual int GetTechPrerequisites(GameCore::TechTypes, GameCore::Interfaces::TechList *) const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
