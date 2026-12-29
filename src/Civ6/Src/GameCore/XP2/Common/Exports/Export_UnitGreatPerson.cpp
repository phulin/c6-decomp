#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "au/GameCore/Interfaces/IUnitGreatPerson1.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitGreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "au/GameCore/Exports/UnitGreatPerson.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94100
void UnitGreatPerson::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c94110
void * UnitGreatPerson::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

} // namespace GameCore::Exports
