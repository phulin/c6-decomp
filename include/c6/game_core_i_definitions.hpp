#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IDefinitions1
namespace GameCore::Interfaces {
class IDefinitions1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c10
    IDefinitions1();
    // XP2 declaration 0x2c80c50
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetTypeHash(GameCore::UnitTypes) = 0;  // virtual slot 2
    // No separate body
    virtual uint GetTypeIndex(GameCore::UnitTypes) = 0;  // virtual slot 3
    // No separate body
    virtual const char * GetTypeName(GameCore::UnitTypes) = 0;  // virtual slot 4
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::UnitTypes) = 0;  // virtual slot 5
    // No separate body
    virtual uint GetTypeCount_Units() = 0;  // virtual slot 6
    // No separate body
    virtual uint GetTypeHash(GameCore::BuildingTypes) = 0;  // virtual slot 7
    // No separate body
    virtual uint GetTypeIndex(GameCore::BuildingTypes) = 0;  // virtual slot 8
    // No separate body
    virtual const char * GetTypeName(GameCore::BuildingTypes) = 0;  // virtual slot 9
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::BuildingTypes) = 0;  // virtual slot 10
    // No separate body
    virtual uint GetTypeCount_Buildings() = 0;  // virtual slot 11
    // No separate body
    virtual uint GetTypeHash(GameCore::CivilizationTypes) = 0;  // virtual slot 12
    // No separate body
    virtual uint GetTypeIndex(GameCore::CivilizationTypes) = 0;  // virtual slot 13
    // No separate body
    virtual const char * GetTypeName(GameCore::CivilizationTypes) = 0;  // virtual slot 14
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::CivilizationTypes) = 0;  // virtual slot 15
    // No separate body
    virtual uint GetTypeCount_Civilizations() = 0;  // virtual slot 16
    // No separate body
    virtual uint GetTypeHash(GameCore::LeaderTypes) = 0;  // virtual slot 17
    // No separate body
    virtual uint GetTypeIndex(GameCore::LeaderTypes) = 0;  // virtual slot 18
    // No separate body
    virtual const char * GetTypeName(GameCore::LeaderTypes) = 0;  // virtual slot 19
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::LeaderTypes) = 0;  // virtual slot 20
    // No separate body
    virtual uint GetTypeCount_Leaders() = 0;  // virtual slot 21
    // No separate body
    virtual uint GetTypeHash(GameCore::ImprovementTypes) = 0;  // virtual slot 22
    // No separate body
    virtual uint GetTypeIndex(GameCore::ImprovementTypes) = 0;  // virtual slot 23
    // No separate body
    virtual const char * GetTypeName(GameCore::ImprovementTypes) = 0;  // virtual slot 24
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::ImprovementTypes) = 0;  // virtual slot 25
    // No separate body
    virtual uint GetTypeCount_Improvements() = 0;  // virtual slot 26
    // No separate body
    virtual uint GetTypeHash(GameCore::FeatureTypes) = 0;  // virtual slot 27
    // No separate body
    virtual uint GetTypeIndex(GameCore::FeatureTypes) = 0;  // virtual slot 28
    // No separate body
    virtual const char * GetTypeName(GameCore::FeatureTypes) = 0;  // virtual slot 29
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::FeatureTypes) = 0;  // virtual slot 30
    // No separate body
    virtual uint GetTypeCount_Features() = 0;  // virtual slot 31
    // No separate body
    virtual uint GetTypeHash(GameCore::ResourceTypes) = 0;  // virtual slot 32
    // No separate body
    virtual uint GetTypeIndex(GameCore::ResourceTypes) = 0;  // virtual slot 33
    // No separate body
    virtual const char * GetTypeName(GameCore::ResourceTypes) = 0;  // virtual slot 34
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::ResourceTypes) = 0;  // virtual slot 35
    // No separate body
    virtual uint GetTypeCount_Resources() = 0;  // virtual slot 36
    // No separate body
    virtual uint GetTypeHash(GameCore::YieldTypes) = 0;  // virtual slot 37
    // No separate body
    virtual uint GetTypeIndex(GameCore::YieldTypes) = 0;  // virtual slot 38
    // No separate body
    virtual const char * GetTypeName(GameCore::YieldTypes) = 0;  // virtual slot 39
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::YieldTypes) = 0;  // virtual slot 40
    // No separate body
    virtual uint GetTypeCount_Yields() = 0;  // virtual slot 41
    // No separate body
    virtual uint GetTypeHash(GameCore::PolicyTypes) = 0;  // virtual slot 42
    // No separate body
    virtual uint GetTypeIndex(GameCore::PolicyTypes) = 0;  // virtual slot 43
    // No separate body
    virtual const char * GetTypeName(GameCore::PolicyTypes) = 0;  // virtual slot 44
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::PolicyTypes) = 0;  // virtual slot 45
    // No separate body
    virtual uint GetTypeCount_Policies() = 0;  // virtual slot 46
    // No separate body
    virtual uint GetTypeHash(GameCore::DistrictTypes) = 0;  // virtual slot 47
    // No separate body
    virtual uint GetTypeIndex(GameCore::DistrictTypes) = 0;  // virtual slot 48
    // No separate body
    virtual const char * GetTypeName(GameCore::DistrictTypes) = 0;  // virtual slot 49
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::DistrictTypes) = 0;  // virtual slot 50
    // No separate body
    virtual uint GetTypeCount_Districts() = 0;  // virtual slot 51
    // No separate body
    virtual uint GetTypeHash(GameCore::TerrainTypes) = 0;  // virtual slot 52
    // No separate body
    virtual uint GetTypeIndex(GameCore::TerrainTypes) = 0;  // virtual slot 53
    // No separate body
    virtual const char * GetTypeName(GameCore::TerrainTypes) = 0;  // virtual slot 54
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::TerrainTypes) = 0;  // virtual slot 55
    // No separate body
    virtual uint GetTypeCount_Terrain() = 0;  // virtual slot 56
    // No separate body
    virtual uint GetTypeHash(GameCore::TerrainClassTypes) = 0;  // virtual slot 57
    // No separate body
    virtual uint GetTypeIndex(GameCore::TerrainClassTypes) = 0;  // virtual slot 58
    // No separate body
    virtual const char * GetTypeName(GameCore::TerrainClassTypes) = 0;  // virtual slot 59
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::TerrainClassTypes) = 0;  // virtual slot 60
    // No separate body
    virtual uint GetTypeCount_TerrainClass() = 0;  // virtual slot 61
    // No separate body
    virtual uint GetTypeHash(GameCore::EraTypes) = 0;  // virtual slot 62
    // No separate body
    virtual uint GetTypeIndex(GameCore::EraTypes) = 0;  // virtual slot 63
    // No separate body
    virtual const char * GetTypeName(GameCore::EraTypes) = 0;  // virtual slot 64
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::EraTypes) = 0;  // virtual slot 65
    // No separate body
    virtual uint GetTypeCount_Eras() = 0;  // virtual slot 66
    // No separate body
    virtual uint GetTypeHash(GameCore::GoodyHutTypes) = 0;  // virtual slot 67
    // No separate body
    virtual uint GetTypeIndex(GameCore::GoodyHutTypes) = 0;  // virtual slot 68
    // No separate body
    virtual const char * GetTypeName(GameCore::GoodyHutTypes) = 0;  // virtual slot 69
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::GoodyHutTypes) = 0;  // virtual slot 70
    // No separate body
    virtual uint GetTypeCount_GoodyHuts() = 0;  // virtual slot 71
    // No separate body
    virtual uint GetTypeHash(GameCore::GameSpeedTypes) = 0;  // virtual slot 72
    // No separate body
    virtual uint GetTypeIndex(GameCore::GameSpeedTypes) = 0;  // virtual slot 73
    // No separate body
    virtual const char * GetTypeName(GameCore::GameSpeedTypes) = 0;  // virtual slot 74
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::GameSpeedTypes) = 0;  // virtual slot 75
    // No separate body
    virtual uint GetTypeCount_GameSpeeds() = 0;  // virtual slot 76
    // No separate body
    virtual uint GetTypeHash(GameCore::MapSizeTypes) = 0;  // virtual slot 77
    // No separate body
    virtual uint GetTypeIndex(GameCore::MapSizeTypes) = 0;  // virtual slot 78
    // No separate body
    virtual const char * GetTypeName(GameCore::MapSizeTypes) = 0;  // virtual slot 79
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::MapSizeTypes) = 0;  // virtual slot 80
    // No separate body
    virtual uint GetTypeCount_MapSizes() = 0;  // virtual slot 81
    // No separate body
    virtual uint GetTypeHash(GameCore::RouteTypes) = 0;  // virtual slot 82
    // No separate body
    virtual uint GetTypeIndex(GameCore::RouteTypes) = 0;  // virtual slot 83
    // No separate body
    virtual const char * GetTypeName(GameCore::RouteTypes) = 0;  // virtual slot 84
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::RouteTypes) = 0;  // virtual slot 85
    // No separate body
    virtual uint GetTypeCount_Routes() = 0;  // virtual slot 86
    // No separate body
    virtual uint GetTypeHash(GameCore::Notifications::Types) = 0;  // virtual slot 87
    // No separate body
    virtual uint GetTypeIndex(GameCore::Notifications::Types) = 0;  // virtual slot 88
    // No separate body
    virtual const char * GetTypeName(GameCore::Notifications::Types) = 0;  // virtual slot 89
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::Notifications::Types) = 0;  // virtual slot 90
    // No separate body
    virtual uint GetTypeCount_Notifications() = 0;  // virtual slot 91
    // No separate body
    virtual uint GetTypeHash(GameCore::UnitPromotionTypes) = 0;  // virtual slot 92
    // No separate body
    virtual uint GetTypeIndex(GameCore::UnitPromotionTypes) = 0;  // virtual slot 93
    // No separate body
    virtual const char * GetTypeName(GameCore::UnitPromotionTypes) = 0;  // virtual slot 94
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::UnitPromotionTypes) = 0;  // virtual slot 95
    // No separate body
    virtual uint GetTypeCount_UnitPromotions() = 0;  // virtual slot 96
    // No separate body
    virtual uint GetTypeHash(GameCore::HandicapTypes) = 0;  // virtual slot 97
    // No separate body
    virtual uint GetTypeIndex(GameCore::HandicapTypes) = 0;  // virtual slot 98
    // No separate body
    virtual const char * GetTypeName(GameCore::HandicapTypes) = 0;  // virtual slot 99
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::HandicapTypes) = 0;  // virtual slot 100
    // No separate body
    virtual uint GetTypeCount_Handicaps() = 0;  // virtual slot 101
    // No separate body
    virtual uint GetTypeHash(GameCore::VictoryTypes) = 0;  // virtual slot 102
    // No separate body
    virtual uint GetTypeIndex(GameCore::VictoryTypes) = 0;  // virtual slot 103
    // No separate body
    virtual const char * GetTypeName(GameCore::VictoryTypes) = 0;  // virtual slot 104
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::VictoryTypes) = 0;  // virtual slot 105
    // No separate body
    virtual uint GetTypeCount_Victories() = 0;  // virtual slot 106
    // No separate body
    virtual uint GetTypeHash(GameCore::AgendaTypes) = 0;  // virtual slot 107
    // No separate body
    virtual uint GetTypeIndex(GameCore::AgendaTypes) = 0;  // virtual slot 108
    // No separate body
    virtual const char * GetTypeName(GameCore::AgendaTypes) = 0;  // virtual slot 109
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::AgendaTypes) = 0;  // virtual slot 110
    // No separate body
    virtual uint GetTypeCount_Agendas() = 0;  // virtual slot 111
    // No separate body
    virtual uint GetTypeHash(GameCore::Diplomacy::Deal::Item::Types) = 0;  // virtual slot 112
    // No separate body
    virtual uint GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types) = 0;  // virtual slot 113
    // No separate body
    virtual const char * GetTypeName(GameCore::Diplomacy::Deal::Item::Types) = 0;  // virtual slot 114
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types) = 0;  // virtual slot 115
    // No separate body
    virtual uint GetTypeCount_DealItems() = 0;  // virtual slot 116
    // No separate body
    virtual uint GetTypeHash(GameCore::GossipTypes) = 0;  // virtual slot 117
    // No separate body
    virtual uint GetTypeIndex(GameCore::GossipTypes) = 0;  // virtual slot 118
    // No separate body
    virtual const char * GetTypeName(GameCore::GossipTypes) = 0;  // virtual slot 119
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::GossipTypes) = 0;  // virtual slot 120
    // No separate body
    virtual uint GetTypeCount_Gossips() = 0;  // virtual slot 121
    // No separate body
    virtual uint GetTypeHash(GameCore::MomentTypes) = 0;  // virtual slot 122
    // No separate body
    virtual uint GetTypeIndex(GameCore::MomentTypes) = 0;  // virtual slot 123
    // No separate body
    virtual const char * GetTypeName(GameCore::MomentTypes) = 0;  // virtual slot 124
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::MomentTypes) = 0;  // virtual slot 125
    // No separate body
    virtual uint GetTypeCount_Moments() = 0;  // virtual slot 126
    // No separate body
    virtual uint GetTypeHash(GameCore::WMDTypes) = 0;  // virtual slot 127
    // No separate body
    virtual uint GetTypeIndex(GameCore::WMDTypes) = 0;  // virtual slot 128
    // No separate body
    virtual const char * GetTypeName(GameCore::WMDTypes) = 0;  // virtual slot 129
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::WMDTypes) = 0;  // virtual slot 130
    // No separate body
    virtual uint GetTypeCount_WMDs() = 0;  // virtual slot 131
    // No separate body
    virtual uint GetTypeHash(GameCore::ContinentTypes) = 0;  // virtual slot 132
    // No separate body
    virtual uint GetTypeIndex(GameCore::ContinentTypes) = 0;  // virtual slot 133
    // No separate body
    virtual const char * GetTypeName(GameCore::ContinentTypes) = 0;  // virtual slot 134
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::ContinentTypes) = 0;  // virtual slot 135
    // No separate body
    virtual uint GetTypeCount_Continents() = 0;  // virtual slot 136
    // No separate body
    virtual uint GetTypeHash(GameCore::GovernmentTypes) = 0;  // virtual slot 137
    // No separate body
    virtual uint GetTypeIndex(GameCore::GovernmentTypes) = 0;  // virtual slot 138
    // No separate body
    virtual const char * GetTypeName(GameCore::GovernmentTypes) = 0;  // virtual slot 139
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::GovernmentTypes) = 0;  // virtual slot 140
    // No separate body
    virtual uint GetTypeCount_Governments() = 0;  // virtual slot 141
    // No separate body
    virtual uint GetTypeHash(GameCore::CivicTypes) = 0;  // virtual slot 142
    // No separate body
    virtual uint GetTypeIndex(GameCore::CivicTypes) = 0;  // virtual slot 143
    // No separate body
    virtual const char * GetTypeName(GameCore::CivicTypes) = 0;  // virtual slot 144
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::CivicTypes) = 0;  // virtual slot 145
    // No separate body
    virtual uint GetTypeCount_Civics() = 0;  // virtual slot 146
    // No separate body
    virtual uint GetTypeHash(GameCore::TechTypes) = 0;  // virtual slot 147
    // No separate body
    virtual uint GetTypeIndex(GameCore::TechTypes) = 0;  // virtual slot 148
    // No separate body
    virtual const char * GetTypeName(GameCore::TechTypes) = 0;  // virtual slot 149
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::TechTypes) = 0;  // virtual slot 150
    // No separate body
    virtual uint GetTypeCount_Techs() = 0;  // virtual slot 151
    // No separate body
    virtual uint GetTypeHash(GameCore::ReligionTypes) = 0;  // virtual slot 152
    // No separate body
    virtual uint GetTypeIndex(GameCore::ReligionTypes) = 0;  // virtual slot 153
    // No separate body
    virtual const char * GetTypeName(GameCore::ReligionTypes) = 0;  // virtual slot 154
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::ReligionTypes) = 0;  // virtual slot 155
    // No separate body
    virtual uint GetTypeCount_Religions() = 0;  // virtual slot 156
    // No separate body
    virtual uint GetTypeHash(GameCore::BeliefTypes) = 0;  // virtual slot 157
    // No separate body
    virtual uint GetTypeIndex(GameCore::BeliefTypes) = 0;  // virtual slot 158
    // No separate body
    virtual const char * GetTypeName(GameCore::BeliefTypes) = 0;  // virtual slot 159
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::BeliefTypes) = 0;  // virtual slot 160
    // No separate body
    virtual uint GetTypeCount_Beliefs() = 0;  // virtual slot 161
    // No separate body
    virtual uint GetTypeHash(GameCore::ProjectTypes) = 0;  // virtual slot 162
    // No separate body
    virtual uint GetTypeIndex(GameCore::ProjectTypes) = 0;  // virtual slot 163
    // No separate body
    virtual const char * GetTypeName(GameCore::ProjectTypes) = 0;  // virtual slot 164
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::ProjectTypes) = 0;  // virtual slot 165
    // No separate body
    virtual uint GetTypeCount_Projects() = 0;  // virtual slot 166
    // No separate body
    virtual uint GetTypeHash(GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 167
    // No separate body
    virtual uint GetTypeIndex(GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 168
    // No separate body
    virtual const char * GetTypeName(GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 169
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::GreatPersonIndividualTypes) = 0;  // virtual slot 170
    // No separate body
    virtual uint GetTypeCount_GreatPersonIndividuals() = 0;  // virtual slot 171
    // No separate body
    virtual uint GetTypeHash(GameCore::TurnTimerTypes) = 0;  // virtual slot 172
    // No separate body
    virtual uint GetTypeIndex(GameCore::TurnTimerTypes) = 0;  // virtual slot 173
    // No separate body
    virtual const char * GetTypeName(GameCore::TurnTimerTypes) = 0;  // virtual slot 174
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::TurnTimerTypes) = 0;  // virtual slot 175
    // No separate body
    virtual uint GetTypeCount_TurnTimers() = 0;  // virtual slot 176
    // No separate body
    virtual uint GetTypeHash(GameCore::RandomEventTypes) = 0;  // virtual slot 177
    // No separate body
    virtual uint GetTypeIndex(GameCore::RandomEventTypes) = 0;  // virtual slot 178
    // No separate body
    virtual const char * GetTypeName(GameCore::RandomEventTypes) = 0;  // virtual slot 179
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::RandomEventTypes) = 0;  // virtual slot 180
    // No separate body
    virtual uint GetTypeCount_RandomEvents() = 0;  // virtual slot 181
    // No separate body
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes) = 0;  // virtual slot 182
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Interfaces::IDefinitions2
namespace GameCore::Interfaces {
class IDefinitions2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c80c30
    IDefinitions2();
    // XP2 declaration 0x2c80c70
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetTypeHash(GameCore::UnitAbilityTypes) = 0;  // virtual slot 2
    // No separate body
    virtual uint GetTypeIndex(GameCore::UnitAbilityTypes) = 0;  // virtual slot 3
    // No separate body
    virtual const char * GetTypeName(GameCore::UnitAbilityTypes) = 0;  // virtual slot 4
    // No separate body
    virtual const char * GetTypeDisplayName(GameCore::UnitAbilityTypes) = 0;  // virtual slot 5
    // No separate body
    virtual uint GetTypeCount_UnitAbilityTypes() = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::Interfaces::IFeatureDefinition1 * GetDefinition(GameCore::FeatureTypes) = 0;  // virtual slot 7
};
}
#endif // XP2 scaffold
