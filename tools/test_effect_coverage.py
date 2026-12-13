import sqlite3
import unittest

from effect_coverage import catalog, rank_scenarios, reachable


class EffectCoverage(unittest.TestCase):
    def test_ranking_counts_shared_types_once_per_domain(self):
        rows = [
            ("leader", "A", "common", "C", 0, 1, ""),
            ("leader", "B", "common", "C", 0, 1, ""),
            ("leader", "B", "extra", "E", 0, 1, ""),
            ("leader", "A", "hit", "H", 1, 1, ""),
            ("building", "A", "common", "C", 0, 1, ""),
        ]
        self.assertEqual(list(rank_scenarios(rows)), [
            ("building", "A", 1, 1, "common"),
            ("leader", "B", 2, 2, "common,extra"),
        ])

    def test_arg_collections_and_nested_rules(self):
        with sqlite3.connect(":memory:") as db:
            db.executescript("""
                CREATE TABLE Victories(VictoryType,RequirementSetId);
                INSERT INTO Victories VALUES ('default','outer');
                CREATE TABLE Defeats(DefeatType,RequirementSetId);
                CREATE TABLE Leaders(LeaderType,InheritFrom);
                INSERT INTO Leaders VALUES ('human','base');
                CREATE TABLE LeaderTraits(LeaderType,TraitType);
                INSERT INTO LeaderTraits VALUES ('base','trait');
                CREATE TABLE CivilizationTraits(CivilizationType,TraitType);
                CREATE TABLE TraitModifiers(TraitType,ModifierId);
                INSERT INTO TraitModifiers VALUES ('trait','m1');
                CREATE TABLE BuildingModifiers(BuildingType,ModifierId);
                INSERT INTO BuildingModifiers VALUES ('temple','m2');
                CREATE TABLE Modifiers(ModifierId,ModifierType,OwnerRequirementSetId,SubjectRequirementSetId);
                INSERT INTO Modifiers VALUES ('m1','grant',NULL,NULL),('m2','grant',NULL,'outer');
                CREATE TABLE DynamicModifiers(ModifierType,EffectType,CollectionType);
                INSERT INTO DynamicModifiers VALUES ('grant','apply','owner');
                CREATE TABLE ModifierArguments(ModifierId,Name,Value);
                INSERT INTO ModifierArguments VALUES ('m1','ModifierId','m2'),('m2','ModifierId','m1');
                CREATE TABLE RequirementSetRequirements(RequirementSetId,RequirementId);
                INSERT INTO RequirementSetRequirements VALUES ('outer','test'),('inner','count');
                CREATE TABLE Requirements(RequirementId,RequirementType);
                INSERT INTO Requirements VALUES ('test','nested'),('count','equals');
                CREATE TABLE RequirementArguments(RequirementId,Name,Value);
                INSERT INTO RequirementArguments VALUES ('test','RequirementSetId','inner'),
                    ('count','CollectionType','teams'),('count','Other','ignored');
            """)
            graph = catalog(db)
        tokens = {'nested', 'equals', 'teams'}
        self.assertEqual(reachable(graph, ('victory', 'default')), tokens)
        for root in [('building', 'temple'), ('leader', 'human')]:
            self.assertEqual(reachable(graph, root), tokens | {'apply', 'owner'})


if __name__ == "__main__":
    unittest.main()
