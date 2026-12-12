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
