#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/TechList.hpp"
#include "GameCore/TechTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IGameTechs1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b20
    static ::Types::GUID GetInterfaceId();
    virtual bool HasTech(GameCore::TechTypes) const = 0;
    virtual uint GetNumTechs() const = 0;
    virtual int GetTechCost(GameCore::TechTypes) const = 0;
    virtual int GetActiveTechs(GameCore::Interfaces::TechList *) const = 0;
    virtual int GetTechPrerequisites(GameCore::TechTypes, GameCore::Interfaces::TechList *) const = 0;
};

} // namespace GameCore::Interfaces
