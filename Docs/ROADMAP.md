## Economic specialization of locations (new design requirement)

- [ ] Introduce explicit, versioned economic profiles for registered locations. Profile selection must use location kind, celestial body and optional local industry tags; do not infer a complete industrial economy from Orbiter body properties alone.
- [ ] Earth surface bases default to life-support and biosphere production: food, medical supplies, oxygen and water. They may import industrial feedstock and specialist components.
- [ ] Surface bases on other planets and moons default to local extraction: body-appropriate ores, metals, minerals, water/ice and other raw resources. Define resource availability per celestial body rather than granting every resource everywhere.
- [ ] Orbital stations default to scientific and advanced-industry roles: electronics, instruments, precision components and other high-technology goods. Their recipes should consume imported/extracted materials and intermediate components.
- [ ] Preserve explicit exceptions and future special facilities: shipyards, heavy factories, research labs, refineries and specialist outposts can override the default profile without changing the location's physical identity.
- [ ] Apply each profile consistently to opening stock, renewable primary-resource sources, production recipes, market prices/availability and background-agent demand/supply. A location must not receive every recipe and every natural resource by default.
- [ ] Ensure production chains have viable inputs and sinks across the network. Avoid both infinite self-sufficiency and deadlocks where a location cannot obtain an essential imported input.
- [ ] Persist profile assignment and generated opening stock deterministically within a new campaign. Profile/schema changes are allowed to require a clean OEMData reset during this development phase; no migration or backward compatibility with disposable test configurations is required.
- [ ] Runtime-test a representative Earth base, off-world mining base and orbital research station, checking stock, production, trade flows and save/reload recovery.

## Procedural planetary opening stock (planned)

- [ ] Generate initial cargo stock from the selected location economic profile, not from one universal stock list.
- [ ] Derive eligible cargo categories and quantity ranges from explicit body/industry profiles; use bounded deterministic generation only within those rules.
- [ ] Persist the generated result in the normal per-location stock config so reloads never reroll it. A new profile baseline starts from a clean OEMData set; old test stock files and journals are disposable and are not migrated.
- [ ] Keep a configurable empty-stock mode and distinguish generated economic stock from physically loaded vessel cargo.

# Roadmap

## Recommended next work order

1. **Roadmap and validation cleanup** — keep completion marks aligned with confirmed in-game behavior; finish only the remaining targeted edge-case checks (ship sale at both location types, missing/renamed vessel recovery, and untested transfer rejection/docking cases).
2. **Maintenance balancing** — observe wear and repair costs over longer flights, tune the configurable rates, and only then consider condition-based engine or handling penalties.
3. **Economic location specialization** — implement explicit Earth/off-world/orbital profiles across starter stock, extraction, recipes, prices and agent behavior; then validate cross-location supply chains and trade. The four-agent roster remains a starting framework, not a substitute for location-specific economic roles.
4. **Mission issuers and reputation** — complete organization-specific issuer identities and independent reputation in generated and settled missions; then broaden mission objectives and abstract simulation-resolved missions.
5. **Unified OEM interface** — consolidate the existing MFD functions into one navigable interface while preserving transaction safeguards and the 35-character line limit.


### Phase 0 — first-run installation bootstrap

- [ ] Make the native module self-initializing so installation can consist of copying the single OEM DLL into the Orbiter module folder.
- [ ] On first load, resolve the module's own data root and create every required OEM directory automatically (including `OEMData` and any dedicated subdirectories).
- [ ] Generate a complete, valid starter configuration set for a new installation: account definition, cargo catalogue, empty cargo-service/station registries, and any required versioned state headers. Define safe, documented gameplay defaults rather than requiring the user to author files.
- [ ] Create only missing files. Never overwrite existing user configuration, campaign journals, stock files, or player progress; validate existing files and report malformed/incompatible data clearly.
- [ ] Keep generated planetary/station stock empty unless an explicit future starting-stock profile is enabled; first-run bootstrap must not fabricate cargo or physical vessel inventory.
- [ ] Make all ordinary setup and ongoing administration available in-game. Users must not need to edit configuration files or create folders manually.
- [ ] Add a first-run/bootstrap status report to the OEM MFD/log and tests for missing files, partial installations, existing custom files, and repeat launches.
- [ ] Verify a clean installation by copying only the built DLL into a fresh Orbiter installation, launching the simulator, and confirming that OEM creates its complete data tree and becomes ready without manual file preparation.

# Phase 0 — foundation (in progress)
- [x] Establish repository and development branch.
- [x] Record system boundaries and safety invariants.
- [x] Confirm Orbiter 2010 SDK headers are present in the repository.
- [x] Add first LuaMFD telemetry probe and validate it in Orbiter 2010.
- [x] Build the portable core and test harness in GitHub CI.
- [x] Verify native landed-state, vessel-position, surface-base enumeration, and 5 km distance path in a diagnostic MFD.
- [x] Validate `VESSEL::GroundContact()` in a separate diagnostic MFD in the target Orbiter installation.
- [x] Implement and runtime-validate the background bridge for takeoff/landing timestamps, vessel identity, body/base and distance.
- [x] Add portable takeoff/landing monitors and an idempotent simulation event journal with deterministic event IDs.
- [x] Add versioned journal serialization, atomic replacement, and recovery tests for an incomplete final record.
- [x] Build and runtime-validate the bridge-to-event-journal integration.
- [x] Build and runtime-validate journal persistence across scenario reloads.
- [x] Add a native MFD flight log with paging over persisted events.
- [x] Runtime-validate the flight log MFD in Orbiter 2010.
- [x] Add native docking/undocking observation and publish those events from actual dock-port state.
- [x] Runtime-validate docking/undocking event detection and journal display in Orbiter 2010.
- [x] Connect verified events to contract/cargo eligibility and settlement; delivery, VISIT and DOCK mission behavior has been runtime-confirmed by the user.
- [x] Generalize the native market location resolver to accept either a registered docked station or a landed vessel within 5 km of an Orbiter surface base.
- [x] Use the same explicit per-location stock configuration and global economy journal for planetary bases and stations.
- [x] Runtime-validate planetary-base BUY/SELL, stock accounting, and recovery after scenario restart in Orbiter 2010. The user confirmed planetary-base trading works.

## Phase A — career and persistence
- [ ] New company / career state beyond the explicitly configured opening account.
- [x] Company account ledger with idempotent transactions.
- [x] Versioned global economy journal with durable append and transactional recovery.
- [x] Use Orbiter simulation time for cargo and market operation timestamps.

## Phase B — stations, markets, and cargo
- [ ] Solar-system location identifiers and station definitions, shared by stations and planetary bases.
- [x] Add a versioned planetary spaceport registry with stable body/base IDs, coordinates, parent-body mass/radius, derived gravity/escape velocity, and VTOL pad/ILS metadata.
- [x] Runtime-validate the generated spaceport registry against the active Orbiter installation and compare its entries with the simulator's configured surface bases. The user confirmed the registry matches the bases actually present in the game.
- [x] Portable market catalog, quote engine, and atomic BUY/SELL transaction engine.
- [x] Global journal records market trades in the same ordered stream as cargo exchanges.
- [x] Native Location Market MFD (key M) with cargo selection, 1/5/10/MAX quantity selection, BUY/SELL operations, account/stock/manifest display, and registered-station or verified-spaceport access.
- [x] Add seven built-in commodities to the untouched legacy TEST-only starter catalogue while leaving user-customized catalogues unchanged.
- [x] Give every registered cargo service an independent opening inventory; add only missing built-in stock lines and preserve existing stock and journal history.
- [x] Seed built-in opening commodities at planetary spaceports after the cargo catalogue is initialized, including locations whose empty stock files were preloaded earlier during startup; preserve per-cargo history and existing balances.
- [x] Add stock-driven dynamic buy/sell prices per station: scarcity premium below target stock, surplus discount above target stock, and immutable historical quote values in the trade journal.
- [x] Display live station-specific buy/sell prices in the Location Market MFD and calculate affordability from the dynamic quote.
- [x] Add portable tests for dynamic pricing boundaries, bounded scarcity/surplus, station-specific prices and inventory-driven price changes.
- [x] Migrate built-in opening stock per commodity, preserving legacy TEST balances and journal history; allow unrelated cargo to be seeded after other goods have been traded.
- [x] Runtime-validate market purchases, sales, and correct opening balance in Orbiter 2010. (The user confirmed BUY/SELL and opening balance; restart recovery remains a separate check.)
- [x] Add portable abstract cargo manifests with transfer history, mass accounting and idempotent load/unload operations.
- [x] Add portable station-side stock accounting with explicit initial stock, load debits, unload credits, quantity bounds and idempotent transfer IDs.
- [x] Add a unified durable exchange journal that commits station-stock and vessel-manifest projections from one record and recovers them transactionally.
- [x] Persist cargo manifest transfer history through the global versioned, durable, idempotent economy journal.
- [x] Add a portable authorization gate requiring verified landed + ground-contact spaceport state or an explicitly recognized OEM cargo-service dock.
- [x] Require an explicit trusted cargo-service registry; arbitrary docked vessels cannot authorize transfers.
- [x] Add versioned, atomic persistence and corruption-safe loading for the trusted cargo-service allowlist.
- [x] Load the cargo-service allowlist in the native bridge and annotate actual dock/undock events for registered counterpart vessels.
- [x] Build and runtime-validate cargo-service registry loading and recognized-service dock/undock annotations in Orbiter 2010.
- [x] Integrate the global economy journal into native bridge startup and transfer commits; old test journals are ignored without being modified.
- [x] Persist explicit per-service initial-stock configuration and validate it before exchange replay; a missing file means zero stock.
- [x] Runtime-validate native global-journal exchange commit and recovery across scenario restart in Orbiter 2010.
- [x] Specify the global economy journal format, ordered replay model, unlimited station funds, and legacy migration safety.
- [x] Implement and test the portable global economy journal across stations and operation types.
- [x] Add a read-only legacy journal inspector that detects malformed files and refuses multiple non-empty streams without provable chronology.
- [x] Adopt clean-start policy: ignore test-era per-station exchange and per-vessel manifest journals; preserve them untouched and seed the global economy from explicit configuration.
- [x] Connect native cargo exchange commits and recovery to the global economy journal.
- [x] Build the updated Win32 Orbiter 2010 bridge and publish the rolling native release.
- [x] Runtime-validate clean global-journal startup, first exchange commit, and recovery after scenario restart in Orbiter 2010.
- [ ] Add stock-vessel cargo adapters only where a documented physical cargo interface exists.
- [x] Docking and spaceport-location observation through the Orbiter bridge.

### Production chains — in progress

- [x] Add a portable recipe model with location-bound input/output cargo lines, cycle scheduling, enable/disable state, and deterministic operation IDs.
- [x] Add durable atomic production commits to the global economy journal: all inputs are debited and all outputs credited together, with idempotent replay after scenario restart.
- [x] Recover each recipe's last committed simulation time from the journal so a restart cannot repeat a completed production cycle.
- [x] Add versioned, atomic persistence for editable production recipes and validate cargo IDs, unit masses, quantities, and economic locations at startup.
- [x] Connect scheduled recipes to the Orbiter simulation-time update loop and log each successful production cycle.
- [x] Generate starter recipes for every registered economic location on first initialization: water electrolysis, hydroponics, machinery fabrication, and medical synthesis. Existing recipe files are never overwritten.
- [x] Runtime-test input consumption, output creation, dynamic market price response, and save/reload recovery in Orbiter 2010. The user confirmed production and cargo behavior in-game; detailed insufficient-input edge-case coverage remains open.
- [ ] Tune production cycle lengths and quantities after observing the first in-game economic simulation; keep recipes configurable rather than hard-coding future balancing changes.

### Live vessel refuelling — implemented (runtime-confirmed)

- [x] Treat all propellant resources on a vessel as one unified OEM fuel commodity, regardless of Orbiter resource type or vessel-specific fuel naming. The player sees one aggregate fuel quantity and one aggregate capacity; no per-engine/per-resource fuel selection or chemical-type distinction is exposed.
- [x] Add a portable, tested aggregate propellant snapshot validator and deterministic multi-resource fill planner (`PropellantPlan`); it rejects invalid values, missing resources, and over-capacity requests without mutating an existing plan.
- [x] Use Orbiter's native propellant API to inspect every live resource: `GetPropellantCount`, `GetPropellantHandleByIndex`, `GetPropellantMass`, and `GetPropellantMaxMass`. Calculate vessel-wide current fuel and maximum capacity by summing the masses/capacities of all valid propellant resources; the read-only OEM Propellant Monitor was runtime-validated against live vessel data and dynamic fuel consumption.
- [x] Refuel the actual running vessel through Orbiter's live propellant resources, distributing the purchased aggregate quantity across available free capacity. This is physical tank mutation, not a CargoManifest-only counter.
- [x] Offer unified-fuel purchases at eligible registered economic stations and verified planetary spaceports, using the existing docking and landed/ground-contact/same-body spaceport checks.
- [x] Calculate purchasable quantity from aggregate live capacity minus aggregate current mass; reject overfill, invalid handles, non-finite values, negative quantities, and transactions with no available tank capacity. The portable fill planner is tested; the live read-only monitor validates the Orbiter snapshot path.
- [x] Treat fuel availability as unlimited at every eligible economic station and planetary spaceport; fuel is not represented as cargo stock.
- [x] Calculate the unified-fuel sale price contextually from the eligible location and celestial-body context.
- [x] Add a portable validated propellant purchase quote model. It carries the canonical location/body context and quoted unit rate, validates the full tank-fill plan and company balance, rounds fractional credit totals upward, and does not depend on fuel stock.
- [x] Define configurable fuel pricing inputs and retain the quoted price/context for the purchase transaction.
- [x] Commit each refuelling purchase idempotently to the global economy journal, charging the company account exactly once and persisting before/after per-resource and aggregate tank state for recovery. The user confirms that live refuelling works in Orbiter.
- [x] Add a portable prepared-transaction model that captures each resource's before/after mass and capacity alongside the immutable quote; classify restart recovery as finalize-charge, abort-unchanged, rollback-partial, or conflict without guessing.
- [x] Persist immutable PREPARED intent and one-way COMMITTED/ABORTED terminal records in a dedicated append-only, fsync-backed propellant transaction journal, with operation-ID idempotency, transition validation, and corruption/torn-tail refusal. This is separate from the existing v1 economy journal to preserve backward compatibility.
- [x] Add an idempotent propellant-charge record to the existing v1 global economy journal; replay debits the company ledger exactly once, and the portable tests cover duplicate calls, restart recovery, and insufficient-funds refusal.
- [x] Connect the propellant transaction journal to native startup and recovery; validate the re-enumerated vessel resources before reconciling pending operations.
- [x] Treat Orbiter propellant mass mutation as the physical commit operation: validate the fill plan, read back resulting masses, and handle rollback/recovery for interrupted operations.
- [x] Add the in-game Refuelling MFD (key U), showing location, body, aggregate fuel/capacity, price, balance, partial-fill and full-fill quotes, and explicit confirmation/cancel.
- [x] Runtime-confirm the live refuelling flow in Orbiter 2010. The user reports that refuelling currently works; exhaustive fault-injection and every recovery edge case remain a separate hardening task.

### Delivery-contract runtime coverage — runtime-confirmed

- [x] Runtime-validate delivery, automatic handover, payout, and recovery after scenario restart between orbital stations. The user confirmed the scenario reloads correctly and no duplicate payout occurs.
- [x] Runtime-validate a delivery contract whose origin is a verified planetary spaceport and destination is a registered orbital station.
- [x] Runtime-validate a delivery contract whose origin is a registered orbital station and destination is a verified planetary spaceport.
- [x] Runtime-validate a delivery contract between two planetary spaceports and verify canonical body-aware destination identity.
- [x] Runtime-validate landing + ground contact + same-body spaceport proximity, automatic cargo handover, stock accounting, contract completion, payout, and restart recovery without duplicate payout. The user confirmed the mission system works.


## Phase C — contracts
- [x] Portable delivery contract model with vessel, cargo, quantity, origin, destination, reward and deadline.
- [x] Evidence-based eligibility using post-acceptance origin loads and verified destination landing/docking events.
- [x] In-memory idempotent payout through the company ledger.
- [x] Durable contract acceptance/completion/payout history in the global economy journal; settlement and company payout are committed as one journal record and replay exactly once.
- [x] Native bridge integration and Delivery Contracts MFD (key D), with offers derived from configured source stock and other registered orbital stations or planetary spaceports; planetary destination inventories are available during journal recovery.
- [x] Runtime-validate delivery and payout recovery after scenario restart in Orbiter 2010. (The user confirmed that the scenario reloads correctly and no duplicate payout occurs.)

### Mission generation and contract system — implemented foundation; expansion planned

Current route-quote defaults are centralized in `MissionEconomicsConfig`: nominal estimate speed 10 km/s, 1.5 deadline margin, six-hour base allowance, one credit per estimated kilometre, 100-credit minimum reward, 500,000-credit reward cap, and a one-year maximum allowance. These are economic tuning assumptions, not Orbiter flight-performance predictions.

- [x] Replace first-match delivery destination selection with a complete eligible-location pool and a session-seeded pseudo-random choice, so registry/file order does not dictate every route; keep the selected destination stable while its pending offer is displayed.
- [x] Refresh unaccepted delivery offers once per in-game day; accepted contracts retain their original terms.
- [x] Runtime-test destination distribution across several registered planetary bases and orbital stations, confirming that changing the order of `spaceports.registry` does not change the selection bias. The user confirmed in Orbiter 2010 that destinations are selected randomly with no noticeable directional preference.
- [x] Give each base/station a variable local mission board with zero to three offers, generated from eligible cargo stock and reachable registered cargo-service destinations; an empty board is a valid result.
- [x] Resolve and validate the exact canonical origin location (including celestial body for planetary bases) before generating each mission; persist boards under canonical location keys while retaining legacy stock/journal storage IDs, with v1 board-file migration.
- [x] Use a consistent route-distance model: great-circle surface distance for same-body spaceport routes; Orbiter global endpoint separation as an explicitly typed estimate for station/orbital/inter-body combinations. The latter is a straight-line estimate, never represented as a proven flight path.
- [x] Derive each mission's deadline/time allowance and reward from its route distance through `MissionEconomicsConfig`, with configurable nominal speed, time margin, base allowance, per-kilometre reward, and minimum/maximum bounds; longer routes generally allow more time and pay more.
- [x] Persist generated mission-board contents and per-location generation state in `OEMData/mission_boards.dat`; offers remain stable across MFD refresh and scenario reload, and acceptance removes an offer from the shared board. Accepted missions retain their quoted reward/deadline in the economy journal.
- [x] Expand the existing delivery-contract prototype into a durable mission system, initially offering standalone missions while keeping the data model extensible to future multi-stage chains and campaigns.
- [x] Generate validated delivery offers procedurally from a curated starter pool of four compatible delivery templates (routine supply, priority delivery, regional logistics, and long-range logistics); validate registered locations, cargo catalogue, available stock, and Orbiter route observations before publishing. The starter templates are delivery variants, not yet separate non-delivery objective mechanics.
- [x] Assemble deterministic mission flavor text from reusable context-aware templates (routine supply, priority shortage, regional logistics, or remote logistics); text is stored with board v3 and carried into the accepted-contract journal, and every briefing matches the actual cargo and destination.
- [ ] Add more varied mission flavor-text templates, situational details, and phrasing so repeated offers feel less repetitive while remaining consistent with the actual cargo, issuer, origin, destination, and mission type.
- [x] Add validated objective rules for cargo delivery, verified spaceport visits, and verified station docking; match the exact vessel, target, body, acceptance time, deadline, and required cargo evidence. Visit/docking offers are generated from registered economic locations and presented in a separate MFD.
- [x] Add a portable lifecycle book for non-delivery objectives: acceptance, evidence-based completion, deadline expiry, cancellation, idempotent ledger payout, and replay hooks.
- [x] Add a persistent independent-objective board in `OEMData/objective_mission_boards.dat`, with deterministic zero-to-three visit/docking offers per registered economic origin and daily simulation-time refresh.
- [x] Add OEM Independent Missions MFD (key I), accept/cancel actions, exact Orbiter event verification, event-history reconciliation after restart, automatic payout, and deadline expiry.
- [x] Runtime-test visit and docking objectives in Orbiter, including completion and payout-once recovery after scenario reload. The user confirmed the mission system works.
- [x] Add durable global-economy-journal records for independent mission acceptance, verified completion evidence, settlement, expiry, and cancellation; replay restores mission state and credits the company ledger exactly once. Portable replay tests pass in CI, the Win32 Orbiter bridge links successfully, and the user confirmed runtime behavior.
- [x] Automatically load delivery-contract cargo into the vessel's OEM cargo manifest on acceptance, debit origin stock, and commit acceptance plus loading as one durable, replay-safe journal record. This is an accounting manifest, not a physical Orbiter payload API.
- [ ] Support two complementary mission classes: player-executed missions verified against actual Orbiter state/events, and abstract missions resolved entirely by the economic simulation without requiring physical NPC vessels.
- [ ] Do not require physical NPC ships, NPC transporters, escorts, rescue targets, or autonomous NPC piloting. Abstract organizations, carriers, customers, suppliers, and competitors may participate as economic agents without being instantiated as Orbiter vessels.
- [ ] Initial player-executed objective pool: cargo delivery, base/station supply, urgent delivery, verified spaceport visit, verified station docking, and research/route visits where the required position and dwell-time evidence can be measured reliably.
- [ ] Keep mission definition, generated mission instance, objective, conditions, reward, penalty, issuer/reputation, and journal/persistence as separate extensible concepts.
- [x] Persist delivery and independent-objective board offers and per-location generation state separately; daily refresh is based on Orbiter simulation time, while accepted mission state and objective evidence/payouts replay idempotently from the global economy journal.
- [x] On mission failure, apply both a monetary penalty and a reputation reduction. Declining an unaccepted offer has no penalty; cancellation/failure rules for accepted contracts must be explicit per mission. Runtime-validated in Orbiter 2010, including scenario reload.
- [ ] Track reputation independently for each organization/issuer; use it to influence future mission availability and offer quality, without implying the issuer is a physical NPC vessel. Stable default issuer identities are now assigned by canonical location class/body, while explicit `mission_issuers.cfg` mappings take precedence.
  - [ ] Add stable issuer IDs to delivery and independent mission definitions and persist them in the global journal with backward-compatible replay of legacy records.
  - [ ] Apply expiry penalties to the company account while applying reputation changes only to the issuing organization; keep company-wide reputation separate.
  - [ ] Give generated offers explicit issuer identities, then use issuer reputation to weight mission availability and procedural offer quality without changing already-published offers. Default issuer groups now include Terran logistics, lunar authority, Mars industry, orbital commerce, and frontier development.
- [x] Use Orbiter simulation time for deadlines and mission timing; never use wall-clock time.

### Primary resources, starter stock, and background production — in progress

- [x] Add a portable, profile-driven starter-stock initializer that only accepts untouched empty inventories; it never overwrites existing stock or transfer history.
- [x] Add bounded primary-resource source definitions and deterministic production intents using Orbiter simulation time, per-cycle output, and a maximum local stock cap.
- [x] Add versioned, atomically replaced persistence for primary-resource source definitions and scheduling state.
- [x] Add durable primary-production records to the global economy journal; replay adds stock exactly once, and duplicate operation IDs cannot create cargo twice.
- [x] Recover each source's last committed production timestamp from the global journal before scheduling resumes; reject source-definition conflicts and prevent an early extra cycle after a crash between journal commit and config save.
- [x] Apply configured one-time starter stock only to empty, history-free location inventories; preserve non-empty or journal-backed stock, clear the consumed opening quantity, and refuse to recreate a missing baseline if the global journal already references that location.
- [ ] Configure initial resource profiles and renewable sources according to location specialization: Earth life-support outputs; body-specific off-world extraction; orbital research/advanced-industry inputs and outputs. Keep resource types, quantities, cycle times and caps configurable.
- [ ] Remove the current universal assignment of the same natural-resource sources and production recipes to every location; recipes must be enabled only where the economic profile supports that industry.
- [x] Load primary-resource source definitions in the native bridge, commit due production using Orbiter simulation time, persist scheduler timestamps, and log each committed production cycle.

### Abstract economic agents and background trade — core implemented; controls and UI planned

- [x] Introduce abstract economic agents (organizations, suppliers, customers, carriers, and competitors) that exist only in the OEM economy model and do not require physical Orbiter vessels or NPC navigation AI.
- [x] Simulate background trade between abstract agents and registered orbital stations/planetary spaceports so the player is not the only economic actor in the solar system. The first default profile is one interplanetary trader; the configuration supports additional agents.
- [x] Model each agent's role, home/operating locations, cargo demand/supply policies, available funds or agreed unlimited-credit policy, and configurable activity cadence.
- [x] Execute background purchases and sales as real economic transactions: update the relevant location stock, agent inventory/balance where applicable, and market supply/demand using deterministic, auditable transaction records.
- [x] Never create cargo from nowhere or allow stock to become negative. Purchases require configured station stock; sales require agent inventory and a different destination location.
- [x] Distinguish abstract economic stock movement from physical vessel cargo and player CargoManifest transfers. Background trades use the OEM-AGENT identity and never create or move an Orbiter vessel.
- [x] Use simulation time for trade scheduling. Activity is rate-limited in wall time, while due checks use simulation timestamps; journal replay prevents duplicate transactions after reload.
- [x] Persist agent definitions/opening state in versioned economic_agents.cfg and replay balances, inventory, cargo origin/cost basis, and activity timestamps from the global economy journal.
- [x] Expand the default agent roster from one trader to four named economic organizations with distinct home locations, opening balances, cargo-policy partitions, and activity intervals. Merge missing default organizations into existing opening profiles before journal replay without overwriting existing records.
- [ ] Specialize agent policies and route choices around the production/consumption profiles of locations: agents should connect terrestrial life-support producers, off-world resource exporters and orbital technology consumers rather than trading an arbitrary equal mix of every cargo.
- [ ] Runtime-test that the expanded roster produces varied trade flows across orbital stations and planetary spaceports without exhausting essential inventories or creating persistent deadlocks.
- [x] Replace the fixed inter-location wait with distance-aware transit estimates: same-body spaceports use great-circle surface distance; other routes use current Orbiter global endpoint separation as an explicitly abstract straight-line estimate. Transit uses a nominal 10 km/s economic speed and never falls below the agent activity interval.
- [ ] Validate that the expanded agent roster produces varied but stable trade flows across orbital stations and planetary spaceports without exhausting essential inventories or creating persistent deadlocks.

### Player fleet ownership and ship purchasing — core implemented; edge-case validation planned

Orbital purchasing and initial fuel delivery have been implemented and runtime-tested by the user. Planetary-surface purchasing is implemented on `feature/ship-purchasing` and runtime-tested by the user: vessel creation, initial fuel, and scenario save/reload work. Automatic DeltaGlider landing-gear deployment remains an accepted vehicle-specific limitation.

- [x] Portable ship catalogue, delivery-compatibility and affordability quote model with automated tests, including surface-only delivery eligibility.
- [x] Discover installed vessel classes from `Config/Vessels` and require the configured module DLL (or built-in Orbiter module); discovery alone never grants sale eligibility.
- [x] Restrict the purchasable catalogue to an explicit `OEMData/shipyard_catalog.cfg` allowlist; create a commented empty template by default, with per-class display name, fixed price, size and orbital/surface delivery flags. Unlisted vessel classes are excluded.
- [x] Persist purchased-vessel ownership in a versioned fleet registry with atomic replacement, idempotent identity and corruption-safe loading.
- [x] Add OEM Shipyard MFD (key B) with two-step confirmation and OEM Player Fleet MFD (key V); filter available classes by the current orbital or planetary delivery location.
- [x] Create real Orbiter vessels through `oapiCreateVesselEx`.
- [x] For orbital shipyards, use a size-scaled radial delivery offset from a registered free-flight station and reject a point within the clearance radius of another vessel.
- [x] For planetary shipyards, resolve the registered base and body coordinates, choose a nearby candidate surface position, reject occupied positions, and create the vessel in a landed state.
- [x] Deliver an initial fuel reserve equal to 10% of actual combined tank capacity; charge it separately using the existing location/body-specific propellant pricing and durable propellant transaction journal.
- [x] Persist ownership before charging through the existing version-1 durable debit record; startup reconciliation removes uncharged purchase intents and orphaned OEMBUY vessels.
- [x] Add configurable class-specific prices and orbital/surface delivery rules through the shipyard allowlist.
- [x] Add optional per-class surface gear key handling; the stock DeltaGlider catalogue entry sends its G key to deploy landing gear after planetary creation.
- [x] Close automatic landing-gear deployment as an accepted limitation: the configured DeltaGlider G-key attempt did not deploy the gear in the user's Orbiter runtime. Ship creation, fuel delivery, and persistence work; do not block shipyard progress on this vehicle-specific issue.
- [x] Initial fleet MFD shows purchased vessels, presence/missing status, class, acquisition price and acquisition location.
- [x] User runtime-tested orbital purchase, vessel creation, initial 10% fuel, separate fuel debit and scenario reload; no repeated purchase debit occurred after reload.
- [x] User runtime-tested planetary purchase: the vessel is created at the surface shipyard, receives its initial fuel reserve, and survives scenario save/reload. Landing gear remains retracted; this is an accepted limitation.
- [x] Runtime-test insufficient funds for combined ship and initial fuel. The user confirmed the insufficient-funds case behaves correctly.
- [ ] Runtime-test missing/renamed vessels and recovery from interrupted surface delivery.
- [x] Expand fleet MFD for OEM-purchased vessels only to show each vessel's current location; do not add remote control or remote management actions. Vessel control remains a physical focus transfer that requires the existing proximity/docking conditions.
- [x] Resolve fleet display location from each vessel's own live Orbiter handle (registered station, docked partner, landed base/body, orbiting body, or free flight); keep each displayed line within the 35-character MFD limit.
- [x] Runtime-test fleet location display across the relevant vessel states; user confirmed that all location displays work correctly, including for non-focused vessels.
- [x] Treat every non-focused owned vessel as mothballed: no fuel, maintenance, storage, or other recurring charges. Apply operating costs and maintenance only to the currently focused player vessel.
- [x] Add physical control transfer to an OEM-purchased vessel from the fleet MFD. The target must exist in the current scenario and be recorded in the OEM purchase registry; transfer uses Orbiter focus switching without creating, deleting, or repositioning vessels.
- [x] Require free-flight targets to be within 100 metres of the currently focused vessel.
- [x] Allow transfer to a docked target when the focused vessel is docked directly to that target, or when both vessels share the same docking partner (station or ship); transfer never detaches either vessel.
- [x] User runtime-tested fleet focus transfer on a planetary surface; the active vessel switched to the purchased target without Orbiter crashing.
- [x] User runtime-tested docking two ships and transferring control between them; docking and focus transfer both work.
- [x] Runtime-test free-flight proximity transfer at an orbital station and a planetary spaceport. The user confirmed control transfer works in both free-flight contexts.
- [ ] Runtime-test rejection outside 100 metres, direct ship-to-ship transfer, transfer between ships sharing a station/ship docking partner, and rejection when not physically connected.

- [x] Add a 70% resale valuation based on the original OEM acquisition price, rounded down using overflow-safe integer arithmetic.
- [x] Add replay-safe ship-sale journal entries that credit the company account exactly once; reconcile sold purchase records and remove leftover scenario vessels after reload.
- [x] Add fleet MFD sale preparation and explicit confirmation; only OEM-purchased vessels are eligible, and the currently focused vessel cannot be sold.
- [x] Require the sold vessel to be physically present at a registered orbital station or planetary spaceport; refuse sale while OEM cargo or active assigned missions/contracts remain.
- [x] Runtime-test ship sale in Orbiter: 70% of the original purchase price is credited to the company account, the vessel is physically removed, disappears from the fleet list, and does not return after scenario reload; no duplicate payout occurs.
- [ ] Repeat ship-sale runtime validation at both an orbital shipyard and a planetary spaceport.

- [x] Define the OEM fleet strictly as vessels recorded by a successful OEM ship purchase. Ordinary scenario vessels and economic stations are not automatically added to the fleet.
- [x] Keep station identity separate from cargo-service permissions. Cargo-service permission does not implicitly register a vessel as an economic station; this separation is implemented and was tested in Orbiter.
- [x] Reconcile OEM purchase records against live Orbiter vessels on scenario load; retain missing purchase records for recovery and display them as missing.
- [x] Apply fleet management and sale eligibility only to vessels present in the OEM purchase registry.

- [x] Add a persistent player-owned vessel registry, separate from the general list of vessels currently present in Orbiter; purchased-vessel ownership survives scenario reloads and is reconciled against durable purchase debits.
- [x] Add an in-game ship catalogue based on explicitly approved vessel classes that are actually installed in the user's Orbiter configuration; scan Config/Vessels, validate the class and referenced module, and apply the `shipyard_catalog.cfg` allowlist.
- [x] Support purchasing an available ship from an eligible registered orbital station or registered planetary surface spaceport, with class, price and delivery location shown before confirmation.
- [x] Use the Orbiter SDK live vessel-creation API (`oapiCreateVesselEx`) and `VESSELSTATUS2` to instantiate a real vessel during the running simulation.
- [x] Validate installed class, account balance, delivery eligibility, reference body/base and vessel spawn clearance before charging. Persist ownership before the existing v1 durable debit; startup reconciliation removes uncharged intents/orphans, and purchase IDs are idempotent.
- [x] Persist ownership independently of runtime vessel handles and reconcile purchase records against the durable company debit and vessel name on scenario load. Missing vessels remain recorded and are shown as missing.
- [x] Integrate purchases with the company ledger using the existing backward-compatible v1 durable debit record, plus the separate persistent fleet registry. The journal schema/version is unchanged.
- [x] Add the initial OEM Player Fleet MFD showing purchased ships, presence/missing status, class, acquisition price and acquisition location.
- [x] Treat SDK vessel creation as creation of an instance of an already installed vessel class, not arbitrary generation of a new spacecraft design.

### Unified OEM in-game interface — planned

- [ ] Replace the collection of separate OEM MFD screens with one unified OEM interface, so the player does not have to switch Orbiter MFD modes to reach routine functions.
- [ ] Bring the existing functions into one consistent shell with an in-interface section/navigation system: overview/dashboard, market and cargo, contracts and independent missions, refuelling, shipyard and fleet, flight log/cargo manifest, and economic administration.
- [ ] Preserve the existing business logic, persistence, permissions, and transaction-confirmation safeguards while consolidating presentation and input handling; this is a UI integration, not a rewrite of the underlying systems.
- [ ] Provide a persistent overview with key company/fleet/location information and clear status/notifications, while keeping detailed screens one or two navigation actions away.
- [ ] Standardize controls and selection behavior across sections, including keyboard/MFD button navigation, paging, back navigation, and contextual actions; avoid conflicting key assignments between modules.
- [ ] Keep the interface usable within Orbiter's MFD dimensions: **hard limit of 35 characters per text line** (including headings, status messages, menus, and button labels); wrap or paginate longer content, use concise summaries, and do not rely on multiple simultaneously open MFDs.
- [ ] Add a migration/compatibility pass so existing individual MFD entry points can remain available temporarily during development, then retire redundant registrations only after the unified interface has equivalent coverage.
- [ ] Runtime-test every consolidated section in Orbiter 2010, including market transactions, mission acceptance/completion, refuelling, ship purchase, fleet transfer, and save/reload behavior.

### Ship maintenance — runtime-confirmed
- [x] Add a portable maintenance model with per-vessel condition and accumulated flight time.
- [x] Accumulate wear only while an OEM-owned vessel is the active focus and is airborne; inactive fleet vessels and parked vessels remain mothballed.
- [x] Set the initial test rate to 0.1% condition loss per 10 hours of active flight (1 basis point per flight hour); keep the rate easy to rebalance.
- [x] Persist maintenance condition and flight time in OEMData/ship_maintenance.dat.
- [x] Show condition and flight hours in the Player Fleet MFD.
- [x] Add full repair at registered orbital stations and planetary spaceports, with payment through the company economy journal.
- [x] Runtime-test wear accumulation, save/reload, repair eligibility, repair pricing, and persistence after repair in Orbiter. The user confirmed that the full flow works and maintenance state and account balance survive a full simulator restart.
- [ ] Revisit wear rate and repair cost after the first gameplay test; do not apply any physical-stat or handling penalties until this phase is verified.

## Phase E — fleet and company growth
- [x] Active-vessel operating costs and maintenance only; inactive owned vessels remain mothballed and incur no recurring costs.
- [ ] Stock-vessel adapters, then documented third-party adapters.
- [ ] Company levels, hiring, and fleet management.

## Acceptance tests for the first playable release
- Module loads in the confirmed Orbiter installation.
- Career can be created, saved, closed, and reloaded.
- Purchase changes both account ledger and cargo manifest exactly once.
- Docking is detected from Orbiter state, not a UI button.
- Spaceport landing requires landed + ground contact + distance <= 5 km from a base on the same body.
- Delivery is rejected for the wrong vessel, location, or cargo.
- Valid delivery pays once, including after save/reload.
- Time acceleration and large simulation-time jumps do not duplicate production or payouts.
