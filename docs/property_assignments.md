# Definition property assignments

The [property assignment records](functions/property_assignments.tsv) cover
523 SQL getters, 519 assignment methods, 92 delegated setters and the boost
collection index setter. The other four query and assignment pairs already
have records in [property builders](functions/property_builders.tsv) and
[definition builder](functions/definition_builder.tsv).

Run `python3 tools/property_assignments.py` against the pinned XP2 image and
DWARF cache. It checks both static methods and the builder base, follows each
RIP-relative load to the SQL string and each tail jump to its exact setter,
then matches the pointer store or collection move to the row field offset.
The [resolver check](../tools/property_assembly.py) covers row ID binding,
column zero reads, lookup, assignment order and reset.

The `definition_property_assignments` test executes the 523 queries against
synthetic in-memory SQLite tables. It checks missing and matching IDs, joins,
negative row IDs, ascending order and scalar limits. It separately exercises
replacement and clearing on concrete rows, including duplicate references.
The `definition_property_builders` test covers both resolver templates end
to end on selected rows. These are static and synthetic checks. A live XP2
run with the stock database has not been compared.

Ordinary definition rows borrow pointers. Some gameplay views use signed
indices, with -1 for a missing reference, or optional values. They require
stable indices before assignment. TurnPhase copies its active segment and
Congress copies the option and modifier of each effect. These copies do not
reflect subsequent edits to the linked rows. The resolver omits missing
targets before supplying a collection.

## Pending assignments

* `0x2288f50` and `0x2322430` store civic and technology prerequisite links.
  The gameplay vectors contain the final prerequisite IDs. Preserve late
  resolution of the link rows before using those IDs.
* `0x2292e50` stores feature removal links. A removal's yield reference may
  be resolved later. The gameplay view currently holds yield IDs and amounts.
* `0x23204d0` links resource consumption to a resource. The stockpile setter
  takes a different resource view from the one in the definition collection.
  Reconcile the two owners before assigning the pointer.
