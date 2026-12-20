#pragma once

#include "GameCore/Messages/CityCommand.hpp"

namespace GameCore::City::Commands {

class WMDStrike final : public BaseHandler {
public:
    struct ClassParameters final : Payload {
        ClassParameters();
        ~ClassParameters() override;
        bool Read(const Simulation::CityCommandRequests::Inputs&) override;
        bool Read(const ::Data::TypedVariantMap&);
        bool Write(Serialization::OStream&) const;
        bool Read(Serialization::IStream&);
        bool Write(std::ostream&) const override;
        bool Read(std::istream&) override;
        Simulation::CityCommand::Payload Decode(const Map::IInstance*) const override;
        // XP2 declaration 0x281f340
        std::string toString() const override;

        PlotCoord source, target;
        WMDTypes eWMDType;
    private:
        bool ReadArguments(const Simulation::CityCommandRequests::Arguments&);
    };

    static void Register(Manager&);
    static std::unique_ptr<WMDStrike> Create();
    WMDStrike();
    ~WMDStrike() override;
    bool Supported() const override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool,
                  Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;
    SharedParameters::InstanceRef MakeParameters() const;
    std::shared_ptr<Payload> NewParameters() const override;
    void SetParameters(const PlotCoord&, SharedParameters::Instance*) const;
    // XP2 declaration 0x281f960
    static bool MakeRequest(const PlotCoord&, Request*);
    bool UpdatesEndTurnBlockingState() const;
    bool UpdatesBlocking(const Simulation::CityCommandManager&) const override;
    ClassParameters* EditParameters(SharedParameters::Instance*) const;
    const ClassParameters* GetParameters(const SharedParameters::Instance*) const;
};

} // namespace GameCore::City::Commands
