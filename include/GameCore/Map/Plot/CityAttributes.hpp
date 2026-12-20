#pragma once

#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Map/Plot/ICityAttributes.hpp"
#include "Simulation/FoundCity/Types.hpp"

#include <cstdint>
#include <optional>

namespace GameCore::Map::Plot::Reflection { class CityAttributes1; }
namespace Simulation::PlotYield { struct Plot; }
namespace Simulation::FoundCity {
using CityAttributes1 = GameCore::Map::Plot::Reflection::CityAttributes1;
}

namespace GameCore::Map::Plot {

struct CityAttributes : ICityAttributes {
    const GameCore::City::Instance* GetCity(const Simulation::TeleportOperations::World&, GameCore::Player::CityID) const override;
    const Simulation::CaptureDistrict* GetDistrict(const Simulation::TeleportOperations::World&, GameCore::Player::DistrictID) const override;
    void Initialize();
    Simulation::FoundCity::Id owner = -1, landmass = -1, continent = -1;
    bool water = false, impassable = false, city = false;
    Simulation::FoundCity::Id feature = -1, district = -1, improvement = -1, improvement_owner = -1;
    std::optional<Simulation::WorkerCityID> purchased{}, working{};
    Simulation::FoundCity::Id terrain = -1;
    std::int16_t valid_domains = 0;
    Simulation::FoundCity::Hash yield_effect = 0;
    std::uint16_t attributes = 0;
    Simulation::FoundCity::Hash district_id = UINT32_MAX; // Component ID, separate from the resolved district type.
    void Initialize(Simulation::PlotYield::Plot& live);
    void Update(const Simulation::FoundCity::CityAttributes1&, Simulation::PlotYield::Plot& live);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Simulation::FoundCity::Id GetPlayer() const;
    void SetPlayer(Simulation::FoundCity::Id player);
    void SetOwningCity(Simulation::FoundCity::Hash city);
    void SetWorkingCity(Simulation::FoundCity::Hash city);
    void SetWorkingCity(Simulation::WorkerCityID key);
    void SetDistrict(Simulation::FoundCity::Hash id);
    [[nodiscard]] GameCore::Player::ComponentID GetDistrict() const;
    [[nodiscard]] bool AreAllDomainsValid(Simulation::FoundCity::Id mask) const;
    void SetDomainTypeValid(Simulation::FoundCity::Id domain, bool enabled);
    void InitializeCityAttributes();
    [[nodiscard]] bool HasCityAttributes() const;
    void SetOwningCity(Simulation::WorkerCityID);
    [[nodiscard]] Simulation::FoundCity::Hash GetPlotYieldEffect() const;
    void SetPlotYieldEffect(Simulation::FoundCity::Hash);
    [[nodiscard]] Simulation::FoundCity::Id GetImprovementOwner() const;
    void SetDomainValid(Simulation::FoundCity::Id mask, bool enabled);
    void SetWorkingCity(Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city);

public:
    // XP2 declaration 0x2426880
    CityAttributes(const CityAttributes&);
    // XP2 declaration 0x27bbae0
    CityAttributes(CityAttributes&&) noexcept;
    // XP2 declaration 0x27bbbf0
    CityAttributes();
    CityAttributes& operator=(const CityAttributes&) = default;
    CityAttributes& operator=(CityAttributes&&) = default;
};

} // namespace GameCore::Map::Plot
