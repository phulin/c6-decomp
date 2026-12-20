#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include <type_traits>
#include "GameCore/Unit/Instance.hpp"
#include "UnitOwnerFixture.hpp"

#include <stdexcept>

void unit_iinstance_tests() {
    static_assert(std::is_abstract_v<GameCore::Unit::IInstance>);
    static_assert(std::is_abstract_v<GameCore::Unit::CInstance>);
    struct Concrete final : GameCore::Unit::CInstance {
        int& destroyed;
        explicit Concrete(int& count) : destroyed(count) {}
        ~Concrete() override { ++destroyed; }
        bool IsKindOf(unsigned int type) const override { return type == 0; }
        bool IsFinalKindOf(unsigned int type) const override { return type == 0; }
    };
    int destroyed = 0;
    std::unique_ptr<GameCore::Unit::IInstance> base = std::make_unique<Concrete>(destroyed);
    base.reset();
    if (destroyed != 1) throw std::runtime_error("unit base deletion must reach the concrete destructor");

    owner_tests::Fixture f;
    f.config.slots[0].SetAsHuman();
    f.config.slots[1].SetAsAI();

    GameCore::Unit::Instance human_unit{.owner = 0, .type = 0, .id = 1};
    GameCore::Unit::Instance ai_unit{.owner = 1, .type = 0, .id = 2};
    if (human_unit.IsAI(f.game) || !ai_unit.IsAI(f.game)) {
        throw std::runtime_error("unit IsAI did not follow player human status");
    }
}
