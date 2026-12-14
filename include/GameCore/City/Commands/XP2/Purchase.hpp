#pragma once

#include "GameCore/City/Commands/XP1/Purchase.hpp"

namespace GameCore::City::Commands::XP2 {

class Purchase : public GameCore::City::Commands::XP1::Purchase {
public:
    static std::unique_ptr<Purchase> Create();
    Purchase();
    ~Purchase() override;
    bool CanStart(const c6::CityCommandManager&, const c6::CityCommand&, bool, c6::CityCommandResults*) const override;
    bool Start(const c6::CityCommandManager&, const c6::CityCommand&) const override;
};

} // namespace GameCore::City::Commands::XP2
