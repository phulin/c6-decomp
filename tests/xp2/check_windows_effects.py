"""Check XP2 effects, requirement subscriptions and emergency unit handlers."""
from pathlib import Path
import sys

import cmp
import wincoverage
import winregistrations
import winnames

# These event tables are in the order in which each requirement installs them.
# Two subscriptions can reuse the same std::function type.
SETUP = {
    'PlayerIsMajor': (0x7f5010, ()),
    'PlayerIsMinor': (0x803690, ()),
    'PlayerIsBarbarian': (0x884dd0, ()),
    'CityHasCounterspy': (0x8a0640, (0xab7ed8,0xab7f08)),
    'CityHasAnyWonder': (0x81d0d0, (0xab7de8,0xab7e18)),
    'DefensivePact': (0x8b2490, (0xab8298,)),
    'Delegation': (0x82fbe0, (0xab82c8,0xab82f8)),
    'Denounced': (0x8ae550, (0xab8358,0xab8388)),
    'ResidentEmbassy': (0x846db0, (0xab9ca8,)),
}
# Windows calls these helpers separately. Skip unsupported removals.
MODIFIERS = {
    'AdjustTradeRouteWaterRange': (0x7f0c30,),
    'AdjustCityStateTradeRouteFlatYield': (0x7f7540,0x7f8060),
    'AdjustModifiedFreePowerInCity': (0x818220,0x819360),
    'AdjustPlayerGoldInterestPercent': (0x844000,0x845030),
    'AdjustGovernorIdentityPressure': (0x889720,0x889a40),
    'AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute': (0x88cdf0,0x88d680),
    'AdjustPlayerTradeRouteOriginYieldForSuzerainRoute': (0x8b5940,0x8b6030),
    'AdjustNeutralizeIndefinitely': (0x8cb820,0x8cc410),
    'AdjustPlayerTradeRouteYieldPerFollower': (0x8de730,0x8dee30),
    'EnableSpecificBuildingFaithPurchase': (0x8e71f0,0x8e7b90),
}
# These setters have their own bodies in the DLL. Check them separately
# from the effects that call them, including both overloads of Event::Send.
SETTERS = {
    '?ChangeExtraWaterRangeRefuel@Trade@Player@GameCore@@': 0x33c520,
    '?EditIdentityPressureDomesticOncePerCity@Instance@Governor@GameCore@@': 0x2595c0,
    '?EditIdentityPressureForeignOncePerCity@Instance@Governor@GameCore@@': 0x259620,
    '?ChangeNeutralizedIndefinitely@Governors@Player@GameCore@@': 0x2de310,
    '?ChangePlayerEraScorePerCurrentCivic@Eras@Game@GameCore@@': 0x1e2700,
    '?ChangePlayerEraScorePerCurrentTech@Eras@Game@GameCore@@': 0x1e2780,
    '?ChangePlayerEraScorePerUnitPromotionEarned@Eras@Game@GameCore@@': 0x1e2d00,
    '?ChangeDomesticTradeDisabledCount@Trade@Player@GameCore@@': 0x33c4b0,
    '?ChangeInternationalMajorsTradeDisabledCount@Trade@Player@GameCore@@': 0x33c780,
    '?ChangeInternationalMinorsTradeDisabledCount@Trade@Player@GameCore@@': 0x33c7f0,
    '?ChangePointsThreshold@Influence@Player@GameCore@@': 0x2e9350,
    '?ChangeTokensPerThreshold@Influence@Player@GameCore@@': 0x2e9430,
}
TARGETS = {
    **SETTERS,
    '?Send@Event@Reporting@GameCore@@YAHUType@123@H@Z': 0x5fc4f0,
    '?Send@Event@Reporting@GameCore@@YAHUType@123@HH@Z': 0x5fc5a0,
    '??$MoveAssignmentDo@HV?$FAutoVariable@HVTrade@Player@GameCore@@': 0x64a6d0,
    '??$CopyAssignmentDo@HV?$FAutoVariable@HVInfluence@Player@GameCore@@': 0x2ca0f0,
    '?Edit@Manager@Trade@GameCore@@': 0x38f6c0,
    '?DisableDomesticRoutesForPlayer@Manager@Trade@GameCore@@': 0x38e2c0,
    '?DisableInternationalMajorsRoutesForPlayer@Manager@Trade@GameCore@@': 0x38e3b0,
    '?DisableInternationalMinorsRoutesForPlayer@Manager@Trade@GameCore@@': 0x38e530,
    '?ChangeFlatYieldBonusForCityState@Trade@': 0x33c5d0,
    '?edit@?$FAutoVariable@': 0x72a920,
    '?ChangeModifiedFreePower@Power@': 0x1471d0,
    '?ChangeGoldInterestPercent@Treasury@': 0x3434b0,
    '?EditIdentityPressureDomestic@': 0x259590,
    '?EditIdentityPressureForeign@': 0x2595f0,
    '?ChangeDestinationYieldForSuzerainRoute@Trade@': 0x33c240,
    '?ChangeOriginYieldForSuzerainRoute@Trade@': 0x33c9b0,
    '?Edit@Governors@': 0x2de930,
    '?NeutralizeGovernor@': 0x2df270,
    '?ChangeYieldPerFollower@Trade@': 0x33cd70,
    '?SetBuildingFaithPurchaseEnabled@Gold@': 0x121ca0,
    '?id@?1??GetInterfaceTypeId@IPlayerInterface@': 0xa9a4f8,
    '?IsMajor@Instance@Player@': 0x2f9860,
    '?IsBarbarian@Instance@Player@': 0x2f9790,
    '?SetState@ConstRequirement@Requirements@': 0x975550,
    '?ms_pkCurrentGame@Globals@Context@': 0xb8aa68,
    '?EnsureRing@?$ProtoSignal@': 0x620660,
    '?AddBefore@SignalLink@?$ProtoSignal@': 0x2208e0,
    '??0Handle@Message@GameCore@@': 0x602990,
    '??4Handle@Message@GameCore@@': 0x602960,
    '??1Handle@Message@GameCore@@': 0x6029a0,
    '?id@?1??GetInterfaceTypeId@IEmergencyInterface@': 0xa9a4b8,
    '?Edit@Manager@Emergency@': 0x19a7b0,
    '?EditEmergency@Manager@Emergency@': 0x19a810,
    '?ContainsPlayerID@Instance@Emergency@': 0x199910,
    '?MakeObject@GameEffects@@': 0x95e860,
    '?AddItem@SimpleCollection@Collections@': 0x891830,
    '?RemoveItem@SimpleCollection@Collections@': 0x891d30,
}


def check(obj=Path('obj6/_unit_all.cpp.obj')):
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    methods = {f'?OnInitialize@{cls}@Requirements@GameEffects@@':item for cls,item in SETUP.items()}
    methods['?OnUnitCreated@EmergencyUnits@Collections@GameEffects@@'] = 0x96d5b0,()
    methods['?OnUnitDestroyed@EmergencyUnits@Collections@GameEffects@@'] = 0x96d7b0,()
    for cls,addresses in MODIFIERS.items():
        for action,a in zip(('Apply','Remove'),addresses):
            methods[f'?{action}@{cls}@Effects@GameEffects@@'] = a,()
    methods.update({n:(a,()) for n,a in SETTERS.items()})
    inventory = wincoverage.inventory()
    objects = (obj, obj.parent/'Player_Trade.cpp.obj', obj.parent/'Player_Influence.cpp.obj')
    funcs = {n.split('@@',1)[0]+'@@':(n,c,rs) for path in objects
             for n,c,rs,_ in cmp.objfuncs(path)[1]
             if n.startswith(tuple(methods))}
    total = fields = 0
    for prefix,(a,tables) in methods.items():
        name,c,rs = funcs[prefix]
        refs = [t for _,_,t,_,_ in rs if t.startswith(winnames.FUNC)]
        assert len(tables)==len(set(refs))==len(refs),name
        targets = dict(zip(refs,tables))
        for _,_,t,_,_ in rs:
            if t not in targets:
                targets[t], = [v for key,v in TARGETS.items() if t.startswith(key)]
        assert inventory[a][-1]==len(c),name
        status,reason = wincoverage.check_body(image,a,len(c),a+len(c),name,c,rs,{},targets,None)
        assert status=='match',(name,status,reason)
        total += len(c)
        fields += len(rs)
    print('Game effects',len(methods),'methods,',total,'bytes,',fields,'address fields')


if __name__ == '__main__':
    check()
