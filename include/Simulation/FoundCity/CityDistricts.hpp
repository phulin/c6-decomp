#pragma once

#include "Simulation/FoundCity/Types.hpp"

#include <vector>

namespace GameCore::City { struct Districts; struct Instance; struct Placement; }
namespace GameCore::Player { struct Districts; struct Instance; }
namespace Simulation { struct DistrictWork; }
namespace Simulation::PlotYield { struct DistrictState; }

namespace Simulation::FoundCity {

struct CityDistricts {
    CityDistricts(GameCore::City::Districts* const&, const std::vector<const PlotYield::DistrictState*>&);
    CityDistricts& operator=(CityDistricts&&);
    ~CityDistricts();
    void DestroyAll();
    GameCore::City::Districts* const& production;
    const std::vector<const PlotYield::DistrictState*>& states;
    GameCore::City::Instance* parent = nullptr;
    GameCore::City::Placement* world = nullptr;
    std::vector<Hash> ids{};
    Id extra_districts = 0;
    [[nodiscard]] Id GetExtraDistricts() const;
    void SetExtraDistricts(Id);

    void InitializeLists() const;
    void Initialize(GameCore::City::Instance&, GameCore::City::Placement&);
    [[nodiscard]] const GameCore::City::Instance& GetCity() const;
    [[nodiscard]] GameCore::City::Instance& EditCity();
    [[nodiscard]] const GameCore::Player::Instance* GetPlayer() const;
    [[nodiscard]] GameCore::Player::Instance* EditPlayer();
    [[nodiscard]] const GameCore::Player::Districts& GetOwnerDistricts() const;
    [[nodiscard]] GameCore::Player::Districts& EditOwnerDistricts();
    [[nodiscard]] const std::vector<Hash>& GetList() const;
    [[nodiscard]] std::vector<Hash>::const_iterator Begin() const;
    [[nodiscard]] std::vector<Hash>::const_iterator End() const;
    [[nodiscard]] std::vector<Hash>::const_iterator begin() const;
    [[nodiscard]] std::vector<Hash>::const_iterator end() const;
    [[nodiscard]] const DistrictWork* Find(Hash id) const;
    [[nodiscard]] const DistrictWork* GetDistrictByID(Hash id) const;
    [[nodiscard]] DistrictWork* EditDistrictByID(Hash id);
    [[nodiscard]] const DistrictWork* GetDistrictByIndex(Hash index) const;
    [[nodiscard]] DistrictWork* EditDistrictByIndex(Hash index);
    [[nodiscard]] DistrictWork* EditDistrict(Id type);
    void RemoveDistrict(Id type);
    void RemoveDistrict(DistrictWork*);
};

} // namespace Simulation::FoundCity
