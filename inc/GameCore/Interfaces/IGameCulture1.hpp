#pragma once

#include "Libraries.hpp"

#include "GameCore/CivicTypes.hpp"
#include "GameCore/Interfaces/CivicList.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IGameCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b40
    static ::Types::GUID GetInterfaceId();
    virtual bool HasCivic(GameCore::CivicTypes) const = 0;
    virtual uint GetNumCivics() const = 0;
    virtual int GetCivicCost(GameCore::CivicTypes) const = 0;
    virtual int GetActiveCivics(GameCore::Interfaces::CivicList *) const = 0;
    virtual int GetCivicPrerequisites(GameCore::CivicTypes, GameCore::Interfaces::CivicList *) const = 0;
};

} // namespace GameCore::Interfaces
