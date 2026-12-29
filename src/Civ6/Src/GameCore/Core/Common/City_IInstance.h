#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { struct IInitializationParameters; }
namespace GameCore::City { class Placement; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City {

class IInstance : public GameCore::Interfaces::ICore {
    friend class Placement;
protected:
    FAutoArchiveClassContainer<GameCore::City::IInstance> m_syncArchive;
    FAutoVariable<unsigned int, GameCore::City::IInstance> m_id;
    FAutoVariable<GameCore::PlotCoord, GameCore::City::IInstance> m_kLocation;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance> m_eOwner;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::IInstance> m_eOriginalOwner;
    FAutoVariable<::Data::VariantMap, GameCore::City::IInstance> m_kAttributes;
    FAutoVariable<::Data::TypedVariantMap, GameCore::City::IInstance> m_kProperties;
public:
    // XP2 declaration 0x288cb70
    IInstance();
    // XP2 declaration 0x288cdc0
    // XP2 declaration 0x288ce30
    virtual ~IInstance();
    // XP2 declaration 0x1fe2720
    uint GetID() const;
    // XP2 declaration 0x1fe2200
    GameCore::Player::CityID GetComponentID() const;
    // XP2 declaration 0x1fe29b0
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x285fbf0
    int GetX() const;
    // XP2 declaration 0x285fc00
    int GetY() const;
    // XP2 declaration 0x288cee0
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x1fe2290
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x206e2c0
    GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x288ce90
    bool IsHuman() const;
    // XP2 declaration 0x288ceb0
    bool IsAI() const;
    const ::Data::VariantMap & GetAttributes() const;
    // XP2 declaration 0x265afd0
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
protected:
    // XP2 declaration 0x288ce40
    virtual void Initialize(const GameCore::City::IInitializationParameters & kParams);
    // XP2 declaration 0x288cf10
    virtual void InitializePostLoad();
};

} // namespace GameCore::City

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe2200
inline GameCore::Player::CityID IInstance::GetComponentID() const {
    return Player::CityID(m_eOwner.get(), m_id.get());
}

// Linux XP2 RVA 0x1fe2290
inline GameCore::PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

inline const GameCore::PlotCoord & IInstance::GetLocation() const {
    return m_kLocation.get();
}
}
namespace GameCore::City {
inline int IInstance::GetX() const {
    return m_kLocation.get().x;
}
}
namespace GameCore::City {
inline int IInstance::GetY() const {
    return m_kLocation.get().y;
}
}
namespace GameCore::City {
inline const Data::TypedVariantMap & IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
inline GameCore::PlayerTypes GameCore::City::IInstance::GetOriginalOwner() const { return m_eOriginalOwner.get(); }
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe2720
inline uint IInstance::GetID() const {
    return m_id.get();
}

} // namespace GameCore::City
