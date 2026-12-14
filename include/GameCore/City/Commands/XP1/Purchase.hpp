#pragma once

#include "GameCore/City/Commands/Purchase.hpp"

namespace GameCore::City::Commands::XP1 {

class Purchase : public GameCore::City::Commands::Purchase {
public:
    static std::unique_ptr<Purchase> Create();
    Purchase();
    ~Purchase() override;
    bool CanStart(const c6::CityCommandManager&, const c6::CityCommand&, bool, c6::CityCommandResults*) const override;
    bool Start(const c6::CityCommandManager&, const c6::CityCommand&) const override;

    using ClassParameters = c6::city_command_requests::Purchase;
    static void Register(Manager&);
    std::shared_ptr<Payload> NewParameters() const override;
    static bool MakeRequest(const Manager&, Id district, c6::city_command_requests::Request&);
    static bool MakeRequest(const Manager&, Id district, const c6::PlotCoord&, c6::city_command_requests::Request&);
};

} // namespace GameCore::City::Commands::XP1
