#pragma once

#include "Simulation/CityTransfer/Types.hpp"

#include <optional>

namespace Simulation::CityCommandRequests { struct Parameters; struct Destroy; }
namespace Simulation { struct CityCommandContext; }
namespace GameCore::City { struct Instance; }
namespace Simulation { struct ActivationCity; }
namespace Simulation::CityTransfer { struct World; }

namespace Simulation::CityTransfer {

// The registered XP1 Destroy handler supplies all five decisions in XP2.
struct Destroy {
    static const CityCommandRequests::Destroy* GetParameters(const CityCommandRequests::Parameters*);
    static CityCommandRequests::Destroy* EditParameters(CityCommandRequests::Parameters*);
    World& world;
    std::optional<Int> handler = 0; // Resolved type index of command 0x7b72d9ea.
    struct Request {
        Int type = -1;
        std::optional<Int> directive{};
    };
    [[nodiscard]] static bool BaseCanStart(const ActivationCity*, const Request&);
    void BaseStart(GameCore::City::Instance&, const Request&, const CityCommandContext* = nullptr) const;
    static void SetParameters(Int directive, Request&);
    bool MakeRequest(Int directive, Request&) const;
    [[nodiscard]] bool CanStart(const ActivationCity*, const Request&) const;
    [[nodiscard]] static bool UpdatesEndTurnBlockingState();
    void Start(GameCore::City::Instance&, const Request&, const CityCommandContext* = nullptr) const;
};

} // namespace Simulation::CityTransfer
