#pragma once

#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Player/CityID.hpp"

namespace Simulation::Modifiers::Events {

// XP2 uses s_ObjectPool and global game managers. Bind their simulator
// equivalents only for the duration of construction, including nested calls.
class ObjectScope {
public:
    explicit ObjectScope(Objects&);
    ObjectScope(Objects&, GameCore::Trade::Manager&);
    ObjectScope(Objects&, GameCore::Player::Governors&);
    ObjectScope(Objects&, const Congress::EmergencyStore&, GameCore::City::CManager&);
    ObjectScope(const ObjectScope&) = delete;
    ObjectScope& operator=(const ObjectScope&) = delete;
    ~ObjectScope();
    static ObjectScope& Current();

    template<class T, class... Args>
    Object Make(const Args&...) const;

    template<class... Args>
    auto Arguments(const Args&... args) const {
        return std::tie(objects, args...);
    }

    template<class Instance, class Subtype>
    auto Arguments(const Instance* const& value, const Subtype& subtype, const int& hash) const {
        return std::tuple<Objects&, const Instance*, int, Hash>{objects, value, int(subtype), Hash(hash)};
    }

    std::tuple<Objects&, int, int> Arguments(GameEffects::GameSubType, int) const;
    std::tuple<Objects&, int> Arguments(GameCore::TeamTypes) const;
    std::tuple<Objects&, BeliefReference> Arguments(const GameEffects::BeliefReference&) const;
    std::tuple<Objects&, Collections::AllianceReference> Arguments(const GameEffects::AllianceReference&) const;
    std::tuple<Objects&, const Congress::EmergencyStore&, GameCore::City::CManager&, Congress::EmergencyStore::Key>
        Arguments(const GameEffects::EmergencyReference&) const;
    std::tuple<GameCore::Player::Governors&, const GameCore::Governor::Instance*, int, int>
        Arguments(const GameCore::Governor::Instance*, GameEffects::GovernorSubType, int) const;
    std::tuple<Objects&, GameCore::Trade::Manager&, const GameCore::Trade::Route&>
        Arguments(const GameCore::Trade::Route*) const;
    std::tuple<Objects&, GameCore::Trade::Manager&, WorkerCityID, WorkerCityID>
        Arguments(const GameCore::Player::CityID&, const GameCore::Player::CityID&) const;

    Objects& objects;
private:
    static thread_local ObjectScope* current;
    ObjectScope* previous;
    GameCore::Trade::Manager* routes{};
    GameCore::Player::Governors* governors{};
    const Congress::EmergencyStore* emergencies{};
    GameCore::City::CManager* cities{};
};

} // namespace Simulation::Modifiers::Events

// Linux XP2 RVA 0x242d880 0x242d940 0x242da00 0x242dab0 0x242db70 0x242dc30 0x242dcf0 0x242de20 0x242ded0 0x242e070 0x242e120 0x242e1d0 0x242e280 0x242e330 0x242e3e0 0x242e4a0 0x242e560 0x242e610
template<class T, class... Args>
GameEffects::ModifierObjectReference DefaultMakeObject(const Args&... args) {
    auto& scope = Simulation::Modifiers::Events::ObjectScope::Current();
    GameEffects::Memory::Allocator<T> allocator;
    return scope.objects.pool.Share(std::apply([&](auto&&... values) {
        return std::allocate_shared<T>(allocator, std::forward<decltype(values)>(values)...);
    }, scope.Arguments(args...)));
}

namespace Simulation::Modifiers::Events {

template<class T, class... Args>
Object ObjectScope::Make(const Args&... args) const {
    return std::static_pointer_cast<GameEffects::Objects::ModifierObject>(DefaultMakeObject<T>(args...));
}

} // namespace Simulation::Modifiers::Events
