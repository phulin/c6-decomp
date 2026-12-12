# City operation requests

The [function records](functions/city_operation_requests.tsv) cover the
cache, exported requests and game messages that feed the [production
queue](production.md). Bind a cache to one owner's city operation manager,
a map, the loaded production definitions and a live city lookup. Supply
the cached active flag independently of the current turn processor.

The two request paths differ when the player has already ended a turn.
At `0x271c5c0` the cache also accepts a player eligible to undo that
decision. The exported operation at `0x2c7c010` requires the cached active
flag. The context entry point forwards only the Build hash. Neither sender
looks up the city. Both queries do, and only the cache query acquires the
engine lock after decoding and before validation.

The message constructor at `0x2d215b0` sets type `0x7ce9adc2`. Its name
pointer relocates from `0x3c005a8` to `0x2f84702` in the pinned Linux XP2
library. Messages copy queue indices, mode, flags and the trailing byte,
and share the parameter object. Delivery looks up the current city. When
the city exists it calls Add with mode zero and refreshes the owner's
end-turn blocking state even when Add rejects the order. The manager
uses the insertion mode inside the request.

The synthetic checks cover a vanished city, human pause, cached and live
turn state, and removal of a queued item. The Granary fixture sends a
building hash through the context, cache, message and manager before
checking the recorded production outcome. The message transport, locking
and blocker subscribers are supplied by the caller. No engine run was used.

## Production order streams

The message body starts with the eight-byte component ID. Its request
stores the operation index and subtype, a parameter block when allocated,
then the insertion mode, destination and source indices. The trailing
request byte and the flags are copied in memory but are absent from this
stream. The reader resolves the handler before reading the parameters.

The request parameter version at `0x2f18e30` is 1. Every parameter block
stores the building, unit, military formation, district and project slots,
then modifiers and coordinates. The order inside `Build::Write` at
`0x2822620` uses version 2 from `0x2f18e34`. This layout includes flags,
only the selected production type, formation for units, then modifiers
and coordinates. Queue edits have no selected definition. Both readers
consume their version word unconditionally.

Supply the four definition hash spans in collection order. A row index
writes its type hash. An already resolved hash survives if the row exists.
A missing reference becomes all ones. Formation and operation IDs remain
signed 32-bit integers. The stream preserves auxiliary type slots and raw
coordinates separately from the selected index and resolved map tile.

`streams` checks little-endian field order against synthetic byte strings,
reverses all four tables before decoding and checks byte-for-byte
re-encoding. It also exercises edits, null parameters and truncated input.
The pinned instructions and version constants establish the layout.
The check does not compare an archived transport packet.
