#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerTechs::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerTechs1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90b70
    static ::Types::GUID GetInterfaceId();
    virtual int GetTurnsLeft(GameCore::TechTypes) const = 0;
    virtual int CanResearch(GameCore::TechTypes) const = 0;
    virtual int GetResearchCost(GameCore::TechTypes) const = 0;
    virtual uint GetResearchQueueSize() const = 0;
    virtual void GetResearchQueue(GameCore::TechTypes *, uint) const = 0;
    virtual bool HasTech(GameCore::TechTypes) const = 0;
    virtual uint GetBoostListSize() const = 0;
    virtual void GetBoostList(bool *, uint) const = 0;
    virtual void GetCanTriggerBoostList(bool *, uint) const = 0;
    virtual uint GetResearchedListSize() const = 0;
    virtual void GetResearchedList(bool *, uint) const = 0;
    virtual uint GetResearchProgressListSize() const = 0;
    virtual void GetResearchProgressList(GameCore::FixedPoint *, uint) const = 0;
    virtual void FillCache(GameCore::PlayerTechs::Reflection::Variants1 *) const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerTechs1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfb402030, 0x68c7, 0x4c09,
            {0x80, 0xe4, 0xfa, 0xb3, 0x56, 0xac, 0x4c, 0x9d}};
    return id;
}
}
