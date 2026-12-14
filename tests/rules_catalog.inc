// Row type, availability of both name overloads and FindIndex, extra row getters.
// LINK compares the target collection index, retaining null separately from index zero.
COLLECTION(Unit, true,
    VALUE(Cost) VALUE(Maintenance) VALUE(Combat) VALUE(RangedCombat) VALUE(Range)
    LINK(PrereqTech, Technology) LINK(PrereqCivic, Civic) LINK(PrereqDistrict, District)
    LINK(StrategicResource, Resource))
COLLECTION(Building, true,
    VALUE(Cost) VALUE(Maintenance) VALUE(Housing) VALUE(DefenseModifier)
    LINK(PrereqTech, Technology) LINK(PrereqCivic, Civic) LINK(PrereqDistrict, District))
COLLECTION(District, true,
    VALUE(Cost) VALUE(Maintenance) VALUE(Housing)
    LINK(PrereqTech, Technology) LINK(PrereqCivic, Civic))
COLLECTION(Improvement, true,
    VALUE(DefenseModifier) LINK(PrereqTech, Technology) LINK(PrereqCivic, Civic))
COLLECTION(Civilization, true, PROPERTIES())
COLLECTION(Leader, true, )
COLLECTION(Resource, false,
    VALUE(Happiness) LINK(PrereqTech, Technology) LINK(PrereqCivic, Civic))
COLLECTION(Technology, false, VALUE(Cost) LINK(Era, Era))
COLLECTION(Civic, false, VALUE(Cost) LINK(Era, Era))
COLLECTION(Policy, false, LINK(PrereqTech, Technology) LINK(PrereqCivic, Civic))
COLLECTION(Era, false, VALUE(ChronologyIndex))
COLLECTION(Yield, false, )
COLLECTION(Terrain, false, VALUE(DefenseModifier) VALUE(Appeal))
COLLECTION(Feature, false, VALUE(DefenseModifier) VALUE(Appeal))
COLLECTION(Religion, false, )
COLLECTION(GreatPersonIndividual, false, LINK(Era, Era))
COLLECTION(UnitPromotion, false, )
COLLECTION(UnitCommand, false, )
