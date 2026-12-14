#pragma once

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/geometry.hpp"

namespace c6::archaeology { struct World; }
namespace c6::climate { struct Manager; }
namespace c6::production_commands { struct World; }
namespace c6::terrain { struct Builder; }

namespace c6::modifiers {

struct WorldBindings {
    terrain::Builder& terrain;
    climate::Manager& climate;
    std::function<archaeology::World*(const Object&)> archaeology;
    std::function<const initialization::Player*(const Object&)> player;
    std::function<const Map::Plot*(const Object&)> plot;
    std::span<const ArgumentFunction> functions{};
    production_commands::World* production = nullptr;
    std::span<const std::string> yield_types{};

    std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

struct GameEffect : BaseEffect {
    using Game = archaeology::World;
    explicit GameEffect(WorldBindings& data) : data_(data) {}
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(Game&) = 0;
    virtual bool Remove(Game&);
private:
    WorldBindings& data_;

};

class TriggerGameMechanic final : public GameEffect {
public:
    using GameEffect::GameEffect;
    using GameEffect::Apply;
    using GameEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
    bool SupportsRemove() const override;
private:
    std::string name_;

};

struct PlayerEffect : BaseEffect {
    using Player = initialization::Player;
    explicit PlayerEffect(WorldBindings& data) : data_(data) {}
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(const Player&) = 0;
    virtual bool Remove(const Player&);
protected:
    WorldBindings& data_;

};

struct AdjustPlayerUnitDistrictPercent final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id amount_ = 0;
};

struct PlayerAdjustYieldFromDelegations final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id yield_ = -1, amount_ = 0;
};

struct PlayerAdjustYieldFromEmbassies final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id yield_ = -1, amount_ = 0;
};

struct ExploreEntireMap final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;

};

class AddSequesteredCarbon final : public PlayerEffect {
public:
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id amount_ = 0;

};

PlotCoord GetAdjacentPlotAtDistance(PlotCoord origin, Id direction, Id distance,
                                    Id width, Id height, bool wrap_x, bool wrap_y);

class MapRemoveCliffsInDirection final : public BaseEffect {
public:
    explicit MapRemoveCliffsInDirection(WorldBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    WorldBindings& data_;
    Id radius_ = 0;
    std::uint32_t directions_ = 0;

};

} // namespace c6::modifiers
