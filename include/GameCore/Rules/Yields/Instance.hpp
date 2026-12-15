#pragma once

#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Yields/Shared/Instance.hpp"

namespace Simulation::PlotYield { struct PlotInput; }
namespace GameCore::Map { struct Instance; }

namespace GameCore::Rules::Yields {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf5a60
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf5a70
    void Write(Serialization::OStream & stream);
    [[nodiscard]] Simulation::Components::Id GetAdjacencyYield(const GameCore::Map::Instance&, Simulation::PlotYield::PlotInput,
        Simulation::Components::Id player, Simulation::Components::Hash city, Simulation::Components::Id district, Simulation::Components::Id yield);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Yields
