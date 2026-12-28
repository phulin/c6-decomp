#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/UnitRockBand.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/UnitRockBand.cpp.h"

namespace GameCore::Exports {









} // namespace GameCore::Exports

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

namespace GameCore::Exports {

}
