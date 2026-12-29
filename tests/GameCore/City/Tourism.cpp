#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include <cassert>

int main() {
    using namespace GameCore;
    City::Culture culture;
    assert(culture.GetWonderTourismModifier() == 100);
    assert(culture.GetTourismPerFeature() == 0);
    const ImprovementTypes farm{1};
    const GreatWorkObjectTypes work{2};
    culture.ChangeTourism(farm, work, true, false, 130, 9);
    culture.ChangeTourism(farm, work, true, false, 80, 9);
    culture.ChangeTourism(farm, work, false, false, 200, 9);
    culture.ChangeTourism(farm, work, true, false, 0, 9);
    assert(culture.GetWonderTourismModifier() == 110);

    culture.ChangeTourism(farm, work, true, true, 101, 9);
    culture.ChangeTourism(farm, work, true, false, 102, 10);
    culture.ChangeTourism(ImprovementTypes{3}, work, true, false, 104, 9);
    culture.ChangeTourism(farm, GreatWorkObjectTypes{4}, true, false, 108, 9);
    assert(culture.GetWonderTourismModifier() == 125);
    culture.ChangeTourism(farm, work, true, false, -1, 9);
    assert(culture.GetWonderTourismModifier() == 115);
    culture.ChangeTourism(farm, work, true, false, -130, 9);
    assert(culture.GetWonderTourismModifier() == 115);
    culture.ChangeTourism(farm, work, true, true, -1, 9);
    assert(culture.GetWonderTourismModifier() == 114);
}
