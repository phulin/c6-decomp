#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::UnitGreatPerson::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IUnitGreatPerson1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94230
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const = 0;
    virtual GameCore::GreatPersonClassTypes GetClass() const = 0;
    virtual int GetActionCharges() const = 0;
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitGreatPerson1::GetInterfaceId() {
    static const ::Types::GUID id = {0x301d4f08, 0x49ff, 0x4e1c,
            {0x9b, 0x56, 0xfd, 0xf5, 0xba, 0x88, 0x66, 0xcf}};
    return id;
}
}
