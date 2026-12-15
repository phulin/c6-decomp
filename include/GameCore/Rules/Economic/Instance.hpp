#pragma once

#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"

namespace GameCore::Game { struct Eras; }

namespace GameCore::Rules::Economic {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    [[nodiscard]] Simulation::Components::Id GetGoldPerPlayerForEmergency(const GameCore::Game::Eras&, Simulation::Components::Id gold_per_member_per_era) const;

    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be2e30
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be2e40
    void Write(Serialization::OStream & stream);
    [[nodiscard]] int GetHappinessInEra(GameCore::ResourceTypes resource, GameCore::EraTypes era);
    bool IsPopulationDistrict(GameCore::DistrictTypes eDistrict);
    int AdjustForGameSpeedInverted(int iStandardSpeedValue);
    int GetFavorForEmergency();
    int GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer);
    int GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Economic
