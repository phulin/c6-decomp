#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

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

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c94760
inline ::Types::GUID IWorldBuilder1::GetInterfaceId() {
    static const ::Types::GUID id = {0x17f82b60, 0xe7a, 0x4c16, {0xa3, 0x0a, 0xaa, 0x83, 0x86, 0x6d, 0x6b, 0xa8}};
    return id;
}

} // namespace GameCore::Interfaces
