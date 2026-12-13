#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerUnits1
namespace GameCore::Interfaces {
class IPlayerUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91430
    IPlayerUnits1();
    // XP2 declaration 0x2c91450
    static Types::GUID GetInterfaceId();
private:
    using UnitListConstIterator = void *;
public:
    // No separate body
    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType) const = 0;  // virtual slot 2
    // No separate body
    virtual uint GetSize() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Begin() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator End() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::Interfaces::IUnit1 * Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator) const = 0;  // virtual slot 7
};
}
#endif // XP2 scaffold
