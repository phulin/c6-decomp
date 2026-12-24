# Definition property assignments

The [property assignment records](functions/property_assignments.tsv) cover
523 SQL getters, 523 assignment methods, 94 delegated setters and the boost
collection index setter. The other four query and assignment pairs already
have records in [property builders](functions/property_builders.tsv) and
[definition builder](functions/definition_builder.tsv).

Run `python3 tools/property_assignments.py` against the pinned XP2 image and
DWARF cache. It checks both static methods and the builder base, follows each
RIP-relative load to the SQL string and each tail jump to its exact setter,
then matches the pointer store or collection move to the row field offset.

A live XP2
run with the stock database has not been compared.

TurnPhase copies its active segment and
Congress copies the option and modifier of each effect. These copies do not
reflect subsequent edits to the linked rows. The resolver omits missing
targets before supplying a collection.

## Late references

Civic, Technology and Feature retain ordered references to CivicPrereq,
TechnologyPrereq and Feature_Remove rows. Graph initialization reads the
target collection indices when building the game nodes. Player requirement
progress traverses the definition links directly. Feature removal yields
and amounts remain on the linked rows.

The stockpile still takes a span of definitions.
