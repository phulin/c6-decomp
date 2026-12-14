#pragma once

#include "c6/city_command_requests/city_command_requests.hpp"

namespace GameCore::City::Commands {

class Purchase : public BaseHandler {
public:
    static std::unique_ptr<Purchase> Create();
    Purchase();
    ~Purchase() override;
    bool CanStart(const c6::CityCommandManager&, const c6::CityCommand&, bool, c6::CityCommandResults*) const override;
    bool Start(const c6::CityCommandManager&, const c6::CityCommand&) const override;

    using ClassParameters = c6::city_command_requests::PurchaseBase;
    static void Register(Manager&);
    std::shared_ptr<Payload> NewParameters() const override;
    bool Supported() const override { return true; }
    bool UpdatesBlocking(const c6::CityCommandManager&) const override;
    ClassParameters* EditParameters(Payload*) const;
    const ClassParameters* GetParameters(const Payload*) const;
    static bool MakeRequest(const Manager&, Id building, c6::city_command_requests::Request&);
    static bool MakeRequest(const Manager&, Id unit, Id formation, c6::city_command_requests::Request&);
protected:
    static Payload* Prepare(const Manager&, c6::city_command_requests::Request&);
};

} // namespace GameCore::City::Commands
