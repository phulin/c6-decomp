#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include <cassert>

namespace GameCore {
extern GreatWorkSlotTypes GREATWORKSLOT_ART;
extern GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
extern GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
}

using namespace GameCore;

int main() {
    assert(GREATWORKSLOT_ART == GreatWorkSlotTypes{0});
    assert(GREATWORKSLOT_PRODUCT == GreatWorkSlotTypes{0});
    assert(GREATWORKOBJECT_SCULPTURE == GreatWorkObjectTypes{0});
    assert(GREATWORKOBJECT_PRODUCT == GreatWorkObjectTypes{0});

    Game::CivicNode civic(CivicTypes{7}, false, FixedPoint(12));
    civic.AddPrereq(CivicTypes{4});
    civic.AddPrereq(CivicTypes{9});
    civic.AddPrereq(CivicTypes{4});
    assert(civic.GetType() == CivicTypes{7} && !civic.IsActive());
    assert(civic.GetPrereqs().size() == 2);
    assert(civic.GetPrereqs()[0] == CivicTypes{4} && civic.GetPrereqs()[1] == CivicTypes{9});

    Game::TechNode tech(TechTypes{7}, false, FixedPoint(12));
    tech.AddPrereq(TechTypes{4});
    tech.AddPrereq(TechTypes{9});
    tech.AddPrereq(TechTypes{4});
    assert(tech.GetType() == TechTypes{7} && !tech.IsActive());
    assert(tech.GetPrereqs().size() == 2);
    assert(tech.GetPrereqs()[0] == TechTypes{4} && tech.GetPrereqs()[1] == TechTypes{9});

    const Player::ComponentID stats(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_STATS);
    assert(stats.GetBits() == 0xaffffu);
}
