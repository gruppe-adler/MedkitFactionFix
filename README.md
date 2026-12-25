<p align="center">
    <img src="thumbnail.png" width="512" alt="GRAD Medkit Faction Fix">
</p>

<p align="center">
    <a href="https://reforger.armaplatform.com/workshop/7BE839119362CA4F">
        <img src="https://img.shields.io/badge/Workshop-Arma%20Reforger-orange.svg?style=flat-square" alt="GRAD Medkit Faction Fix on the Workshop">
    </a>
    <a href="https://www.bohemia.net/community/licenses/arma-public-license">
        <img src="https://img.shields.io/badge/License-APL-red.svg?style=flat-square" alt="GRAD Medkit Faction Fix License">
    </a>
</p>

# GRAD Medkit Faction Fix

## Summary
GRAD Medkit Faction Fix is a mod for Arma Reforger that lets players drag medical kits and other supply items that belong to another faction.

In the unmodded game, a supply item can only be dragged in the inventory if its faction is the player's. There are three vanilla medical kits: US, USSR and FIA. A player holding another faction's kit can't move it to a quick slot or another container, it snaps back.

This happens with:
- Factions without a kit of their own. RHS adds the factions RHS_USAF, RHS_AFRF and RHS_ION but no medical kit, so their players can't drag any medical kit.
- Custom loadouts, faction-neutral arsenals and kits picked up from someone else

## Features
- A supply item that goes into a character's inventory gets the faction of that character: picked up, moved from another player, spawned by a loadout or arsenal, taken from a vehicle or looted from a body
- Covers every item with a supply (resource) or support station component and a faction, such as the medical kit
- Works for any faction, also ones that have no kit of their own
- Runs on the server, the faction is replicated to the players
- No settings, no dependencies

## What stays the same
- Items in vehicles, crates and arsenals keep their faction
- All other items, such as bandages and weapons

## Good to know
- The mod has to be loaded on the server. Players download it when they join.
- A kit taken from the enemy becomes yours. In PvP, players can use enemy kits they picked up, which the unmodded game prevents.
- The faction is set when the item enters a character's inventory. If the character changes faction later, the items it already carries keep the old one.
- Tested with Arma Reforger 1.9.0.42 on a dedicated server, with ACE Medical and the 2HGZ Loadout Manager and AutoArsenal.

## For modders
Everything is in [one script](Scripts/Game/MKFF/MKFF_SCR_InventoryStorageManagerComponent.c). It mods `SCR_InventoryStorageManagerComponent.OnItemAdded`: on the server, after `super`, it sets the item's `FactionAffiliationComponent` to the faction of the character that owns the inventory manager. Only items with an `SCR_ResourceComponent` or `SCR_BaseSupportStationComponent` are changed, and only in inventories of an `SCR_ChimeraCharacter` with a faction.

The drag check is `SCR_SupplyInventorySlotUI.IsDraggable`, which calls `SCR_ResourceComponent.CanBeUsedByCharacter` on the player's client.

## Links
- Workshop: https://reforger.armaplatform.com/workshop/7BE839119362CA4F
- Discord: https://discord.com/invite/ZDqp45q
- Website: https://gruppe-adler.de/home

## License
GRAD Medkit Faction Fix is licensed under the [Arma Public License (APL)](https://www.bohemia.net/community/licenses/arma-public-license).
