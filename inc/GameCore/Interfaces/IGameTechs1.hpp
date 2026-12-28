#pragma once

#include "Types/guid_t.hpp"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86b20
inline ::Types::GUID IGameTechs1::GetInterfaceId() {
    static const ::Types::GUID id = {0x1d72430e, 0x2160, 0x40fb, {0x93, 0xf7, 0xd7, 0x52, 0xb9, 0x6c, 0x56, 0x32}};
    return id;
}

} // namespace GameCore::Interfaces
