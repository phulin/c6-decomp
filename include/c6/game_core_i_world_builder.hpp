#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IWorldBuilder1
namespace GameCore::Interfaces {
class IWorldBuilder1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94740
    IWorldBuilder1();
    // XP2 declaration 0x2c94760
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool IsActive() const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsUnserializing() const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsGenerating() const = 0;  // virtual slot 4
    // No separate body
    virtual Database::IDatabaseConnection1 * CreateSerializationDatabase(const Types::IOPath *) = 0;  // virtual slot 5
    // No separate body
    virtual Database::IDatabaseConnection1 * OpenSerializationDatabase(const Types::IOPath *) = 0;  // virtual slot 6
    // No separate body
    virtual bool ReadFromSerializationDatabase() = 0;  // virtual slot 7
    // No separate body
    virtual bool WriteToSerializationDatabase() = 0;  // virtual slot 8
    // No separate body
    virtual void CloseSerializationDatabase() = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold
