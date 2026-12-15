#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

#include "GameCore/Player/Resources.hpp"

namespace Simulation::FoundCity {
// A standalone record can be constructed before the map and definitions exist.
void BindResourcePlots(GameCore::City::Instance&, std::span<const GameCore::Map::Plot::CityAttributes>);
}

namespace Simulation::ResourceModifiers {

using Id = std::int32_t;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435c30 0x257ddb0
struct AdjustCityResourceHarvestBonus : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24375b0 0x25e94c0
struct AdjustCityExtraAccumulate : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24375d0 0x25e9a20
struct AdjustCityExtraAccumulateForStrategicDiversity : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24375f0 0x25e9f80
struct AdjustCityExtraAccumulateSpecificResource : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
};

// Linux XP2 RVA 0x2437610 0x25ea4e0
struct AdjustCityExtraAmenityForLuxuryDiversity : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24378d0
struct AdjustExtraAccumaltionTerrainModifier : CityEffect {
    AdjustExtraAccumaltionTerrainModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
    GameCore::TerrainTypes m_TerrainType;
};

// Linux XP2 RVA 0x2437f20 0x2602070
struct AdjustPlayerPreventHarvestResource : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bEnable;
};

// Linux XP2 RVA 0x2437f60 0x2602b60
struct AdjustPlayerResourceAccumulationModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_eResourceType;
    int m_iDelta;
};

// Linux XP2 RVA 0x2437f80 0x26030c0
struct AdjustPlayerResourceStockpileCap : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_eResource;
    int m_iAmount;
};

// Linux XP2 RVA 0x2437e40 0x25ffad0
struct AdjustPlayerFreeResourceImportExtraction : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
};

// Linux XP2 RVA 0x24320a0
struct AdjustPlayerFreeResourceImport : PlayerEffect {
    AdjustPlayerFreeResourceImport();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
};

// Linux XP2 RVA 0x2437cc0
struct AdjustPlayerBanResource : PlayerEffect {
    AdjustPlayerBanResource();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_Resource;
};

// Linux XP2 RVA 0x2437ec0
struct AdjustPlayerNoCapResource : PlayerEffect {
    AdjustPlayerNoCapResource();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_Resource;
};

// Linux XP2 RVA 0x24320c0 0x2495c60
struct AdjustPlayerFullAccessOneStrategic : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_Access;
};

// Linux XP2 RVA 0x2432270 0x2499dc0
struct AdjustPlayerOwnedBonusResourceAmenities : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2432290 0x249a320
struct AdjustPlayerOwnedLuxuryAmenities : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24344f0
struct GrantFreeResourceFromUnitPlot : UnitEffect {
    GrantFreeResourceFromUnitPlot();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434510
struct GrantFreeResourceInCity : CityEffect {
    GrantFreeResourceInCity();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
};

// Linux XP2 RVA 0x2434530
struct GrantFreeResourceVisibility : PlayerEffect {
    GrantFreeResourceVisibility();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::ResourceTypes m_ResourceType;
};

// Linux XP2 RVA 0x2438ba0 0x261f520
struct GrantPlayerFreeResourceExtracted : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
};

// Linux XP2 RVA 0x2438b60 0x261ea60
struct GrantFreeResourceExtracted : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
};

} // namespace GameEffects::Effects
