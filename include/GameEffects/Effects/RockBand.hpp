#pragma once

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437fa0 0x2603620
struct AdjustPlayerRockBandUnitAlbumSales : PlayerEffect {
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

// Linux XP2 RVA 0x2438260 0x260ace0
struct AdjustRockBandLevelDistrict : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2438280 0x260b240
struct AdjustRockBandLevelImprovement : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::ImprovementTypes m_eImprovementType;
    int m_iAmount;
};

// Linux XP2 RVA 0x24382a0 0x260b7a0
struct AdjustRockBandLevelNationalPark : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24382c0 0x260bd00
struct AdjustRockBandLevelNaturalWonder : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24382e0 0x260c260
struct AdjustRockBandTourismBombValueTargetPeace : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2438380 0x260dd40
struct AdjustTourismBombConvertCity : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bConvert;
};

// Linux XP2 RVA 0x24383a0 0x260e2a0
struct AdjustTourismBombDistrict : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
};

// Linux XP2 RVA 0x24383c0 0x260e800
struct AdjustTourismBombNationalPark : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24383e0 0x260ed60
struct AdjustTourismBombNaturalWonder : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2438400 0x260f2c0
struct AdjustTourismBombRange : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iRange;
    int m_iModifier;
};

// Linux XP2 RVA 0x2438420 0x260f820
struct AdjustTourismBombValueImprovement : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::ImprovementTypes m_eImprovementType;
    int m_iAmount;
};

// Linux XP2 RVA 0x24386a0 0x26153a0
struct AdjustUnitPostTourismBombLoyalty : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2438700 0x26163c0
struct AdjustYieldPerTourismBomb : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
    GameCore::YieldTypes m_eYieldType;
};

} // namespace GameEffects::Effects
