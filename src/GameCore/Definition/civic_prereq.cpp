#include "GameCore/Definition/civic_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2229510
CivicPrereq::CivicPrereq() = default;

// Linux XP2 RVA 0x2279c30
// Linux XP2 RVA 0x2279c60
CivicPrereq::~CivicPrereq() = default;

// Linux XP2 RVA 0x231b310
void CivicPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
