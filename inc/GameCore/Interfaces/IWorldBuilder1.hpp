#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseConnection1; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"
#include "Types/IOPath.hpp"

namespace GameCore::Interfaces {

class IWorldBuilder1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94760
    static ::Types::GUID GetInterfaceId();
    virtual bool IsActive() const = 0;
    virtual bool IsUnserializing() const = 0;
    virtual bool IsGenerating() const = 0;
    virtual ::Database::IDatabaseConnection1 * CreateSerializationDatabase(const ::Types::IOPath *) = 0;
    virtual ::Database::IDatabaseConnection1 * OpenSerializationDatabase(const ::Types::IOPath *) = 0;
    virtual bool ReadFromSerializationDatabase() = 0;
    virtual bool WriteToSerializationDatabase() = 0;
    virtual void CloseSerializationDatabase() = 0;
};

} // namespace GameCore::Interfaces
