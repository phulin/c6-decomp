#pragma once

#include <memory>

namespace GameCore {
namespace Context { struct Instance; }
namespace Exports { struct Context; }
namespace Map { struct IInstance; namespace Improvement { struct Builder; } }
}

namespace Simulation {

struct BarbarianUnitEnd;

// The camp scenario supplies the world normally installed during game startup.
// The player owns the turn schedule. Homeland chooses and issues all orders.
class HotseatScouts {
    struct World;
    std::unique_ptr<World> world;
public:
    HotseatScouts(GameCore::Context::Instance&, GameCore::Exports::Context&,
                  GameCore::Map::IInstance&, GameCore::Map::Improvement::Builder&, BarbarianUnitEnd&);
    ~HotseatScouts();
    void initialize();
};

}
