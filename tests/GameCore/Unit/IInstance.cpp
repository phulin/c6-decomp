#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "UnitOwnerFixture.hpp"

#include <stdexcept>

void unit_iinstance_tests() {
    owner_tests::Fixture f;
    f.config.slots[0].SetAsHuman();
    f.config.slots[1].SetAsAI();

    GameCore::Unit::Instance human_unit{.owner = 0, .type = 0, .id = 1};
    GameCore::Unit::Instance ai_unit{.owner = 1, .type = 0, .id = 2};
    if (human_unit.IsAI(f.game) || !ai_unit.IsAI(f.game)) {
        throw std::runtime_error("unit IsAI did not follow player human status");
    }
}

// XP2 test 0x2c1c590 IInstance::~IInstance
// XP2 test 0x2c1c630 IInstance::~IInstance
