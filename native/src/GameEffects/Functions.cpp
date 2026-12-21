#include "GameEffects/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ObjectPool.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) {
    switch (static_cast<unsigned>(curState)) {
        case 0: return "[ICON_Bolt]";
        case 1: return "[ICON_Checkmark]";
        case 2: return "[ICON_CheckSuccess]";
        case 3: return "[ICON_CheckFail]";
        default: return nullptr;
    }
}

// Linux XP2 RVA 0x233d560
std::string StringOrEmpty(const char * value) {
    if (!value) return {};
    return std::string(value);
}

// Linux XP2 RVA 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    return {b, {p, r}};
}

// Linux XP2 RVA 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * city) { return city; }

// Linux XP2 RVA 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * district) { return district; }

// Linux XP2 RVA 0x244c060
void MakeHash(uint64_t &) {}

} // namespace GameEffects
