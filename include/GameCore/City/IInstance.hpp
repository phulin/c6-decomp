#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/VariantMap.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::City {

class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x288cdc0
    // XP2 declaration 0x288ce30
    virtual ~IInstance();
protected:
    virtual void InitializePostLoad();
private:
    ::FAutoArchiveClassContainer<GameCore::City::IInstance> m_syncArchive{*this, "City"};  // 0x8
    ::FAutoVariable<unsigned int, GameCore::City::IInstance> m_id;  // 0xa0
    ::FAutoVariable<GameCore::PlotCoord, GameCore::City::IInstance> m_kLocation;  // 0xb8
    ::FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance> m_eOwner;  // 0xd0
    ::FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance> m_eOriginalOwner;  // 0xe8
    ::FAutoVariable<::Data::VariantMap, GameCore::City::IInstance> m_kAttributes;  // 0x100
    ::FAutoVariable<::Data::TypedVariantMap, GameCore::City::IInstance> m_kProperties;  // 0x198
};

} // namespace GameCore::City
