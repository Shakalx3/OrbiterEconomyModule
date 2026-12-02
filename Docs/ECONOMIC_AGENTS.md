# OEM abstract economic agents

## Purpose

Economic agents are simulated organizations, not Orbiter vessels. They trade with the stock of registered economic locations (orbital stations and planetary spaceports) without creating physical ships, docking events, or player cargo manifests.

## First-run behavior

When `OEMData/economic_agents.cfg` is absent, OEM creates a starter profile if the economy has at least two registered locations and a cargo catalogue:

- Four default competitors: Terran Logistics, Lunar Freight Cooperative, Mars Trading Combine, and Solar Commerce Network.
- Each organization can operate at all registered economic locations, with a different home location, opening balance, activity interval, and partition of cargo policies.
- Cargo policies are distributed deterministically across the four agents; target quantities differ by agent.
- Activity intervals range from one to four simulation days.
- During this development phase, economic-agent configuration belongs to a new campaign baseline. Changes to the starter roster or profile schema may require deleting the disposable test OEMData set and starting clean; no migration of old test agent records or journals is provided.

The starter profile is written once. If fewer than two locations or no cargo definitions exist, an empty agent configuration is created instead.

## Configuration format

The file starts with:

```
OEM_ECONOMIC_AGENTS|1
```

Records are pipe-delimited. Text identifiers and names are encoded as hexadecimal UTF-8 bytes.

- `A|agentId|displayName|role|homeLocation|balance|unlimitedFunds|activityInterval|lastActivityTime|enabled`
- `L|agentId|operatingLocation`
- `P|agentId|cargoId|targetQuantity|maximumBuyPrice|minimumSellPrice`
- `I|agentId|cargoId|quantity|originLocation|unitCost`

Role values: `1=SUPPLIER`, `2=CUSTOMER`, `3=CARRIER`, `4=COMPETITOR`. Boolean fields are `0` or `1`. Use `-` for an empty opening cargo-origin location.

`activityInterval` is measured in simulation seconds. Credits and quantities are integer values. Cargo mass comes from the cargo catalogue, not from the agent file.

## Trading rules

- A buyer chooses the operating location with the lowest current dynamic buy quote, provided the location has stock and the agent can afford the purchase.
- A supplier can sell only cargo already present in its agent inventory.
- A competitor or carrier can buy and then sell at a different operating location.
- A sale is considered only when the destination's current sell-to-station quote covers the recorded purchase cost and the configured minimum sale price.
- Producer locations apply a 35% quote discount; consumer locations apply an 80% demand premium. This wider spread is intentional: it gives abstract traders a viable margin between source and sink markets while preserving stock-driven dynamic pricing.
- The station inventory is debited/credited by a normal cargo inventory transfer. Agent inventory and balance are updated in the same journalled transaction.
- No physical Orbiter vessel is created. An abstract sale is not a claim that a vessel flew or docked.

Route travel time is now distance-aware. The bridge resolves registered Orbiter locations each agent tick and estimates same-body spaceport routes with great-circle surface distance; station, inter-body, and mixed routes use current global endpoint separation as an explicitly abstract straight-line estimate. Transit time is distance divided by a nominal 10 km/s economic speed, with the agent's configured activity interval as a minimum. This is not a physical flight path or a simulated vessel. Transport capacity, a global intensity setting, and an in-game activity screen are intentionally outside the current scope. The current expansion focuses on a larger roster of abstract trading organizations.

## Persistence and recovery

`economic_agents.cfg` is the opening profile, not a continuously rewritten snapshot. Do not replace it with the current in-memory balances after trades: the global `economy.journal` is authoritative for committed agent trades. On startup, OEM loads the opening profile and replays agent trade records to reconstruct agent balance, inventory, cargo origin/cost basis, and last activity time together with station stock.

Keep the configuration and global journal together for an active campaign. For a deliberate clean test campaign during development, remove the entire disposable OEMData directory before launching the new build; do not selectively delete the journal while retaining post-trade stock/configuration files.
