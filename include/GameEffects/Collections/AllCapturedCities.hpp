#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace c6::found_city { struct Record; }

namespace GameEffects::Collections {

class AllCapturedCities final : public c6::modifiers::collections::RosterCollection {
public:
    explicit AllCapturedCities(c6::modifiers::collections::Roster&);
    AllCapturedCities(const AllCapturedCities&) = delete;
    AllCapturedCities& operator=(const AllCapturedCities&) = delete;
    ~AllCapturedCities() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool IsStreamingCollection() const override;
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityConquered(c6::modifiers::Id, const c6::found_city::Record*);
};

} // namespace GameEffects::Collections
