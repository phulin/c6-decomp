#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/UnitGreatPerson.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/UnitGreatPerson.cpp.h"

namespace GameCore::Exports {









} // namespace GameCore::Exports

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

namespace GameCore::Exports {

}
