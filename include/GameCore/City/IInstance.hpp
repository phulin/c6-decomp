#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"
#include "GameCore/Interfaces/ICore.hpp"

namespace GameCore::City {

class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x288cdc0
    // XP2 declaration 0x288ce30
    virtual ~IInstance();
protected:
    // XP2 declaration 0x288cf10
    virtual void InitializePostLoad();
private:
    ::c6::FAutoArchiveClassContainer<GameCore::City::IInstance> m_syncArchive{*this, "City"};  // 0x8
    ::c6::FAutoVariable<unsigned int, GameCore::City::IInstance> m_id;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::City::IInstance>"> m_kLocation;  // 0xb8
    ::c6::FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance> m_eOwner;  // 0xd0
    ::c6::FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance> m_eOriginalOwner;  // 0xe8
    xp2::Type<"FAutoVariable<Data::VariantMap, GameCore::City::IInstance>"> m_kAttributes;  // 0x100
    ::c6::FAutoVariable<::Data::TypedVariantMap, GameCore::City::IInstance> m_kProperties;  // 0x198
};

} // namespace GameCore::City
