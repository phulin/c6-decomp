#pragma once

#include "GameCore/Messages/CityCommand.hpp"

namespace GameCore::City::Commands {

class NameCity final : public BaseHandler {
public:
    class ClassParameters final : public Simulation::CityCommandRequests::Parameters {
    public:
        ClassParameters();
        ~ClassParameters() override;
        bool Write(std::ostream&) const override;
        bool Read(std::istream&) override;
        bool Read(const ::Data::TypedVariantMap&);
        bool Read(const Simulation::CityCommandRequests::Inputs&) override;
        // XP2 declaration 0x281c440
        std::string toString() const override;
        Simulation::CityCommand::Payload Decode(const GameCore::Map::IInstance*) const override;

    private:
        String::BasicU8 sName;
    };

    static void Register(Manager&);
    static std::unique_ptr<NameCity> Create();
    NameCity();
    ~NameCity() override;
    bool Supported() const override;
    bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool,
                  Simulation::CityCommandResults*) const override;
    bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const override;
    bool UpdatesBlocking(const Simulation::CityCommandManager&) const override;
    bool UpdatesEndTurnBlockingState() const;
    std::shared_ptr<Payload> NewParameters() const override;
    GameCore::SharedParameters::InstanceRef MakeParameters() const;
    ClassParameters* EditParameters(GameCore::SharedParameters::Instance*) const;
    const ClassParameters* GetParameters(const GameCore::SharedParameters::Instance*) const;
};

} // namespace GameCore::City::Commands
