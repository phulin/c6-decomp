#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitRockBand.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "au/GameCore/Interfaces/IUnitRockBand1.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitRockBand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "au/GameCore/Exports/UnitRockBand.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943d0
void UnitRockBand::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c943e0
void * UnitRockBand::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

} // namespace GameCore::Exports
