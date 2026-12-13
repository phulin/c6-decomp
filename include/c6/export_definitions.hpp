#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Definitions
namespace GameCore::Exports {
class Definitions : public GameCore::Interfaces::IDefinitions1, public GameCore::Interfaces::IDefinitions2 {
public:
    // XP2 declaration 0x2c7ea60
    Definitions();
    // XP2 declaration 0x2c7ea90
    ~Definitions();
    // XP2 declaration 0x2c7eaa0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7eb40
    virtual uint GetTypeHash(GameCore::UnitTypes eType);  // virtual slot 2
    // XP2 declaration 0x2c7eb70
    virtual uint GetTypeIndex(GameCore::UnitTypes eType);  // virtual slot 3
    // XP2 declaration 0x2c7eba0
    virtual const char * GetTypeName(GameCore::UnitTypes eType);  // virtual slot 4
    // XP2 declaration 0x2c7ebd0
    virtual const char * GetTypeDisplayName(GameCore::UnitTypes eType);  // virtual slot 5
    // XP2 declaration 0x2c7ec00
    virtual uint GetTypeCount_Units();  // virtual slot 6
    // XP2 declaration 0x2c7ec20
    virtual uint GetTypeHash(GameCore::BuildingTypes eType);  // virtual slot 7
    // XP2 declaration 0x2c7ec50
    virtual uint GetTypeIndex(GameCore::BuildingTypes eType);  // virtual slot 8
    // XP2 declaration 0x2c7ec80
    virtual const char * GetTypeName(GameCore::BuildingTypes eType);  // virtual slot 9
    // XP2 declaration 0x2c7ecb0
    virtual const char * GetTypeDisplayName(GameCore::BuildingTypes eType);  // virtual slot 10
    // XP2 declaration 0x2c7ece0
    virtual uint GetTypeCount_Buildings();  // virtual slot 11
    // XP2 declaration 0x2c7ed00
    virtual uint GetTypeHash(GameCore::CivilizationTypes eType);  // virtual slot 12
    // XP2 declaration 0x2c7ed30
    virtual uint GetTypeIndex(GameCore::CivilizationTypes eType);  // virtual slot 13
    // XP2 declaration 0x2c7ed60
    virtual const char * GetTypeName(GameCore::CivilizationTypes eType);  // virtual slot 14
    // XP2 declaration 0x2c7ed90
    virtual const char * GetTypeDisplayName(GameCore::CivilizationTypes eType);  // virtual slot 15
    // XP2 declaration 0x2c7edc0
    virtual uint GetTypeCount_Civilizations();  // virtual slot 16
    // XP2 declaration 0x2c7ede0
    virtual uint GetTypeHash(GameCore::LeaderTypes eType);  // virtual slot 17
    // XP2 declaration 0x2c7ee10
    virtual uint GetTypeIndex(GameCore::LeaderTypes eType);  // virtual slot 18
    // XP2 declaration 0x2c7ee40
    virtual const char * GetTypeName(GameCore::LeaderTypes eType);  // virtual slot 19
    // XP2 declaration 0x2c7ee70
    virtual const char * GetTypeDisplayName(GameCore::LeaderTypes eType);  // virtual slot 20
    // XP2 declaration 0x2c7eea0
    virtual uint GetTypeCount_Leaders();  // virtual slot 21
    // XP2 declaration 0x2c7eec0
    virtual uint GetTypeHash(GameCore::ImprovementTypes eType);  // virtual slot 22
    // XP2 declaration 0x2c7eef0
    virtual uint GetTypeIndex(GameCore::ImprovementTypes eType);  // virtual slot 23
    // XP2 declaration 0x2c7ef20
    virtual const char * GetTypeName(GameCore::ImprovementTypes eType);  // virtual slot 24
    // XP2 declaration 0x2c7ef50
    virtual const char * GetTypeDisplayName(GameCore::ImprovementTypes eType);  // virtual slot 25
    // XP2 declaration 0x2c7ef80
    virtual uint GetTypeCount_Improvements();  // virtual slot 26
    // XP2 declaration 0x2c7efa0
    virtual uint GetTypeHash(GameCore::FeatureTypes eType);  // virtual slot 27
    // XP2 declaration 0x2c7efd0
    virtual uint GetTypeIndex(GameCore::FeatureTypes eType);  // virtual slot 28
    // XP2 declaration 0x2c7f000
    virtual const char * GetTypeName(GameCore::FeatureTypes eType);  // virtual slot 29
    // XP2 declaration 0x2c7f030
    virtual const char * GetTypeDisplayName(GameCore::FeatureTypes eType);  // virtual slot 30
    // XP2 declaration 0x2c7f060
    virtual uint GetTypeCount_Features();  // virtual slot 31
    // XP2 declaration 0x2c7f080
    virtual uint GetTypeHash(GameCore::ResourceTypes eType);  // virtual slot 32
    // XP2 declaration 0x2c7f0b0
    virtual uint GetTypeIndex(GameCore::ResourceTypes eType);  // virtual slot 33
    // XP2 declaration 0x2c7f0e0
    virtual const char * GetTypeName(GameCore::ResourceTypes eType);  // virtual slot 34
    // XP2 declaration 0x2c7f110
    virtual const char * GetTypeDisplayName(GameCore::ResourceTypes eType);  // virtual slot 35
    // XP2 declaration 0x2c7f140
    virtual uint GetTypeCount_Resources();  // virtual slot 36
    // XP2 declaration 0x2c7f160
    virtual uint GetTypeHash(GameCore::YieldTypes eType);  // virtual slot 37
    // XP2 declaration 0x2c7f190
    virtual uint GetTypeIndex(GameCore::YieldTypes eType);  // virtual slot 38
    // XP2 declaration 0x2c7f1c0
    virtual const char * GetTypeName(GameCore::YieldTypes eType);  // virtual slot 39
    // XP2 declaration 0x2c7f1f0
    virtual const char * GetTypeDisplayName(GameCore::YieldTypes eType);  // virtual slot 40
    // XP2 declaration 0x2c7f220
    virtual uint GetTypeCount_Yields();  // virtual slot 41
    // XP2 declaration 0x2c7f240
    virtual uint GetTypeHash(GameCore::PolicyTypes eType);  // virtual slot 42
    // XP2 declaration 0x2c7f270
    virtual uint GetTypeIndex(GameCore::PolicyTypes eType);  // virtual slot 43
    // XP2 declaration 0x2c7f2a0
    virtual const char * GetTypeName(GameCore::PolicyTypes eType);  // virtual slot 44
    // XP2 declaration 0x2c7f2d0
    virtual const char * GetTypeDisplayName(GameCore::PolicyTypes eType);  // virtual slot 45
    // XP2 declaration 0x2c7f300
    virtual uint GetTypeCount_Policies();  // virtual slot 46
    // XP2 declaration 0x2c7f320
    virtual uint GetTypeHash(GameCore::DistrictTypes eType);  // virtual slot 47
    // XP2 declaration 0x2c7f350
    virtual uint GetTypeIndex(GameCore::DistrictTypes eType);  // virtual slot 48
    // XP2 declaration 0x2c7f380
    virtual const char * GetTypeName(GameCore::DistrictTypes eType);  // virtual slot 49
    // XP2 declaration 0x2c7f3b0
    virtual const char * GetTypeDisplayName(GameCore::DistrictTypes eType);  // virtual slot 50
    // XP2 declaration 0x2c7f3e0
    virtual uint GetTypeCount_Districts();  // virtual slot 51
    // XP2 declaration 0x2c7f400
    virtual uint GetTypeHash(GameCore::TerrainTypes eType);  // virtual slot 52
    // XP2 declaration 0x2c7f430
    virtual uint GetTypeIndex(GameCore::TerrainTypes eType);  // virtual slot 53
    // XP2 declaration 0x2c7f460
    virtual const char * GetTypeName(GameCore::TerrainTypes eType);  // virtual slot 54
    // XP2 declaration 0x2c7f490
    virtual const char * GetTypeDisplayName(GameCore::TerrainTypes eType);  // virtual slot 55
    // XP2 declaration 0x2c7f4c0
    virtual uint GetTypeCount_Terrain();  // virtual slot 56
    // XP2 declaration 0x2c7f4e0
    virtual uint GetTypeHash(GameCore::TerrainClassTypes eType);  // virtual slot 57
    // XP2 declaration 0x2c7f510
    virtual uint GetTypeIndex(GameCore::TerrainClassTypes eType);  // virtual slot 58
    // XP2 declaration 0x2c7f540
    virtual const char * GetTypeName(GameCore::TerrainClassTypes eType);  // virtual slot 59
    // XP2 declaration 0x2c7f570
    virtual const char * GetTypeDisplayName(GameCore::TerrainClassTypes eType);  // virtual slot 60
    // XP2 declaration 0x2c7f5a0
    virtual uint GetTypeCount_TerrainClass();  // virtual slot 61
    // XP2 declaration 0x2c7f5c0
    virtual uint GetTypeHash(GameCore::EraTypes eType);  // virtual slot 62
    // XP2 declaration 0x2c7f5f0
    virtual uint GetTypeIndex(GameCore::EraTypes eType);  // virtual slot 63
    // XP2 declaration 0x2c7f620
    virtual const char * GetTypeName(GameCore::EraTypes eType);  // virtual slot 64
    // XP2 declaration 0x2c7f650
    virtual const char * GetTypeDisplayName(GameCore::EraTypes eType);  // virtual slot 65
    // XP2 declaration 0x2c7f680
    virtual uint GetTypeCount_Eras();  // virtual slot 66
    // XP2 declaration 0x2c7f6a0
    virtual uint GetTypeHash(GameCore::GoodyHutTypes eType);  // virtual slot 67
    // XP2 declaration 0x2c7f6d0
    virtual uint GetTypeIndex(GameCore::GoodyHutTypes eType);  // virtual slot 68
    // XP2 declaration 0x2c7f700
    virtual const char * GetTypeName(GameCore::GoodyHutTypes eType);  // virtual slot 69
    // XP2 declaration 0x2c7f730
    virtual const char * GetTypeDisplayName(GameCore::GoodyHutTypes eType);  // virtual slot 70
    // XP2 declaration 0x2c7f760
    virtual uint GetTypeCount_GoodyHuts();  // virtual slot 71
    // XP2 declaration 0x2c7f780
    virtual uint GetTypeHash(GameCore::GameSpeedTypes eType);  // virtual slot 72
    // XP2 declaration 0x2c7f7b0
    virtual uint GetTypeIndex(GameCore::GameSpeedTypes eType);  // virtual slot 73
    // XP2 declaration 0x2c7f7e0
    virtual const char * GetTypeName(GameCore::GameSpeedTypes eType);  // virtual slot 74
    // XP2 declaration 0x2c7f810
    virtual const char * GetTypeDisplayName(GameCore::GameSpeedTypes eType);  // virtual slot 75
    // XP2 declaration 0x2c7f840
    virtual uint GetTypeCount_GameSpeeds();  // virtual slot 76
    // XP2 declaration 0x2c7f860
    virtual uint GetTypeHash(GameCore::MapSizeTypes eType);  // virtual slot 77
    // XP2 declaration 0x2c7f890
    virtual uint GetTypeIndex(GameCore::MapSizeTypes eType);  // virtual slot 78
    // XP2 declaration 0x2c7f8c0
    virtual const char * GetTypeName(GameCore::MapSizeTypes eType);  // virtual slot 79
    // XP2 declaration 0x2c7f8f0
    virtual const char * GetTypeDisplayName(GameCore::MapSizeTypes eType);  // virtual slot 80
    // XP2 declaration 0x2c7f920
    virtual uint GetTypeCount_MapSizes();  // virtual slot 81
    // XP2 declaration 0x2c7f940
    virtual uint GetTypeHash(GameCore::RouteTypes eType);  // virtual slot 82
    // XP2 declaration 0x2c7f970
    virtual uint GetTypeIndex(GameCore::RouteTypes eType);  // virtual slot 83
    // XP2 declaration 0x2c7f9a0
    virtual const char * GetTypeName(GameCore::RouteTypes eType);  // virtual slot 84
    // XP2 declaration 0x2c7f9d0
    virtual const char * GetTypeDisplayName(GameCore::RouteTypes eType);  // virtual slot 85
    // XP2 declaration 0x2c7fa00
    virtual uint GetTypeCount_Routes();  // virtual slot 86
    // XP2 declaration 0x2c7fa20
    virtual uint GetTypeHash(GameCore::Notifications::Types eType);  // virtual slot 87
    // XP2 declaration 0x2c7fa50
    virtual uint GetTypeIndex(GameCore::Notifications::Types eType);  // virtual slot 88
    // XP2 declaration 0x2c7fa80
    virtual const char * GetTypeName(GameCore::Notifications::Types eType);  // virtual slot 89
    // XP2 declaration 0x2c7fab0
    virtual const char * GetTypeDisplayName(GameCore::Notifications::Types eType);  // virtual slot 90
    // XP2 declaration 0x2c7fae0
    virtual uint GetTypeCount_Notifications();  // virtual slot 91
    // XP2 declaration 0x2c7fb00
    virtual uint GetTypeHash(GameCore::UnitPromotionTypes eType);  // virtual slot 92
    // XP2 declaration 0x2c7fb30
    virtual uint GetTypeIndex(GameCore::UnitPromotionTypes eType);  // virtual slot 93
    // XP2 declaration 0x2c7fb60
    virtual const char * GetTypeName(GameCore::UnitPromotionTypes eType);  // virtual slot 94
    // XP2 declaration 0x2c7fb90
    virtual const char * GetTypeDisplayName(GameCore::UnitPromotionTypes eType);  // virtual slot 95
    // XP2 declaration 0x2c7fbc0
    virtual uint GetTypeCount_UnitPromotions();  // virtual slot 96
    // XP2 declaration 0x2c7fbe0
    virtual uint GetTypeHash(GameCore::HandicapTypes eType);  // virtual slot 97
    // XP2 declaration 0x2c7fc10
    virtual uint GetTypeIndex(GameCore::HandicapTypes eType);  // virtual slot 98
    // XP2 declaration 0x2c7fc40
    virtual const char * GetTypeName(GameCore::HandicapTypes eType);  // virtual slot 99
    // XP2 declaration 0x2c7fc70
    virtual const char * GetTypeDisplayName(GameCore::HandicapTypes eType);  // virtual slot 100
    // XP2 declaration 0x2c7fca0
    virtual uint GetTypeCount_Handicaps();  // virtual slot 101
    // XP2 declaration 0x2c7fcc0
    virtual uint GetTypeHash(GameCore::VictoryTypes eType);  // virtual slot 102
    // XP2 declaration 0x2c7fcf0
    virtual uint GetTypeIndex(GameCore::VictoryTypes eType);  // virtual slot 103
    // XP2 declaration 0x2c7fd20
    virtual const char * GetTypeName(GameCore::VictoryTypes eType);  // virtual slot 104
    // XP2 declaration 0x2c7fd50
    virtual const char * GetTypeDisplayName(GameCore::VictoryTypes eType);  // virtual slot 105
    // XP2 declaration 0x2c7fd80
    virtual uint GetTypeCount_Victories();  // virtual slot 106
    // XP2 declaration 0x2c7fda0
    virtual uint GetTypeHash(GameCore::AgendaTypes eType);  // virtual slot 107
    // XP2 declaration 0x2c7fdd0
    virtual uint GetTypeIndex(GameCore::AgendaTypes eType);  // virtual slot 108
    // XP2 declaration 0x2c7fe00
    virtual const char * GetTypeName(GameCore::AgendaTypes eType);  // virtual slot 109
    // XP2 declaration 0x2c7fe30
    virtual const char * GetTypeDisplayName(GameCore::AgendaTypes eType);  // virtual slot 110
    // XP2 declaration 0x2c7fe60
    virtual uint GetTypeCount_Agendas();  // virtual slot 111
    // XP2 declaration 0x2c7fe80
    virtual uint GetTypeHash(GameCore::Diplomacy::Deal::Item::Types eType);  // virtual slot 112
    // XP2 declaration 0x2c7feb0
    virtual uint GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types eType);  // virtual slot 113
    // XP2 declaration 0x2c7fee0
    virtual const char * GetTypeName(GameCore::Diplomacy::Deal::Item::Types eType);  // virtual slot 114
    // XP2 declaration 0x2c7ff10
    virtual const char * GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types eType);  // virtual slot 115
    // XP2 declaration 0x2c7ff40
    virtual uint GetTypeCount_DealItems();  // virtual slot 116
    // XP2 declaration 0x2c7ff60
    virtual uint GetTypeHash(GameCore::GossipTypes eType);  // virtual slot 117
    // XP2 declaration 0x2c7ff90
    virtual uint GetTypeIndex(GameCore::GossipTypes eType);  // virtual slot 118
    // XP2 declaration 0x2c7ffc0
    virtual const char * GetTypeName(GameCore::GossipTypes eType);  // virtual slot 119
    // XP2 declaration 0x2c7fff0
    virtual const char * GetTypeDisplayName(GameCore::GossipTypes eType);  // virtual slot 120
    // XP2 declaration 0x2c80020
    virtual uint GetTypeCount_Gossips();  // virtual slot 121
    // XP2 declaration 0x2c80040
    virtual uint GetTypeHash(GameCore::MomentTypes eType);  // virtual slot 122
    // XP2 declaration 0x2c80070
    virtual uint GetTypeIndex(GameCore::MomentTypes eType);  // virtual slot 123
    // XP2 declaration 0x2c800a0
    virtual const char * GetTypeName(GameCore::MomentTypes eType);  // virtual slot 124
    // XP2 declaration 0x2c800d0
    virtual const char * GetTypeDisplayName(GameCore::MomentTypes eType);  // virtual slot 125
    // XP2 declaration 0x2c80100
    virtual uint GetTypeCount_Moments();  // virtual slot 126
    // XP2 declaration 0x2c80120
    virtual uint GetTypeHash(GameCore::WMDTypes eType);  // virtual slot 127
    // XP2 declaration 0x2c80150
    virtual uint GetTypeIndex(GameCore::WMDTypes eType);  // virtual slot 128
    // XP2 declaration 0x2c80180
    virtual const char * GetTypeName(GameCore::WMDTypes eType);  // virtual slot 129
    // XP2 declaration 0x2c801b0
    virtual const char * GetTypeDisplayName(GameCore::WMDTypes eType);  // virtual slot 130
    // XP2 declaration 0x2c801e0
    virtual uint GetTypeCount_WMDs();  // virtual slot 131
    // XP2 declaration 0x2c80200
    virtual uint GetTypeHash(GameCore::ContinentTypes eType);  // virtual slot 132
    // XP2 declaration 0x2c80230
    virtual uint GetTypeIndex(GameCore::ContinentTypes eType);  // virtual slot 133
    // XP2 declaration 0x2c80260
    virtual const char * GetTypeName(GameCore::ContinentTypes eType);  // virtual slot 134
    // XP2 declaration 0x2c80290
    virtual const char * GetTypeDisplayName(GameCore::ContinentTypes eType);  // virtual slot 135
    // XP2 declaration 0x2c802c0
    virtual uint GetTypeCount_Continents();  // virtual slot 136
    // XP2 declaration 0x2c802e0
    virtual uint GetTypeHash(GameCore::GovernmentTypes eType);  // virtual slot 137
    // XP2 declaration 0x2c80310
    virtual uint GetTypeIndex(GameCore::GovernmentTypes eType);  // virtual slot 138
    // XP2 declaration 0x2c80340
    virtual const char * GetTypeName(GameCore::GovernmentTypes eType);  // virtual slot 139
    // XP2 declaration 0x2c80370
    virtual const char * GetTypeDisplayName(GameCore::GovernmentTypes eType);  // virtual slot 140
    // XP2 declaration 0x2c803a0
    virtual uint GetTypeCount_Governments();  // virtual slot 141
    // XP2 declaration 0x2c803c0
    virtual uint GetTypeHash(GameCore::CivicTypes eType);  // virtual slot 142
    // XP2 declaration 0x2c803f0
    virtual uint GetTypeIndex(GameCore::CivicTypes eType);  // virtual slot 143
    // XP2 declaration 0x2c80420
    virtual const char * GetTypeName(GameCore::CivicTypes eType);  // virtual slot 144
    // XP2 declaration 0x2c80450
    virtual const char * GetTypeDisplayName(GameCore::CivicTypes eType);  // virtual slot 145
    // XP2 declaration 0x2c80480
    virtual uint GetTypeCount_Civics();  // virtual slot 146
    // XP2 declaration 0x2c804a0
    virtual uint GetTypeHash(GameCore::TechTypes eType);  // virtual slot 147
    // XP2 declaration 0x2c804d0
    virtual uint GetTypeIndex(GameCore::TechTypes eType);  // virtual slot 148
    // XP2 declaration 0x2c80500
    virtual const char * GetTypeName(GameCore::TechTypes eType);  // virtual slot 149
    // XP2 declaration 0x2c80530
    virtual const char * GetTypeDisplayName(GameCore::TechTypes eType);  // virtual slot 150
    // XP2 declaration 0x2c80560
    virtual uint GetTypeCount_Techs();  // virtual slot 151
    // XP2 declaration 0x2c80580
    virtual uint GetTypeHash(GameCore::ReligionTypes eType);  // virtual slot 152
    // XP2 declaration 0x2c805b0
    virtual uint GetTypeIndex(GameCore::ReligionTypes eType);  // virtual slot 153
    // XP2 declaration 0x2c805e0
    virtual const char * GetTypeName(GameCore::ReligionTypes eType);  // virtual slot 154
    // XP2 declaration 0x2c80610
    virtual const char * GetTypeDisplayName(GameCore::ReligionTypes eType);  // virtual slot 155
    // XP2 declaration 0x2c80640
    virtual uint GetTypeCount_Religions();  // virtual slot 156
    // XP2 declaration 0x2c80660
    virtual uint GetTypeHash(GameCore::BeliefTypes eType);  // virtual slot 157
    // XP2 declaration 0x2c80690
    virtual uint GetTypeIndex(GameCore::BeliefTypes eType);  // virtual slot 158
    // XP2 declaration 0x2c806c0
    virtual const char * GetTypeName(GameCore::BeliefTypes eType);  // virtual slot 159
    // XP2 declaration 0x2c806f0
    virtual const char * GetTypeDisplayName(GameCore::BeliefTypes eType);  // virtual slot 160
    // XP2 declaration 0x2c80720
    virtual uint GetTypeCount_Beliefs();  // virtual slot 161
    // XP2 declaration 0x2c80740
    virtual uint GetTypeHash(GameCore::ProjectTypes eType);  // virtual slot 162
    // XP2 declaration 0x2c80770
    virtual uint GetTypeIndex(GameCore::ProjectTypes eType);  // virtual slot 163
    // XP2 declaration 0x2c807a0
    virtual const char * GetTypeName(GameCore::ProjectTypes eType);  // virtual slot 164
    // XP2 declaration 0x2c807d0
    virtual const char * GetTypeDisplayName(GameCore::ProjectTypes eType);  // virtual slot 165
    // XP2 declaration 0x2c80800
    virtual uint GetTypeCount_Projects();  // virtual slot 166
    // XP2 declaration 0x2c80820
    virtual uint GetTypeHash(GameCore::GreatPersonIndividualTypes eType);  // virtual slot 167
    // XP2 declaration 0x2c80850
    virtual uint GetTypeIndex(GameCore::GreatPersonIndividualTypes eType);  // virtual slot 168
    // XP2 declaration 0x2c80880
    virtual const char * GetTypeName(GameCore::GreatPersonIndividualTypes eType);  // virtual slot 169
    // XP2 declaration 0x2c808b0
    virtual const char * GetTypeDisplayName(GameCore::GreatPersonIndividualTypes eType);  // virtual slot 170
    // XP2 declaration 0x2c808e0
    virtual uint GetTypeCount_GreatPersonIndividuals();  // virtual slot 171
    // XP2 declaration 0x2c80900
    virtual uint GetTypeHash(GameCore::TurnTimerTypes eType);  // virtual slot 172
    // XP2 declaration 0x2c80930
    virtual uint GetTypeIndex(GameCore::TurnTimerTypes eType);  // virtual slot 173
    // XP2 declaration 0x2c80960
    virtual const char * GetTypeName(GameCore::TurnTimerTypes eType);  // virtual slot 174
    // XP2 declaration 0x2c80990
    virtual const char * GetTypeDisplayName(GameCore::TurnTimerTypes eType);  // virtual slot 175
    // XP2 declaration 0x2c809c0
    virtual uint GetTypeCount_TurnTimers();  // virtual slot 176
    // XP2 declaration 0x2c809e0
    virtual uint GetTypeHash(GameCore::RandomEventTypes eType);  // virtual slot 177
    // XP2 declaration 0x2c80a10
    virtual uint GetTypeIndex(GameCore::RandomEventTypes eType);  // virtual slot 178
    // XP2 declaration 0x2c80a40
    virtual const char * GetTypeName(GameCore::RandomEventTypes eType);  // virtual slot 179
    // XP2 declaration 0x2c80a70
    virtual const char * GetTypeDisplayName(GameCore::RandomEventTypes eType);  // virtual slot 180
    // XP2 declaration 0x2c80aa0
    virtual uint GetTypeCount_RandomEvents();  // virtual slot 181
    // XP2 declaration 0x2c80ac0
    virtual uint GetTypeHash(GameCore::UnitAbilityTypes eType);  // virtual slot 183
    // XP2 declaration 0x2c80b00
    virtual uint GetTypeIndex(GameCore::UnitAbilityTypes eType);  // virtual slot 184
    // XP2 declaration 0x2c80b40
    virtual const char * GetTypeName(GameCore::UnitAbilityTypes eType);  // virtual slot 185
    // XP2 declaration 0x2c80b80
    virtual const char * GetTypeDisplayName(GameCore::UnitAbilityTypes eType);  // virtual slot 186
    // XP2 declaration 0x2c80bc0
    virtual uint GetTypeCount_UnitAbilityTypes();  // virtual slot 187
    // XP2 declaration 0x2c80bf0
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes eType);  // virtual slot 182
protected:
    // XP2 declaration 0x2c7eb20
    virtual void Destroy();  // virtual slot 1
public:
    // XP2 declaration 0x2c7ea40
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ea50
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
