//------------------------------------------------------------------------------------------------
//! Medical kits and other supply items carried by a player of another faction cannot be dragged.
//! SCR_SupplyInventorySlotUI.IsDraggable only lets a supply item be dragged when its faction is the
//! player's, and every vanilla kit belongs to a faction (US, USSR, FIA). Custom loadouts and
//! faction-neutral arsenals easily give a player another faction's kit, which then cannot be moved.
//! This gives a supply or support station item the faction of the character carrying it, on the
//! server, so the faction replicates to every client.
modded class SCR_InventoryStorageManagerComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnItemAdded(BaseInventoryStorageComponent storageOwner, IEntity item)
	{
		super.OnItemAdded(storageOwner, item);

		if (Replication.IsServer())
			MKFF_AffiliateItemWithCarrier(item);
	}

	//------------------------------------------------------------------------------------------------
	//! Give a supply or support station item the faction of the character carrying it.
	//! The character is the owner of this manager; storageOwner is only the storage the item went into.
	protected void MKFF_AffiliateItemWithCarrier(IEntity item)
	{
		if (!item)
			return;

		if (!SCR_ResourceComponent.FindResourceComponent(item) && !item.FindComponent(SCR_BaseSupportStationComponent))
			return;

		FactionAffiliationComponent itemFacComp = FactionAffiliationComponent.Cast(item.FindComponent(FactionAffiliationComponent));
		if (!itemFacComp)
			return;

		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(GetOwner());
		if (!character)
			return;

		Faction faction = character.GetFaction();
		if (faction && itemFacComp.GetAffiliatedFaction() != faction)
			itemFacComp.SetAffiliatedFaction(faction);
	}
}
